#include <stdio.h>
#include <stdlib.h>

#include "binary_search_tree.h"

typedef struct bst bst_t;
typedef struct bst_node bst_node_t;

typedef enum leaf_position
{
	LEFT = 0,
	RIGHT = 1
} leaf_position_t;

struct bst
{
	bst_node_t * root;
	size_t node_qty;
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
 * Helper function to recursive_print().
 * 
 * @param bst_t * tree 
 */

static void calc_levels (bst_node_t * root, int current, int * most);
/**
 * @brief 
 * Recursive helper function for bst_print().
 * 
 * @param bst_node_t * tree to print. 
 */
static void recursive_print (bst_node_t * tree, int iters, int current_level);

/**
 * @brief 
 * A simple function to print a visual representation of the tree for 
 * testing/debugging.
 * 
 * Prints every node in the tree in order from left to right, grouped by level.
 * Information from the nodes is printed in the following format, where a blank
 * line represents the next level:
 * 
 * 		Example:
 * 
 * 		Level 1:
 * 		[ Value | Parent | L Child | R Child ]
 * 
 * 		Level 2:
 * 		[ Value | Parent | L Child | R Child ]
 * 		[ Value | Parent | L Child | R Child ]
 * 
 * 		Level 3:
 * 		[ Value | Parent | L Child | R Child ]
 * 		[ Value | Parent | L Child | R Child ]
 * 		[ Value | Parent | L Child | R Child ]
 *  
 * @param bst_t * tree 
 */
static void bst_print (bst_t * tree);

static void calc_levels (bst_node_t * root, int current, int * most) 
{
	if (NULL != root)
	{
		current++;
		if (current > (*most))
		{
			(*most) = current;
		}
		calc_levels(root->left_child, current, most);
		calc_levels(root->right_child, current, most);
	}
}

static void recursive_print (bst_node_t * node, int iter, int current_level)
{
	if (NULL == node)
	{
		goto END;
	}
	else if (iter == current_level)
	{
		printf("[ ");
		if (NULL == node->parent)
		{
			printf("ROOT: ");
			printf("%d", * ((int *) node->val));
		}
		else
		{
			printf("%d", * ((int *) node->val));
			printf(" | ");
			if (NULL != node->parent)
			{
				printf("Parent: %d", * ((int *) (node->parent)->val));
			}
			else
			{
				printf("NULL");
			}
		}

		printf(" | Lchild: ");

		if (NULL != node->left_child)
		{
			printf("%d", * ((int *) (node->left_child)->val));
		}
		else
		{
			printf("NULL");
		}

		printf(" | Rchild: ");
		if (NULL != node->right_child)
		{
			printf("%d", * ((int *) (node->right_child)->val));
		}
		else
		{
			printf("NULL");
		}
		printf(" ]");

		printf("\n");
	}
	else
	{
		current_level++;
		recursive_print(node->left_child, iter, current_level);
		recursive_print(node->right_child, iter, current_level);
	}

END:
	return;
}

static void bst_print (bst_t * tree)
{
	int levels = 0; 
	calc_levels(tree->root, levels, &levels);
	int current_level;

	for (int iter = 0; iter < levels; iter++)
	{
		current_level = 0;
		printf("Level: %d\n", iter + 1);
		recursive_print(tree->root, iter, current_level);
		printf("\n");
	}
}

int custom_compare_nodes (void * val_a, void * val_b)
{
	int result = 0; 

	if (NULL == val_a)
	{
		printf("\n\nError: bst_compare_nodes\n\n"
			"param bst_node_t * node_a is NULL\n\n");
		goto END;
	}
	if (NULL == val_b)
	{
		printf("\n\nError: bst_compare_nodes\n\n"
			"param bst_node_t * node_b is NULL\n\n");
		goto END;
	}

	int val_a_deref = * (int *) val_a;
	int val_b_deref = * (int *) val_b;

	result = val_a_deref - val_b_deref;

END:
	return result;
}

int main(int argc, char * argv[])
{
	printf("\n******************************\n");
    printf(    "*  BINARY SEARCH TREE TESTS  *\n");
    printf(    "******************************\n\n");
	printf("Creating tree...\n\n");
	bst_t * tree = bst_create(custom_compare_nodes);
	int arr_size = 20;
	int test_vals[20] = {0};

	//Test insertion

	srand(1337);
	printf("Inserting %d values:  ", arr_size);
	for (int val = 0; val < arr_size; val++)
	{
		test_vals[val] = rand()/1000000;
		printf("%d", test_vals[val]);
		if (val != arr_size-1)
		{
			printf(", ");
		}
	}
	printf("...\n\n");

	for (int val = 0; val < arr_size; val++)
	{
		bst_insert(tree, &(test_vals[val]));
	}

	printf("Quantity nodes: %zu\n\n", bst_node_count(tree));
	printf("**** **** **** **** **** **** **** **** **** **** ****\n");
	printf("**** **** **** **** **** **** **** **** **** **** ****\n\n");
	bst_print(tree);
	printf("**** **** **** **** **** **** **** **** **** **** ****\n");
	printf("**** **** **** **** **** **** **** **** **** **** ****\n\n");

	// Test deletion	

	printf("Deleting values ");

	printf("%d, ", test_vals[2]);
	printf("%d, ", test_vals[5]);
	printf("%d, ", test_vals[8]);
	printf("%d...\n\n", test_vals[10]);

	bst_node_delete(tree, &test_vals[2]);
	bst_node_delete(tree, &test_vals[5]);
	bst_node_delete(tree, &test_vals[8]);
	bst_node_delete(tree, &test_vals[10]);

	printf("Quantity nodes: %zu\n\n", bst_node_count(tree));
	printf("**** **** **** **** **** **** **** **** **** **** ****\n");
	printf("**** **** **** **** **** **** **** **** **** **** ****\n\n");
	bst_print(tree);
	printf("**** **** **** **** **** **** **** **** **** **** ****\n");
	printf("**** **** **** **** **** **** **** **** **** **** ****\n\n");

	printf("Deleting root...\n\n");
	bst_node_delete(tree, &test_vals[0]);

	printf("Quantity nodes: %zu\n\n", bst_node_count(tree));
	printf("**** **** **** **** **** **** **** **** **** **** ****\n");
	printf("**** **** **** **** **** **** **** **** **** **** ****\n\n");
	bst_print(tree);
	printf("**** **** **** **** **** **** **** **** **** **** ****\n");
	printf("**** **** **** **** **** **** **** **** **** **** ****\n\n");

	printf("Deleting values ");

	printf("%d, ", test_vals[4]);
	printf("%d, ", test_vals[9]);
	printf("%d, ", test_vals[12]);
	printf("%d...\n\n", test_vals[18]);

	bst_node_delete(tree, &test_vals[4]);
	bst_node_delete(tree, &test_vals[9]);
	bst_node_delete(tree, &test_vals[12]);
	bst_node_delete(tree, &test_vals[18]);

	printf("Quantity nodes: %zu\n\n", bst_node_count(tree));
	printf("**** **** **** **** **** **** **** **** **** **** ****\n");
	printf("**** **** **** **** **** **** **** **** **** **** ****\n\n");
	bst_print(tree);
	printf("**** **** **** **** **** **** **** **** **** **** ****\n");
	printf("**** **** **** **** **** **** **** **** **** **** ****\n\n");
}

