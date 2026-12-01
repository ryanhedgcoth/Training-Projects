#ifndef COMMAND_LINE_INTERFACE_H
#define COMMAND_LINE_INTERFACE_H

#include "file_transfer_service.h"

#define ARG_COUNT 3

/**
 * @brief
 * @param
 * @return
 */
int parse_args(int argc, char * argv[], fts_params_t * params);

/**
 * @brief
 * @param
 */
void cli_loop(void);

#endif