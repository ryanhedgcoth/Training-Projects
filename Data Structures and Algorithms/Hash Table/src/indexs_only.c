#include <stdio.h>
#include <stdlib.h>

#include "hash_table.h"

#define QTY_TEST_VALS 100

int
custom_compare_nodes (void * node_a, void * node_b)
{
    int result = 0;

    if (NULL == node_a)
    {
        printf(
            "\n\nError: bst_compare_nodes\n\n"
            "param bst_node_t * node_a is NULL\n\n");
        goto END;
    }
    if (NULL == node_b)
    {
        printf(
            "\n\nError: bst_compare_nodes\n\n"
            "param bst_node_t * node_b is NULL\n\n");
        goto END;
    }

    int a_val = *(int *)node_a;
    int b_val = *(int *)node_b;

    result = a_val - b_val;

END:
    return result;
}

int
main ()
{

    int random_ints[QTY_TEST_VALS] = { 0 };

    srand(7337);

    for (int i = 0; i < QTY_TEST_VALS; i++)
    {
	random_ints[i] = i;
    }

    hash_table_t * htable = hash_table_create(custom_compare_nodes, QTY_TEST_VALS);

    for (int i = 0; i < QTY_TEST_VALS; i++)
    {
        hash_table_insert(htable, &random_ints[i], sizeof(int));
    }

    return 0;
}
