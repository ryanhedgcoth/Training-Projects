/**
 * @file linked_list.c
 * @author Ryan Hedgcoth (ryan.hedgcoth@gmail.com)
 * @brief Singly-linked list iplementation. Only handles integer values. 
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "linked_list.h"

int sll_size(const sll_t * p_list)
{
    int size = 0;
    if (NULL == p_list)
    {
        printf("\nError -- sll_print(): Invalid argument --"
                "'sll_t * list': NULL pointer passed to function\n");
        goto END;
    }
    while (NULL != p_list)
    {
        size += 1;
        p_list = p_list->p_next; 
    }

END:
    return size;
}

void sll_print(const sll_t * p_list)
{
    if (NULL == p_list)
    {
        printf("\nError -- sll_print(): Invalid argument --"
                "'sll_t * list': NULL pointer passed to function\n");
        goto END;
    }

    while (NULL != p_list)
    {
        printf("%d ", p_list->data);
        p_list = p_list->p_next; 
    }

END:
    return;
}

sll_t * create_node(int in_data)
{
    sll_t * new_node = malloc(sizeof(sll_t));
    new_node->data = in_data;
    new_node->p_next = NULL;
    return new_node;
}

void sll_insert_front (sll_t ** pp_list, sll_t * p_node)
{
    if ((NULL == pp_list) || (NULL == (*pp_list)) || (NULL == p_node))
    {
        printf("\nError --\nNULL pointer passed to 'sll_insert_front()'\n");
        goto END; 
    }

    sll_t * prev_head = *pp_list;
    p_node->p_next = prev_head;
    *pp_list = p_node;

END:
    return;
}

void sll_insert_back(sll_t * p_list, sll_t * p_node)
{
    if ((NULL == p_list) || (NULL == p_node))
    {
        printf("\n\n-- Error --\nNULL pointer passed to "
                "'sll_insert_front()'\n");
        goto END; 
    }

    while (NULL != p_list->p_next)
    {
        p_list = p_list->p_next;
    }
    p_list->p_next = p_node;

END:
    return;
}

void sll_insert_at(sll_t ** pp_list, sll_t * p_node, int index)
{
    if ((NULL == pp_list) || (NULL == (*pp_list)) || (NULL == p_node))
    {
        printf("\nError --\nNULL pointer passed to 'sll_insert_front()'\n");
        goto END; 
    }

    int size = sll_size(*pp_list);
    if (index > size)    
    {
        printf("\n\n-- Error --\nsll_insert_at(): index out of bounds\n"
                "List size: %d\nInsertion attempted at index %d\n\n", 
                size, index);
    }

    if (0 == index)
    {
        sll_insert_front(pp_list, p_node);
        goto END;
    }

    sll_t * prev_node = (*pp_list);
    sll_t * current_node = prev_node->p_next; 
    for (int node = 1; node < index; node++)
    {
        prev_node = prev_node->p_next;
        current_node = prev_node->p_next;
    }

    p_node->p_next = current_node;
    prev_node->p_next = p_node;

END:
    return;
}

void sll_delete_at (sll_t ** pp_list, int index)
{
    if ((NULL == pp_list) || (NULL == *pp_list))
    {
        printf("\n\n-- Error --\n"
                "NULL pointer passed to 'sll_insert_front()'\n\n");
        goto END; 
    }

    int size = sll_size(*pp_list);
    if (index >= size)    
    {
        printf("\n\n-- Error --\nsll_delete_at(): index out of bounds\n"
                "List size: %d\nHighest possible index to delete is %d"
                "\nDeletion attempted at index %d\n\n", 
                size, size-1, index);
        goto END;
    }

    sll_t * prev_node = *pp_list;
    sll_t * current_node = *pp_list;

    if (0 == index)
    {
        *pp_list = (*pp_list)->p_next;
        free(prev_node);
        prev_node = NULL;
        goto END;
    }

    for (int node = 0; node < index; node++)
    {
        prev_node = current_node;
        current_node = current_node->p_next;
    }

    prev_node->p_next = current_node->p_next;
    free(current_node);
    current_node = NULL;

END:
    return;
}

void sll_delete (sll_t ** pp_list) 
{
    if ((NULL == pp_list) || (NULL == *pp_list))
    {
        printf("\n\n-- Error --\nNULL pointer passed to "
                "'sll_delete()'\n");
        goto END; 
    }

    int size = sll_size(*pp_list);
    for (int node = 0; node < size; node++)
    {
        sll_delete_at(pp_list, 0);
    }

END:
    return;
}

/*** End of file linked_list.c ***/
