/**
 * @brief What it do???
 *
 */

#ifndef SESSION_MANAGER_H
#define SESSION_MANAGER_H

#include <stdint.h>

#include "users.h" // user_id

#define INVALID_SESSION_ID      0
#define MAX_CONCURRENT_SESSIONS UINT16_MAX

typedef uint32_t session_id_t;

/**
 * @brief
 * @param
 * @return
 */
int session_manager_start(time_t timeout);

/**
 * @brief
 * @param
 */
void session_manager_shutdown(void);

/**
 * @brief Validates session ID and returning associated authorized permissions
 * @param sess_id [in]: User request session ID
 * @param perm [out]: The user's authorized permissions
 * @return: EXIT_SUCCESS if session ID is current and valid
 */
int session_authorize(session_id_t sess_id, perm_code_t * perm);

/**
 * @brief Create a new session by issuing new unique session ID
 * @param uname: non-null, null-terminated string of the user's username
 * @param perms: the associated user's permissions
 * @return: new, unique session ID on success
 *          session id containing value INVALID_SESSION_ID on failure
 */
session_id_t session_create(char * uname, perm_code_t perms);

#endif // SESSION_MANAGER_H

/*** end of file ***/