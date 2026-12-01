/**
 * @brief   Blocking queue implementation using the pthreads API.
 */

#include <pthread.h>
#include <stdlib.h>

#include "blocking_queue.h"
#include "signal_handler.h"
#include "utils.h" //PRINT_DEBUG, operational_state_t

pthread_mutex_t mutex_blocking_queue = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t task_submitted = PTHREAD_COND_INITIALIZER;
pthread_cond_t task_removed = PTHREAD_COND_INITIALIZER;

typedef struct bq_elem bq_elem_t;

struct bq_elem
{
    bq_elem_t *next;
    bq_elem_t *prev;
    void *data;
    node_free_f user_free_fn;
};

struct queue
{
    size_t max_elems;
    size_t qty_elems;
    bq_elem_t *head;
    bq_elem_t *tail;
    _Atomic execution_status_t state;
};

/**
 * @brief       Add an element to the blocking queue.
 * @param data: Pointer to the user's data to store in an element.
 * @return:     Newly allocated element or NULL on failure.
 */
static bq_elem_t *bq_elem_create(void *data);

/**
 * @brief       Destroy an element by removing it from the queue and freeing
 *              its memory.
 * @param node: non-NULL bq_elem_t *
 */
static void bq_elem_destroy(bq_elem_t *node);

blocking_queue_t *
blocking_queue_create(size_t max_elems)
{
    blocking_queue_t *new_queue = NULL;

    new_queue = malloc(sizeof(blocking_queue_t));
    if (NULL == new_queue)
    {
        PRINT_DEBUG("create_queue: malloc() failure.\n");
        goto END;
    }

    new_queue->max_elems = max_elems;
    new_queue->qty_elems = 0;
    new_queue->head = NULL;
    new_queue->tail = NULL;
    atomic_init(&(new_queue->state), RUN);

END:
    return new_queue;
}

void blocking_queue_destroy(blocking_queue_t **queue)
{
    if ((NULL == queue) || (NULL == *queue))
    {
        PRINT_DEBUG("destroy_queue: Prevented NULL pointer dereference.\n");
        goto END;
    }

    (*queue)->head = NULL;
    (*queue)->tail = NULL;
    free(*queue);
    *queue = NULL;

END:
    return;
}

int blocking_queue_enqueue(blocking_queue_t *queue,
                           void *new_elem_data,
                           node_free_f custom_free)
{
    int exit_status = EXIT_FAILURE;
    if (NULL == queue)
    {
        PRINT_DEBUG("blocking_queue_enqueue: Prevented NULL ptr deref\n");
        goto END;
    }

    bq_elem_t *new_node = bq_elem_create(new_elem_data);
    new_node->user_free_fn = custom_free;

    if (NULL == new_node)
    {
        PRINT_DEBUG("blocking_queue_enqueue: malloc() failure.\n");
        goto END;
    }

    pthread_mutex_lock(&mutex_blocking_queue);

    for (;;)
    {
        if (SHUTDOWN == atomic_load(&(queue->state)))
        {
            bq_elem_destroy(new_node);
            goto UNLOCK;
        }
        else if (queue->max_elems == queue->qty_elems)
        {
            pthread_cond_wait(&task_removed, &mutex_blocking_queue);
        }
        else
        {
            break;
        }
    }

    if (0 == queue->qty_elems)
    {
        queue->head = new_node;
    }
    else
    {
        (queue->tail)->next = new_node;
        new_node->prev = queue->tail;
    }

    queue->tail = new_node;
    queue->qty_elems++;

    pthread_cond_signal(&task_submitted);
    exit_status = EXIT_SUCCESS;

UNLOCK:
    pthread_mutex_unlock(&mutex_blocking_queue);

END:
    return exit_status;
}

