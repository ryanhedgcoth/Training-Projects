#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "circular_dll.h"

struct cdll_node {
    struct cdll_node * previous;
    struct cdll_node * next;
    int data;
};

static void cdll_link (cdll_node_t * left_node,
                               cdll_node_t * right_node,
                               cdll_node_t * node_to_link)
{
    if ((NULL == left_node) || (NULL == right_node) || (NULL == node_to_link))
    {
        goto END;
    }

    node_to_link->previous = left_node;
    node_to_link->next = right_node;

    left_node->next = node_to_link;
    right_node->previous = node_to_link;

END:
    return;
}

static void cdll_unlink (cdll_node_t * node_to_unlink)
{
    if (NULL == node_to_unlink)
    {
        goto END;
    }

    if ((NULL == node_to_unlink->previous) || (NULL == node_to_unlink->next))
    {
        goto END;
    }

    (node_to_unlink->previous)->next = node_to_unlink->next;
    (node_to_unlink->next)->previous = node_to_unlink->previous;

    node_to_unlink->previous = NULL;
    node_to_unlink->next = NULL;

END:
    return;
}

/*** Public API ***/

int cdll_list_size (const cdll_node_t * list)
{
    int size = 0;

    if (NULL == list)
    {
        goto END;
    }

    const cdll_node_t *current_node = list;

    do
    {
        size += 1;
        current_node = current_node->next;
    }
    while ((NULL != current_node) && (current_node != list));

END:
    return size;
}

cdll_node_t * cdll_create_node (int in_data)
{
    cdll_node_t *new_node = malloc(sizeof(cdll_node_t));
    if (NULL == new_node)
    {
        goto END;
    }

    new_node->data = in_data;
    new_node->next = NULL;
    new_node->previous = NULL;

END:
    return new_node;
}

cdll_node_t * cdll_get_node_at (cdll_node_t * list, int index)
{
    cdll_node_t *requested_node = NULL;

    if (NULL == list)
    {
        goto END;
    }

    int size = cdll_list_size(list);
    if ((index < 0) || (index > (size - 1)))
    {
        goto END;
    }

    requested_node = list;

    for (int node_index = 0; node_index < index; node_index++)
    {
        requested_node = requested_node->next;
    }

END:
    return requested_node;
}

void cdll_insert_head (cdll_node_t ** list, cdll_node_t * node)
{
    if ((NULL == list) || (NULL == node))
    {
        printf("\n\n-- Error: cdll_insert_head() --\n"
               "NULL pointer passed to 'cdll_insert_head()'\n\n");
        goto END;
    }

    /* Empty list: node points to itself */
    if (NULL == (*list))
    {
        node->next = node;
        node->previous = node;
        *list = node;
        goto END;
    }

    cdll_node_t *current_head = *list;
    cdll_node_t *current_tail = (*list)->previous;

    cdll_link(current_tail, current_head, node);

    *list = node;

END:
    return;
}

/*
 * IMPORTANT (per your header): this function cannot update the head pointer,
 * because it only receives cdll_node_t *list (not **list).
 * Therefore, it assumes list != NULL (non-empty circular list).
 */
void cdll_insert_tail (cdll_node_t * list, cdll_node_t * node)
{
    if ((NULL == list) || (NULL == node))
    {
        printf("\n\n-- Error: cdll_insert_tail() --\n"
               "NULL pointer passed to 'cdll_insert_tail()'\n\n");
        goto END;
    }

    cdll_node_t *current_head = list;
    cdll_node_t *current_tail = list->previous;

    /* Link node between tail and head (node becomes new tail) */
    cdll_link(current_tail, current_head, node);

END:
    return;
}

void cdll_insert_at (cdll_node_t ** list, cdll_node_t * node, int index)
{
    if ((NULL == list) || (NULL == node))
    {
        printf("\n\n-- Error: cdll_insert_at() --\n"
               "NULL pointer passed to 'cdll_insert_at()'\n\n");
        goto END;
    }

    /* Empty list: any index inserts as sole node */
    if (NULL == (*list))
    {
        node->next = node;
        node->previous = node;
        *list = node;
        goto END;
    }

    int size = cdll_list_size(*list);

    if (index <= 0)
    {
        cdll_insert_head(list, node);
        goto END;
    }
    else if (index >= size)
    {
        /* Must call the tail insert that takes a single pointer */
        cdll_insert_tail(*list, node);
        goto END;
    }

    cdll_node_t *node_currently_at_index = cdll_get_node_at(*list, index);
    if (NULL == node_currently_at_index)
    {
        goto END;
    }

    cdll_node_t *node_before_index = node_currently_at_index->previous;

    cdll_link(node_before_index, node_currently_at_index, node);

END:
    return;
}

void cdll_delete_at (cdll_node_t ** list, int index)
{
    if ((NULL == list) || (NULL == (*list)))
    {
        printf("\n\n-- Error: cdll_delete_at() --\n"
               "NULL pointer passed to 'cdll_delete_at()'\n\n");
        goto END;
    }

    int size = cdll_list_size(*list);
    if (size <= 0)
    {
        goto END;
    }

    if (index < 0)
    {
        index = 0;
    }
    else if (index >= size)
    {
        index = (size - 1);
    }

    cdll_node_t *node_to_delete = cdll_get_node_at(*list, index);
    if (NULL == node_to_delete)
    {
        goto END;
    }

    if (1 == size)
    {
        free(node_to_delete);
        node_to_delete = NULL;
        *list = NULL;
        goto END;
    }

    if (node_to_delete == (*list))
    {
        *list = (*list)->next;
    }

    cdll_unlink(node_to_delete);
    free(node_to_delete);
    node_to_delete = NULL;

END:
    return;
}

void cdll_delete_node (cdll_node_t ** list, cdll_node_t * node)
{
    if ((NULL == list) || (NULL == (*list)) || (NULL == node))
    {
        printf("\n\n-- Error: cdll_delete_node() --\n"
               "NULL pointer passed to 'cdll_delete_node()'\n\n");
        goto END;
    }

    int size = cdll_list_size(*list);
    if (size <= 0)
    {
        goto END;
    }

    cdll_node_t *current_node = *list;

    do
    {
        if (current_node == node)
        {
            if (1 == size)
            {
                free(current_node);
                current_node = NULL;
                *list = NULL;
                goto END;
            }

            if (current_node == (*list))
            {
                *list = (*list)->next;
            }

            cdll_unlink(current_node);
            free(current_node);
            current_node = NULL;

            break;
        }

        current_node = current_node->next;
    }
    while ((NULL != current_node) && (current_node != (*list)));

END:
    return;
}

void cdll_list_delete (cdll_node_t ** list)
{
    if ((NULL == list) || (NULL == (*list)))
    {
        printf("\n\n-- Error --\nNULL pointer passed to "
               "'cdll_list_delete()'\n\n");
        goto END;
    }

    int size = cdll_list_size(*list);
    if (size <= 0)
    {
        *list = NULL;
        goto END;
    }

    cdll_node_t *current_node = *list;

    for (int node_index = 0; node_index < size; node_index++)
    {
        cdll_node_t *next_node = current_node->next;

        current_node->previous = NULL;
        current_node->next = NULL;

        free(current_node);
        current_node = next_node;
    }

    *list = NULL;

END:
    return;
}

/*** End of file ***/