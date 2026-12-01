#include <stdint.h>
#include <stdlib.h>

#include "hash_table.h"
#include "utils.h"

#define RESIZE_FACTOR 2

typedef struct ht_elem_ ht_elem_t;

struct ht_elem_
{
    void *      data;
    size_t      data_size;
    ht_elem_t * next;
    ht_elem_t * prev;
};

struct hash_table_
{
    size_t         capacity;
    size_t         qty_elems;
    ht_elem_t **   elems;
    elem_compare_f compare_f;
};

static uint32_t compute_hash(const void * data, size_t data_len);
static int      hash_table_resize(hash_table_t * htable);
static void     hash_table_free_nodes(ht_elem_t * node);

hash_table_t *
hash_table_create (elem_compare_f custom_compare_f, size_t initial_capacity)
{
    hash_table_t * new_table = NULL;

    if (NULL == custom_compare_f)
    {
        PRINT_DEBUG("hash_table_create: illegal NULL ptr\n");
        goto END;
    }

    if (0 == initial_capacity)
    {
        initial_capacity = DEFAULT_HASH_TABLE_SIZE;
    }

    new_table = calloc(1, sizeof(*new_table));
    if (NULL == new_table)
    {
        PRINT_DEBUG("hash_table_create: calloc failure\n");
        goto END;
    }

    new_table->elems = calloc(initial_capacity, sizeof(*(new_table->elems)));
    if (NULL == new_table->elems)
    {
        free(new_table);
        new_table = NULL;
        PRINT_DEBUG("hash_table_create: calloc failure\n");
        goto END;
    }

    new_table->capacity  = initial_capacity;
    new_table->qty_elems = 0;
    new_table->compare_f = custom_compare_f;

END:
    return new_table;
}

void
hash_table_destroy (hash_table_t * htable)
{
    if (NULL == htable)
    {
        return;
    }

    if (NULL != htable->elems)
    {
        for (size_t idx = 0; idx < htable->capacity; idx++)
        {
            hash_table_free_nodes(htable->elems[idx]);
            htable->elems[idx] = NULL;
        }
    }

    free(htable->elems);
    htable->elems = NULL;
    free(htable);
}

size_t
hash_table_get_size (hash_table_t * htable)
{
    size_t size = 0;

    if (NULL == htable)
    {
        PRINT_DEBUG("hash_table_get_size: NULL ptr deref\n");
        goto END;
    }

    size = htable->qty_elems;

END:
    return size;
}

int
hash_table_insert (hash_table_t * htable, void * new_data, size_t data_size)
{
    int         exit_status = EXIT_FAILURE;
    ht_elem_t * new_elem    = NULL;

    if ((NULL == htable) || (NULL == new_data))
    {
        PRINT_DEBUG("hash_table_insert: NULL ptr deref\n");
        goto END;
    }
    if ((0 == data_size) || (0 == htable->capacity) || (NULL == htable->elems))
    {
        PRINT_DEBUG("hash_table_insert: invalid table state or data_size\n");
        goto END;
    }

    new_elem = calloc(1, sizeof(*new_elem));
    if (NULL == new_elem)
    {
        PRINT_DEBUG("hash_table_insert: calloc failure for element\n");
        goto END;
    }

    new_elem->data      = new_data;
    new_elem->data_size = data_size;

    size_t      index  = compute_hash(new_data, data_size) % htable->capacity;
	printf("%zu\n", index);
    ht_elem_t * bucket = htable->elems[index];

    if (NULL == bucket)
    {
        htable->elems[index] = new_elem;
    }
    else
    {
        while (NULL != bucket->next)
        {
            bucket = bucket->next;
        }
        bucket->next   = new_elem;
        new_elem->prev = bucket;
    }

    htable->qty_elems++;

    if (htable->qty_elems >= (htable->capacity / RESIZE_FACTOR))
    {
        if (EXIT_SUCCESS != hash_table_resize(htable))
        {
            PRINT_DEBUG(
                "hash_table_insert: resize failed; keeping existing table\n");
        }
    }

    new_elem    = NULL;
    exit_status = EXIT_SUCCESS;

END:
    free(new_elem);
    return exit_status;
}

