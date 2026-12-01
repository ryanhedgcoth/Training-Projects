#include <arpa/inet.h> //ntohs() //ntohl
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "blocking_queue.h"
#include "operations.h"
#include "protocol.h"
#include "query.h"
#include "server.h"
#include "session_manager.h"
#include "utils.h"

blocking_queue_t * response_queue = NULL;

// TODO: why not just pass query? It has all these things already.
// TODO: Also, rename. authorize_request()?
/**
 * @brief Authorizes a non-login client by validating session and permissions
 * @param session_id: User request session ID
 * @param opcode: User request operation_code_t
 * @param flag: User request user operation flag
 * @return: EXIT_SUCCESS
 *          EXIT_FAILURE
 */
static return_code_t authorize_client(session_id_t          session_id,
                                      operation_code_t      opcode,
                                      user_operation_flag_t flag);

/**
 * @brief
 * @param query
 * @return
 */
static int dispatch_operation_handler(query_t * query);

query_t *
query_create (int fd_client, void * raw_request, size_t size_raw_request)
{
    query_t * query = NULL;

    if (0 > fd_client)
    {
        PRINT_DEBUG("create_query: file descriptor invalid.\n");
        goto END;
    }

    if (MIN_SIZE_MESSAGE > size_raw_request)
    {
        PRINT_DEBUG("process_query: request size invalid: too small\n");
        goto END;
    }

    query = calloc(1, sizeof(query_t));
    if (NULL == query)
    {
        PRINT_DEBUG("create_query: allocation failed (calloc).\n");
        goto END;
    }

    // TODO: FIXME: should malloc these and simply pass the reference
    // memcpy is inefficient
    memcpy(query->request, (uint8_t *)raw_request, size_raw_request);
    query->size_request = size_raw_request;

    query->operation        = OPC_INVALID;
    query->flag             = FLAG_INVALID;
    query->session_id       = INVALID_SESSION_ID;
    query->authorized_perms = OPC_INVALID;
    query->client_fd        = fd_client;
    query->keep_client      = false;

END:
    return query;
}

int
process_request (query_t * query)
{
    int exit_status = EXIT_FAILURE;

    return_code_t ret_code    = RET_FAILURE;
    uint8_t *     ser_request = query->request;

    operation_code_t      opcode = OPC_INVALID;
    user_operation_flag_t flag   = FLAG_INVALID;

    size_t       session_id_offset = 0;
    session_id_t session_id        = INVALID_SESSION_ID;
    perm_code_t  authorized_perms  = PERM_INVALID;

    if (NULL == query)
    {
        PRINT_DEBUG("screen_request: Invalid arg(s) (Null pointer(s)).\n");
        exit_status = EXIT_FAILURE;
        goto END;
    }

    memcpy(&opcode, ser_request, SIZE_OP_CODE);
    printf("Opcode: %u\n", opcode);

    for (operation_code_t idx = 0; idx < QTY_OPC; idx++)
    {
        if (opcode == operation_codes[idx])
        {
            opcode = operation_codes[idx];
            break;
        }
    }

    if (OPC_INVALID == opcode)
    {
        printf("Invalid Op code: %hhu. Rejecting.\n", opcode);
        goto REPLY_WITH_ERR;
    }

    if (OPC_USER == opcode)
    {
        memcpy(&flag,
               ser_request + OFFSET_USER_FLAG,
               sizeof(user_operation_flag_t));
        printf("User op flag: %u\n", flag);

        if (FLAG_INVALID == flag)
        {
            goto REPLY_WITH_ERR;
        }

        session_id_offset = OFFSET_SESS_ID_USR_REQ;
    }
    else
    {
        session_id_offset = OFFSET_SESS_ID_FILE_REQ;
    }

    memcpy(&session_id, ser_request + session_id_offset, SIZE_SESS_ID);
    session_id = ntohl(session_id);
    printf("Session Id: %u\n\n", session_id);

    if (LOGIN != flag)
    {
        ret_code = authorize_client(session_id, opcode, flag);
        if (RET_SUCCESS != ret_code)
        {
            goto REPLY_WITH_ERR;
        }
        printf(" *  Authorization succesful. Permissions: %u\n\n",
               authorized_perms);
    }

    query->keep_client      = true;
    query->operation        = opcode;
    query->flag             = flag;
    query->session_id       = session_id;
    query->authorized_perms = authorized_perms;

    exit_status = dispatch_operation_handler(query);
    goto END;

REPLY_WITH_ERR:
    exit_status = EXIT_SUCCESS;
    memcpy(query->response, &ret_code, sizeof(ret_code));
    query->size_response = SIZE_RESP_SCREEN_FAIL;

END:
    return exit_status;
}

ssize_t
load_response (query_t * query, void * response)
{
    ssize_t response_len = 0;

    if ((NULL == query) || (NULL == response))
    {
        PRINT_DEBUG("load_response: Illegal args (Null pointer).\n");
        goto END;
    }

    memcpy(response, query->response, query->size_response);
    response_len = query->size_response;

END:
    return response_len;
}

static return_code_t
authorize_client (session_id_t          session_id,
                  operation_code_t      opcode,
                  user_operation_flag_t flag)
{
    return_code_t ret_code     = RET_FAILURE;
    perm_code_t   actual_perms = PERM_INVALID;
    perm_code_t   needed_perms = PERM_INVALID;

    int session_auth_status = session_authorize(session_id, &actual_perms);
    if (EXIT_FAILURE == session_auth_status)
    {
        PRINT_DEBUG("No active session ID for this user.\n\n");
        ret_code = RET_SESSION_ERROR;
        goto END;
    }

    switch (opcode)
    {
        case OPC_USER:
            switch (flag)
            {
                case USER_CREATE_R:
                    needed_perms = PERM_READ;
                    break;
                case USER_CREATE_RW:
                    needed_perms = PERM_READ_WRITE;
                    break;
                case USER_CREATE_ADMIN:
                case USER_DELETE:
                    needed_perms = PERM_ADMIN;
                    break;
            }
            break;

        case OPC_GET:
        case OPC_LS:
            needed_perms = PERM_READ;
            break;

        case OPC_PUT:
        case OPC_MKDIR:
        case OPC_DELETE:
            needed_perms = PERM_READ_WRITE;
            break;
    }

    printf("Needed perms: %u\nAuthorized perms: %u\n\n",
           needed_perms,
           actual_perms);

    if (actual_perms < needed_perms)
    {
        printf("User is not authorized to perform the requested action.\n\n");
        ret_code = RET_PERMISSIONS_ERROR;
        goto END;
    }

    ret_code = RET_SUCCESS;

END:
    return ret_code;
}

static int
dispatch_operation_handler (query_t * query)
{
    int exit_status = EXIT_SUCCESS;

    if (NULL == query)
    {
        PRINT_DEBUG(
            "dispaptch_operation_handler: "
            "Illegal args (Null pointer).\n");
        exit_status = EXIT_FAILURE;
        goto END;
    }

    switch (query->operation)
    {
        case (OPC_USER):
            exit_status = handle_user_operation(query);
            break;
        case (OPC_LS):
        case (OPC_MKDIR):
        case (OPC_DELETE):
        case (OPC_GET):
        case (OPC_PUT):
            exit_status = handle_file_operation(query);
            break;
    }

END:
    return exit_status;
}

/*** end of file ***/