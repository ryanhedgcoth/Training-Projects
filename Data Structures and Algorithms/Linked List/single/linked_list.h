/**
 * @file linked_list.h
 * @brief Singly-linked list interface. Only handles integer values...for now.
 */

#ifndef SLL_H
#define SLL_H

/**
 * @typedef sll_t
 * @brief Struct for the singly-linked list/node.
 *
 * @param sll_t::p_next The pointer to the next node in the list.
 * @param sll_t::data The integer data of the node.
 */
typedef struct sll
{
	struct sll * p_next;
	int 	     data;
} sll_t;

/**
 * @brief Get the size of the singly-linked list.
 *
 * @param p_list The pointer to the list.
 * @return int The size of the list.
 */
int sll_size (const sll_t * p_list);

/**
 * @brief Print the contents of the singly-linked list.
 *
 * @param p_list The pointer to the list.
 */
void sll_print (const sll_t * p_list);

/**
 * @brief Create a node object for a singly-linked list.
 *
 * @param data The data for the node.
 * @return sll_t* The pointer to the node.
 */
sll_t * sll_create_node (int data);

/**
 * @brief Insert a node at the front of a singly-linked list.
 *
 * @param pp_list The double pointer to the list.
 * @param p_node The pointer to the node to insert.
 */
void sll_insert_front (sll_t ** pp_list, sll_t * p_node);

/**
 * @brief Insert a node at the back of a singly-linked list.
 *
 * @param p_list The pointer to the list.
 * @param p_node The pointer to the node to insert.
 */
void sll_insert_back (sll_t * p_list, sll_t * p_node);

/**
 * @brief Insert a node at a given index of a singly-linked list.
 *
 * @param pp_list The double pointer to the list.
 * @param p_node The pointer to the node to insert.
 * @param index The index to insert the node at.
 */
void sll_insert_at (sll_t ** pp_list, sll_t * p_node, int index);

/**
 * @brief Delete a node of a singly-linked list.
 *
 * @param pp_list The double pointer to the list.
 * @param index The index of the node to delete.
 */
void sll_delete_at (sll_t ** pp_list, int index);

/**
 * @brief Delete a singly-linked list.
 *
 * @param pp_list The double pointer to the list.
 */
void sll_delete (sll_t ** pp_list);

#endif
