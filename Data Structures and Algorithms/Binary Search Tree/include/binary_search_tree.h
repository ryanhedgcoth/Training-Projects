/**
 * @brief 
 * Interface for a Binary Search Tree (BST).
 * 
 * Supports nodes insertion/deletion
 * 
 * @todo
 * [ ] search function (search by node or node value?)
 */

#include <stdbool.h>    

/**
 * @brief 
 * Represents a binary search tree object as an opaque type.
 * Acts as a container object for the tree. Tracks the number of nodes and
 * the root node, and houses the user-defined compare function for comparing
 * nodes in this trees context.
 */
typedef struct bst bst_t;

/**
 * @brief 
 * This interface's implementation depends on the following user-defined
 * function to behave as described here. 
 * 
 * Returns a positive value if first parameter is larger than the second,
 * zero if the parameter values are equal, or a negative number if the
 * second parameter is larger than the first.
 * 
 * This function must be present and properly passed to the binary search
 * tree upon creation, and it must operate as expected for the implementation
 * to function correctly.
 */
typedef int (* BST_Compare_Nodes)(void *, void *);

/**
 * @brief 
 * Creates a Binary Search Tree object.
 * Attempts to allocate memory for a new binary search tree object on the heap.
 * Variables are initialized and quantity of nodes is set to zero.
 * 
 * @param compare(bst_node_t * a, bst_node_t * b)
 * User-defined compare function
 * 
 * @return bst_t * 
 * A pointer to the newly allocated binary search tree; NULL if memory
 * allocation or other unrecoverable error occurs (e.g. malloc() failure).
 */
bst_t * bst_create (BST_Compare_Nodes);

/**
 * @brief 
 * Gets the number of nodes in the binary search tree.
 * 
 * @param bst_t * tree 
 * pointer to the binary search tree object
 * 
 * @return size_t quantity 
 * Quantity of nodes. Zero if the tree is NULL.
 */
size_t bst_node_count (bst_t * tree);

/**
 * @brief 
 * Inserts a node into a binary search tree. The node is "inserted" into the 
 * tree by identifying its correct position and configuring its parent/child
 * nodes accordingly.
 * 
 * @param bst_t * tree 
 * Pointer to the binary search tree in which to insert the new data
 *  
 * @param void * new_val 
 * The user's data to be stored in the tree. NULL values are not allowed to be
 * inserted into the tree. If a NULL pointer is passed here, a node will
 * not be created. NULL may not be used because the bst must be able to
 * dereference node values in order to compare nodes when determining where to 
 * place them in the tree or when finding values.
 *  
 */
bool bst_insert (bst_t * tree, void * new_val);

/**
 * @brief 
 * Removes a node from a binary search tree. This does not destroy the node, it
 * simply removes it from the tree by reconfiguring parent/child node 
 * relationships. bst_node_destroy() may be used to destroy the node and free 
 * its memory.
 * 
 * @param bst_t * tree
 * Pointer to the binary search tree from which to delete the node
 * 
 * @param void * val 
 * 
 */
bool bst_node_delete (bst_t * tree, void * val);


/*** End of file working_binary_search_tree.h ***/