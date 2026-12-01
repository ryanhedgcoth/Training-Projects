/**
 * TODO: should remove functions preserve order? (for now it doesn't matter)
 */

#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdlib.h>

// Multiple by which to increase or decrease the array's capacity
#define RESIZE_FACTOR 2

typedef struct dynamic_array_ dynamic_array_t;

typedef int (*user_compare)(void *, void *);
typedef void (*user_free)(void *);

/**
 * @brief: Initialize a new dynamic array with specified initial capacity
 * @param custom_compare_f: User's custom compare function or NULL if N/A
 * @param custom_free_f: User's custom free function, free(), or NULL if N/A
 * @param start_capacity: Initial array capacity
 * @return: initialized dynamic_array_t * or NULL on failure
 */
dynamic_array_t *dynamic_array_create(user_compare custom_compare_f,
                                      user_free custom_free_f,
                                      size_t start_capacity);

/**
 * @brief: Add an element to the dynamic array
 * @param dyn_array: Non-NULL dynamic_array_t *
 * @param elem: Non-NULL
 * @return 0 on success, else non-zero
 */
int dynamic_array_append(dynamic_array_t *dyn_array, void *elem);

/**
 * @brief
 * @param dyn_array: Non-NULL dynamic_array_t *
 * @param elem: non-NULL element to insert
 * @param where: array index to insert elem
 * @return: EXIT_SUCCESS, EXIT_FAILURE
 */
int dynamic_array_insert(dynamic_array_t *dyn_array,
                         void *elem,
                         size_t where);

/**
 * @brief
 * @param dyn_array: Non-NULL dynamic_array_t *
 * @param elem
 * @return: The element on success, else NULL
 */
void *dynamic_array_peek(dynamic_array_t *dyn_array);

/**
 * @brief: Get the value of an element in the array at a specified index
 * @param dyn_array: Non-NULL dynamic_array_t *
 * @param index: offset
 * @return: The element on success, else NULL
 */
void *dynamic_array_peek_at(dynamic_array_t *dyn_array, size_t where);

/**
 * @brief: Check if an element is present in the array
 * @param dyn_array: Non-NULL dynamic_array_t *
 * @param elem: non-NULL element to search for
 * @return: 1 if present, else 0
 */
int dynamic_array_contains(dynamic_array_t *dyn_array, void *elem);

/**
 * @brief Remove the last item from the array
 * @param dyn_array: non-NULL dynamic_array_t *
 * @return: The element or NULL if the array is empty
 */
void *dynamic_array_pop(dynamic_array_t *dyn_array);

/**
 * @brief
 * @param dyn_array: Non-NULL dynamic_array_t *
 * @param elem
 * @return
 */
void *dynamic_array_remove(dynamic_array_t *dyn_array, void *elem);

/**
 * @brief
 * @param dyn_array: Non-NULL dynamic_array_t *
 * @param index
 * @return
 */
void *dynamic_array_remove_at(dynamic_array_t *dyn_array, size_t index);

/**
 * @brief: Remove all elements from the array.
 * @param dyn_array: Non-NULL dynamic_array_t *
 */
void dynamic_array_remove_all(dynamic_array_t *dyn_array);

/**
 * @brief: Remove all elements from the array and free it
 * @param dyn_array_p: Non-NULL dynamic_array_t *
 */
void dynamic_array_destroy(dynamic_array_t **dyn_array_p);

#endif // DYNAMIC_ARRAY_H

/*** end of file ***/