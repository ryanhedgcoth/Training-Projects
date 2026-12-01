#include <stdbool.h>
#include <string.h>

#include "arpa/inet.h" //ntohs()
#include "operations.h"
#include "protocol.h"
#include "session_manager.h"
#include "users.h"
#include "utils.h"

typedef struct user_operation_
{
    user_operation_flag_t flag;
    char                  username[MAX_SIZE_USERNAME];
    size_t                size_username;
    char                  password[MAX_SIZE_PASSWORD];
} user_operation_t;

/**
 * @brief
 * @param query
 * @return
 */
static user_operation_t * parse_user_op_request(query_t * query);

/**
 * @brief
 * @param query
 * @param user_op
 * @return
 */
static return_code_t login(query_t * query, user_operation_t * user_op);

/**
 * @brief
 * @param
 * @return
 */

int
handle_user_operation (query_t * query)
{

    int           exit_status          = EXIT_FAILURE;
    return_code_t resp_code            = RET_FAILURE;
    perm_code_t   new_user_permissions = PERM_INVALID;

    if (NULL == query)
    {
        PRINT_DEBUG("handle_user_operation: Invalid arg (NULL pointer)\n");
        goto DROP_REQUEST;
    }

    user_operation_t * user_op = parse_user_op_request(query);
    if (NULL == user_op)
    {
        printf("Likely client %d's request was malformed.\n\n",
               query->client_fd);

        query->keep_client = false;
        goto DROP_REQUEST;
    }

    switch (query->flag)
    {
        case (LOGIN):
            resp_code = login(query, user_op);
            if (RET_SUCCESS == resp_code)
            {
                session_id_t net_ord_sess_id = htonl(query->session_id);
                memcpy(query->response + OFFSET_SESS_ID_USR_RESP,
                       &net_ord_sess_id,
                       sizeof(net_ord_sess_id));
            }
            break;

        case (USER_CREATE_R):
            new_user_permissions = PERM_READ;
            resp_code            = user_create(
                user_op->username, user_op->password, new_user_permissions);
            break;

        case (USER_CREATE_RW):
            new_user_permissions = PERM_READ_WRITE;
            resp_code            = user_create(
                user_op->username, user_op->password, new_user_permissions);
            break;

        case (USER_CREATE_ADMIN):
            new_user_permissions = PERM_ADMIN;
            resp_code            = user_create(
                user_op->username, user_op->password, new_user_permissions);
            break;

        case (USER_DELETE):
            resp_code = user_delete(user_op->username);
            break;

        default:
            printf(" [!] Somehow, invalid flag in handle_user_operation.\n\n");
            goto DROP_REQUEST;
    }

    memcpy(query->response, &resp_code, sizeof(resp_code));
    query->size_response = SIZE_RESP_USER_OP;
    exit_status          = EXIT_SUCCESS;

DROP_REQUEST:
    free(user_op);
    user_op = NULL;

    return exit_status;
}

static user_operation_t *
parse_user_op_request (query_t * query)
{
    printf("Parsing user operation...\n\n");
    user_operation_t * user_op = NULL;
    if (NULL == query)
    {
        goto END;
    }

    uint16_t uname_size    = 0;
    uint16_t passwd_size   = 0;
    uint16_t passwd_offset = 0;

    user_op = calloc(1, sizeof(user_operation_t));
    if (NULL == user_op)
    {
        PRINT_DEBUG("create_user_operation: allocation failed (calloc)\n");
        goto END;
    }

    size_t offset = OFFSET_UNAME_LEN;
    memcpy(&uname_size, (query->request) + offset, SIZE_USERNAME_LEN);
    uname_size = ntohs(uname_size);

    if ((MIN_SIZE_USERNAME > uname_size) || (MAX_SIZE_USERNAME < uname_size))
    {
        PRINT_DEBUG("Username length field contains an illegal value\n");
        goto FREE_ON_FAIL;
    }

    offset = OFFSET_CREDENTIALS;
    memcpy(&(user_op->username), (query->request) + offset, uname_size);
    user_op->size_username = uname_size;

    if (query->flag == USER_DELETE)
    {
        goto END;
    }

    offset = OFFSET_PASSWD_LEN;
    memcpy(&passwd_size, (query->request) + offset, SIZE_USERNAME_LEN);
    passwd_size = ntohs(passwd_size);

    if ((MIN_SIZE_PASSWORD > passwd_size) || (MAX_SIZE_PASSWORD < passwd_size))
    {
        PRINT_DEBUG("Password length field contains an illegal value\n");
        goto FREE_ON_FAIL;
    }

    passwd_offset = OFFSET_CREDENTIALS + uname_size;
    memcpy(&(user_op->password), (query->request) + passwd_offset, passwd_size);

    goto END;

FREE_ON_FAIL:
    free(user_op);
    user_op = NULL;

END:
    return user_op;
}

static return_code_t
login (query_t * query, user_operation_t * user_op)
{
    return_code_t ret_code         = RET_FAILURE;
    int           auth_exit_status = EXIT_FAILURE;
    perm_code_t   perms            = PERM_INVALID;

    if ((NULL == query) || (NULL == user_op))
    {
        PRINT_DEBUG("login: Invalid args (NULL pointer)\n");
        goto END;
    }

    auth_exit_status
        = authenticate(user_op->username, user_op->password, &perms);
    if (EXIT_FAILURE == auth_exit_status)
    {
        printf("login: Failed to authenticate '%s'...\n", user_op->username);
        goto END;
    }

    session_id_t new_id = session_create(user_op->username, perms);
    if (INVALID_SESSION_ID == new_id)
    {
        printf("login: Failed to obtain new session ID for '%s'...\n",
               user_op->username);
        goto END;
    }

    query->authorized_perms = perms;
    query->session_id       = new_id;
    ret_code                = RET_SUCCESS;

END:
    if (RET_SUCCESS == ret_code)
    {
        printf("'%s' logged in.\n\n", user_op->username);
    }
    else
    {
        printf("Login failed.\n\n");
    }

    return ret_code;
}

/*** end of file ***/