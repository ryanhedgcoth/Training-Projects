""" Single point of reference for all wire protocol constant. """

from enum import IntEnum

SIZE_SESSION_ID = 4
SIZE_USER_OP_RESPONSE = 8

MAX_FILE_SIZE = 1024
MAX_MESSAGE_SIZE = 2048

class ReturnCode(IntEnum):
    RETC_SUCCESS          = 0x01
    RETC_SESSION_ERROR    = 0x02
    RETC_PERMISSION_ERROR = 0x03
    RETC_USER_EXISTS      = 0x04
    RETC_FILE_EXISTS      = 0x05
    RETC_FAILURE          = 0xFF

class UserOperationFlag(IntEnum):
    USERF_LOGIN = 0x00
    USERF_CREATE_R = 0x01
    USERF_CREATE_RW = 0x02
    USERF_CREATE_ADMIN = 0x03
    USERF_DELETE = 0xFF 

class OperationCode(IntEnum):
    OPC_USER = 0x01
    OPC_FILE_DELETE = 0x02
    OPC_FILE_LS = 0x03
    OPC_FILE_GET = 0x04
    OPC_FILE_MKDIR = 0x05
    OPC_FILE_PUT = 0x06