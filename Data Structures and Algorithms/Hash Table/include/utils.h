/**
 * @file utils.h
 *
 * @brief Module for utilities for wide-variety of use cases
 */
#ifndef _UTILS_H
#define _UTILS_H

#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h> // strrchr()

// Exit codes
typedef enum ret_status
{

    SUCCESS = 0,

    FAIL           = 1,
    NO_WORK        = 2,
    INVALID        = 3,
    INVALID_ARGS   = 4,
    NULL_PTR_DEREF = 5,

    UNDEF_ARITH    = 10,
    ARITH_OVERFLOW = 11,
    NOT_A_NUMBER   = 12,

    FILE_NOT_FOUND     = 20,
    INVALID_HEADER     = 21,
    INSUF_PERMISSION   = 22,
    FILENAME_COLLISION = 23
} status_t;

extern pthread_mutex_t stdout_mutex;

#ifdef DEBUG

#define RED   "\x1B[31m"
#define GREEN "\x1B[32m"
#define RESET "\x1B[0m"

#define __FILENAME__ \
    (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)

#define PRINT_DEBUG(...)             \
    do                               \
    {                                \
        printf("%s@ %s%s:%s%d%s | ", \
               RED,                  \
               __FILENAME__,         \
               RESET,                \
               GREEN,                \
               __LINE__,             \
               RESET);               \
        printf(__VA_ARGS__);         \
    } while (0);

#else
#define PRINT_DEBUG(...)     \
    do                       \
    {                        \
        printf(__VA_ARGS__); \
    } while (0);

#endif // DEBUG

#endif /* _UTILS_H */

/*** end of file ***/