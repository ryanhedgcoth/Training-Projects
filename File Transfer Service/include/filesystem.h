#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <linux/limits.h> // PATH_MAX
#include <stdbool.h>

#include "protocol.h"
#include "query.h"

typedef enum file_type_
{
    REGULAR_FILE,
    DIRECTORY
} file_type_t;

typedef struct file_data_
{
    file_type_t type;
    char        rel_path[PATH_MAX];
    void *      data;
    size_t      size;
} file_data_t;

/**
 * @brief Initialize the filesystem.
 * @param fs_root: non-Null string <= PATH_MAX file server directory.
 * @return: EXIT_SUCCESS on success.
 *          EXIT_FAILURE on failure.
 */
int filesystem_init(char * fs_root);

/**
 * @brief Join any working threads and deallocate any associated memory
 */
void filesystem_shutdown(void);

/**
 * @brief Creates a relative path of a given filename within the filesystem.
 * @param name: non-null string < PATH_MAX, the file's plain name.
 * @return: Relative pathname of the file on success.
 *          NULL on failure.
 */
char * get_relname(char * name);

/**
 * @brief Gets the size of a given file in the filesystem in bytes.
 * @param rel_name: non-null relative path of an existing file.
 * @return: size_t bytes
 *          0 on failure
 */
size_t get_filesize(char * rel_path);

/**
 * @brief Retrieve a file from the server directory and send it to the client
 * @param name: Null-terminated string
 * @param query: Non-null query
 * @return: return_code_t for the response
 */
return_code_t file_get(char * name, query_t * query);

return_code_t file_put(char * name, query_t * query);
/**
 * @brief
 * @param name
 * @return
 */
return_code_t file_delete(char * name);

return_code_t make_dir(char * name);

#endif
