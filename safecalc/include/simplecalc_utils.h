#ifndef SIMPLECALC_UTILS_H
#define SIMPLECALC_UTILS_H

#include <stdint.h>

typedef union number {
    int32_t int32;
    uint32_t uint32;
} number_t;   

/**
 * @brief Construction containing information needed to evaluate an expression.
 * 
 * Created during the validation process. If validation is successful, the 
 * calculation may be passed to dispath_calculation() to evaluate expression 
 * and produce a solution.
 */
typedef struct calculation calculation_t;

/**
 * @brief 
 * 
 * @return calculation_t* 
 */
calculation_t * new_calc();

/**
 * @brief Validate the user's input by:
 * - Ensuring each operand is a proper number
 * - Ensuring that numbers are not larger than what the program allows
 * - Ensuring that the arithmetic operator is a valid operator
 *
 * @param user_input: Command line arguments (argv).
 * @return func_id_t: The fuction label to run in dispatch_arithfunc.
 * INVALID indicates failure--arguments were found to be unsuitable.
 */
int validate_expression (char ** expression, calculation_t * calc);

/**
 * @brief Calls the correct arithmetic function, given a validated expression
 * and a non-INVALID func_id_t from validate_args().
 *
 * @param solution[out]: Pointer in which to store the expression's solution.
 * @param expression[in]: The user's valid command line arguments to evaluate
 *  as a mathematical expression.
 * @return int status; 0 indicates success, all others indicate failure.
 */
int dispatch_calc_fn (calculation_t * calc, number_t * solution);

/**
 * @brief 
 * 
 * @param expn 
 * @param calc 
 * @param solution 
 */
void print_solution(char ** expn, calculation_t * calc, number_t solution);

/**
 * @brief 
 * 
 */
void print_usage();

#endif

/*** End of file ***/