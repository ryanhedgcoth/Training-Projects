#include <arpa/inet.h>
#include <dirent.h> // DIR
#include <fcntl.h>  // open, creat()
#include <limits.h> // realpath, PATH_MAX
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>    // strnlen, strcmp
#include <sys/stat.h>  // stat()
#include <sys/types.h> // ssize_t
#include <unistd.h>    // read() // access()

#include "filesystem.h"
#include "protocol.h"
#include "utils.h"

static char * fs_root      = NULL;
static size_t size_fs_root = 0;

int
filesystem_init (char * dir)
{
    int exit_status = EXIT_FAILURE;

    if (NULL == dir)
    {
        PRINT_DEBUG("filesystem_init: Invalid arg (Null pointer).\n");
        goto END;
    }

    fs_root      = realpath(dir, NULL);
    size_fs_root = strnlen(dir, PATH_MAX - 3); // PATHMAX + char + '/' + '\0'

    if (PATH_MAX <= size_fs_root)
    {
        printf(" [!] -- Filesystem root name too long.\n\n");
        goto END;
    }

    printf(" *  Verifying root directory exists...\n");

    if (NULL == fs_root)
    {
        printf(" *  '%s' doesn't exist. Attemping to create it... ", dir);
        fs_root = calloc(size_fs_root + 1, sizeof(char));
        fs_root = strncpy(fs_root, dir, size_fs_root);

        exit_status = mkdir(fs_root, S_IRWXU | S_IRWXG | S_IRWXO);
        if (EXIT_SUCCESS == exit_status)
        {
            printf("Success.\n");
        }
        else
        {
            printf("\n *  Failed to create root directory: %s\n\n", fs_root);
        }
    }

    size_fs_root = strnlen(fs_root, PATH_MAX);
    printf("\n\n    FS ROOT: %s \n\n\n", fs_root);

    exit_status = EXIT_SUCCESS;

END:
    return exit_status;
}

void
filesystem_shutdown ()
{
    free(fs_root);
}

char *
get_rel_name (char * name)
{
    char * fullname  = NULL;
    size_t name_len  = 0;
    size_t total_len = 0;

    if (NULL == name)
    {
        PRINT_DEBUG("get_rel_name: Invalid arg (Null pointer).\n");
        goto END;
    }

    name_len  = strnlen(name, PATH_MAX - size_fs_root);
    total_len = name_len + size_fs_root;

    if (PATH_MAX <= total_len)
    {
        printf(" !  File name is too long.\n\n");
        goto END;
    }

    char separator = '/';
    total_len += sizeof(separator) + sizeof('\0');
    fullname = calloc(total_len, sizeof(char));

    strncat(fullname, fs_root, size_fs_root);
    strncat(fullname, &separator, sizeof(char));
    strncat(fullname, name, name_len);

END:
    return fullname;
}

size_t
get_filesize (char * filename)
{
    size_t size    = 0;
    FILE * getfile = NULL;

    if (NULL == filename)
    {
        PRINT_DEBUG("get_filesize: Illegarl arg (Null pointer).\n");
        goto END;
    }

    getfile = fopen(filename, "rb");
    if (NULL == getfile)
    {
        printf(" !  Failed to open file for reading.");
        goto END;
    }

    int seek_status = fseek(getfile, 0, SEEK_END);
    if (EXIT_SUCCESS != seek_status)
    {
        PRINT_DEBUG("get_filesize: fseek failure\n\n");
        fclose(getfile);
        goto END;
    }

    size = ftell(getfile);
    fclose(getfile);

END:
    return size;
}

return_code_t
file_get (char * name, query_t * query)
{
    return_code_t ret_code     = RET_SUCCESS;
    int           check_exists = EXIT_FAILURE;
    char *        fullname     = NULL;
    int           getfile_fd   = -1;
    size_t        filesize     = 0;

    printf("User is requesting file '%s'...\n", name);

    fullname = get_rel_name(name);
    if (NULL == fullname)
    {
        ret_code = RET_FAILURE;
        goto END;
    }

    check_exists = access(fullname, F_OK);
    if (EXIT_SUCCESS != check_exists)
    {
        printf("File '%s' doesn't exist.\n\n", fullname);
        ret_code = RET_FAILURE;
        goto FREE_ON_FAIL;
    }

    printf("Getting '%s'\n\n", fullname);

    filesize = get_filesize(fullname);
    if (MAX_FILE_SIZE < (filesize))
    {
        printf("File is too large. Aborting.\n\n");
        ret_code = RET_FAILURE;
        goto FREE_ON_FAIL;
    }

    getfile_fd = open(fullname, O_RDONLY);
    if (0 > getfile_fd)
    {
        printf("Failed to open file for reading.\n\n");
        ret_code = RET_FAILURE;
        goto FREE_ON_FAIL;
    }

    size_t bytes_read
        = read(getfile_fd, query->response + OFFSET_GET_CONTENT, filesize);

    if (bytes_read != filesize)
    {
        printf("Failed to read all data from %s\n\n", fullname);
    }

    printf("read %zu bytes\n", bytes_read);
    uint32_t net_ord_bytes_read = htonl(bytes_read);

    memcpy(query->response + OFFSET_FILENAME_LEN,
           &net_ord_bytes_read,
           SIZE_CONTENT_LEN);

    query->size_response = bytes_read + OFFSET_GET_CONTENT;

    close(getfile_fd);

FREE_ON_FAIL:
    free(fullname);

END:
    return ret_code;
}

