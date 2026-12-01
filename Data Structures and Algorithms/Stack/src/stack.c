#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "stack.h"

typedef struct stack_node stack_node_t;

typedef struct my_stack my_stack_t;

struct stack_node
{
    void * value;
    stack_node_t * above;
    stack_node_t * below;
};

struct my_stack
{
    size_t node_qty;
    stack_node_t * top;
};

/**
 * @brief 
 * Create a stack node variable in which to store the user's newly pushed data.
 * Attempts to allocate memory with malloc() and initializes its variables.
 * 
 * @param void * node_val 
 * The user's data to be stored in the node. Since the stack has no need to be
 * able to dereference these values for comparison or any other reason, value 
 * may be NULL.
 * 
 * @return stack_node_t * 
 * Pointer to the newly created stack node.
 */
static stack_node_t * stack_node_create (void * node_val);

/**
 * @brief 
 * Deallocates memory allocated in stack_node_create() and sets the node's value
 * to NULL.
 * 
 * @param stack_node_t * node 
 * Pointer to the node to destroy.
 */
static void stack_node_destroy (stack_node_t ** node);

static stack_node_t * stack_node_create (void * node_val)
{
    stack_node_t * new_node = NULL;

    new_node = malloc(sizeof(stack_node_t));
    if (NULL == new_node)
    {
        goto END;
    }
    else
    {
        new_node->above = NULL;
        new_node->below = NULL;
        new_node->value = node_val;
    }

END:
    return new_node;

}

static void stack_node_destroy (stack_node_t ** node)
{
    (*node)->value = NULL;
    free(*node);
    *node = NULL;
}

my_stack_t * stack_create ()
{
    my_stack_t * new_stack = NULL;
    new_stack = malloc(sizeof(my_stack_t));

    if (NULL == new_stack)
    {
        printf( "Error in stack_create():\n"
                "malloc() failure\n");
        goto END;
    }

    new_stack->node_qty = 0;
    new_stack->top = NULL;

END:
    return new_stack;
}

void * peek (my_stack_t * stack)
{
    void * peeked = NULL;

    if ((NULL == stack) || (0 == stack->node_qty))
    {
        goto END;
    }

    peeked = (stack->top)->value;

END:
    return peeked;
}

bool push (my_stack_t * stack, void * pushed_val)
{    
    int op_success = false;

    if (NULL == stack) 
    {
        printf( "Error in push():\n"
                "Null pointer argument caught\n");
        goto END;
    } 

    stack_node_t * new_node = stack_node_create(pushed_val);

    if (NULL == new_node)
    {
        fprintf(stderr, "push(): failed to create new node. Aborting push.\n");
        goto END;
    }

    if (0 != stack->node_qty)
    {
        new_node->below = stack->top; 
        (stack->top)->above = new_node;
    }

    stack->top = new_node; 
    (stack->node_qty)++;
    op_success = true;

END:
    return op_success;
}

void * pop (my_stack_t * stack)
{
    stack_node_t * popped = NULL;
    void * popped_val = NULL;

    if (NULL == stack)
    {
        printf( "Error in pop():\n"
                "Null pointer argument caught\n");
        goto END;
    } 

    if (0 == stack->node_qty)
    {
        goto END;
    }
    
    popped = stack->top;
    popped_val = popped->value;

    if (1 == stack->node_qty)
    {
        stack->top = NULL;
    }
    else
    {
        stack->top = popped->below;
        (stack->top)->above = NULL;
    }

    stack_node_destroy(&popped);
    stack->node_qty--;

END:
    return popped_val;
}

void * stack_pop_all (my_stack_t * stack)
{    
    void * last_popped = NULL;

    if (NULL == stack)
    {
        printf( "Error in pop():\n"
                "Null pointer argument caught\n");
        goto END;
    } 

    while (0 < stack->node_qty)
    {
        last_popped = pop(stack);
    }

END:
    return last_popped;
}

void stack_destroy (my_stack_t ** stack)
{
    stack_pop_all(*stack);
    (*stack)->top = NULL;
    free(*stack);
    *stack = NULL;
}