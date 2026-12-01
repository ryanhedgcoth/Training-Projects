/**
 * @brief Here--and in general with this program--typedefs are used abundantly.
 * This is intentional, as, with so many size variables to keep track of, and a
 * need to maintain the the highest degree of precision, intuitive descriptive
 * typedefs help the reader or writer to maintain accuracy. Additionally, if
 * the specifications change such that a field size or offset is changed, it
 * only need be updated in a single place.
 *
 * All enum constants should only be used as their corresponding typedef type.
 * This is a security measure to ensure that a macro value cannot be erroneous
 * or maliciously promoted to a type it shouldn't be.
 */

#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>

//  Message size limits
#define MIN_SIZE_MESSAGE 8
#define MAX_SIZE_MESSAGE 2048

//  File limits
#define MAX_FILE_SIZE     1048
#define MAX_SIZE_FILENAME (MAX_FILE_SIZE - MIN_SIZE_MESSAGE)

//  Field lengths - General
#define SIZE_OP_CODE 1
#define SIZE_SESS_ID 4

//  Field lengths - User operations
#define SIZE_USER_FLAG        1
#define SIZE_RESP_USER_OP     8
#define SIZE_RESP_SCREEN_FAIL 8
#define SIZE_USERNAME_LEN     2
#define SIZE_PASSWORD_LEN     2

//  Field lenghts - File operations
#define SIZE_FILENAME         2
#define SIZE_CONTENT_LEN      4
#define SIZE_CURRENT_POSITION 4

//  Field positions relative to zeroth byte of a message
//  Field positions - User operations
#define OFFSET_SESS_ID_USR_REQ  8
#define OFFSET_USER_FLAG        1
#define OFFSET_UNAME_LEN        4
#define OFFSET_PASSWD_LEN       6
#define OFFSET_CREDENTIALS      12
#define OFFSET_SESS_ID_USR_RESP 2

//  Field positions - File operations
#define OFFSET_SESS_ID_FILE_REQ 4
#define OFFSET_FILENAME_LEN     2

#define OFFSET_GET_FILENAME    8
#define OFFSET_GET_CONTENT_LEN 2
#define OFFSET_GET_CONTENT     6

#define OFFSET_PUT_OVERWRITE_FLAG 1
#define OFFSET_PUT_CONT_LEN       8
#define OFFSET_PUT_CONTENT        12

#define OVERWRITE_YES 1
#define OVERWRITE_NO  0

#define OFFSET_FILENAME_DELETE 8
#define OFFSET_DIRNAME_LS      12
#define OFFSET_DIRNAME_MKDIR   12
#define OFFSET_FILENAME_PUT    12

#define OFFSET_LS_CURRENT_POS_REQ 8
#define OFFSET_LS_CONTENT_LEN     4
#define OFFSET_LS_MESSAGE_LEN     8
#define OFFSET_LS_CURRENT_POS_RES 12

#define MAX_SIZE_USERNAME (UINT8_MAX - 1)
#define MAX_SIZE_PASSWORD (UINT8_MAX - 1)

//  Codes
//  Maintaining matching arrays in protocol.c allows for easy validation

typedef uint8_t               operation_code_t;
extern const operation_code_t operation_codes[];

#define QTY_OPC 6 // omit OPC_INVALID
enum operation_code_
{
    OPC_INVALID = 0x00U,
    OPC_USER    = 0x01U,
    OPC_DELETE  = 0x02U,
    OPC_LS      = 0x03U,
    OPC_GET     = 0x04U,
    OPC_MKDIR   = 0x05U,
    OPC_PUT     = 0x06U,
};

typedef uint8_t                    user_operation_flag_t;
extern const user_operation_flag_t user_operation_flags[];

#define QTY_USER_FLAGS 5
enum user_operation_flag_
{
    LOGIN             = 0x00U,
    USER_CREATE_R     = 0x01U,
    USER_CREATE_RW    = 0x02U,
    USER_CREATE_ADMIN = 0x03U,
    FLAG_INVALID,
    USER_DELETE = 0xFFU,
};

typedef uint8_t          perm_code_t;
extern const perm_code_t perm_codes[];

#define QTY_PERM_CODES 3 // Omit PERM_IVNALID
enum permission_val_
{
    PERM_INVALID,
    PERM_READ,
    PERM_READ_WRITE,
    PERM_ADMIN,
};

typedef uint8_t            return_code_t;
extern const return_code_t return_codes[];

#define QTY_RETC 6
enum return_code_
{
    RET_SUCCESS           = 0x01U,
    RET_SESSION_ERROR     = 0x02U,
    RET_PERMISSIONS_ERROR = 0x03U,
    RET_USER_EXISTS       = 0x04U,
    RET_FILE_EXISTS       = 0x05U,
    RET_FAILURE           = 0xFFU,
};

#endif // PROTOCOL_H

/*** end of file ***/