/**
 * @file binary_search_tree.c
 * @author Ryan Hedgcoth (ryan.hedgcoth@gmail.com)
 * 
 * @brief 
 * General-purpose binary search tree implementation.
 * For now, this is a non-balanced-tree implementation.
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "binary_search_tree.h"

/**
 * @brief 
 * Represents a leaf node object for a binary search tree as an opaque type.
 * Nodes may store any type of data for their value, but it is the user's
 * responsibility to manage this data's memory allocation and deletion.
 * The node simply acts as a wrapper for the user's data, keeping track of its position
 * in the tree.
 */
typedef struct bst_node bst_node_t;

typedef enum leaf_position
{
	LEFT,
	RIGHT
} leaf_position_t;

struct bst
{
	size_t node_qty;
	bst_node_t * root;
	BST_Compare_Nodes node_compare;
};

struct bst_node
{
	void * val; 
	leaf_position_t position;

	bst_node_t * parent;
	bst_node_t * left_child;	
	bst_node_t * right_child;
};

/**
 * @brief 
 * Creates a new bst_node_t object. Attempts to allocate heap memory for and 
 * initializes its variables. It's parent/child nodes are NULL until it is
 * inserted into a tree. 
 * 
 * @param void * new_node_val
 * The user's data to be stored in the tree. NULL values are not allowed to be
 * assigned as the node's value. If a NULL pointer is passed here, the node will
 * not be created. NULL may not be used because the bst must be able to
 * dereference node values in order to compare nodes when determining where to 
 * place them in the tree.
 * 
 * @return bst_node_t * 
 * Pointer to the newly created node. Returns NULL if encounters error (e.g.
 * memory allocation fails).
 */
static bst_node_t * bst_node_create (void * new_node_val);

/**
 * @brief 
 * Traverses through the binary tree by continuously calling
 * itself on each next correct upstream subtree, searching for an 
 * empty (NULL) in-order node where the new node should be inserted. 
 * When found, the node is "inserted" at the correct location by configuring
 * the new parent-child relationship appropriately.
 * 
 * @param bst_node_t * root 
 * The bst_node_t * root of the subtree. 
 * Can be presumed to be not NULL since this function is only called from 
 * one other function that already checks.
 * 
 * @param bst_node_t * to_insert 
 * The node to be inserted into the binary search tree.
 * Also may be presumed to not be NULL.
 */
static bool recursive_insert (	bst_t * tree,
								bst_node_t * root,
								bst_node_t * to_insert);

/**
 * @brief 
 * Helper function to recursive_delete() to determine if a node has zero, one,
 * or two direct child nodes.
 *   
 * @param bst_node_t * node 
 * 
 * @return size_t number of children
 */
static size_t count_children (bst_node_t * node);

/**
 * @brief 
 * Attempts to find and delete the node to_delete.
 * 
 * Recursively traverses the tree, comparing each new root node to the node
 * which is to be deleted. If a match is found, one of three helper functions
 * is called, depending on if the node has zero, one, or two child nodes.
 * 
 * The tree is traversed with the node_compare function passed as the final
 * argument. The function recursively traverses left if node_compare returns a
 * positive integer or right for a negative integer. 0 indicates a match, at
 * which point the function begins the deletion process.
 * 
 * This function does not destroy the node. 'Deletion' here means simply
 * removing the node from the tree structure by reconfiguring its parent/child
 * relationships, not memory management. 
 * 
 * @param bst_t * tree
 * The tree object containing the node to be deleted 
 * 
 * @param bst_node_t * root 
 * The root of the next subtree to be evaluated. The node to be deleted if a 
 * match is found
 * 
 * @param to_delete 
 * This is a copy of the node to be deleted. Here, it is only used to compare
 * against root for identifying if the root node the node to be deleted.
 */
static bool recursive_delete (	bst_t * tree,
								bst_node_t * root, 
								bst_node_t * key_node);

/**
 * @brief 
 * Helper function to recursive_delete().
 * Deletes a child which has no children nodes.
 * 
 * @param bst_node_t * node 
 * The node to delete 
 */
static void no_child_delete (bst_node_t * node);

/**
 * @brief 
 * Helper function to recursive_delete().
 * Deletes a child which has one--and only one--direct descendent child node.
 * 
 * @param node 
 * The node to remove from the tree
 */
static void one_child_delete (bst_node_t * node);

/**
 * @brief 
 * Helper function to recursive_delete() called when the node selected for
 * deletion is identified as having two child nodes. 
 * 
 * @param bst_node_t * to_delete 
 * The node to be deleted
 */
