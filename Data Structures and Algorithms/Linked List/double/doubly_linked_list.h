/**
 * @file dll.h
 * @brief Header file for the doubly-linked list exercise. Implement the
 * provided function prototypes to be able to pass the tests.
 */

#ifndef DLL_H
#define DLL_H

/**
 * @typedef dll_t
 * @brief Struct for the doubly-linked list/node.
 *
 * @param dll_t::previous The pointer to the previous node in the list.
 * @param dll_t::next The pointer to the next node in the list.
 * @param dll_t::data The integer data of the node.
 */

typedef struct dll_node dll_node_t;

dll_create();

/**
 * @brief Get the size of the doubly-linked list.
 *
 * @param p_list The pointer to the list
 * @return int The size of the list.
 */
int dll_get_size(const dll_node_t * list);

/**
 * @brief Get the node at the given index of the doubly-linked list.
 *
 * @param p_list The pointer to the list.
 * @param index The index of the node to retrieve.
 * @return dll_t* The pointer to the node at the given index.
 */
dll_node_t * dll_retreive_index(dll_node_t * list, size_t index);

/**
 * @brief Insert a node at the front of a doubly-linked list.
 *
 * @param pp_list The double pointer to the list.
 * @param p_node The pointer to the node to insert.
 */
void dll_insert_head(dll_node_t ** list, dll_node_t * node);

/**
 * @brief Insert a node at the back of a double-linked list.
 *
 * @param p_list The pointer to the list.
 * @param p_node The pointer to the node.
 */
void dll_insert_tail(dll_node_t * list, dll_node_t * node);

/**
 * @brief Insert a node at a given index of a doubly-linked list.
 *
 * @param pp_list The double pointer to the list.
 * @param p_list The pointer to the node to insert.
 * @param index The index to insert the node at.
 */
void dll_insert_index(dll_node_t ** list, dll_node_t * node, int index);

/**
 * @brief Delete a node from a doubly-linked list.
 *
 * @param pp_list The double pointer to the list.
 * @param p_node The pointer to the node.
 */
void dll_delete_node(dll_node_t ** list, dll_node_t * node);

/**
 * @brief Delete a doubly-linked list.
 *
 * @param pp_list The double pointer to the list.
 */
void dll_destroy(dll_node_t ** list);

/**
 * @brief
 *
 * @param list
 */
void dll_merge_sort(dll_node_t ** list);

#endif