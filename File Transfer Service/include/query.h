/**
 * @brief While the server module handles I/O and socket management, this module
 * exists to handle the specifics of request/response interactions between a
 * client and the server, allowing the server itself to remain 'dumb', and
 * therefore fast.
 *
 * This module deserialzes/serializes, validates/constructs request and
 * response payloads respectively. It receives raw requests from the
 */

#ifndef QUERY_H
#define QUERY_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/types.h> // ssize_t

#include "dynamic_array.h"
#include "protocol.h"
#include "session_manager.h" // session_id_t

/**
 * @brief A container for data of request-response pair.
 *
 * Raw, serialized request data is stored in request. Throughout the validation
 * and parsing process, deserialized fields are placed in the struct, and upon
 * reaching its final destination--whether that be a validator that rejects
 * the request, or a dispatched operation function, that code can in turn
 * write the serialized response data into response. If this query is submitted
 * to the server, the I/O handler sends the response data back to the client.
 *
 * This approach, of packaging requests and responses together, lends itself to
 * a highly modular design, and strong separation of concerns, since any
 * request/response-processing code only has to care about the data itself, and
 * correct "outbox" for where to place the response is readily available.
 *
 * Responses are only delivered back to the server I/O response queue in two
 * places: in triage_request(), where requests may be rejected early for failing
 * basic validation checks, or in dispatch_handler if any given handler returns
 * EXIT_SUCCESS.
 */

typedef struct query
{
    uint8_t request[MAX_SIZE_MESSAGE];
    int64_t size_request;
    uint8_t response[MAX_SIZE_MESSAGE];
    int64_t size_response;

    operation_code_t      operation;
    user_operation_flag_t flag;
    session_id_t          session_id;
    perm_code_t           authorized_perms;

    int  client_fd;
    bool keep_client;
} query_t;

query_t * query_create(int fd_client, void * request, size_t size_request);

int process_request(query_t * query);

ssize_t load_response(query_t * query, void * response);

#endif // QUERY_PARSER_H

/*** end of file ***/