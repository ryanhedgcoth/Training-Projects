#include <stddef.h> //  fnv1a algorithm
#include <stdint.h> //  fnv1a algorithm
#include <stdlib.h>

#include "hash_table.h"
#include "utils.h"

#define RESIZE_FACTOR 2

typedef struct ht_elem_    ht_elem_t;
typedef struct hash_table_ hash_table_t;
typedef int (*elem_compare_f)(void *, void *);

typedef struct ht_elem_
{
    void *      data;
    ht_elem_t * next;
    ht_elem_t * prev;
} ht_elem_t;

struct hash_table_
{
    size_t         capacity;
    size_t         qty_elems;
    ht_elem_t **   elems;
    elem_compare_f compare_f;
};

/**
 * @brief fvn1a hash algorithm
 * @param data: data to hash and store in the hash table
 * @param data_len: the length of the data intself; not its pointer
 * @return
 */
static uint32_t compute_hash(const void * data, size_t data_len);

/**
 * @brief
 * @param table
 * @return
 */
static int hash_table_resize(hash_table_t * table);

hash_table_t *
hash_table_create (elem_compare_f custom_compare_f, size_t initial_capacity)
{
    hash_table_t * new_table = NULL;

    if (NULL == custom_compare_f)
    {
        PRINT_DEBUG("hash_table_create: illegal NULL ptr\n");
        goto END;
    }

    new_table = calloc(1, sizeof(hash_table_t));
    if (NULL == new_table)
    {
        PRINT_DEBUG("hash_table_create: calloc failure\n");
        goto END;
    }

    new_table->capacity  = initial_capacity;
    new_table->qty_elems = 0;
    new_table->compare_f = custom_compare_f;

    new_table->elems = calloc(initial_capacity, sizeof(ht_elem_t *));
    if (NULL == (new_table->elems))
    {
        free(new_table);
        new_table = NULL;
        PRINT_DEBUG("hash_table_create: calloc failure\n");
    }

END:
    return new_table;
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
    else
    {
        size = htable->qty_elems;
    }

END:
    return size;
}

int
hash_table_insert (hash_table_t * htable, void * new_data, size_t data_size)
{
    int exit_status = EXIT_FAILURE;

    if ((NULL == htable) || (NULL == new_data))
    {
        PRINT_DEBUG("hash_table_insert: NULL ptr deref\n");
        goto END;
    }
    if (0 == data_size)
    {
        PRINT_DEBUG("hash_table_insert: data_size must be positive integer\n");
        goto END;
    }

    ht_elem_t * new_elem = calloc(1, sizeof(ht_elem_t));
    if (NULL == new_elem)
    {
        PRINT_DEBUG("hash_table_insert: calloc failure for element\n");
        goto END;
    }

    new_elem->data = new_data;
    new_elem->next = NULL;
    new_elem->prev = NULL;

    printf("before hash\n");
    size_t      index  = compute_hash(new_data, data_size) % htable->capacity;
    ht_elem_t * bucket = (htable->elems)[index];
    printf("after hash\n");
    if (NULL == bucket)
    {
        bucket->data = new_data;
    }
    else
    {
        while (NULL != bucket->next)
        {
            bucket = bucket->next;
        }
        bucket->next         = new_elem;
        (bucket->next)->prev = bucket;
    }

    htable->qty_elems++;
    if ((htable->capacity / RESIZE_FACTOR) >= htable->qty_elems)
    {
        hash_table_resize(htable);
    }

    exit_status = EXIT_SUCCESS;

END:
    return exit_status;
}

void *
hash_table_retreive (hash_table_t * htable, void * value, size_t value_size)
{
    void * retval = NULL;

    if ((NULL == htable) || (NULL == value))
    {
        PRINT_DEBUG("hash_table_retreive: NULL ptr deref\n");
        goto END;
    }

    size_t       index    = compute_hash(value, value_size);
    ht_elem_t ** bucket_p = &((htable->elems)[index]);
    ht_elem_t *  bucket   = *bucket_p;

    if (NULL == bucket->next)
    {
        retval = bucket->data;
        free(*bucket_p);
        *bucket_p = NULL;

        goto END;
    }

    int match = -1;
    while (NULL != bucket->next)
    {
        bucket = bucket->next;
        match  = htable->compare_f(bucket->data, value);
        if (0 == match)
        {
            break;
        }
    }

    retval = bucket->data;

    if (NULL != (bucket->prev))
    {
        (bucket->prev)->next = bucket->next;
    }
    if (NULL != (bucket->next))
    {
        (bucket->next)->prev = bucket->next;
    }

    free(bucket);
    bucket = NULL;

END:
    return retval;
}

static uint32_t
compute_hash (const void * data, size_t len)
{
    // Standard 32-bit FNV parameters
    const uint32_t FNV_OFFSET_BASIS = 2166136261U;
    const uint32_t FNV_PRIME        = 16777619U;

    uint32_t              hash = FNV_OFFSET_BASIS;
    const unsigned char * ptr  = (const unsigned char *)data;

    for (size_t i = 0; i < len; i++)
    {
        hash ^= ptr[i];    // XOR the hash with the current byte
        hash *= FNV_PRIME; // Multiply by the FNV prime
    }

    return hash;
}

static int
hash_table_resize (hash_table_t * htable)
{
    int exit_status = EXIT_FAILURE;
    // edit table size
    // recompute element indices
    if (NULL == htable)
    {
        PRINT_DEBUG("hash_table_resize: NULL ptr deref\n");
        goto END;
    }

END:
    return exit_status;
}

/*** end of file ***/