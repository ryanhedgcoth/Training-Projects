/**
 * @brief In a more mature version of this program, this implementation would
 * allow changes to the user database to persist between restarts. However, for
 * the purposes of meeting specification requirements, this is currently not the
 * case, and the user database is initialized empty, with the exception of one
 * default "admin" user.
 */

#include <stdatomic.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h> //strnlen

#include "dynamic_array.h"
#include "protocol.h"
#include "users.h"
#include "utils.h"

static dynamic_array_t * user_database = NULL;

typedef struct user_
{
    char * username;
    char * password;
    int    permissions;
} user_t;

/**
 * @brief Helper comparison function for dynamic_array
 * @param user: The user to compare against
 * @param username: The username to match
 * @return: EXIT_SUCCESS on match
 *          EXIT_FAILURE on no match
 */
static int find_user_by_username(void * user, void * username);

/**
 * @brief
 * @param user
 */
static void user_t_free(void * user);

/**
 * @brief Simple helper function to print the user
 * @param new_user: Non-Null user_t *
 */
static void print_new_user(user_t * new_user);

int
user_database_init (void)
{
    int exit_status = EXIT_SUCCESS;

    user_database
        = dynamic_array_create(MAX_USERS, find_user_by_username, user_t_free);

    if (NULL == user_database)
    {
        PRINT_DEBUG("[!] -- Failed to initialize user database.\n\n");
        exit_status = EXIT_FAILURE;
        goto END;
    }

END:
    return exit_status;
}

void
user_database_shutdown (void)
{
    dynamic_array_destroy(&user_database);
}

return_code_t
user_create (char * username, char * password, perm_code_t new_users_perms)
{
    return_code_t ret_code     = RET_FAILURE;
    user_t *      new_user     = NULL;
    char *        new_username = NULL;
    char *        new_password = NULL;
    size_t        username_len = 0;
    size_t        password_len = 0;

    if ((NULL == username) || (NULL == password))
    {
        PRINT_DEBUG("create_user: Invalid arguments (NULL pointer).\n");
        goto END;
    }

    new_user = dynamic_array_search(user_database, username);
    if (NULL != new_user)
    {
        printf("User %s already exists.\n", username);
        ret_code = RET_USER_EXISTS;
        goto END;
    }

    size_t user_count = dynamic_array_size(user_database);
    if (MAX_USERS == user_count)
    {
        printf("Can't create user; maximum capacity for uers reached\n");
        goto END;
    }

    username_len = strnlen(username, MAX_SIZE_USERNAME) + sizeof('\0');
    if (MAX_SIZE_USERNAME == username_len)
    {
        printf(" [!] New user's username exceeds max allowable length.\n\n");
    }

    password_len = strnlen(password, MAX_SIZE_PASSWORD) + sizeof('\0');
    if (MAX_SIZE_PASSWORD == password_len)
    {
        printf(" [!] New user's password exceeds max allowable length.\n\n");
    }

    new_user     = calloc(1, sizeof(user_t));
    new_username = calloc(username_len, sizeof(char));
    new_password = calloc(password_len, sizeof(char));

    if ((NULL == new_user) || (NULL == new_username) || (NULL == new_password))
    {
        PRINT_DEBUG("create_user: allocation failure (calloc).\n");
        goto FREE_ON_FAIL;
    }

    strncpy(new_username, username, username_len);
    strncpy(new_password, password, password_len);

    int add_user_status = dynamic_array_append(user_database, new_user);
    if (EXIT_FAILURE == add_user_status)
    {
        PRINT_DEBUG("user_create: Failed adding user to database\n");
        goto FREE_ON_FAIL;
    }

    new_user->username    = new_username;
    new_user->password    = new_password;
    new_user->permissions = new_users_perms;
    ret_code              = RET_SUCCESS;
    print_new_user(new_user);
    goto END;

FREE_ON_FAIL:
    free(new_user);
    new_user = NULL;
    free(new_username);
    new_username = NULL;
    free(new_password);
    new_password = NULL;

END:
    return ret_code;
}

return_code_t
user_delete (char * username)
{
    return_code_t ret_code = RET_SUCCESS;

    if (NULL == username)
    {
        PRINT_DEBUG("delete_user: Invalid arguments (NULL pointer).\n");
        ret_code = EXIT_FAILURE;
        goto END;
    }

    user_t * to_delete = dynamic_array_remove(user_database, username);
    if (NULL == to_delete)
    {
        printf("User %s doesn't exists.\n", username);
        ret_code = RET_FAILURE;
        goto END;
    }

    printf(" *\n | User deleted: %s\n *\n\n", username);
    free(to_delete);

END:

    return ret_code;
}

static void
print_new_user (user_t * new_user)
{
    printf(
        "\n *\n | Added new user:\n"
        " | - Username: %s\n"
        " | - Password: %s\n"
        " | - Permissions: %u\n *\n\n",
        new_user->username,
        new_user->password,
        new_user->permissions);
}

perm_code_t
get_user_permissions (user_t * user)
{
    perm_code_t perms = OPC_INVALID;

    if (NULL == user)
    {
        PRINT_DEBUG("get_user_permissions: Illegal argument (NULL pointer).\n");
        goto END;
    }

END:
    return perms;
}

int
authenticate (char * username, char * password, perm_code_t * perms)
{
    int exit_status = EXIT_FAILURE;

    if ((NULL == username) || (NULL == password) || (NULL == perms))
    {
        PRINT_DEBUG("authenticate: Invalid arg(s) (Null pointer).\n");
        exit_status = EXIT_FAILURE;
        goto END;
    }

    printf("Attempting to authenticate '%s'...\n", username);

    user_t * user = dynamic_array_search(user_database, username);
    if (NULL == user)
    {
        printf("Cannot authenticate %s. No such user exists.\n", username);
        exit_status = EXIT_FAILURE;
        goto END;
    }

    exit_status = strncmp(password, user->password, MAX_SIZE_PASSWORD);

    if (EXIT_SUCCESS != exit_status)
    {
        printf("Failed to authenticate '%s'. Invalid password.\n", username);
        exit_status = EXIT_FAILURE;
        goto END;
    }

    *perms = user->permissions;
    printf("Authentication succeessful for '%s'.\n", username);

END:
    return exit_status;
}

static int
find_user_by_username (void * user, void * username)
{
    int match_status = 0;

    if ((NULL == user) || (NULL == username))
    {
        PRINT_DEBUG("find_user_by_username: Illegal args (NULL pointer)\n");
        goto END;
    }

    user_t * this_user = (user_t *)user;
    char *   to_match  = (char *)username;

    match_status = strncmp(this_user->username, to_match, MAX_SIZE_USERNAME);

END:
    return match_status;
}

static void
user_t_free (void * user)
{
    if (NULL == user)
    {
        PRINT_DEBUG("user_free: Invalid arg(s): null pointer.\n");
    }

    user_t * this_user = (user_t *)user;

    free(this_user->username);
    this_user->username = NULL;

    free(this_user->username);
    this_user->password = NULL;

    free(user);
}

/*** end of file ***/