void *
hash_table_retreive (hash_table_t * htable, void * value, size_t value_size)
{
    void * retval = NULL;

    if ((NULL == htable) || (NULL == value) || (0 == value_size)
        || (0 == htable->capacity) || (NULL == htable->elems))
    {
        PRINT_DEBUG("hash_table_retreive: invalid argument\n");
        goto END;
    }

    size_t      index  = compute_hash(value, value_size) % htable->capacity;
    ht_elem_t * bucket = htable->elems[index];

    while (NULL != bucket)
    {
        if (0 == htable->compare_f(bucket->data, value))
        {
            retval = bucket->data;

            if (NULL != bucket->prev)
            {
                bucket->prev->next = bucket->next;
            }
            else
            {
                htable->elems[index] = bucket->next;
            }

            if (NULL != bucket->next)
            {
                bucket->next->prev = bucket->prev;
            }

            free(bucket);
            htable->qty_elems--;
            break;
        }

        bucket = bucket->next;
    }

END:
    return retval;
}

int
hash_table_search (hash_table_t * htable, void * data)
{
    int found = 0;

    if ((NULL == htable) || (NULL == data) || (NULL == htable->elems))
    {
        PRINT_DEBUG("hash_table_search: NULL ptr deref\n");
        goto END;
    }

    for (size_t idx = 0; idx < htable->capacity; idx++)
    {
        for (ht_elem_t * node = htable->elems[idx]; NULL != node;
             node             = node->next)
        {
            if (0 == htable->compare_f(node->data, data))
            {
                found = 1;
                goto END;
            }
        }
    }

END:
    return found;
}

static uint32_t
compute_hash (const void * data, size_t len)
{
    const uint32_t FNV_OFFSET_BASIS = 2166136261U;
    const uint32_t FNV_PRIME        = 16777619U;

    uint32_t              hash = FNV_OFFSET_BASIS;
    const unsigned char * ptr  = data;

    for (size_t idx = 0; idx < len; idx++)
    {
        hash ^= ptr[idx];
        hash *= FNV_PRIME;
    }

    return hash;
}

static int
hash_table_resize (hash_table_t * htable)
{
    int          exit_status  = EXIT_FAILURE;
    size_t       new_capacity = 0;
    ht_elem_t ** new_elems    = NULL;

    if ((NULL == htable) || (0 == htable->capacity) || (NULL == htable->elems))
    {
        PRINT_DEBUG("hash_table_resize: invalid table\n");
        goto END;
    }

    new_capacity = htable->capacity * RESIZE_FACTOR;
    if (new_capacity <= htable->capacity)
    {
        PRINT_DEBUG("hash_table_resize: capacity overflow\n");
        goto END;
    }

    new_elems = calloc(new_capacity, sizeof(*new_elems));
    if (NULL == new_elems)
    {
        PRINT_DEBUG("hash_table_resize: calloc failure\n");
        goto END;
    }

    for (size_t idx = 0; idx < htable->capacity; idx++)
    {
        ht_elem_t * node = htable->elems[idx];

        while (NULL != node)
        {
            ht_elem_t * next = node->next;
            size_t      new_index
                = compute_hash(node->data, node->data_size) % new_capacity;

            node->next = new_elems[new_index];
            node->prev = NULL;

            if (NULL != new_elems[new_index])
            {
                new_elems[new_index]->prev = node;
            }

            new_elems[new_index] = node;
            node                 = next;
        }

        htable->elems[idx] = NULL;
    }

    free(htable->elems);
    htable->elems    = new_elems;
    htable->capacity = new_capacity;
    new_elems        = NULL;

    exit_status = EXIT_SUCCESS;

END:
    free(new_elems);
    return exit_status;
}

static void
hash_table_free_nodes (ht_elem_t * node)
{
    while (NULL != node)
    {
        ht_elem_t * next = node->next;
        free(node);
        node = next;
    }
}

/*** end of file ***/