static void two_children_delete (bst_t * tree, bst_node_t * to_delete);

/**
 * @brief 
 * Helper function for two_child_delete(), in which a replacement node must
 * be found to replace the node; Its inorder successor or predecesor. This
 * implementation finds the latter.  
 * 
 * Seeks through the left subtree of a given root node to find its direct 
 * inorder predecesor, i.e. the node furthest to the right in the node's left
 * subtree.
 * 
 * @param bst_node_t * node 
 * The direct left descendent of the node to be deleted.
 * 
 * @return bst_node_t * the replacement node.
 */
static bst_node_t * find_replacement (bst_node_t * node);

static bool recursive_insert (	bst_t * tree,
								bst_node_t * root, 
								bst_node_t * to_insert)
{
	bool success = false;

	int node_parity = tree->node_compare(root->val, to_insert->val);
	
	if (0 < node_parity)
	{
		if (NULL == root->left_child) 
		{
			root->left_child = to_insert;
			(root->left_child)->parent = root;
			(root->left_child)->position = LEFT; 
			success = true;
		}
		else
		{
			success = recursive_insert(	tree,
										root->left_child, 
										to_insert);
		}
	}
	else if (0 > node_parity)
	{
		if (NULL == root->right_child) 
		{
			root->right_child = to_insert;
			(root->right_child)->parent = root;
			(root->right_child)->position = RIGHT;
			success = true;
		}
		else
		{
			success = recursive_insert(	tree,
										root->right_child, 
										to_insert);
		}
	}
	else 
	{
		printf("Won't insert duplicate. Stopping.\n");	
	}

return success;
}

static size_t count_children (bst_node_t * node)
{
	int qty_children = 0;

	if (NULL == node)
	{
		goto END;
	}

	if (NULL != node->left_child)
	{
		qty_children++;
	}
	
	if (NULL != node->right_child)
	{
		qty_children++;
	}

END:
	return qty_children;
}

static bool recursive_delete (	bst_t * tree, 
								bst_node_t * root, 
								bst_node_t * key_node)
{

	bool success = false;

	if (NULL == root)
	{
		goto END;
	}

	int node_parity = tree->node_compare(root->val, key_node->val);
	if (0 < node_parity)
	{
		success = recursive_delete(tree, root->left_child, key_node);
	}
	else if (0 > node_parity)
	{
		success = recursive_delete(tree, root->right_child, key_node);
	}
	else
	{
		int child_qty = count_children(root);

		if (0 == child_qty) 
		{
			no_child_delete(root);
		}
		else if (1 == child_qty) 
		{
			one_child_delete(root);
		}
		else
		{
			two_children_delete(tree, root);
		}

		success = true;
	}

END:
	return success;
}

static void delete_root (bst_t * tree, bst_node_t * old_root)
{
	int child_qty = count_children(old_root);

	if (0 == child_qty)
	{
		tree->root = NULL;
	}
	else if (1 == child_qty)
	{
		if (NULL != old_root->left_child)
		{
			tree->root = old_root->left_child;
			(tree->root)->parent = NULL;
			(tree->root)->position = -1;

			(old_root->left_child)->parent = NULL;
			(old_root->left_child)->position = -1;
			old_root->left_child = NULL;
		}
		else
		{
			tree->root = old_root->right_child;
			(old_root->right_child)->parent = NULL;
			(old_root->right_child)->position = -1;
			old_root->right_child = NULL;
		}
	}
	else
	{
		two_children_delete(tree, old_root);
	}
}

static void no_child_delete (bst_node_t * node)
{
	if (NULL == node)
	{
		printf(	"\n\nError: no_child_delete()\n\n"
				"param bst_node_t * tree is NULL\n\n");
		goto END;
	}

	bst_node_t * parent = node->parent;

	if (LEFT == node->position)
	{
		parent->left_child = NULL;
	}
	else
	{
		parent->right_child = NULL;
	}

END:
	return;
}

static void one_child_delete (bst_node_t * node)
{
	if (LEFT == node->position)
	{
		if (NULL != node->left_child)
		{
			(node->parent)->left_child = node->left_child;
			(node->left_child)->parent = node->parent;
			(node->left_child)->position = LEFT;
		}
		else
		{
			(node->parent)->left_child = node->right_child;
			(node->right_child)->parent = node->parent;
			(node->right_child)->position = LEFT;
		}
	}
	else
	{
		if (NULL != node->left_child)
		{
			(node->parent)->right_child = node->left_child;
			(node->left_child)->parent = node->parent;
			(node->left_child)->position = RIGHT;
		}
		else
		{
			(node->parent)->right_child = node->right_child;
			(node->right_child)->parent = node->parent;
			(node->right_child)->position = RIGHT;
		}
	}
}

