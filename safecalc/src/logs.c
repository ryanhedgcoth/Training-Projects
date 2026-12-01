#include <stdio.h>

#include "simplecalc_utils.h"
#include "logs.h"


void logerr_nullptr (const char * fn_name, const char * var_name)
{
    fprintf(stderr,
        "\n"
        " [!] Error: Arithmetic undefined behavior attempted in %s.\n"
        "\n"
        "  %s\n"
        "\n", fn_name, var_name);
}

void logerr_badmath (const char * fn_name, const char * behavior)
{
    fprintf(stderr,
        "\n"
        " [!] Error: Arithmetic undefined behavior attempted in %s.\n"
        "\n"
        "  %s\n"
        "\n", fn_name, behavior);
}

void logerr_overflow (const char * fn_name) 
{
    fprintf(stderr,
        "\n"
        " [!] Error: Overflow condition detected, prevented in %s.\n"
        "\n"
        "  Expression may not evaluate to a number larger than what can be "
        "expressed with 32 bits.\n"
        "\n", fn_name);
}

void logerr_out_of_range (const char * bad_opnd)
{
    fprintf(stderr,
        "\n"
        " [!] Error: Operand too large: %s\n"
        "  This program will only compute arithmetic for numbers at most "
        "32-bits wide.\n"
        "\n"
        "  Acceptable numbers range from -%d to %d.\n"
        "\n", bad_opnd, INT32_MAX, INT32_MAX);
}

void logerr_not_a_number (const char * bad_opnd)
{
    fprintf(stderr,
        "\n"
        " [!] Error: Operand \'%s\' is not a valid base 10 integer.\n"
        "\n", bad_opnd);
}