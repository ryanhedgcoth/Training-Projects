#include <arpa/inet.h> //ntohs()
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "filesystem.h"
#include "operations.h"
#include "protocol.h"
#include "utils.h"

#include "operations.h"
#include "query.h"
#include "utils.h"

typedef uint16_t filename_len_t;
typedef uint16_t index_field_t;

typedef struct file_operation_
{
    char        file_name[MAX_SIZE_FILENAME];
    size_t      len_file_name;
    uint8_t     file_data[MAX_FILE_SIZE];
    perm_code_t needed_perms;

    index_field_t size_already_received;
    index_field_t size_total_content;
    index_field_t size_message_content;
    index_field_t size_sent_after_send;

} file_operation_t;

/**
 * @brief
 * @param query
 * @return
 */
static int parse_filename(query_t * query, file_operation_t * file_op);

/**
 * @brief
 * @param
 * @return
 */

int
handle_file_operation (query_t * query)
{

    int           exit_status = EXIT_SUCCESS;
    return_code_t resp_code   = RET_SUCCESS;
    query->size_response      = MIN_SIZE_MESSAGE;

    if (NULL == query)
    {
        PRINT_DEBUG("handle_file_operation: Invalid arg (NULL pointer)\n");
        exit_status = EXIT_FAILURE;
        goto END;
    }

    file_operation_t file_op = { 0 };

    exit_status = parse_filename(query, &file_op);
    if (EXIT_FAILURE == exit_status)
    {
        printf("Client %d's request was malformed.\n", query->client_fd);
        exit_status        = EXIT_FAILURE;
        query->keep_client = false;
        goto END;
    }

    if (query->authorized_perms < file_op.needed_perms)
    {
        resp_code = RET_PERMISSIONS_ERROR;
        goto END;
    }

    switch (query->operation)
    {
        case (OPC_DELETE):
            resp_code            = file_delete(file_op.file_name);
            query->size_response = 1;
            break;

        case (OPC_MKDIR):
            resp_code            = make_dir(file_op.file_name);
            query->size_response = 1;
            break;

        case (OPC_GET):
            resp_code = file_get(file_op.file_name, query);
            break;

        case (OPC_PUT):
            resp_code = file_put(file_op.file_name, query);
            break;

        default:
            PRINT_DEBUG("[!] -- Unkown OP Code in handle_file_operation\n\n");
            exit_status = EXIT_FAILURE;
    }

END:
    if (EXIT_SUCCESS == exit_status)
    {
        memcpy(query->response, &resp_code, sizeof(resp_code));
    }

    return exit_status;
}

static int
parse_filename (query_t * query, file_operation_t * file_op)
{
    int exit_status = EXIT_SUCCESS;

    size_t offset_filename = (OPC_PUT == query->operation)
                                 ? OFFSET_PUT_CONTENT
                                 : OFFSET_FILENAME_DELETE;

    printf("Parsing file operation...\n\n");

    if ((NULL == query) || (NULL == file_op))
    {
        exit_status = EXIT_FAILURE;
        goto END;
    }

    uint8_t * ser_request  = query->request;
    size_t    filename_len = 0;

    memcpy(&(filename_len),
           ser_request + OFFSET_FILENAME_LEN,
           sizeof(filename_len_t));

    filename_len = ntohs(filename_len);

    if (MAX_SIZE_FILENAME < filename_len)
    {
        exit_status = EXIT_FAILURE;
        goto END;
    }

    file_op->len_file_name = filename_len;

    memcpy(&(file_op->file_name), ser_request + offset_filename, filename_len);

END:
    return exit_status;
}

/*** end of file ***/