static void two_children_delete (bst_t * tree, bst_node_t * to_replace)
{
	bst_node_t * replacement = find_replacement(to_replace->left_child);

	void * tmp_val = replacement->val; 
	replacement->val = to_replace->val;
	to_replace->val = tmp_val;

	int child_qty = count_children(replacement);

	if (0 == child_qty)
	{
		no_child_delete(replacement);
	}
	else
	{
		one_child_delete(replacement);
	}
}

static bst_node_t * find_replacement (bst_node_t * root)
{
	bst_node_t * successor = root;

	if ((NULL == root) || (NULL == root->right_child))
	{
		goto END;
	}
	
	successor = find_replacement(root->right_child);

END:
	return successor;
}


bst_t * bst_create (BST_Compare_Nodes user_compare)
{
	bst_t * new_tree = NULL;
	new_tree = malloc(sizeof(bst_t));

	if (NULL == new_tree)
	{
		printf("\n\nError: create_bst\nmalloc() failure\n\n");
		goto END;
	}

	new_tree->root = NULL;
	new_tree->node_qty = 0;
	new_tree->node_compare = user_compare;

END:
	return new_tree;
}

size_t bst_node_count (bst_t * tree)
{
    size_t nodes = 0;

    if (NULL != tree) 
    {
        nodes = tree->node_qty;
    }

    return nodes;
}

bst_node_t * bst_node_create (void * new_node_val)
{
	bst_node_t * new_node = NULL;

	if (NULL == new_node_val)
	{
		printf("NULL value received as node value\n"
				"Will not create a node with non-dereferenceable node value\n");
		goto END;
	}

	new_node = malloc(sizeof(bst_node_t));
	if (NULL == new_node)
	{
		printf("\n\nError: create_bst_node\n"
				"malloc() failed. Can't create new node\n");
		goto END;
	}

	new_node->parent = NULL;
	new_node->left_child = NULL;
	new_node->right_child = NULL;
	new_node->position = -1;
	new_node->val = new_node_val; 

END:
	return new_node;
}

bool bst_insert (bst_t * tree, void * new_val)
{
	bool success = false;

	if (NULL == tree)
	{
		printf("\n\nError: bst_insert\n\nparam bst_node_t * tree is NULL\n\n");
		goto END;
	}
	if (NULL == new_val)
	{
		printf(	"\n\nError: bst_insert\n\n"
				"void * new_val is NULL\n"
				"Will not insert a non-dereferenceable value\n\n");
		goto END;
	}

	bst_node_t * new_node = bst_node_create(new_val);

	if (0 == tree->node_qty)
	{
		tree->root = new_node;
		success = true;
	}
	else
	{
		success = recursive_insert(tree, tree->root, new_node);
	}

	if (success)
	{
		(tree->node_qty)++;
	}

END:
	return success;
}

bool bst_node_delete (bst_t * tree, void * key)
{
	if (NULL == tree)
	{
		printf("\n\nError: bst_delete_node\n\n"
				"param bst_node_t * tree is NULL\n\n");
		goto END;
	}
	if (NULL == key)
	{
		printf("\n\nError: bst_delete_node\n\n"
				"param bst_node_t * key is NULL\n\n");
		goto END;
	}
	if (NULL == tree->root)
	{
		goto END;
	}

	bool success = false;

	bst_node_t * key_node = bst_node_create(key);
	int root_check = tree->node_compare((tree->root)->val, key_node->val);

	if (0 == root_check)
	{
		delete_root(tree, tree->root);
		success = true;
	}
	else
	{
		success = recursive_delete(tree, tree->root, key_node);
	}

	if (success)
	{
		(tree->node_qty)--;
	}

END:
	return success;	
}

void * bst_node_val (bst_node_t * node)
{
	void * val = NULL;

	if ((NULL != node) && (NULL != node->val))
	{
		val = node->val;	
	}
	else
	{
		printf("Error: Tried to retrieve NULL node's value\n\n");
	}

	return val;
}

void bst_node_destroy (bst_node_t ** node)
{
	free(*node);
	(*node) = NULL;
}

/*** End of file binary_search_tree.c ***/