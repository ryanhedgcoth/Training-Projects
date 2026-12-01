/**
 * @file arithmetic.c
 * @author Ryan Hedgcoth (ryan.hedgcoth@gmail.com)
 * @brief Implementation for a library of safe arithmetic and bitwise functions.
 * Provides protection against overflow conditions and mathematically undefined
 * behavior, e.g. divide by zero operations.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "arithmetic.h"
#include "logs.h"
#include "utils.h"

// For bitwise rotation. The number of bits to shift the furthest left/right
// digit in a 64-bit int to the opposite furthest position.
#define UINT32_END_SHIFT 31

#ifndef UINT32_WIDTH
#define UINT32_WIDTH 32
#endif

/**
 * @brief Compute the sum of two signed integers.
 *
 * @param sum[out]: Pointer to the sum of the operands.
 * @param opnd_a[in]: First operand.
 * @param opnd_b[in]: Second operand.
 * @return int: status code--0 for success, 1 for failure
 */
static int add_int32(int32_t * sum, int32_t opnd_a, int32_t opnd_b);

/**
 * @brief Compute the difference between two signed integers.
 *
 * @param diff[out]: Pointer to difference of opnd_b subtracted from opnd_a.
 * @param opnd_a[in]: First operand.
 * @param opnd_b[in]: Second operand.
 * @return int: status code--0 for success, 1 for failure
 */
static int subtract_int32(int32_t * diff, int32_t opnd_a, int32_t opnd_b);

/**
 * @brief Compute the product of two signed integers.
 *
 * @param diff[out]: Pointer to product of opnd_a times opnd_b.
 * @param opnd_a[in]: First operand.
 * @param opnd_b[in]: Second operand.
 * @return int: status code--0 for success, 1 for failure
 */
static int multiply_int32(int32_t * prod, int32_t opnd_a, int32_t opnd_b);

/**
 * @brief Compute the quotient of a given signed integer divided by another.
 *
 * @param diff[out]: Pointer to the quotient of opnd_a divided by opnd_b.
 * @param opnd_a[in]: Divident.
 * @param opnd_b[in]: Divisor.
 * @return int: status code--0 for success, 1 for failure
 * */
static int divide_int32(int32_t * product, int32_t opnd_a, int32_t opnd_b);

/**
 * @brief Compute the modulus of a given signed integer modulo another.
 *
 * @param diff[out]: Pointer to the solution.
 * @param opnd_a[in]: Divident.
 * @param opnd_b[in]: Divisor.
 * @return int: Remainder of opnd_a divided by opnd_b.
 */
static int modulo_int32(int32_t * remainder, int32_t opnd_a, int32_t opnd_b);

/**
 * @brief Compute bitwise shift left of operand a by `bits` bits.
 *
 * @param result: Pointer in which to store the solution.
 * @param opnd_a: first operand
 * @param opnd_b: second operand
 * @return int: status code--0 for success, 1 for failure
 */
static int bitwise_shiftl(uint32_t * result, uint32_t operand, uint32_t bits);

/**
 * @brief Compute bitwise shift right of operand a by `bits` bits.
 *
 * @param result: Pointer to the solution.
 * @param opnd_a: first operand
 * @param opnd_b: second operand
 * @return int: status code--0 for success, 1 for failure
 */
static int bitwise_shiftr(uint32_t * result, uint32_t operand, uint32_t bits);

/**
 * @brief Compute operand a bitwise and operand b.
 *
 * @param result: Pointer to the solution.
 * @param opnd_a: first operand
 * @param opnd_b: second operand
 * @return int: status code--0 for success, 1 for failure
 */
static int bitwise_and(uint32_t * result, uint32_t opnd_a, uint32_t opnd_b);

/**
 * @brief Compute operand a bitwise or operand b.
 *
 * @param result: Pointer to the solution.
 * @param opnd_a: first operand
 * @param opnd_b: second operand
 * @return int: status code--0 for success, 1 for failure
 */
static int bitwise_or(uint32_t * result, uint32_t opnd_a, uint32_t opnd_b);

/**
 * @brief Compute operand a bitwise exclusive or operand b.
 *
 * @param result: Pointer in to the solution.
 * @param opnd_a: first operand
 * @param opnd_b: second operand
 * @return int: status code--0 for success, 1 for failure
 */
static int bitwise_xor(uint32_t * result, uint32_t opnd_a, uint32_t opnd_b);

