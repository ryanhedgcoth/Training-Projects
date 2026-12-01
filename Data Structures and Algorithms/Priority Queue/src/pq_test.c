#include <stdio.h>
#include <stdlib.h>

#include "priority_queue.h"

int main()
{
    printf("\n\n**************************\n");
    printf("*  PRIORITY QUEUE TESTS  *\n");
    printf("**************************\n\n");

    printf("Generating 20 test values...\n");
    int random_ints[20] = {0};

    for (int i = 0; i < 20; i++)
    {
        random_ints[i] = (rand() / 1000000);
        printf("%d", random_ints[i]);
        if (i != 19)
        {
            printf(", ");
        }
    }

    printf("\n\n");

    printf("Creating new priority queue...");
    p_queue_t * p_queue = pq_create();
    printf("done. ");
    printf("Size: %zu\n\n", pq_size(p_queue));

    printf("Inserting values...\n\n");
    
    for (int i = 0; i < 20; i++)
    {
        printf("Inserting %d...", random_ints[i]);
        pq_insert(p_queue, random_ints[i], &random_ints[i]);
        printf("done. \t");
        printf("Node count: %zu \t", pq_size(p_queue));
        printf("Current highest: %d\n", * (int *) pq_peek(p_queue));
    }
    printf("\n"); 

    printf("Pulling all values...\n\n");

    for (int i = 0; i < 20; i++)
    {
        printf("Pulling %d from front of queue...", * (int *) pq_pull(p_queue));
        printf("done.    \t");
        printf("Node count: %zu \t", pq_size(p_queue));
        if (i != 19)
        {
            printf("Current highest: %d\n", * (int *) pq_peek(p_queue));
        }
        else
        {
            printf("Current highest: None--list empty\n"); 
        }
    }
    printf("\n"); 
    printf("Destroying list...");

    pq_destroy(&p_queue);
    if (NULL == p_queue)
    {
        printf("done.\n\n");
    }

    printf("Tests complete.\n\n");

    return 0;
}