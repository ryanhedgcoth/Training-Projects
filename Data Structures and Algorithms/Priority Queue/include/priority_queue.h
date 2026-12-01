/**
 * @file priority_queue.h
 * @author Ryan Hedgcoth (ryan.hedgcoth@gmail.com)
 * @brief 
 * Interface for a general-purpose priority queue.
 */

#include <stdbool.h>

/**
 * @brief 
 * Priority queue opaque type
 */
typedef struct priority_queue p_queue_t;

/**
 * @brief 
 * Create a priority queue object.
 * The priority queue stores pointers to arbitrary data provided by the user.
 * 
 * @return priority_queue_t *
 * Pointer to the new priority queue.
 */
p_queue_t * pq_create ();

/**
 * @brief 
 * Get the size of a priority queue.
 * 
 * @param p_queue_t * 
 * priority queue object
 * 
 * @return size_t 
 * size of the priority queue
 */
size_t pq_size (p_queue_t * p_queue);

/**
 * @brief 
 * Insert data into the priority queue.
 * 
 * @param p_queue_t * queue 
 * 
 * @param size_t priority 
 * 
 * @param void * data 
 * The user's data to store. The type of data is totally arbitrary.
 * Any type of data may be stored, including NULL values. 
 * 
 * @return bool
 * True if the insertion operation is successful.
 * False if insertion fails for any reason.  
 */
bool pq_insert (p_queue_t * q_queue, size_t priority, void * data);

/**
 * @brief 
 * Retrieve the item at the front of the queue (i.e. the object with the 
 * highest priority currently in the queue.)
 * 
 * @param p_queue * p_queue 
 * 
 * @return pq_node_t * current_highest
 * The node at the front of the queue (current highest priority).
 */
void * pq_pull (p_queue_t * p_queue);

/**
 * @brief 
 * Get the value currently at the front of the queue. 
 * 
 * @return pq_node_t * current_highest
 */

void * pq_peek(p_queue_t * p_queue);

/**
 * @brief 
 * Free allocated memory for the priority queue. 
 * 
 * @param p_queue 
 */
void pq_destroy (p_queue_t ** p_queue);

/*** End of file priority_queue.h ***/