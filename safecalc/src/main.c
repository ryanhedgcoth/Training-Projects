#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "arithmetic.h"
#include "logs.h"
#include "simplecalc_utils.h"
#include "utils.h"

#define CORRECT_NUM_ARGS 4

int main(int argc, char * argv[])
{
    int status = FAIL;

    if (CORRECT_NUM_ARGS != argc)
    {
        print_usage();
        goto END;
    }

    calculation_t * calculation = new_calc();
    number_t        solution    = { 0 };

    status = validate_expression(argv, calculation);
    if (RET_SUCCESS != status)
    {
        fprintf(stderr, "\n  Argument(s) invalid.\n\n");
        print_usage();
        goto END;
    }

    status = dispatch_calc_fn(calculation, &solution);
    if (RET_SUCCESS != status)
    {
        goto END;
    }

    print_solution(argv, calculation, solution);

END:
    return status;
}

/*** End of file ***/
