/**
 * @brief
 *
 * NOTE: 0 is the invalid user_id (authenticate return)
 */
#ifndef USERS_H
#define USERS_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "protocol.h" // return_code_t

#define MAX_USERS       1000
#define INVALID_USER_ID 0

//  Arbitrary. Recommend a good balance between security and reasonableness
#define MIN_SIZE_USERNAME 1 // At this time, the specification has no minimum
#define MIN_SIZE_PASSWORD 1 //
#define MAX_SIZE_USERNAME (UINT8_MAX - 1) // Allow room for a NULL terminator
#define MAX_SIZE_PASSWORD (UINT8_MAX - 1) //

/**
 * @brief
 * @param
 * @return
 */
int user_database_init(void);

/**
 * @brief
 * @param
 * @return
 */
void user_database_shutdown(void);

/**
 * @brief Attempt to  match given password against registered one.
 *        This function also returns a value by pointer, which is what the
 *        authenticating user is authorized to do on this system.
 *
 * @param username[in]: Non-null string
 * @param password[in]: Non-null string
 * @param perms[out]: perm_code_t: Registered authorized permissions for user
 * @return EXIT_SUCCESS if user was successfully authenticated
 *         EXIT_FAILURE user not authenticated
 */
int authenticate(char * username, char * password, perm_code_t * perms);

/**
 * @brief Register a new user in the user database
 * @param username: non-null char * < MAX_SIZE_USERNAME
 * @param password: non-null char * < MAX_SIZE_PASSWORD
 * @param perm: The new user's permissions
 * @return: EXIT_SUCCESS if the user is successfully registered
 *          EXIT_FAILURE if fail to register new user
 */
return_code_t user_create(char * username, char * password, perm_code_t perm);

/**
 * @brief Delete a user and remove it from the database
 * @param username: non-null char *
 * @return: EXIT_SUCCESS on successful deletion
 *          EXIT_FAILURE on failure
 */
return_code_t user_delete(char * username);

#endif // USERS_H

/*** end of file ***/