void *blocking_queue_dequeue(blocking_queue_t *queue)
{
    void *dequed_data = NULL;
    if (NULL == queue)
    {
        PRINT_DEBUG("blocking_queue_dequeue: Prevented NULL ptr deref\n");
        goto END;
    }

    pthread_mutex_lock(&mutex_blocking_queue);

    for (;;)
    {
        if (0 == queue->qty_elems)
        {
            if (SHUTDOWN == queue->state)
            {
                goto UNLOCK;
            }
            else
            {
                pthread_cond_wait(&task_submitted, &mutex_blocking_queue);
            }
        }
        else
        {
            break;
        }
    }

    bq_elem_t *to_dequeue = queue->head;
    dequed_data = to_dequeue->data;
    queue->head = to_dequeue->next;
    queue->qty_elems--;

    if (NULL == queue->head)
    {
        queue->tail = NULL;
    }
    else
    {
        (queue->head)->prev = NULL;
    }

    bq_elem_destroy(to_dequeue);
    pthread_cond_signal(&task_removed);

UNLOCK:
    pthread_mutex_unlock(&mutex_blocking_queue);

END:
    return dequed_data;
}

void *blocking_queue_peek(blocking_queue_t *queue)
{
    void *head_elem_data = NULL;
    if (NULL == queue)
    {
        PRINT_DEBUG("blocking_queue_peek: NULL ptr deref\n");
        goto END;
    }

    pthread_mutex_lock(&mutex_blocking_queue);

    if (NULL != queue->head)
    {
        head_elem_data = (queue->head)->data;
    }
    pthread_mutex_unlock(&mutex_blocking_queue);

END:
    return head_elem_data;
}

size_t blocking_queue_get_size(blocking_queue_t *queue)
{
    if (NULL == queue)
    {
        PRINT_DEBUG("blocking_queue_get_size: NULL ptr deref\n");
        goto END;
    }

    pthread_mutex_lock(&mutex_blocking_queue);
    size_t qty_nodes = queue->qty_elems;
    pthread_mutex_unlock(&mutex_blocking_queue);

END:
    return qty_nodes;
}

void blocking_queue_flush(blocking_queue_t *queue)
{
    if (NULL == queue)
    {
        PRINT_DEBUG("flush_queue: prevented NULL pointer deref\n");
        goto END;
    }

    pthread_mutex_lock(&mutex_blocking_queue);

    bq_elem_t *cur_node = (queue->head);
    bq_elem_t *next_node = {0};
    size_t num_nodes = queue->qty_elems;

    for (size_t node = 0; node < num_nodes; node++)
    {
        next_node = cur_node->next;
        if (NULL != cur_node->user_free_fn)
        {
            cur_node->user_free_fn(cur_node->data);
        }

        bq_elem_destroy(cur_node);
        cur_node = next_node;
        queue->qty_elems--;
    }

    pthread_mutex_unlock(&mutex_blocking_queue);

END:
    return;
}

void blocking_queue_shutdown(blocking_queue_t *queue)
{
    if (NULL == queue)
    {
        PRINT_DEBUG("blocking_queue_shutdown: NULL ptr deref\n");
        goto END;
    }

    pthread_mutex_lock(&mutex_blocking_queue);
    queue->state = SHUTDOWN;

    while (0 != queue->qty_elems)
    {
        pthread_cond_wait(&task_removed, &mutex_blocking_queue);
    }
    pthread_cond_broadcast(&task_submitted);
    pthread_cond_broadcast(&task_removed);

    pthread_mutex_unlock(&mutex_blocking_queue);

END:
    return;
}

static bq_elem_t *bq_elem_create(void *data)
{
    bq_elem_t *new_node = NULL;
    new_node = malloc(sizeof(bq_elem_t));
    if (NULL == new_node)
    {
        PRINT_DEBUG("create_queue_node: malloc() failure.\n");
        goto END;
    }

    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;

END:
    return new_node;
}

static void bq_elem_destroy(bq_elem_t *node)
{
    if (NULL == node)
    {
        PRINT_DEBUG("destroy_queue_node: prevented NULL pointer deref\n");
        goto END;
    }

    node->next = NULL;
    node->prev = NULL;

    free(node);
    node = NULL;
END:
    return;
}

/*** end of file ***/
