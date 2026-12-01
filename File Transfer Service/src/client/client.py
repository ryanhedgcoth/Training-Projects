#!/usr/bin/python3

"""Program start point for the File Transfer Service client.

This module starts the program in interactive or non-interactive mode depending
on command line arguments. 

Usage:
    python3 client.py localhost:8080
"""

from sys import argv

from command_line_interface import CommandLineInterface
from user_input_validation import validate_main_args

def main():
    """ File Transfer Service main entry point. """

    try:
        ipaddr, port, command_args = validate_main_args(argv)
        repl_cli = CommandLineInterface(ipaddr, port)

        command_args_count = len(command_args.split())
        interactive_mode = True if command_args_count ==  0 else False
        
        if interactive_mode:
            repl_cli.cmdloop()
        else:
            repl_cli.run_once(command_args)

    except ValueError as bad_args:
        print(bad_args)

    except ConnectionError as con_err:
        print(con_err)

if __name__ == "__main__":
    main()

### end of file ###
