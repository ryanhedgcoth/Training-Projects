#include <stdlib.h>

#include "dynamic_array.h"

typedef enum
{
    INCREASE,
    DECREASE
} resize_flag_t;

struct dynamic_array_
{
    void **      array;
    size_t       size;
    size_t       capacity;
    user_compare compare_f;
    user_free    free_f;
};

/**
 * @brief Reallocate memory to accomodate change in array's size
 * @param dyn_arr: non-NULL dynamic_array_t *
 * @param how: increase or decrease
 * @return: 0 on success, not 0 on failure
 */
static int resize(dynamic_array_t * dyn_arr, resize_flag_t how);

dynamic_array_t *
dynamic_array_create (size_t       start_capacity,
                      user_compare custom_compare_f,
                      user_free    custom_free_f)
{
    dynamic_array_t * new_dyn_array = NULL;

    if (1 > start_capacity)
    {
        PRINT_DEBUG("dynamic_array_create: Invalid arguments.\n");
        goto END;
    }

    new_dyn_array = calloc(1, sizeof(dynamic_array_t));
    if (NULL == new_dyn_array)
    {
        PRINT_DEBUG("dynamic_array_create: allocation failure.\n");
        goto END;
    }

    new_dyn_array->array = calloc(start_capacity, sizeof(void *));
    if (NULL == new_dyn_array->array)
    {
        free(new_dyn_array);
        PRINT_DEBUG("dynamic_array_create: allocation failure.\n");
        goto END;
    }

    new_dyn_array->size      = 0;
    new_dyn_array->capacity  = start_capacity;
    new_dyn_array->compare_f = custom_compare_f;
    new_dyn_array->free_f    = custom_free_f;

END:
    return new_dyn_array;
}

void
dynamic_array_destroy (dynamic_array_t ** dyn_array_pp)
{
    if ((NULL == dyn_array_pp) || (NULL == (*dyn_array_pp)))
    {
        goto END;
    }

    dynamic_array_remove_all(*dyn_array_pp);

    free((*dyn_array_pp)->array);
    (*dyn_array_pp)->array = NULL;

    free(*dyn_array_pp);
    *dyn_array_pp = NULL;

END:
    return;
}

size_t
dynamic_array_size (dynamic_array_t * dyn_array)
{
    size_t count = 0;
    if (NULL == dyn_array)
    {
        PRINT_DEBUG("dynamic_array_create: Invalid arg (NULL pointer).\n");
        goto END;
    }

    count = dyn_array->size;

END:
    return count;
}

int
dynamic_array_append (dynamic_array_t * dyn_array, void * elem)
{
    int exit_status = EXIT_FAILURE;
    if ((NULL == dyn_array) || (NULL == elem))
    {
        PRINT_DEBUG("dynamic_array_insert_element_at: Invalid arguments.\n");
        goto END;
    }

    if (dyn_array->size == dyn_array->capacity)
    {
        exit_status = resize(dyn_array, INCREASE);
        if (EXIT_SUCCESS != exit_status)
        {
            PRINT_DEBUG("dynamic_array_insert: failed due to resize failure\n");
            goto END;
        }
    }

    dyn_array->array[dyn_array->size] = elem;
    dyn_array->size++;
    exit_status = EXIT_SUCCESS;

END:
    return exit_status;
}

int
dynamic_array_insert (dynamic_array_t * dyn_array, void * element, size_t where)
{
    int exit_status = EXIT_FAILURE;
    if ((NULL == dyn_array) || (NULL == element) || (dyn_array->size < where))
    {
        PRINT_DEBUG("dynamic_array_insert_element_at: Invalid arguments.\n");
        goto END;
    }

    size_t array_size = dyn_array->size;

    if (array_size == dyn_array->capacity)
    {
        exit_status = resize(dyn_array, INCREASE);
        if (EXIT_SUCCESS != exit_status)
        {
            PRINT_DEBUG("dynamic_array_insert: failed due to resize failure\n");
            goto END;
        }
    }

    if (where == array_size)
    {
        dyn_array->array[where] = element;
    }
    else
    {
        for (size_t index = array_size; index > where; index--)
        {
            dyn_array->array[index] = dyn_array->array[index - 1];
        }

        dyn_array->array[where] = element;
    }

    dyn_array->size++;
    exit_status = EXIT_SUCCESS;

END:
    return exit_status;
}

void *
dynamic_array_peek (dynamic_array_t * dyn_array)
{
    void * element = NULL;

    if (NULL == dyn_array)
    {
        PRINT_DEBUG("dynamic_array_get_elem_at: Invalid arguments.\n");
        goto END;
    }

    if (0 < dyn_array->size)
    {
        element = dyn_array->array[(dyn_array->size) - 1];
    }

END:
    return element;
}

