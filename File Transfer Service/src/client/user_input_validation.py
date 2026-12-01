""" A module for user input validation at every level.

This module consists mainly of string constants and standalone validation 
functions. Its function is primarily to act as a middle-man between the raw 
command_line_interface REPL mechanics and the command execution functions.
"""

from ipaddress import ip_address
from socket import gaierror, getaddrinfo

from protocol import UserOperationFlag

MIN_ARGS = 2
MAX_ARGS = 6

# Commands requiring server communications
remote_commands = {
    "user",
    "get",
    "put",
    "delete",
    "ls",
    "mkdir"
}

# Command names and argument requirements
# name: minimum required args, maximum args allowed
commands = {
    "login": (None, None),
    "user": (1, 4),
    "get": (2, 2),
    "put": (2, 3),
    "help": (0, 1),
    "exit": (None, None),
    "quit": (None, None),
    "delete": (1, 1),
    "l_delete": (1, 1),
    "ls": (0, 1),
    "l_ls": (0, 1),
    "mkdir": (1, 1),
    "l_mkdir": (1, 1)
}

user_sub_commands = ["create", "delete"]

user_create_subcommands = ["r", "rw", "admin"]

usage = ("Usage: client.py address:port [optional_command command_args...]\n")

how_to_help = "Use the help command for a list of useable commands."

def tell_reauth():
    """"""
    print((" *  You may try to login again with `login` "
            "or be prompted again the next time a remote command is "
            "executed\n"))

def validate_main_args(args):
    """ Validates command line arguments passed to main. 

    Args:
        Raw command line arguments, as received from argv
    
    Returns: 
        tuple(valid_ip, valid_port, command_str) 

    Raises:
        Value error if arguments are invalid.
    """

    print("\n   [*] Welcome to File Transfer Service [*]\n")

    command_str = ""

    arg_count = len(args)
    if MIN_ARGS > arg_count or MAX_ARGS < arg_count:
        raise ValueError(usage)

    ip_port = args[1].split(":")
    if len(ip_port) != 2:
        raise ValueError(usage)
 
    ipaddr, port = ip_port

    print(" *  Verifying server address... ", end = "")

    try:
        ip_address(ipaddr)
    except ValueError:
        print("No such IP address.")
        print(f" *  Checking if '{ipaddr}' is a name... ", end = "")
        try: 
            getaddrinfo(ipaddr, None)
        except gaierror:
            print("Lookup failed.")
            raise ValueError((f"\n[!] -- '{ipaddr}' is not a valid IP address "
                               "or a resolvable name\n"))
        print("Resolution successful.\n")

    if not port.isdigit():
        raise ValueError(f"\n[!] -- '{port}': not a valid port number")
    
    port = int(port)

    if 1024 > int(port) or 65535 < int(port):
        raise ValueError(("[!] -- Provided port number argument is not "
                        f"in the registered or well-kwown port ranges: {port}"))

    if (arg_count > 3):
        command_str = " ".join(args[2:])

    return (ipaddr, port, command_str)


def validate_line(command, args):
    """ Return True if valid, False if invalid. 
    
    This is a helper function called by precmd() to check if a command is 
    legitimate, and, if so, to perform basic validation on its arguments.
    This allows for better separation of concerns because the actual 
    command dispathcer do not have to worry so much about bad inputs.  
    """

    if command not in commands:
        print(f"Not a valid command: '{command}'")
        return False

    if args is None:
        return True

    arg_count = len(args)
    min_args, max_args = commands[command]

    if min_args is not None and arg_count < min_args:
        print(f"'{command}': Invalid number of arguments.")
        return False

    if max_args is not None and arg_count > max_args:
        print(f"'{command}': Invalid number of arguments.")
        return False

    if command == "user":
        return validate_user_command(arg_count, args)
 
    if command == "put":
        if arg_count == 3:
            return args[2] == ("-f")

    return True

def validate_user_command(arg_count, args):
    if arg_count == 0:
        return False

    subcommand = args[0]

    if subcommand not in user_sub_commands:
        return False

    if subcommand == "delete":
        return arg_count == 2

    if subcommand == "create":
        if arg_count != 4:
            return False

        user_create_subcommand = args[1]
        return user_create_subcommand in user_create_subcommands

    return False
 
def parse_user_command(line):

    split_args = line.split()
    command = split_args[0]
    
    flag = permissions = username = None
    password = ""

    if command == "delete":
        flag = UserOperationFlag.USERF_DELETE
        return flag, (split_args[1], password)

    else:
        permissions, username, password = split_args[1:]
        
        if permissions == "r":
            flag = UserOperationFlag.USERF_CREATE_R
        elif permissions == "rw":
            flag = UserOperationFlag.USERF_CREATE_RW
        else:
            flag = UserOperationFlag.USERF_CREATE_ADMIN
    
    return flag, (username, password)
