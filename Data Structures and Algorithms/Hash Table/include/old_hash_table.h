#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_HASH_TABLE_SIZE 1000

/**
 * @brief
 * Represents a hash table object as an opaque type.
 * Acts as a container object for the table; Tracks the number of nodes and
 * the root node, as well as the user-defined compare function for comparing
 * nodes in this table's context.
 */
typedef struct hash_table_ hash_table_t;

/**
 * @brief
 * This function is used by the interface's logic to determine how to rank
 * disparate nodes in the table. Since node's may contain any sort of data, it
 * is left to the user to define how node's will be compared. This function
 * should expose the following behavior:
 *
 * Returns a positive value if first parameter is larger than the second,
 * zero if the parameter values are equal, or a negative number if the
 * second parameter is larger than the first.
 *
 * This function must be properly passed to the new hash table in which it will
 * be used via hash_table_create(). This implementation's proper operation
 * depends on this function's behavior as outlined above.
 */
typedef int (*elem_compare_f)(void *, void *);

/**
 * @brief
 * Creates a new hashtable object.
 * Attempts to allocate heap memory to the new table with malloc() and
 * initializes the new hash table's variables.
 *
 * @param int (*compare) (hash_table_node_t *, hash_table_node_t *)
 * Pointer to user-defined compare function
 *
 * @return hashtab_t * new_table
 * A pointer to the newly created hashtab_t opaque type or NULL if malloc()
 * fails.
 */
hash_table_t * hash_table_create(elem_compare_f custom_compare_f, size_t size);

/**
 * @brief
 * "Destroy" a hashtable by safely freeing its memory.
 *
 * @param hashtab_t * table
 */
void hash_table_destroy(hash_table_t * table);

/**
 * @brief
 * Get the number of elements stored in given hash table.
 *
 * @param hashtab_t * table
 *
 * @return size_t size
 */
size_t hash_table_get_size(hash_table_t * table);

/**
 * @brief
 * Insert arbitrary data into a given hash table.
 *
 * @param hashtab_t * table
 *
 *
 * @param data
 * @return true
 * @return false
 */
int hash_table_insert(hash_table_t * htable, void * data, size_t data_size);

void * hash_table_retreive(hash_table_t * htable,
                           void *         data,
                           size_t         data_size);

int hash_table_search(hash_table_t * htable, void * data);
