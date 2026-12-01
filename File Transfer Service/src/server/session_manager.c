// TODO: custom free for session_t's
#include <poll.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "dynamic_array.h"
#include "query.h"
#include "server.h"
#include "session_manager.h"
#include "users.h" // user_id_t
#include "utils.h"

#define OFFSET_SESSION_ID_USER_OP 8
#define OFFSET_SESSION_ID_FILE_OP 4

#define MAX_UNAME_LEN 32
#define MAX_PASSW_LEN 32

static uint8_t session_validity_time_span = 0;

typedef struct session_
{
    char *      username;
    uint32_t    session_id;
    perm_code_t perms;
    time_t      session_expires;
} session_t;

// Database for all active sessions
dynamic_array_t *   active_sessions  = NULL;
static session_id_t available_ids    = MAX_CONCURRENT_SESSIONS;
static session_id_t current_sessions = 0;

// Zero is the default value, which also represents the invalid value.
// Any client with a session ID of zero is illegitimate.
static session_id_t session_id_last_issued = INVALID_SESSION_ID;

/**
 * @brief Custom compare function for dynamic_array
 * @param sess_a
 * @param sess_b
 * @return
 */
static int find_session_by_id(void * session, void * sess_id);

/**
 * @brief Get the next issueable session ID for a new session
 * @return: Next available session_id_t on success.
 *          Null on failure.
 */
static session_id_t issue_session_id(void);

/**
 * @brief Custom free function for dynamic_array
 * @param session: non-null session_t *
 */
static void free_session(void * session);

int
session_manager_start (time_t timeout)
{
    int exit_status = EXIT_SUCCESS;

    active_sessions = dynamic_array_create(
        MAX_CONCURRENT_SESSIONS, find_session_by_id, free_session);

    if (NULL == active_sessions)
    {
        PRINT_DEBUG("Failed to create database (dynamic_array_create\n");
        exit_status = EXIT_FAILURE;
        goto END;
    }

    session_validity_time_span = timeout;

END:
    return exit_status;
}

void
session_manager_shutdown (void)
{
    dynamic_array_destroy(&active_sessions);
    active_sessions = NULL;

    active_sessions        = 0;
    available_ids          = 0;
    session_id_last_issued = 0;
}

int
session_authorize (session_id_t session_id, perm_code_t * perm)
{
    int exit_status = EXIT_SUCCESS;

    if (NULL == perm)
    {
        PRINT_DEBUG("authorize_session: Inavalid arg(s).\n");
        exit_status = EXIT_FAILURE;
        goto END;
    }

    session_t * session = dynamic_array_search(active_sessions, &session_id);
    if (NULL == session)
    {
        exit_status = EXIT_FAILURE;
        goto END;
    }

    time_t current_time = time(NULL);
    if (current_time > session->session_expires)
    {
        printf(" *  User \"%s\"'s session has expired. Rejecting.\n\n",
               session->username);

        dynamic_array_remove(active_sessions, session);

        exit_status = EXIT_FAILURE;
        goto END;
    }

    *perm = session->perms;

END:
    return exit_status;
}

session_id_t
session_create (char * username, perm_code_t perms)
{
    session_t *  new_session  = NULL;
    char *       username_cpy = NULL;
    size_t       size_uname   = 0;
    session_id_t new_id       = INVALID_SESSION_ID;
    time_t       timestamp    = time(NULL);

    if (NULL == username)
    {
        PRINT_DEBUG("session_create: invalid args (Null pointer).\n");
        goto END;
    }

    new_session = calloc(1, sizeof(session_t));
    if (NULL == new_session)
    {
        PRINT_DEBUG("session_create: allocation failed (calloc)\n");
        goto END;
    }

    size_uname = strnlen(username, MAX_UNAME_LEN);
    if (MAX_UNAME_LEN == size_uname)
    {
        printf(" [!] session_create: username exceeds max length.\n\n");
        goto FREE_ON_FAIL;
    }

    username_cpy = calloc(size_uname + sizeof('\0'), sizeof(char));
    if (NULL == username_cpy)
    {
        goto FREE_ON_FAIL;
    }

    strncpy(username_cpy, username, size_uname);

    int add_session_status = dynamic_array_append(active_sessions, new_session);
    if (EXIT_FAILURE == add_session_status)
    {
        PRINT_DEBUG("session_create: Failed to add session to session list\n");
        goto FREE_ON_FAIL;
    }

    new_id = issue_session_id();
    if (INVALID_SESSION_ID == new_id)
    {
        PRINT_DEBUG("Failed to get new session ID. Session creation failed.\n");
        goto FREE_ON_FAIL;
    }

    new_session->username        = username_cpy;
    new_session->session_id      = new_id;
    new_session->perms           = perms;
    new_session->session_expires = timestamp + session_validity_time_span;

    goto END;

FREE_ON_FAIL:
    free(new_session);
    free(username_cpy);
    new_session = NULL;

END:
    return new_id;
}

static session_id_t
issue_session_id (void)
{
    session_id_t new_id = INVALID_SESSION_ID;
    if (0 == available_ids)
    {
        printf(
            "[!] -- Can't issue new ID. Max concurrent sessions reached.\n\n");
        goto END;
    }

    session_id_t next_id           = session_id_last_issued++;
    session_t *  check_if_using_id = NULL;

    for (;;)
    {
        check_if_using_id = dynamic_array_search(active_sessions, &next_id);
        if (NULL == check_if_using_id)
        {
            session_id_last_issued = next_id;
            break;
        }

        next_id++;
    }

    new_id = next_id;
    available_ids--;
    current_sessions++;

    if (MAX_CONCURRENT_SESSIONS == session_id_last_issued)
    {
        session_id_last_issued = 0;
    }

    printf("Issued new session ID: %u\n", new_id);

END:
    return new_id;
}

static int
find_session_by_id (void * in_session, void * in_sess_id)
{
    int exit_status = EXIT_FAILURE;

    if ((NULL == in_session) || (NULL == in_sess_id))
    {
        PRINT_DEBUG("compare_sessions: Invalid arguments (Null pointer)\n");
        goto END;
    }

    session_t *    session = (session_t *)in_session;
    session_id_t * sess_id = (session_id_t *)in_sess_id;

    if (*sess_id == session->session_id)
    {
        exit_status = EXIT_SUCCESS;
    }

END:
    return exit_status;
}

static void
free_session (void * session)
{
    session_t * to_free = (session_t *)session;

    free(to_free->username);
    to_free->username = NULL;
    free(to_free);
}

/*** end of file ***/