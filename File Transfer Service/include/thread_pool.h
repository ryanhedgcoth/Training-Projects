/**
 * General-purpose thread pool interface.
 *
 * User-defined tasks (functions) may be submited to the threadpool for
 * processing via function pointers of the form void * (*)(void *).
 * Workeer threads continously check for tasks and execute them immediately
 * once they become available. When a thread completes a task, it attempts to
 * fetch another. If none are available, it waits until more work is submitted.
 * synchronizes resources to avoid deadlocks or race conditions. When threads
 * finish a task, they block until another more work becomes available.
 *
 * The function void*(*thread_task_f)(void *), and, if parameters are involved,
 * the struct thread_task_params_t, must be defined by the user. This module
 * assumes they work and simply handles the logistics.
 *
 * ** NOTE: **
 * The number of threads to be used in a given use case is highly dependent on
 * the situation. For non-I/O tasks, one plus the number of cores is a good
 * starting point. I/O tasks may benefit from dozens, hundreds, or none,
 * depending on the harder and overall system configuration.
 *
 * Keep in mind that too many threads may degrade performance for some
 * situations. Testing may help to reveal the number that suits a particular
 * application.
 */

#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <pthread.h>

#define DEFAULT_THREAD_COUNT 15

#define DEFAULT_MAX_TASKS 1000

typedef struct thread_pool_ thread_pool_t;

/* User-defined functions for a thread in the threadpool to execute
 * and to free allocated memory for the arguments if necessary, respectively
 */
typedef void * (*thread_task_f)(void *);
typedef void * (*task_free_f)(void *);

/**
 * @brief   Initialize a new threadpool.
 *          Given a number of threads to create, attempt to spin-up all threads
 *          and block them until there is work to be done.
 *
 * @param   thread_pool_t * threadpool[out]:
 *          reference to threadpool to initialize.
 *
 * @return  EXIT_SUCCESS (0)
 *          EXIT_FAILURE (not 0)
 */
thread_pool_t * thread_pool_init(size_t qty_threads);

/**
 * @brief   Signal the thread pool to shutdown.
 *          The thread pool will stop accepting new work, and will wait until
 *          all threads currently working have completed their tasks before
 *          exiting. All thread and function resources are freed.
 *
 * @param   thread_pool_t ** pool:
 *          The threadpool's address, so that it may be properly freed.
 */
void thread_pool_destroy(thread_pool_t ** threadpool);

/**
 * @brief   This function takes the user's task (custom function), and any
 *          required parameters (custom struct), and hands them over to the
 *          threadpool to be executed, safely, whenever a thread becomes
 *          available.
 *
 *
 * @param   thread_pool_t * threadpool:
 *              non_NULL thread_pool_
 * t *
 *
 * @param   void*(*)void*:
 *              The user's custom task function
 *
 * @param   void * thread_task_params[in/out]:
 *              User's data (if needed) for custom function. NULL if not needed.
 *              NOTE: This interface does not deal with any information stored
 *              in this field. Rather, it simply hands it to the function to be
 *              executed by a thread from the thread pool. If any return values
 *              are desired, have the function store the return value in the
 *              arguments.
 *
 * @return  0:      operation success
 *          Not 0:  operation failed
 */
int thread_pool_submit_task(thread_pool_t * threadpool,
                            thread_task_f   task,
                            task_free_f     free_f,
                            void *          task_f_args);

#endif // THREAD_POOL_H

/*** end of file ***/