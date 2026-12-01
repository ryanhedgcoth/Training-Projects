/**
 * Multi-thread-safe signal handler interface.
 */

#include <signal.h>
#include <spawn.h> //sigset_t
#include <stdatomic.h>

#ifndef SIGNAL_HANDLER_H
#define SIGNAL_HANDLER_H

/**
 * @brief
 * @return
 */
int signal_handler_init(void);

/**
 * @brief
 * @param
 * @return
 */
int signal_handler_terminate(void);

#endif // SIGNAL_HANDLER_H

/*** end of file ***/