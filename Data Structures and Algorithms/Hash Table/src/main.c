#include <stdio.h>
#include <stdlib.h>

#include "hash_table.h"

#define QTY_TEST_VALS 1000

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
    printf("\n\n*********************\n");
    printf("*  HASHTABLE TESTS  *\n");
    printf("*********************\n\n");

    printf("Generating %d test values...\n", QTY_TEST_VALS);
    int random_ints[QTY_TEST_VALS] = { 0 };

    srand(7337);

    for (int i = 0; i < QTY_TEST_VALS; i++)
    {
        //random_ints[i] = (rand() / 1000000);
	random_ints[i] = i;
        printf("%d", random_ints[i]);
        if (i < QTY_TEST_VALS - 1)
        {
            printf(", ");
        }
    }

    printf("\n\n");

    printf("Creating new hash table...");
    hash_table_t * htable = hash_table_create(custom_compare_nodes, QTY_TEST_VALS);
    printf("done. Size: %zu\n\n", hash_table_get_size(htable));

    for (int i = 0; i < QTY_TEST_VALS; i++)
    {
        printf("Inserting %d...\n", random_ints[i]);
        hash_table_insert(htable, &random_ints[i], sizeof(int));
    }

    printf("\n\n");

    // printf("Searching for all test values...\n\n");

    // for (int i = 0; i < test_arr_size; i++)
    // {
    //     printf("Searching for value %d...", random_ints[i]);
    //     if (hash_table_contains(table, &(random_ints[i])))
    //     {
    //         printf("found!\n");
    //     }
    // }

    // printf("\n\nSearching for values not in table: ");

    // srand(688);
    // int bad_vals[10] = {0};
    // int bad_val_size = 10;

    // for (int i = 0; i < bad_val_size; i++)
    // {
    //     bad_vals[i] = (rand() / 1000000);
    //     printf("%d", bad_vals[i]);
    //     if (i < bad_val_size - 1)
    //     {
    //         printf(", ");
    //     }
    // }

    // printf("\n\n");

    // for (int i = 0; i < 10; i++)
    // {
    //     printf("Searching for value %d...", bad_vals[i]);

    //     if (!hash_table_contains(table, &(bad_vals[i])))
    //     {
    //         printf("graceful fail!\n");
    //     }
    // }

    printf("\nTests complete.\n\n");

    return 0;
}
