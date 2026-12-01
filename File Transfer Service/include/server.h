/**
 * @brief This module provides a basic server interface. The server is only
 * intended for standard TCP/IP connections.
 */

#ifndef SERVER_H
#define SERVER_H

#include <stdint.h>
#include <stdlib.h>

#include "query.h"

#define MAX_CONCURRENT_CLIENTS 255

typedef struct server_ server_t;

/**
 * @brief Attempts to initialize a new server object; Allocate memory
 * initialize variables, and bind the server's listener to the specified port.
 * After a successful call, the server is initialized and bound, but not yet
 * running.
 *              TODO: what if the desired port is already in use?
 * @param server[out]: NULL server_t *. If not NULL, the function fails.
 * @param desired_port[in]: uint16_t > 1024.
 * @return  0:  server initialized, server arugment populated
 *          !0: Error
 */
int server_create(server_t ** server, uint16_t desired_port);

/**
 * @brief The server begins executing in a new thread.
 *
 * @param server: server_t * initialized with server_create()
 * @return  0:   server began execution successfully
 *          !0:  Error
 */
int server_start(server_t * server);

/**
 * @brief A running server is shutdown. Established connections are gracefully
 * closed, and the server thread joins the calling thread when finished.
 *
 * @param server: a currently running server_t *
 * @return  0:  successful shutdown
 *          !0: Error
 */
int server_shutdown(server_t ** server);

/**
 * @brief
 * @param server
 * @param query
 * @return
 */
int submit_response(query_t * query);

#endif // SERVER_H

/*** end of file ***/