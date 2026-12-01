/**
 * @file utils.c
 * @author Ryan Hedgcoth (ryan.hedgcoth@gmail.com)
 * @brief A module for siplecalc support.
 * Mainly handles implementing validation and function dispatching.
 */

#include <ctype.h> // isdigit()
#include <inttypes.h>
#include <math.h> // log10
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arithmetic.h"
#include "logs.h"
#include "simplecalc_utils.h"
#include "utils.h"

#define STRNLEN_MAX 255
#define BASE_10     10

typedef struct arith_fn_matcher
{
    const char *     symbol;
    int32_arith_op_t operation;
} arith_fn_matcher_t;

typedef struct bw_fn_matcher
{
    const char * symbol;
    bitwise_op_t operation;
} bw_fn_matcher_t;

arith_fn_matcher_t arith_fns[] = {
    { "+", ADD },    { "-", SUBTRACT }, { "*", MULTIPLY },
    { "/", DIVIDE }, { "%", MODULO },
};

bw_fn_matcher_t bw_fns[] = { { "<<", BITSHIFT_L },  { ">>", BITSHIFT_R },
                             { "&", BITWISE_AND },  { "|", BITWISE_OR },
                             { "^", BITWISE_XOR },  { "<<<", BITROTATE_L },
                             { ">>>", BITROTATE_R } };

typedef enum calc_category
{
    ARITHMETIC,
    BIT_WISE
} calc_category_t;

struct calculation
{
    calc_category_t cat;

    union
    {
        int32_arith_op_t arith_op;
        bitwise_op_t     bw_op;
    } operation;

    number_t operand_a;
    number_t operand_b;

    bool opnd_a_set;
};

/**
 * @brief Determine if the provided operand is valid input for this program.
 *
 * @param operand: Pointer to the user's argument string
 * @return true: If the operand is suitable as an arithmetic function argument.
 * @return false: If the operand does not meet these requirements.
 */
static bool validate_operand(char * operand, calculation_t * calc);

/**
 * @brief Determine if the operand passed in by the user is valid input.
 *
 * @param operator: Arithmetic operand supplied by user
 * @return true: If the operator is present in funcs.
 * @return false: If the operator is not present in funcs.
 */
static bool validate_operator(char * operator, calculation_t * calc);

/**
 * @brief Helper function to validate_operand.
 * Determines if the string argument is an integer.
 *
 * @param operand: Pointer to the user's argument string
 * @param user_arg_len: Number of chars in the argument.
 * @return true: The string is an integer.
 * @return false: The string is a non-integer.
 */
static bool check_is_number(char * operand, int user_arg_len);

/**
 * @brief Helper function to validate_operand.
 * Checks if the user's input is larger than what can be stored in 33-bit
 * variable.
 *
 * If the number of digits in user input and INT32_MAX are the same, check each
 * digit from left to right to see if the user's number exceeds INT32_MAX.
 * @param operand: The user's operand argument to evaluate.
 * @param user_arg_len: Number of chars in the argument.
 * @return true: If the number can be expressed in 32 bits or fewer.
 * @return false: If the number is too large to store in a 32-bit integer.
 */
static bool check_in_range(char * operand, int user_arg_len);

calculation_t * new_calc()
{
    calculation_t * calc = NULL;

    calc = calloc(1, sizeof(calculation_t));

    if (NULL == calc)
    {
        printf("new_calc(): Malloc failure\n");
    }

    return calc;
}

int validate_expression(char ** expression, calculation_t * calc)
{
    int status = FAIL;
    if ((NULL == expression) || (NULL == expression[1]) ||
        (NULL == expression[2]) || (NULL == expression[3]))
    {
        logerr_nullptr("validate_expression", "expression");
        goto END;
    }

    if (NULL == calc)
    {
        logerr_nullptr("validate_expression", "calc");
        goto END;
    }

    char * operator= expression[2];
    char * operand_a = expression[1];
    char * operand_b = expression[3];

    bool operator_valid = validate_operator(operator, calc);
    if (false == operator_valid)
    {
        goto END;
    }

    bool opnd_a_valid = validate_operand(operand_a, calc);
    if (false == opnd_a_valid)
    {
        goto END;
    }

    bool opnd_b_valid = validate_operand(operand_b, calc);
    if (false == opnd_b_valid)
    {
        goto END;
    }

    status = RET_SUCCESS;

END:
    return status;
}

int dispatch_calc_fn(calculation_t * calc, number_t * solution)
{
    int status = FAIL;

    if (NULL == calc)
    {
        logerr_nullptr("dispatch_calc_fn", "calc");
        goto END;
    }

    if (NULL == solution)
    {
        logerr_nullptr("dispatch_calc_fn", "solution");
        goto END;
    }

    if (ARITHMETIC == calc->cat)
    {
        status = solve_arith_int32(calc->operation.arith_op,
                                   &(solution->int32),
                                   calc->operand_a.int32,
                                   calc->operand_b.int32);
        goto END;
    }

    if (BIT_WISE == calc->cat)
    {
        status = solve_bitwise(calc->operation.bw_op,
                               &(solution->uint32),
                               calc->operand_a.uint32,
                               calc->operand_b.uint32);
    }

END:
    return status;
}

void print_usage()
{
    fprintf(stderr,
            "\n"
            " Usage: simplecalc <num_a> <operator> <num_b>\n"
            " Example: simplecalc 6 + 7\n"
            "\n"
            " Some characters may need to be escaped.\n"
            "\n"
            " e.g.\n"
            "  simplecalc 19 \"<<\" 3\n"
            "  simplecalc 3 \\* 3\n"
            "\n");
}

