#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

#define DEFAULT_HASH_TABLE_SIZE 1000

/**
 * @brief Opaque hash table type.
 */
typedef struct hash_table_ hash_table_t;

/**
 * @brief User-defined comparison function.
 *
 * Return 0 when the two elements should be considered equal.
 */
typedef int (*elem_compare_f)(void *, void *);

/**
 * @brief Create a new hash table.
 *
 * If size is 0, DEFAULT_HASH_TABLE_SIZE is used.
 */
hash_table_t * hash_table_create(elem_compare_f custom_compare_f, size_t size);

/**
 * @brief Free the hash table container and all internal nodes.
 *
 * This does NOT free user-owned data pointers stored in the table.
 */
void hash_table_destroy(hash_table_t * table);

/**
 * @brief Return the number of elements stored in the table.
 */
size_t hash_table_get_size(hash_table_t * table);

/**
 * @brief Insert arbitrary data into the hash table.
 *
 * The table stores the data pointer. It does not copy the pointed-to data.
 */
int hash_table_insert(hash_table_t * htable, void * data, size_t data_size);

/**
 * @brief Find, remove, and return a matching data pointer from the table.
 *
 * Returns NULL if no match is found.
 */
void * hash_table_retreive(hash_table_t * htable,
                           void *         data,
                           size_t         data_size);

/**
 * @brief Search for a matching data pointer in the table.
 *
 * Returns 1 if found, 0 if not found.
 */
int hash_table_search(hash_table_t * htable, void * data);

#endif /* HASH_TABLE_H */
