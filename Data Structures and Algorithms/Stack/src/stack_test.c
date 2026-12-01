#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "stack.h"

typedef struct stack_node stack_node_t;
typedef struct my_stack my_stack_t;

struct my_stack
{
    size_t node_qty;
    stack_node_t * top;
};

typedef struct stack_node
{
    void * value;
    stack_node_t * above;
    stack_node_t * below;
} stack_node_t;

int main()
{
	printf(  "\n*****************\n");
    printf(    "*  STACK TESTS  *\n");
    printf(    "*****************\n\n");

    printf("Creating stack...");
    my_stack_t * stack = stack_create();
    if ((NULL != stack) && (0 == stack->node_qty))
    {
        printf("done. Size: %zu\n\n", stack->node_qty);
    }

    int test_vals[20] = {0};
    int test_val_qty = 20;

    printf("Inserting test vals: ");
    for (int i = 0; i < test_val_qty; i++)
    {
        test_vals[i] = rand() / 1000000;
        printf("%d", test_vals[i]);
        if (test_val_qty - 1 != i)
        {
            printf(", ");
        }
    }
    printf("...");



    // Check insert()

    for (int i = 0; i < test_val_qty; i++)
    {
        push(stack, &test_vals[i]);
    }
    printf("Done.\nStack size: %zu\n\n", stack->node_qty);



    // Check peek() and pop()

    printf("Peeking top... %d\n", * (int *) peek(stack));
    printf("Popping %d off the stack...Done\n", * (int *) pop(stack));
    printf("Stack size: %zu\n\n", stack->node_qty);

    printf("Peeking top... %d\n", * (int *) peek(stack));
    printf("Popping %d off the stack...Done\n", * (int *) pop(stack));
    printf("Stack size: %zu\n\n", stack->node_qty);

    printf("Peeking top... %d\n", * (int *) peek(stack));
    printf("Popping %d off the stack...Done\n", * (int *) pop(stack));
    printf("Stack size: %zu\n\n", stack->node_qty);

    printf("Popping all elements...");
    printf("Bottom element: %d\n", * (int *) stack_pop_all(stack));
    stack_pop_all(stack);
    printf("Stack size: %zu\n\n", stack->node_qty);



    // Check node configuration integrity

    printf("Adding a few more test values: ");
    int new_test_vals[4] = {0};
    int new_test_val_qty = 4;

    for (int i = 0; i < new_test_val_qty; i++)
    {
        new_test_vals[i] = rand() / 1000000;
        printf("%d", new_test_vals[i]);
        if (new_test_val_qty -1 != i)
        {
            printf(", ");
        }
    }
    printf("...");

    for (int i = 0; i < new_test_val_qty; i++)
    {
        push(stack, &new_test_vals[i]);
    }
    printf("Done.\nStack size: %zu\n\n", stack->node_qty);

    printf("Checking stack node configurations for correctness:\n\n");

    stack_node_t *next_node = stack->top;

    for (int i = 0; i < new_test_val_qty; i++)
    {
        printf("Node: %d | above: ", *(int *) next_node->value);

        if (NULL == next_node->above)
        {
            printf("NULL");
        }
        else
        {
            printf("%d",*(int *) (next_node->above)->value);
        }
        printf(" | below: ");

        if (NULL == next_node->below)
        {
            printf("NULL");
        }
        else
        {
            printf("%d",*(int *) (next_node->below)->value);
        }
        next_node = next_node->below;
        printf("\n");
    }



    printf("\nBeyond Goated B-)\n\n");



    // Check stack_destroy()

    printf("Destroying stack...");
    stack_destroy(&stack);

    if (NULL == stack)
    {
        printf("Done.\n\n\n\n");
    }

    printf("Tests complete.\n\n");

    return 0;
}