/**
 * @brief Compute bitwise rotate left operand a by `bits` bits.
 *
 * @param result: Pointer to the solution.
 * @param opnd_a: first operand
 * @param opnd_b: second operand
 * @return int: status code--0 for success, 1 for failure
 */
static int bitwise_rotl(uint32_t * result, uint32_t operand, uint32_t bits);

/**
 * @brief Compute bitwise rotate right operand a by `bits` bits.
 *
 * @param result: Pointer to the solution.
 * @param opnd_a: first operand
 * @param opnd_b: second operand
 * @return int: status code--0 for success, 1 for failure
 */
static int bitwise_rotr(uint32_t * result, uint32_t operand, uint32_t bits);

/*********************
 * Function matchers *
 *********************/
typedef struct int32_fn
{
    int32_arith_op_t symbol;
    int (*fn_int32)(int32_t *, int32_t, int32_t);
} int32_fn_t;

typedef struct bitwise_fn
{
    bitwise_op_t symbol;
    int (*fn_bitwise)(uint32_t *, uint32_t, uint32_t);
} bitwise_fn_t;

/****************************
 * Function dispatch tables *
 ****************************/
int32_fn_t int32_table[] = { { ADD, add_int32 },
                             { SUBTRACT, subtract_int32 },
                             { MULTIPLY, multiply_int32 },
                             { DIVIDE, divide_int32 },
                             { MODULO, modulo_int32 } };

bitwise_fn_t bitwise_table[] = {
    { BITSHIFT_L, bitwise_shiftl }, { BITSHIFT_R, bitwise_shiftr },
    { BITWISE_AND, bitwise_and },   { BITWISE_OR, bitwise_or },
    { BITWISE_XOR, bitwise_xor },   { BITROTATE_L, bitwise_rotl },
    { BITROTATE_R, bitwise_rotr }
};

int solve_arith_int32(int32_arith_op_t operation,
                      int32_t *        solution,
                      int32_t          operand_a,
                      int32_t          operand_b)
{
    int status = FAIL;

    if (NULL == solution)
    {
        logerr_nullptr("solve_arith_int32", "solution");
        goto END;
    }

    switch (operation)
    {
        case ADD:
            status = add_int32(solution, operand_a, operand_b);
            break;
        case SUBTRACT:
            status = subtract_int32(solution, operand_a, operand_b);
            break;
        case MULTIPLY:
            status = multiply_int32(solution, operand_a, operand_b);
            break;
        case DIVIDE:
            status = divide_int32(solution, operand_a, operand_b);
            break;
        case MODULO:
            status = modulo_int32(solution, operand_a, operand_b);
            break;
        default:
            status = FAIL;
            break;
    }

END:
    return status;
}

int solve_bitwise(bitwise_op_t operation,
                  uint32_t *   solution,
                  uint32_t     operand_a,
                  uint32_t     operand_b)
{
    int status = FAIL;

    if (NULL == solution)
    {
        logerr_nullptr("solve_bitwise", "solution");
        goto END;
    }

    switch (operation)
    {
        case BITSHIFT_L:
            status = bitwise_shiftl(solution, operand_a, operand_b);
            break;
        case BITSHIFT_R:
            status = bitwise_shiftr(solution, operand_a, operand_b);
            break;
        case BITWISE_AND:
            status = bitwise_and(solution, operand_a, operand_b);
            break;
        case BITWISE_OR:
            status = bitwise_or(solution, operand_a, operand_b);
            break;
        case BITWISE_XOR:
            status = bitwise_xor(solution, operand_a, operand_b);
            break;
        case BITROTATE_L:
            status = bitwise_rotl(solution, operand_a, operand_b);
            break;
        case BITROTATE_R:
            status = bitwise_rotr(solution, operand_a, operand_b);
            break;
        default:
            status = FAIL;
    }

END:
    return status;
}

static int add_int32(int32_t * sum, int32_t opnd_a, int32_t opnd_b)
{
    int status = FAIL;

    if (NULL == sum)
    {
        logerr_nullptr("safe_add", "num");
        goto END;
    }

    // Check for overflow if both operands are positive
    if ((opnd_a > 0) && (opnd_b > 0))
    {
        if (opnd_b > (INT32_MAX - opnd_a))
        {
            status = ARITH_OVERFLOW;
            goto END;
        }
    }
    // Check for overflow if both operands are negative
    if ((opnd_a < 0) && (opnd_b < 0))
    {
        if (opnd_b < (INT32_MIN - opnd_a))
        {
            status = ARITH_OVERFLOW;
            goto END;
        }
    }

    *sum   = opnd_a + opnd_b;
    status = RET_SUCCESS;

END:
    if (ARITH_OVERFLOW == status)
    {
        logerr_overflow("add_int32");
    }

    return status;
}

