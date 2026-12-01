#ifndef LOGS_H
#define LOGS_H

#include "simplecalc_utils.h"

/**
 * @brief Standardized message for an erroneously passed NULL pointer argument.
 * 
 * @param fn_name: The function in which the error occured (no parentheses).
 * @param var_name: The variable that was NULL. 
 */
void logerr_nullptr (const char * fn_name, const char * var_name);


/**
 * @brief Standardized message for a detected overflow condition.
 * 
 * @param fn_name: The funcion in which the error occured (no parentheses).
 */
void logerr_overflow (const char * fn_name);

/**
 * @brief 
 * 
 * @param fn_name:
 * @param behavior:
 */
void logerr_badmath (const char * fn_name, const char * behavior);

/**
 * @brief 
 * 
 */
void logerr_not_a_number (const char * bad_opnd);

/**
 * @brief 
 * 
 * @param bad_opnd 
 */
void logerr_out_of_range (const char * bad_opnd);


#endif

/*** End of file ***/