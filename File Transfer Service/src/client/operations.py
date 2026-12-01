""" File operation command requests and execution functions. 

This module handles the actual execution of valid commands received by the 
command line interface. It consists of two types of dataclass, which are  used 
to generate remote operation requests, and standalone functions which each have 
a command_line_interface caller counterpart. 

Serialization/deserialization of the requests/responses is achieved using the 
python struct module's pack() and unpack() functions respectively. A format 
string is followed by the data to be (de)serialized. 

For interpreting the format string, consult the documentation: 
https://docs.python.org/3/library/struct.html
"""


from dataclasses import dataclass
from struct import pack, unpack, unpack_from
import os # listdir, mkdir, path, path.isdir, remove
from pathlib import Path

from user_input_validation import tell_reauth
from protocol import OperationCode, UserOperationFlag, ReturnCode

PADDING_VAL = 0
OVERWRITE_FLAG = 1

@dataclass
class UserOperationRequest:
    """ Generates an unserialized user operation request on initialization. """
    flag: int
    session_id: int
    creds: tuple[str, str]

    def __post_init__(self):
        """ After initialization, dependent values may be derived. """
        username, password = self.creds  
        self.encoded_uname = username.encode("utf-8")
        self.encoded_passwd = password.encode("utf-8")
        self.len_uname = len(self.encoded_uname)
        self.len_passwd = len(self.encoded_passwd)

    def serialize(self):
        """ Returns serialized bytes, ready to be sent over the wire. """

        request_bytes = pack( 
            f"!BBHHHI{self.len_uname}s{self.len_passwd}s", 
            int(OperationCode.OPC_USER),
            int(self.flag),
            PADDING_VAL, 
            self.len_uname, 
            self.len_passwd, 
            self.session_id, 
            self.encoded_uname, 
            self.encoded_passwd 
        )

        return request_bytes

@dataclass
class FileOperationRequest:
    """ Generates an unserialized file operation request on initialization. """
    opcode: OperationCode
    session_id: int
    file_name: str = None
    file_data: str = None
    overwrite_flag: int = 0 
    current_pos: int = 0

    def __post_init__(self):
        """ After initialization, dependent values may be derived. """
        if self.file_name:
            self.encoded_fname = self.file_name.encode("utf-8")
            self.len_encoded_fname = len(self.encoded_fname)
        if self.file_data:
            self.len_file_data = len(self.file_data)

    def serialize(self):
        """ Returns serialized bytes, ready to be sent over the wire. """
        request_bytes = None

        match(self.opcode): 

            case OperationCode.OPC_FILE_MKDIR \
               | OperationCode.OPC_FILE_DELETE \
               | OperationCode.OPC_FILE_GET:

                request_bytes = pack(
                    f">BBHI{self.len_encoded_fname}s",
                    int(self.opcode),
                    PADDING_VAL,
                    self.len_encoded_fname,
                    self.session_id,
                    self.encoded_fname
                )

            case OperationCode.OPC_FILE_PUT: 
                request_bytes = pack(
                    f">BBHII{self.len_encoded_fname}s{self.len_file_data}s",
                    int(self.opcode),
                    self.overwrite_flag, 
                    self.len_encoded_fname,
                    self.session_id,
                    self.len_file_data,
                    self.encoded_fname,
                    self.file_data
                )

        return request_bytes

def user_op (flag, session, creds):
    """ Request execution of any user operation on the server. """
    request = UserOperationRequest(flag, session.session_id, creds)
    ser_request = request.serialize()
    ser_response = session.send_request(ser_request)

    response_format = "!BxIxx"
    return_code, session_id  = unpack(response_format, ser_response)

    if flag == UserOperationFlag.USERF_LOGIN:
        if return_code == ReturnCode.RETC_SUCCESS:
            session.session_id = session_id
            print("Authentication successful.", end = " ")
            print(f"Server issued new session ID: {session.session_id}\n")
        else:
            print("  *  Authentication failed.\n")

    check_ret_code(session, return_code, creds[0])


def delete(session, target):
    """ Request the deletion of a file in the server filesystem. """
    request = FileOperationRequest(
        OperationCode.OPC_FILE_DELETE, 
        session.session_id, 
        target = target 
    )

    ser_request = request.serialize()
    ser_response = session.send_request(ser_request)

    return_code = unpack("B", ser_response)[0]
    check_ret_code(session, return_code)


