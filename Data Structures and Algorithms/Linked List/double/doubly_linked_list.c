#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "doubly_linked_list.h"

struct dll_node
{
    struct dll_node * previous;
    struct dll_node * next;
    int               data;
};

int
dll_list_size (const dll_node_t * list)
{
    int size = 0;
    if (NULL == list)
    {
        goto END;
    }
    while (NULL != list)
    {
        size += 1;
        list = list->next;
    }

END:
    return size;
}

dll_node_t *
dll_create_node (int in_data)
{
    dll_node_t * new_node = malloc(sizeof(dll_node_t));
    new_node->data        = in_data;
    new_node->next        = NULL;
    new_node->previous    = NULL;
    return new_node;
}

dll_node_t *
dll_reteive_index (dll_node_t * list, int index)
{
    int size = dll_list_size(list);
    if (index > (size - 1))
    {
        goto END;
    }

    dll_node_t * next_node = list;

    if (0 == index)
    {
        goto END;
    }

    for (int node = 1; node <= index; node++)
    {
        next_node = next_node->next;
    }

END:
    return next_node;
}

void
dll_insert_head (dll_node_t ** list, dll_node_t * node)
{
    if ((NULL == list) || (NULL == (*list)) || (NULL == node))
    {
        printf(
            "\n\n-- Error: dll_insert_front() --\n"
            "NULL pointer passed to 'dll_insert_front()'\n\n");
        goto END;
    }

    dll_node_t * prev_head = *list;
    node->next             = prev_head;
    prev_head->previous    = node;
    *list                  = node;

END:
    return;
}

void
dll_insert_tail (dll_node_t * list, dll_node_t * node)
{
    if ((NULL == list) || (NULL == node))
    {
        printf(
            "\n\n-- Error: dll_insert_back() --\n"
            "NULL pointer passed to 'sll_insert_front()'\n\n");
        goto END;
    }

    while (NULL != list->next)
    {
        list = list->next;
    }

    list->next     = node;
    node->previous = list;

END:
    return;
}

void
dll_insert_at (dll_node_t ** list, dll_node_t * node, int index)
{
    if ((NULL == list) || (NULL == (*list)) || (NULL == node))
    {
        printf("\nError --\nNULL pointer passed to 'sll_insert_front()'\n");
        goto END;
    }

    int size = dll_list_size(*list);

    if (0 == index)
    {
        dll_insert_head(list, node);
        goto END;
    }
    else if (size >= index)
    {
        dll_insert_tail(*list, node);
        goto END;
    }

    dll_node_t * prev_node    = (*list);
    dll_node_t * current_node = prev_node->next;
    for (int node = 1; node < index; node++)
    {
        prev_node    = prev_node->next;
        current_node = prev_node->next;
    }

    node->next             = current_node;
    current_node->previous = node;

    prev_node->next = node;
    node->previous  = prev_node;

END:
    return;
}

void
dll_delete_at (dll_node_t ** list, int index)
{
    if ((NULL == list) || (NULL == *list))
    {
        printf(
            "\n\n-- Error --\n"
            "NULL pointer passed to 'dll_delete_at(): dll_t ** p_list'\n\n");
        goto END;
    }

    int size = dll_list_size(*list);
    if (index >= size)
    {
        index = (size - 1);
    }
    dll_node_t * prev_node    = *list;
    dll_node_t * current_node = *list;
    if (0 == index)
    {
        *list = (*list)->next;
        free(prev_node);
        prev_node = NULL;
        goto END;
    }

    for (int node = 0; node < index; node++)
    {
        prev_node    = current_node;
        current_node = current_node->next;
    }
    prev_node->next = current_node->next;

    if (index > (size - 1))
    {
        (current_node->next)->previous = prev_node;
    }
    free(current_node);
    current_node = NULL;
END:
    return;
}

void
dll_delete_node (dll_node_t ** list, dll_node_t * node)
{
    if ((NULL == list) || (NULL == *list))
    {
        printf(
            "\n\n-- Error --\n"
            "NULL pointer passed to 'sll_insert_front()'\n\n");
        goto END;
    }

    dll_node_t * next_node = *list;
    while (NULL != next_node)
    {
        if (node == next_node)
        {
            (next_node->previous)->next = next_node->next;
            (next_node->next)->previous = next_node->previous;

            free(next_node);
            next_node = NULL;

            break;
        }
        next_node = next_node->next;
    }

END:
    return;
}

void
dll_list_delete (dll_node_t ** list)
{
    if ((NULL == list) || (NULL == *list))
    {
        printf(
            "\n\n-- Error --\nNULL pointer passed to "
            "'sll_delete()'\n");
        goto END;
    }

    dll_node_t * prev_node    = *list;
    dll_node_t * current_node = *list;
    while (NULL != current_node)
    {
        prev_node    = current_node;
        current_node = current_node->next;
        free(prev_node);
        prev_node = NULL;
    }
    *list = NULL;

END:
    return;
}

void
dll_merge_sort (dll_node_t ** list)
{
    if ((NULL == list) || (NULL == (*list)))
    {
        goto END;
    }

    /* 0 or 1 node: already sorted */
    if (NULL == (*list)->next)
    {
        goto END;
    }

    *list = dll_merge_sort_recursive(*list);

    /* Ensure head->previous is always NULL */
    if (NULL != (*list))
    {
        (*list)->previous = NULL;
    }

END:
    return;
}

void
dll_merge_sort (dll_node_t ** list)
{
    if ((NULL == list) || (NULL == (*list)))
    {
        goto END;
    }

    /* 0 or 1 node: already sorted */
    if (NULL == (*list)->next)
    {
        goto END;
    }

    *list = dll_merge_sort_recursive(*list);

    /* Ensure head->previous is always NULL */
    if (NULL != (*list))
    {
        (*list)->previous = NULL;
    }

END:
    return;
}

/*** End of file ***/