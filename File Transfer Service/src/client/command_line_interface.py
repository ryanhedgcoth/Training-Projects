"""Command Line Interface implemented with Python's cmd module.

This module executes the user interface Read-Evaluate-Print Loop (REPL) and 
hands off raw user input to a user_input_validation for validation, and 
validated commands to the appropriate execution function. It also handles bad
inputs resiliently (like empty line, ^D). If the program is run in 
non-interactive mode, this REPL iterates once then terminates with runonece().
In interactive mode, it will run forever until the user enters a valid exit 
command. precmd() and postcmd() are overridden cmd module functions that execute
before and after a command is parsed, respectively.
"""

import cmd

from connection_handler import Session
from user_input_validation import (validate_line, remote_commands, how_to_help,
                                   parse_user_command)

from protocol import UserOperationFlag

import operations

USERNAME_MIN_LEN = 1
PASSWORD_MIN_LEN = 1
USERNAME_MAX_LEN = 254
PASSWORD_MAX_LEN = 254

class CommandLineInterface(cmd.Cmd):
    """ Initializes a new CommandLineInterface (cmd) instance. 

    Each "do_" function is a function that will be executed if the user enters
    that command (e.g. user enters "ls", "do_ls" will execute here). Docstrings
    under each member function's docstring is used as its respective help
    message for the REPL's help functionality. After initializing a 
    CommandLineInterface object, a REPL session may be started with the built-in
    cliloop() for interactive mode, or, runonce() for non-interactive mode.
    
    Attributes:
        prompt (str): The prompt printed on each line in front of user input.
    """
    prompt = " ---[ FTS ]---  "

    def __init__(self, ipaddr, port):
        """ Initialize a cmd CLI object.

        Attributes:
            interactive_mode (bool):
            session (Session):
            argv (list):
        
        This instance stores variables related to the server connection as well.
        """
        super().__init__()
        self.session = Session(ipaddr, port)

        print(how_to_help)
        self.do_help(None)

    def do_user(self, arg):
        """ Create a new user on the remote server.

        Usage:  user create r|rw|admin username password
                user delete username
        """
        flag, creds = parse_user_command(arg)
        operations.user_op(flag, self.session, creds)

    def do_login(self, args):
        """ Authenticate to the server with a username and password. 
        
        Usage:  login
        """
        if self.session.session_id > 0:
            print("  *  Already logged in with a valid session ID. Aborting.\n")
        else:
            login(self.session)

    def do_l_ls(self, args=None):
        """ List the file contents of the current local working directory. 

        Usage:  l_ls [relative_directory] 
        """
        operations.l_ls(args)

    def do_l_mkdir(self, args):
        """ Create a local directory with a path.

        Usage: l_mkdir path_name 
        """
        operations.l_mkdir(args)

    def do_l_delete(self, args):
        """ Delete a local file specified by path.

        Usage:  l_delete file_path
        """
        operations.do_l_delete()

    def do_get(self, args):
        """ Download a copy of a remote file from the server filesystem.

        Usage:  get remote_path local_path 
        """
        src, dst = args.split()
        operations.get(self.session, (src, dst))

    def do_put(self, args):
        """ Upload a local file to the server's filesystem.

        Optionally, an overwrite flag may be provided to overwrite a target.

        Usage:  put local_path remote_path [-f]
        """
        split_args = args.split()
        argc = len(split_args)
        if argc == 2:
            split_args.append(None)
        src, dst, overwrite = split_args 
        operations.put(self.session, (src, dst, overwrite))

    def do_ls(self, args):
        """ List remote directory contents.

        Usage: ls [optional_path]
        """
        pass

    def do_mkdir(self, dir_name):
        """ Create a directory on the remote server filesystem.

        Usage:  mkdir path 
        """
        operations.mkdir(self.session, dir_name)

    def do_delete(self, filename):
        """ Delete a file on the remote filesystem.
        
        Usage:  delete remote_path
        """
        operations.delete(self.session, filename)

    def do_quit(self, args):
        """ Exit File Transfer Service """
        print("Exiting...")
        self.session.close_connection()
        return True

    def do_exit(self, args):
        """ Exit File Transfer Service """
        print("Exiting...")
        self.session.close_connection()
        return True

    def precmd(self, line):
        """ Runs before a each command. Performs basic validation. """
        print()

        if len(line) == 0:
            return line

        split_line = line.split()
        command = split_line[0]

        valid = validate_line(command, split_line[1:])
        if not valid:
            print(how_to_help)
            return ""

        if self.session.session_id == 0 and command in remote_commands:
            login(self.session) 

        return line 

    def postcmd(self, stop, line):
        """ Runs after each command. Only prints a blank line for prettiness. """
        print()
        return stop

    def default(self, command):
        """ Runs if user entered an invalid command. """
        print(f"Invalid command: {command}\n{how_to_help}")

    def run_once(self, line):
        """ Runs a single command, then exists """
        self.precmd(line)
        self.onecmd(line)
        self.postcmd(True, line)

def prompt_for_creds():
    """ Prompt the user for login credentials. """

    def prompt_for(what_for, min_len, max_len):
        usr_input = ""
        while (True):

            user_input = input(f"{what_for}: ")
            if any(char.isspace() for char in user_input):
                print(f"{what_for} may not contain whitespace.\n")
                continue

            if not user_input.isprintable():
                print((f"{what_for} may not contain any non-printable "
                      "characters.\n"))
                continue

            if max_len < len(user_input):
                print((f"{what_for} to long. Max length allowed is "
                       f"{max_len}"))
            if min_len > len(user_input):
                print((f"User input must be at least {max_len} "
                       "characters""in length.\n"))
                continue

            return user_input

    print("\n[*] -- Remote authentication requested.\n")
    print(" * Please enter your username and password:\n")
    
    username = prompt_for("Username", USERNAME_MIN_LEN, USERNAME_MAX_LEN)
    password = prompt_for("Password", PASSWORD_MIN_LEN, PASSWORD_MAX_LEN) 
    print()

    return (username, password)

def login(session):
    """ Wrapper function for authentication """
    creds = prompt_for_creds()
    operations.user_op(UserOperationFlag.USERF_LOGIN, session, creds)

### end of file ###
