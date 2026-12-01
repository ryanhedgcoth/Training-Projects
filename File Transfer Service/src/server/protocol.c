#include "protocol.h"

const return_code_t return_codes[]
    = { RET_SUCCESS,     RET_SESSION_ERROR, RET_PERMISSIONS_ERROR,
        RET_USER_EXISTS, RET_FILE_EXISTS,   RET_FAILURE };

const operation_code_t operation_codes[]
    = { OPC_USER, OPC_DELETE, OPC_LS, OPC_GET, OPC_MKDIR, OPC_PUT };

const user_operation_flag_t user_operation_flags[]
    = { LOGIN, USER_CREATE_R, USER_CREATE_RW, USER_CREATE_ADMIN, USER_DELETE };

const perm_code_t perm_codes[] = { PERM_ADMIN, PERM_READ, PERM_READ_WRITE };