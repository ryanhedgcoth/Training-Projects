#include <pthread.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <unistd.h>

#include "blocking_queue.h"
#include "signal_handler.h"
#include "thread_pool.h"
#include "utils.h"

struct thread_pool_
{
    size_t                     thread_qty;
    pthread_t **               threads;
    blocking_queue_t *         task_queue;
    _Atomic execution_status_t execution_status;
};

typedef struct task_
{
    thread_task_f task_fn_p;
    task_free_f   task_args_free_fn_p;
    void *        task_args;
} task_t;

/**
 * @brief       Loops forever, attempting to execute tasks in the task queue.
 *              A NULL task function pointer result from a dequeue operation
 *              indicates that the blocking queue was shut down, and the thread
 *              exits the loop function.
 *
 * @param args: Non-NULL thread_pool_t *
 * @return:     NULL
 */
static void * thread_work_cycle(void * args);

thread_pool_t *
thread_pool_init (size_t threads_to_make)
{
    thread_pool_t * new_threadpool = NULL;
    new_threadpool                 = malloc(sizeof(thread_pool_t));
    if (NULL == new_threadpool)
    {
        PRINT_DEBUG("thread_pool_init: malloc() failure (thread_pool_t *)\n");
        goto END;
    }

    new_threadpool->thread_qty = 0;
    new_threadpool->task_queue = blocking_queue_create(DEFAULT_MAX_TASKS);

    size_t thread_bytes     = threads_to_make * sizeof(pthread_t *);
    new_threadpool->threads = malloc(thread_bytes);
    if ((NULL == new_threadpool->threads)
        || (NULL == new_threadpool->task_queue))
    {
        PRINT_DEBUG(
            "thread_pool_init: malloc() failure (blocking_queue_t *)\n");
        goto CLEANUP_ON_FAIL;
    }

    int         thread_creation_status = -1;
    pthread_t * new_thread             = NULL;

    for (size_t thrd = 0; thrd < threads_to_make; thrd++)
    {
        new_thread = malloc(sizeof(pthread_t));
        if (NULL == new_thread)
        {
            PRINT_DEBUG("thread_pool_init: malloc() failure for thread\n");
            goto CLEANUP_ON_FAIL;
        }

        thread_creation_status = pthread_create(
            new_thread, NULL, thread_work_cycle, new_threadpool);
        if (EXIT_SUCCESS != thread_creation_status)
        {
            PRINT_DEBUG("thread_pool_init: problem creating thread.\n");
            goto CLEANUP_ON_FAIL;
        }

        new_threadpool->threads[thrd] = new_thread;
        new_threadpool->thread_qty++;
    }

    atomic_init(&(new_threadpool->execution_status), RUN);
    goto END;

CLEANUP_ON_FAIL:
    thread_pool_destroy(&new_threadpool);

END:
    return new_threadpool;
}

void
thread_pool_destroy (thread_pool_t ** pool)
{
    thread_pool_t * pool_p = *pool;
    if ((NULL == pool) || (NULL == pool_p))
    {
        PRINT_DEBUG("thread_pool_destroy: NULL pointer deref.\n");
        goto END;
    }

    pool_p->execution_status = SHUTDOWN;
    blocking_queue_shutdown(pool_p->task_queue);

    size_t num_threads = (*pool)->thread_qty;
    if (NULL != (*pool)->threads)
    {
        pthread_t next_thread = { 0 };
        for (size_t thrd = 0; thrd < num_threads; thrd++)
        {
            if (NULL != (pool_p->threads)[thrd])
            {
                next_thread = *((pool_p->threads)[thrd]);
                pthread_join(next_thread, NULL);

                free((pool_p->threads)[thrd]);
                (pool_p->threads)[thrd] = NULL;
            }
        }
    }

    blocking_queue_destroy(&(pool_p->task_queue));
    pool_p->task_queue = NULL;

    free(pool_p->threads);
    pool_p->threads = NULL;

    free(*pool);
    *pool = NULL;

END:
    return;
}

int
thread_pool_submit_task (thread_pool_t * pool,
                         thread_task_f   task_f,
                         task_free_f     free_f,
                         void *          task_fn_args)
{
    int exit_status = EXIT_FAILURE;

    if (SHUTDOWN == atomic_load(&(pool->execution_status)))
    {
        goto END;
    }
    if ((NULL == pool) || (NULL == task_f))
    {
        PRINT_DEBUG("thread_pool_submit_task: NULL pointer dereference\n");
        goto END;
    }

    task_t * new_task = malloc(sizeof(task_t));
    if (NULL == new_task)
    {
        PRINT_DEBUG("thread_pool_submit_task: malloc failure.\n");
        goto END;
    }

    new_task->task_fn_p           = task_f;
    new_task->task_args_free_fn_p = free_f;
    new_task->task_args           = task_fn_args;

    exit_status = blocking_queue_enqueue(
        pool->task_queue, new_task, (node_free_f)free_f);

END:
    return exit_status;
}

static void *
thread_work_cycle (void * args)
{
    if (NULL == args)
    {
        PRINT_DEBUG("thread_init(): NULL ptr deref\n");
        goto END;
    }

    thread_pool_t * pool      = (thread_pool_t *)args;
    task_t *        next_task = NULL;

    for (;;)
    {
        next_task = (task_t *)(blocking_queue_dequeue(pool->task_queue));
        if (NULL == next_task)
        {
            // Queue was shut down; sent back NULL. Stop working.
            goto END;
        }

        if ((NULL != next_task) && (NULL != next_task->task_fn_p))
        {
            next_task->task_fn_p(next_task->task_args);

            if ((NULL != next_task->task_args_free_fn_p)
                && (NULL != next_task->task_args))
            {
                next_task->task_args_free_fn_p(next_task->task_args);
            }
            free(next_task);
            next_task = NULL;
        }
    }

END:
    return NULL;
}

/*** end of file ***/