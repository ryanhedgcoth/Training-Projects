/**
 * @file priority_queue.c
 * @author Ryan Hedgcoth
 * 
 * @brief 
 * Priority queue implemenetation.
 * 
 * This implementation uses a list approach, which is simpler and may even be
 * faster than heap-based implementations for small-to-medium-sized data sets.
 * For larger data sets, use the heap implementation for guaranteed O(log n).
 */

#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#include "priority_queue.h"

typedef struct pq_node pq_node_t;

struct pq_node
{
    void * data; 
	size_t priority;

	pq_node_t * next;
	pq_node_t * prev;
};

struct priority_queue 
{
    pq_node_t * root;
    size_t node_qty;
};

/**
 * @brief 
 * Creates a priority queue node object. The object acts as a wrapper for the
 * user's data, containing metadata about its position in the queue.
 * Attempts to allocate heap memory with malloc().
 * 
 * @param void * node_data 
 * The user's data to be stored in the queue. Null values are not allowed to be
 * assigned as the node's value. If a NULL pointer is passed here, the node will
 * not be created. NULL may not be used because the queue must be able to
 * dereference node values in order to compare nodes when determining where to 
 * place them in the queue.
 * 
 * @param size_t priority 
 * User's priority. 
 * 
 * @return pq_node_t *
 * Pointer to the newly allocated node.
 */
static pq_node_t * pq_node_create (void * node_data, size_t priority);

/**
 * @brief 
 * Frees a priority queue node after a pq_node_delete().
 * 
 * @param pq_node_t ** node
 * The address of the node's heap allocation.
 */
static void pq_node_destroy (pq_node_t ** node);

static pq_node_t * pq_node_create (void * node_data, size_t priority)
{
	pq_node_t * new_node = NULL;

	if (NULL == node_data)
	{
		printf(	"\n\nError: pq_node_create()\n"
				"NULL pointer passed as void * node_data\n\n");
		goto END;
	}

	new_node = malloc(sizeof(pq_node_t));
	if (NULL == new_node)
	{
		printf("\n\nError: pq_node_create()\n"
				"malloc() failed. Can't create new node\n");
		goto END;
	}

	new_node->data = node_data; 
	new_node->priority = priority;
	new_node->next = NULL;
	new_node->prev = NULL;

END:
	return new_node;
}

static void pq_node_destroy (pq_node_t ** node)
{
	free(*node);
	*node = NULL;
}

p_queue_t * pq_create ()
{
	p_queue_t * new_p_queue = NULL;
	new_p_queue = malloc(sizeof(p_queue_t));

	if (NULL == new_p_queue)
	{
		printf("\n\nError: create_bst\nmalloc() failure\n\n");
		goto END;
	}

	new_p_queue->root = NULL;
	new_p_queue->node_qty = 0;

END:
    return new_p_queue;
}

void * pq_node_get_val (pq_node_t * node)
{
    void * val = NULL;

    if (NULL != node) 
    {
        if (NULL != node->data)
        {
            val = node->data;
        }
    }

    return val;
}

size_t pq_size (p_queue_t * p_queue)
{
	size_t size = 0;

	if (NULL == p_queue)
	{
		printf(	"\n\nError: pq_is_empty\n\n"
				"param p_queue_t * p_queue is NULL\n\n");
		goto END;
	}
    else if (0 < p_queue->node_qty)
    {
		size = p_queue->node_qty;
    }

END:
    return size; 
}

bool pq_insert (p_queue_t * p_queue, size_t priority, void * data)
{
    bool insert_success = false;

	if (NULL == p_queue)
	{
		printf("\n\nError: bst_insert\n\nparam bst_node_t * tree is NULL\n\n");
		goto END;
	}

	if (NULL == data)
	{
		printf("\n\nError: pq_insert\n\n"
				"param void * data is NULL\n\n");
		goto END;
	}

	pq_node_t * new_node = pq_node_create(data, priority);

	if (0 == p_queue->node_qty)
	{
		p_queue->root = new_node;
		insert_success = true;
	}
	else
	{
		pq_node_t * current_node = p_queue->root;
		int node_parity = 0;

		for (int pos = 0; pos < p_queue->node_qty; pos++)
		{
			node_parity = (new_node->priority) - (current_node->priority);

			if (0 < node_parity)
			{
				new_node->next = current_node;
				if (NULL != current_node->prev)
				{
					(current_node->prev)->next = new_node;
					new_node->prev = current_node->prev;
				}
				else
				{
					p_queue->root = new_node;
				}
				current_node->prev = new_node;	


				insert_success = true;
				break;
			}
			else
			{
				if (NULL == current_node->next)
				{
					current_node->next = new_node;
					new_node->prev = current_node;
					insert_success = true;
					break;
				}

				current_node = current_node->next;
			}
		}
	}

	if (insert_success)
	{
		p_queue->node_qty++;
	}

END:
	return insert_success;
}

void * pq_pull (p_queue_t * p_queue)
{
	void * pulled = NULL;

	if (NULL != p_queue) 
	{
		if ((p_queue->node_qty > 0) && (NULL != p_queue->root))
		{

			pulled = (p_queue->root)->data;
			p_queue->node_qty--;

			if (NULL != (p_queue->root)->next)
			{
				p_queue->root = (p_queue->root)->next;
				pq_node_destroy(&((p_queue->root)->prev));

				(p_queue->root)->prev = NULL;
			}
			else
			{
				pq_node_destroy(&(p_queue->root));
			}

		}
	}

	return pulled;
}

void * pq_peek(p_queue_t * p_queue)
{
	void * peeked = NULL;
	if (NULL != p_queue)
	{
		if ((p_queue->node_qty > 0) && (NULL != p_queue->root))
		{
			peeked = (p_queue->root)->data;
		}
	}

	return peeked;
}

void pq_destroy (p_queue_t ** p_queue)
{
	free(*p_queue);
	(*p_queue) = NULL;
}

/*** End of file priority_queue.c ***/