void print_solution(char ** expression, calculation_t * calc, number_t solution)
{
    printf("\n  %s %s %s = ", expression[1], expression[2], expression[3]);

    if (ARITHMETIC == calc->cat)
    {
        printf("%" PRId32, solution.int32);
    }
    else
    {
        printf("%" PRIu32, solution.uint32);
    }
    printf("\n\n");
}

static bool validate_operand(char * operand, calculation_t * calc)
{
    bool valid = false;

    if (NULL == operand)
    {
        logerr_nullptr("validate_operand", "operand");
        goto END;
    }

    if (NULL == calc)
    {
        logerr_nullptr("validate_operand", "calc");
        goto END;
    }

    bool is_number = false;
    bool in_range  = false;

    if (('-' == operand[0]) && (BIT_WISE == calc->cat))
    {
        logerr_badmath("validate_operand",
                       "Bit wise operation with negative operand(s).");
        goto END;
    }

    int str_len = strnlen(operand, STRNLEN_MAX);

    is_number = check_is_number(operand, str_len);
    if (false == is_number)
    {
        goto END;
    }

    in_range = check_in_range(operand, str_len);
    if (false == in_range)
    {
        goto END;
    }

    valid = true;

    char * endptr = NULL; // Required by strtol
    if (ARITHMETIC == calc->cat)
    {
        if (true == calc->opnd_a_set)
        {
            calc->operand_b.int32 = strtol(operand, &endptr, BASE_10);
        }
        else
        {
            calc->operand_a.int32 = strtol(operand, &endptr, BASE_10);
            calc->opnd_a_set      = true;
        }
    }
    else
    {
        if (true == calc->opnd_a_set)
        {
            calc->operand_b.uint32 = strtol(operand, &endptr, BASE_10);
        }
        else
        {
            calc->operand_a.uint32 = strtol(operand, &endptr, BASE_10);
            calc->opnd_a_set       = true;
        }
    }

END:
    return valid;
}

static bool validate_operator(char * operator, calculation_t * calc)
{
    int match = false;

    if (NULL == operator)
    {
        logerr_nullptr("validate_operator", "operator");
        goto END;
    }

    if (NULL == calc)
    {
        logerr_nullptr("validate_operator", "calc");
        goto END;
    }

    // Attempt match with arithmetic function
    int compared = 0;
    for (size_t valid_op = 0; valid_op < NUM_ARITH_FNS; valid_op++)
    {
        compared = strcmp(arith_fns[valid_op].symbol, operator);
        if (0 == compared)
        {
            match                    = true;
            calc->cat                = ARITHMETIC;
            calc->operation.arith_op = arith_fns[valid_op].operation;
            goto END;
        }
    }

    // Attempt match with bitwise function
    for (size_t valid_op = 0; valid_op < NUM_BITWISE_FNS; valid_op++)
    {
        compared = strcmp(bw_fns[valid_op].symbol, operator);
        if (0 == compared)
        {
            match                 = true;
            calc->cat             = BIT_WISE;
            calc->operation.bw_op = bw_fns[valid_op].operation;
            goto END;
        }
    }

    if (false == match)
    {
        fprintf(stderr,
                "\n"
                " \"%s\" is not a valid arithmetic operator.\n"
                "\n"
                "See documentation for a list of acceptable operators.\n"
                "\n",
                operator);
    }

END:
    return match;
}

static bool check_is_number(char * operand, int expression_len)
{
    bool is_number = false;

    if (NULL == operand)
    {
        logerr_nullptr("check_is_number", "operand");
        goto END;
    }

    is_number    = true;
    int opnd_idx = ('-' == operand[0]) ? 1 : 0;
    for (; opnd_idx < expression_len; opnd_idx++)
    {
        if (!isdigit(operand[opnd_idx]))
        {
            logerr_not_a_number(operand);
            is_number = false;
            goto END;
        }
    }

END:
    return is_number;
}

static bool check_in_range(char * operand, int expression_len)
{
    bool in_range = false;

    if (NULL == operand)
    {
        logerr_nullptr("check_in_range", "operand");
        goto END;
    }

    // Get the number of digits in INT32_MAX to compare to user's input
    int max_digits = log10(INT32_MAX) + 1;

    if (expression_len > max_digits)
    {
        logerr_out_of_range(operand);
        goto END;
    }
    else if (max_digits == expression_len)
    {
        int digit_ceiling   = 0;
        int next_opnd_digit = 0;
        int opnd_idx        = ('-' == operand[0]) ? 1 : 0;

        in_range = true;

        /**
         * Get furthest left number of INT32_MAX, then move right, checking
         * each digit against the user's number.
         * Determine each next digit by dividing by next smallest power of ten,
         * then extract the rightmost digit with modulo 10.
         */
        for (size_t digit = max_digits; digit > 0; digit--)
        {
            digit_ceiling =
                (int)((INT32_MAX / pow((double)BASE_10, (double)(digit - 1)))) %
                BASE_10;

            // Convert next char in user input to int
            next_opnd_digit = operand[opnd_idx] - '0';
            if (next_opnd_digit > digit_ceiling)
            {
                logerr_out_of_range(operand);
                in_range = false;
                goto END;
            }
            opnd_idx++;
        }
    }
    else
    {
        in_range = true;
    }

END:
    return in_range;
}

/*** End of file ***/
