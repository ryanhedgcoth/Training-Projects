#include <stdio.h>
#include <stdlib.h>

#include "dynamic_array.h"

#define ITERS 100

int compare_test_elems(void *param1, void *param2)
{
    return *((int *)param1) - *((int *)param2);
}

int main()
{
    dynamic_arr_t *dy_arr = d_arr_init(compare_test_elems);
    printf("Created dynamic array...\n");

    printf("Inserting test values...\n");
    int test_vals[ITERS];
    int tmp;
    for (int i = 0; i < ITERS; i++)
    {
        tmp = rand() % ITERS;
        printf("inserting %d...\n", tmp);
        test_vals[i] = tmp;
        d_arr_insert(dy_arr, &(test_vals[i]));
    }

    for (int i = 0; i < ITERS; i++)
    {
        tmp = *((int *)d_arr_yank_idx(dy_arr, 0));
        printf("Removing %d...\n", tmp);
    }

    return 0;
}

/*** end of file ***/