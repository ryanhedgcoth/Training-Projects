#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <stdbool.h>

#include "query.h"
#include "server.h"

/**
 * @brief
 * @param query
 */
int handle_user_operation(query_t * query);

/**
 * @brief
 * @param query
 */
int handle_file_operation(query_t * query);

#endif // OPERATIONS_H

/*** end of file ***/