static int subtract_int32(int32_t * difference, int32_t opnd_a, int32_t opnd_b)
{
    int status = FAIL;

    if (NULL == difference)
    {
        logerr_nullptr("subtract_int32", "difference");
        goto END;
    }

    int limit = 0;

    // Check for overflow if opnd_a is negative and opnd_b is positive
    // i.e. when subtracting a positive number from a negative number
    if ((opnd_a < 0) && (opnd_b > 0))
    {
        limit = (INT32_MIN + opnd_a) * -1;
        if (opnd_b > limit)
        {
            status = ARITH_OVERFLOW;
            goto END;
        }
    }
    // Check for negatifve overflow if opnd_a is positive and opnd_b is negative
    // i.e. when subtracting a negative number from a positive number
    else if ((opnd_a > 0) && (opnd_b < 0))
    {
        limit = INT32_MAX - opnd_a;
        if ((opnd_b * -1) > limit)
        {
            status = ARITH_OVERFLOW;
            goto END;
        }
    }
    else
    {
        *difference = opnd_a - opnd_b;
        status      = RET_SUCCESS;
    }

END:
    if (ARITH_OVERFLOW == status)
    {
        logerr_overflow("subtract_int32");
    }

    return status;
}

static int multiply_int32(int32_t * product, int32_t opnd_a, int32_t opnd_b)
{
    int status = FAIL;

    if (NULL == product)
    {
        logerr_nullptr("multiply_int32", "product");
        goto END;
    }

    int32_t limit = 0;

    // If operands a and b are both positive or both negative,
    // check for overflow.
    if ((opnd_a > 0) && (opnd_b > 0))
    {
        limit = INT32_MAX / opnd_a;
        if (opnd_b > limit)
        {
            status = ARITH_OVERFLOW;
            goto END;
        }
    }
    else if ((opnd_a < 0) && (opnd_b < 0))
    {
        limit = (INT32_MAX / (opnd_a * -1));
        if ((opnd_b * -1) > limit)
        {
            status = ARITH_OVERFLOW;
            goto END;
        }
    }

    // If one operand negative while the other is positive,
    // check for underflow
    if ((opnd_a > 0) && (opnd_b < 0))
    {
        limit = INT32_MAX / opnd_a;
        if ((opnd_b * -1) > limit)
        {
            status = ARITH_OVERFLOW;
            goto END;
        }
    }
    else if ((opnd_a < 0) && (opnd_b > 0))
    {
        limit = INT32_MAX / (opnd_a * -1);
        if (opnd_b > limit)
        {
            status = ARITH_OVERFLOW;
            goto END;
        }
    }

    // Check for overflow in case INT32_MIN tries to become (INT32_MAX + 1),
    // since INT32_MIN is further from zero thanINT32_MAX
    if (((INT32_MIN == opnd_a) && (-1 == opnd_b)) ||
        ((-1 == opnd_a) && (INT32_MIN == opnd_b)))
    {
        logerr_overflow("multiply_int32");
    }

    *product = opnd_a * opnd_b;
    status   = RET_SUCCESS;

END:
    if (ARITH_OVERFLOW == status)
    {
        logerr_overflow("multiply_int32");
    }

    return status;
}

static int divide_int32(int32_t * quotient, int32_t opnd_a, int32_t opnd_b)
{
    int status = FAIL;

    if (NULL == quotient)
    {
        logerr_nullptr("divide_int32", "quotient");
        goto END;
    }

    if (0 == opnd_b)
    {
        logerr_badmath("divide_int32", "Division by zero");
        status = UNDEF_ARITH;
    }
    // int32_MIN is further from zero thanINT32_MAX
    // Check for overflow in case int32_MIN tries to become (INT32_MAX + 1)
    else if ((INT32_MIN == opnd_a) && (-1 == opnd_b))
    {
        logerr_overflow("divide_int32");
        status = ARITH_OVERFLOW;
    }
    else
    {
        *quotient = opnd_a / opnd_b;
        status    = RET_SUCCESS;
    }

END:
    return status;
}