void *
dynamic_array_peek_at (dynamic_array_t * dyn_array, size_t index_to_get)
{
    void * element = NULL;

    if ((NULL == dyn_array) || (index_to_get >= dyn_array->size))
    {
        PRINT_DEBUG("dynamic_array_get_elem_at: Invalid arguments.\n");
        goto END;
    }

    element = dyn_array->array[index_to_get];

END:
    return element;
}

void *
dynamic_array_search (dynamic_array_t * dyn_array, void * check_val)
{
    void * item = NULL;

    if ((NULL == dyn_array) || (NULL == check_val))
    {
        PRINT_DEBUG("dynamic_array_contains: Invalid arguments: NULL ptr\n");
        goto END;
    }

    if (NULL == dyn_array->compare_f)
    {
        PRINT_DEBUG("dynamic_array_contains: user compare function is NULL\n");
        goto END;
    }

    if (0 == dyn_array->size)
    {
        goto END;
    }

    size_t  qty_elems = dyn_array->size;
    void ** elements  = dyn_array->array;
    for (size_t index = 0; index < qty_elems; index++)
    {
        void * next_elem = elements[index];
        if (0 == dyn_array->compare_f(next_elem, check_val))
        {
            item = next_elem;
            goto END;
        }
    }

END:
    return item;
}

void *
dynamic_array_pop (dynamic_array_t * dyn_array)
{
    void * element = NULL;

    if (NULL == dyn_array)
    {
        PRINT_DEBUG("dynamic_array_get_elem_at: Invalid arguments.\n");
        goto END;
    }

    if (0 < dyn_array->size)
    {
        size_t tail_index            = dyn_array->size - 1;
        element                      = dyn_array->array[tail_index];
        dyn_array->array[tail_index] = NULL;
        dyn_array->size--;
    }

END:
    return element;
}

void *
dynamic_array_remove (dynamic_array_t * dyn_array, void * comp_val)
{
    void * element = NULL;

    if ((NULL == dyn_array) || (NULL == comp_val))
    {
        PRINT_DEBUG("dynamic_array_get_elem: Invalid arguments.\n");
        goto END;
    }

    if (NULL == dyn_array->compare_f)
    {
        PRINT_DEBUG("dynamic_array_remove: user compare function is NULL\n");
        goto END;
    }

    if (0 == dyn_array->size)
    {
        goto END;
    }

    size_t  arr_size = dyn_array->size;
    void ** elements = dyn_array->array;
    for (size_t index = 0; index < arr_size; index++)
    {
        if (0 == dyn_array->compare_f(elements[index], comp_val))
        {
            element = elements[index];

            size_t last_index            = arr_size - 1;
            dyn_array->array[index]      = elements[last_index];
            dyn_array->array[last_index] = NULL;
            dyn_array->size--;

            goto END;
        }
    }

END:
    return element;
}

void *
dynamic_array_remove_at (dynamic_array_t * dyn_array, size_t where)
{
    void * element = NULL;

    if ((NULL == dyn_array) || (where >= dyn_array->size))
    {
        PRINT_DEBUG("dynamic_array_get_elem_at: Invalid arguments.\n");
        goto END;
    }

    element = dyn_array->array[where];

    size_t last_index            = dyn_array->size - 1;
    dyn_array->array[where]      = dyn_array->array[last_index];
    dyn_array->array[last_index] = NULL;

    dyn_array->size--;

END:
    return element;
}

void
dynamic_array_remove_all (dynamic_array_t * dyn_array)
{
    if (NULL == dyn_array)
    {
        PRINT_DEBUG("dynamic_array_remove_all: NULL ptr deref\n");
        goto END;
    }

    if (0 == dyn_array->size)
    {
        goto END;
    }

    void **   elems     = dyn_array->array;
    size_t    qty_elems = dyn_array->size;
    user_free free_f    = dyn_array->free_f;

    for (size_t index = 0; index < qty_elems; index++)
    {
        if (NULL != free_f)
        {
            free_f(elems[index]);
        }

        elems[index] = NULL;
    }

    dyn_array->size = 0;

END:
    return;
}

static int
resize (dynamic_array_t * dyn_array, resize_flag_t how)
{
    int exit_status = EXIT_FAILURE;

    if (NULL == dyn_array)
    {
        PRINT_DEBUG("resize: NULL ptr deref\n");
        goto END;
    }

    size_t new_cap = (INCREASE == how) ? dyn_array->capacity * RESIZE_FACTOR
                                       : dyn_array->capacity / RESIZE_FACTOR;

    size_t  new_size  = new_cap * sizeof(void *);
    void ** new_array = realloc(dyn_array->array, new_size);

    if (NULL == new_array)
    {
        PRINT_DEBUG("resize: reallocation failed\n");
        goto END;
    }

    dyn_array->array    = new_array;
    dyn_array->capacity = new_cap;

    exit_status = EXIT_SUCCESS;

END:
    return exit_status;
}

/*** end of file ***/