return_code_t
file_put (char * name, query_t * query)
{
    return_code_t ret_code     = RET_SUCCESS;
    int           check_exists = EXIT_FAILURE;

    int     fd_newfile     = -1;
    size_t  filesize       = 0;
    size_t  bytes_written  = 0;
    char *  fullname       = NULL;
    uint8_t overwrite_flag = 0;

    printf("User sent file '%s'...\n", name);

    fullname = get_rel_name(name);
    if (NULL == fullname)
    {
        ret_code = RET_FAILURE;
        goto END;
    }

    memcpy(&overwrite_flag,
           query->request + OFFSET_PUT_OVERWRITE_FLAG,
           sizeof(overwrite_flag));

    if ((OVERWRITE_YES != overwrite_flag) && (OVERWRITE_NO != overwrite_flag))
    {
        printf("Invalid overwrite flag: %u\n\n", overwrite_flag);
        goto FREE_ON_FAIL;
    }

    check_exists = access(fullname, F_OK);
    if (EXIT_SUCCESS == check_exists)
    {
        if (OVERWRITE_NO == overwrite_flag)
        {
            printf("File already exists: %s\n", fullname);
            printf("Overwrite code is NO. Doing nothing.\n\n");
            ret_code = RET_FAILURE;
            goto FREE_ON_FAIL;
        }
        else
        {
            remove(fullname);
        }
    }

    printf("Writing '%s' to filesystem.\n\n", fullname);
    fd_newfile = open(fullname, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_newfile < 0)
    {
        printf(" !  Failed to open file for writing.\n\n");
        ret_code = RET_FAILURE;
        goto FREE_ON_FAIL;
    }

    memcpy(&filesize,
           query->request + OFFSET_PUT_CONT_LEN,
           sizeof(SIZE_CONTENT_LEN));

    filesize = ntohl(filesize);

    if (MAX_FILE_SIZE < filesize)
    {
        printf("File is too large. Aborting.\n\n");
        ret_code = RET_FAILURE;
        close(fd_newfile);
        goto FREE_ON_FAIL;
    }

    bytes_written = write(fd_newfile,
                          query->request + OFFSET_PUT_CONTENT + sizeof(name),
                          filesize);

    if (filesize != bytes_written)
    {
        printf(" !  Failed to write file data.\n\n");
        ret_code = RET_FAILURE;
    }

    close(fd_newfile);

FREE_ON_FAIL:
    free(fullname);

END:
    return ret_code;
}

return_code_t
file_delete (char * name)
{
    return_code_t ret_code     = RET_SUCCESS;
    int           check_exists = EXIT_FAILURE;
    char *        fullname     = NULL;

    printf("User wants to delete file %s...\n", name);

    fullname = get_rel_name(name);

    check_exists = access(fullname, F_OK);
    if (EXIT_SUCCESS != check_exists)
    {
        printf("File '%s' doesn't exist.\n\n", fullname);
        ret_code = RET_FAILURE;
        goto FREE_ON_FAIL;
    }

    printf("Deleting '%s'\n", fullname);
    int delete_exit_status = remove(fullname);

    if (EXIT_SUCCESS == delete_exit_status)
    {
        printf("Deleted '%s'\n\n", fullname);
    }
    else
    {
        printf("Failed to delete '%s'\n\n", fullname);
    }

FREE_ON_FAIL:
    free(fullname);

    return ret_code;
}

return_code_t
make_dir (char * name)
{
    return_code_t ret_code     = RET_SUCCESS;
    int           check_exists = EXIT_FAILURE;
    char *        fullname     = NULL;

    printf("User wants to create directory %s...\n", name);

    fullname     = get_rel_name(name);
    check_exists = access(fullname, F_OK);
    if (EXIT_SUCCESS == check_exists)
    {
        printf("Directory '%s' already exists.\n\n", fullname);
        ret_code = RET_FILE_EXISTS;
        goto FREE_ON_FAIL;
    }

    printf("Creating '%s'\n", fullname);
    int mkdir_exit_status = mkdir(fullname, S_IRWXU | S_IRWXG | S_IRWXO);

    if (EXIT_SUCCESS == mkdir_exit_status)
    {
        printf("Successfully created directory '%s'\n\n", fullname);
    }
    else
    {
        printf("Failed to create directory '%s'\n\n", fullname);
    }

FREE_ON_FAIL:
    free(fullname);

    return ret_code;
}
/*** end of file ***/