def mkdir(session, target):
    """ Request the creation of a directory on the server filesystem. """
    request = FileOperationRequest(
        OperationCode.OPC_FILE_MKDIR, 
        session.session_id, 
        file_name = target 
    )

    ser_request = request.serialize()
    ser_response = session.send_request(ser_request)

    return_code = unpack("!B", ser_response)[0]
    check_ret_code(session, return_code)


def get(session, args):
    """ Request the transfer of a file from the server filesystem to local. """
    src, dst = args

    request = FileOperationRequest(
        OperationCode.OPC_FILE_GET,
        session.session_id, 
        file_name = src
    )

    ser_request = request.serialize()
    ser_response = session.send_request(ser_request)

    return_code = unpack_from("!B", ser_response, offset=0)[0]
    filesize = unpack_from("!I", ser_response, offset=2)[0]
    filedata = unpack_from(f"{filesize}s", ser_response, offset = 6)[0]

    check_ret_code(session, return_code, src)
    
    if return_code == ReturnCode.RETC_SUCCESS:
        dst_path = Path(dst)
        print(dst_path)
        dst_path.parent.mkdir(parents=True, exist_ok=True)
        dst_path.write_bytes(filedata)


def put(session, args):
    """ Attempt to upload a file to the server filesystem. """
    src, dst, overwrite = args
    src_file_data = None

    if not os.path.exists(src): 
        print(f"No such file: '{src}'\n")
        return 
    
    if not os.path.isfile(src):
        print(f"'{src}' is not a regular file.\n")
        return 

    with open(src, "rb") as file:
        src_file_data = file.read()

    request = FileOperationRequest(
        OperationCode.OPC_FILE_PUT,
        session.session_id, 
        file_name = dst,
        overwrite_flag = 1 if overwrite else 0,
        file_data = src_file_data,
    )

    ser_request = request.serialize()
    ser_response = session.send_request(ser_request)

    return_code = unpack_from("B", ser_response)[0]
    check_ret_code(session, return_code)

def ls(target):
    """ List contents of a directory in the server filesystem. """
    pass

def l_ls(args):
    """ List contents of a directory in the local filesytem. """
    if "" == args:
        args = "."
    else:
        args = args.split()

    for dir_to_list in args:
        print(f"\nContents of '{dir_to_list}':")
        print()
        if not os.path.exists(dir_to_list):            
                print(f"Directory '{dir}' does not exist.\n")
        elif not os.path.isdir(dir_to_list):
            print(f"'{dir_to_list}' is not a directory.\n")
            return
        else:
            for file in sorted(os.listdir(dir_to_list)):
                print(f"  {file}")

def l_mkdir(args):
    """ Create a directory in the local filesystem. """
    args = args.split()
    for arg in args:
        if os.path.exists(arg):
            print(f"{arg} already exists!")
        else:
            try:
                os.mkdir(arg)
            except Exception:
                print("Operation failed.")
            print("operation successful.")



def l_delete(args):
    """ Delete a file on the local filesystem. """
    target = args[0]

    try:
        if os.path.exists(target) and os.path.isfile(target):
            os.remove(target)
            print(f"Deleted {target}...")
    except:
        print(f"Encountered an error while trying to delete {target}...")

def check_ret_code(session, code, name=None):
    """ Helper function to handle common responses to return codes. """
    if code == ReturnCode.RETC_SUCCESS:
        print("Operation successful.")
    elif code == ReturnCode.RETC_SESSION_ERROR:
        print("Session expired.")
        session.session_id = 0
        tell_reauth()
    elif code == ReturnCode.RETC_PERMISSION_ERROR:
        print(" [!] Operation failed; Insufficient permissions.\n")
    elif code == ReturnCode.RETC_USER_EXISTS:
        print((f" [!] Failed to create user {name} because "
                "user already exists"))
    elif code == ReturnCode.RETC_FILE_EXISTS:
        print((f" [!] Failed to create directory {name} because "
                "it already exists"))
    else:
        print(" [!] Operation failed.")