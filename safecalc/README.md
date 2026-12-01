# SafeCalc
SafeCalc is a simple, text/terminal-based, basic arithmetic calculator.   

The program safely calculates an operation and returns the result or an error message. This version of safecalc only returns integer results and only allows for the use of two operands at a time.

## Setup

Once downloaded, while in the safecalc directory, simply run the `make` command. This will compile the source code into a runnable program file.

To make this command runnable in any directory, you may add it to your "path":
From the safecalc directory, run either of the following:

`sudo install -m 755 /path/to/your_binary /usr/bin/` .   
or   
`sudo cp /path/to/your_binary /usr/bin/`, then  
`sudo chmod +x /usr/bin/your_binary`


## Usage


To run the program, enter the program name (prepended by its relative path, if neccessary), followed by the operation you want to run.
Spaces must be present between the command, the operands, and the operator.    

Valid operators are found in the procdeding table.

*Note: Some operators will need to be escaped with quations or a backslash, so that they are not premeptively interpreted by the shell.*

#### Usage Examples:
`safecalc 1 + 1`   
`safecalc 37 ">>>" 1`   
`safecalc 8 \* 4`

#### Supported operations are: 
| Operation | Syntax |
| :--- | ---: |
| Addition | `+` |
| Subtraction | `-` | 
| Multiplication | `*` | 
| Division | `/` | 
| Bit Shift Left | `<<` | 
| Bit Rotation Left | `<<<` | 
| Bit Shift Right | `>>` | 
| Bit Rotation Right | `>>>` | 



## Known Bugs


## License

[MIT](https://choosealicense.com/licenses/mit/)
