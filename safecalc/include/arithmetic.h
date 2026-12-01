/**
 * @file arithmetic.h
 * @author Ryan Hedgcoth (ryan.hedgcoth@gmail.com)
 *
 * @brief
 * Interface for safe, general purpose arithmetic operations.
 * Operands and return values shall be base ten and 32 bits in length--
 * signed for normal arithmetic and unsigned for bitwise operations.
 */

#ifndef ARITHMETIC_H
#define ARITHMETIC_H

#include <stddef.h>
#include <stdint.h>

typedef enum int32_arith_op 
{
    ADD,
    SUBTRACT,
    MULTIPLY,
    DIVIDE,
    MODULO,
    NUM_ARITH_FNS
} int32_arith_op_t;

typedef enum bitwise_op
{
    BITSHIFT_L,
    BITSHIFT_R,
    BITWISE_AND,
    BITWISE_OR,
    BITWISE_XOR,
    BITROTATE_L,
    BITROTATE_R,
    NUM_BITWISE_FNS
} bitwise_op_t;

int solve_arith_int32 (int32_arith_op_t operation, 
                        int32_t * solution,               
                        int32_t operand_a, 
                        int32_t operand_b);

int solve_bitwise (bitwise_op_t operation, 
                    uint32_t * solution, 
                    uint32_t operand_a, 
                    uint32_t operand_b);

#endif

/*** End of file ***/