static int modulo_int32(int32_t * remainder, int32_t opnd_a, int32_t opnd_b)
{
    int status = FAIL;

    if (NULL == remainder)
    {
        logerr_nullptr("modulo_int32", "remainder");
        goto END;
    }
    else if (0 == opnd_b)
    {
        logerr_badmath("modulo_int32", "Division by zero");
        goto END;
    }
    else if (opnd_b < 0)
    {
        logerr_badmath("modulo_int32", "Modulo with negative divisor");
    }
    else
    {
        *remainder = opnd_a % opnd_b;
        status     = RET_SUCCESS;
    }

END:
    return status;
}

static int bitwise_shiftl(uint32_t * result, uint32_t operand, uint32_t bits)
{
    int status = FAIL;

    if (NULL == result)
    {
        logerr_nullptr("bitwise_shiftl", "result");
        goto END;
    }

    if (bits > UINT32_END_SHIFT)
    {
        logerr_badmath("bitwise_shiftl",
                       "Bitwise shift by amount equal "
                       "to or greater than target operand width in bits.");
        status = UNDEF_ARITH;
    }
    else
    {
        *result = operand << bits;
        status  = RET_SUCCESS;
    }

END:
    return status;
}

static int bitwise_shiftr(uint32_t * result, uint32_t operand, uint32_t bits)
{
    int status = FAIL;

    if (NULL == result)
    {
        logerr_nullptr("bitwise_shiftr", "result");
        goto END;
    }

    if (bits > UINT32_END_SHIFT)
    {
        logerr_badmath("bitwise_shiftl",
                       "Bitwise shift by amount equal "
                       "to or greater than target operand width in bits.");
        status = UNDEF_ARITH;
    }
    else
    {
        *result = operand >> bits;
        status  = RET_SUCCESS;
    }

END:
    return status;
}

static int bitwise_and(uint32_t * result, uint32_t opnd_a, uint32_t opnd_b)
{
    int status = FAIL;

    if (NULL == result)
    {
        logerr_nullptr("bitwise_and", "result");
    }
    else
    {
        *result = opnd_a & opnd_b;
        status  = RET_SUCCESS;
    }

    return status;
}

static int bitwise_or(uint32_t * result, uint32_t opnd_a, uint32_t opnd_b)
{
    int status = FAIL;

    if (NULL == result)
    {
        logerr_nullptr("bitwise_or", "result");
    }
    else
    {
        *result = opnd_a | opnd_b;
        status  = RET_SUCCESS;
    }

    return status;
}

static int bitwise_xor(uint32_t * result, uint32_t opnd_a, uint32_t opnd_b)
{
    int status = FAIL;

    if (NULL == result)
    {
        logerr_nullptr("bitwise_xor", "result");
    }
    else
    {
        *result = opnd_a ^ opnd_b;
        status  = RET_SUCCESS;
    }

    return status;
}

static int bitwise_rotl(uint32_t * result, uint32_t operand, uint32_t bits)
{
    int status = FAIL;

    if (NULL == result)
    {
        logerr_nullptr("bitwise_rotl", "result");
        goto END;
    }

    if (bits > UINT32_WIDTH)
    {
        bits = bits % UINT32_END_SHIFT;
    }

    int bit_to_rotate = 0;
    for (size_t rot = 0; rot < bits; rot++)
    {
        bit_to_rotate = ((operand & INT32_MAX) >> UINT32_END_SHIFT) & 1;
        operand <<= 1;
        operand &= bit_to_rotate;
    }

    *result = operand;
    status  = RET_SUCCESS;

END:
    return status;
}

static int bitwise_rotr(uint32_t * result, uint32_t operand, uint32_t bits)
{
    int status = FAIL;

    if (NULL == result)
    {
        logerr_nullptr("bitwise_rotr", "result");
        goto END;
    }

    if (bits > UINT32_END_SHIFT)
    {
        bits = bits % UINT32_WIDTH;
    }

    int bit_to_rotate = 0;
    for (size_t rot = 0; rot < bits; rot++)
    {
        bit_to_rotate = operand & 1;
        operand >>= 1;

        if (1 == bit_to_rotate)
        {
            operand &= UINT32_MAX;
        }
    }

    *result = operand;
    status  = RET_SUCCESS;

END:
    return status;
}

/*** End of file ***/