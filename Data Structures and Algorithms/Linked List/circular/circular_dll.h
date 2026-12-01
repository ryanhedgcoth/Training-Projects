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

typedef struct cdll_node cdll_node_t;

/**
 * @brief Get the size of the doubly-linked list.
 *
 * @param p_list The pointer to the list
 * @return int The size of the list.
 */
int cdll_list_size (const cdll_node_t * list);

/**
 * @brief Create a node object for a doubly-linked list.
 *
 * @param data The data for the node.
 * @return dll_t* The pointer to the node.
 */
cdll_node_t * cdll_create_node (int data);

/**
 * @brief Get the node at the given index of the doubly-linked list.
 *
 * @param p_list The pointer to the list.
 * @param index The index of the node to retrieve.
 * @return dll_t* The pointer to the node at the given index.
 */
cdll_node_t * cdll_get_node_at (cdll_node_t * list, int index);

/**
 * @brief Insert a node at the front of a doubly-linked list.
 *
 * @param pp_list The double pointer to the list.
 * @param p_node The pointer to the node to insert.
 */
void cdll_insert_head (cdll_node_t ** list, cdll_node_t * node);

/**
 * @brief Insert a node at the back of a double-linked list.
 *
 * @param p_list The pointer to the list.
 * @param p_node The pointer to the node.
 */
void cdll_insert_tail (cdll_node_t * list, cdll_node_t * node);

/**
 * @brief Insert a node at a given index of a doubly-linked list.
 *
 * @param pp_list The double pointer to the list.
 * @param p_list The pointer to the node to insert.
 * @param index The index to insert the node at.
 */
void cdll_insert_at (cdll_node_t ** list, cdll_node_t * node, int index);

/**
 * @brief Delete the node at an index of a doubly-linked list.
 *
 * @param pp_list The double ponter to the list.
 * @param index The index of the node to delete.
 */
void cdll_delete_at (cdll_node_t ** list, int index);

/**
 * @brief Delete a node from a doubly-linked list.
 *
 * @param pp_list The double pointer to the list.
 * @param p_node The pointer to the node.
 */
void cdll_delete_node (cdll_node_t ** list, cdll_node_t * node);

/**
 * @brief Delete a doubly-linked list.
 *
 * @param pp_list The double pointer to the list.
 */
void cdll_list_delete (cdll_node_t ** list);

#endif