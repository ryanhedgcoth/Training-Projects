/**
 * @brief   Blocking queue interface for storing tasks and task variables for
 *          a thread pool.
 *
 *  The queue operates largely the same as a normal queue, storing data
 *  agnostically in FIFO order. This queue differs from a normal one, though,
 *  in that the queue will block a calling producer or consumer thread, if the
 *  queue is full or empty, respectively. When the queue can safely
 *  enqueue/dequeue again due to an element being removed/added, the
 *  appropriate thread is woken up and allowed to proceed.
 *
 *  When the queue is shut down, just-started enqueing operations fail and will
 *  be disallowed. Dequeing continues until the queue is empty. If there are no
 *  more elements in the queue, any threads blocked by the queue will be woken
 *  up, and dequeues will result in NULL.
 */

#ifndef BLOCKING_QUEUE_H
#define BLOCKING_QUEUE_H

#include "thread_pool.h" //task_free_f

#define DEFAULT_MAX_SIZE 65535U

typedef void *(*node_free_f)(void *);

typedef struct queue blocking_queue_t;

/**
 * @brief   Initialize a new queue
 *          Allocate memory [malloc()], initialize queue variables.
 *
 * @param   size_t max_elems
 *          Max number of elements that may exist in the queue.
 *
 * @return  queue_t *:  success
 *          NULL:       failure
 */
blocking_queue_t *blocking_queue_create(size_t max_elems);

/**
 * @brief       Destroy a blocking queue
 *
 * @param queue:Non-NULL queue_t * to blocking queue pointer.
 */
void blocking_queue_destroy(blocking_queue_t **queue);

/**
 * @brief   Push a new element to the tail of the queue.
 *          If the queue is full, the calling thread waits to be signalled that
 *          an element has been dequeued and there is room for the new element.
 *          If the queue has been signaled to shut down and a thread attempts
 *          to run this function, the new element will not be enqueued.
 *
 * @param   queue: non-NULL queue_t *
 * @param   new_elem: non-NULL void *
 *
 * @return  EXIT_FAILURE: if either param is NULL, or error
 *          EXIT_SUCCESS: if element successfully added to queue
 */
int blocking_queue_enqueue(blocking_queue_t *queue,
                           void *new_elem,
                           node_free_f custom_free);

/**
 * @brief   Remove head element from the queue, if queue has element(s).
 *
 * @param   queue: non-NULL blockin_queue_t *
 *
 * @return: void * element on success
 *          NULL if queue is NULL or empty, or error
 */
void *blocking_queue_dequeue(blocking_queue_t *queue);

/**
 * @brief Get number of elements in a given queue
 * @param: non-NULL queue_t *
 * @return: size_t quantity of elements
 */
size_t blocking_queue_get_size(blocking_queue_t *queue);

/**
 * @brief   Shuts down the blocking queue by enforcing that no new enqueue
 *          actions may be performed by the blocking queue, but allows dequeing
 *          until the queue is empty. Wakes blocked threads waiting to enqueue
 *          or dequeue if the queue is empty or full.
 */
void blocking_queue_shutdown(blocking_queue_t *queue);

#endif /*** BLOCKING_QUEUE_H ***/

/*** end of file ***/