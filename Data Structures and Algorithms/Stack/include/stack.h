/**
 * @brief 
 * Interface for a Stack data structure, for LIFO functionality.
 * Any type of data may be stored and retrieved from this data structure via
 * void pointers, but it is the user's responsibility to manage these data's
 * memory.
 */

#include <stdbool.h>

/**
 * @brief 
 * Opaque type for a stack data structure. 
 */
typedef struct my_stack my_stack_t;

my_stack_t * stack_create ();

/**
 * @brief 
 * Check the top item on the stack. 
 * 
 * @param my_stack_t * stack 
 * Pointer to the stack. 
 * 
 * @return void *
 * Pointer to the top element stored on the stack. May be NULL.
 */
void * peek (my_stack_t * stack);

/**
 * @brief 
 * Push user data onto the stack. The data may be of any type--even NULL>
 * 
 * @param my_stack_t * stack 
 * Pointer to the stack.
 *  
 * @param void * data
 * User data.
 */
bool push (my_stack_t * stack, void * data);

/**
 * @brief 
 * Retreive the value at the top of the stack.
 * 
 * @param my_stack_t * stack
 * Pointer to the stack.
 * 
 * @return void * 
 * Pointer to the data previously pushed on the stack. May be NULL.
 */
void * pop (my_stack_t * stack);

/**
 * @brief 
 * Pop every item off the stack until the stack size is 0, returning the first
 * item pushed onto the stack, which was the last data removed. 
 * 
 * @param my_stack_t * stack
 * Pointer to the stack.  
 * 
 * @return void * data
 * The data at the bottom of the stack which was the first to be pushed.
 */
void * stack_pop_all (my_stack_t * stack);

/**
 * @brief 
 * Destroy the stack by cleaning up its memory.
 * 
 * @param my_stack_t * stack 
 * Pointer to the stack. 
 */
void stack_destroy (my_stack_t ** stack);