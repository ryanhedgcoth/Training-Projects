# File Transfer Service
This file transfer utility allows a remote client to send, receive, and list files on a remote server's filesystem. 

# Setup 
This program consists of two major components: a file server, which stores and serves files, and an interactive client that may send or receive files. Before running the service, the C source files must be compiled into a binary executable. 

The program structure is shown below. The program is intended to be run from within the root directory (the dot in the proceeding diagram). To compile the source code files into a runnable program executable, simply type `make`. 

```
.
├── Makefile  
├── README.md  
├── include  
│   └── ...  
└── src     
    ├── client          
    │   └── ...      
    └── server    
        └── ...  
```

The `make` command will compile all source files into a single, executable binary called `capstone`, which will be placed in the newly created `bin` directory. 

# Usage
## Server 
Once the source code has been compiled via `make`, the server may be started using the following syntax: 

     `bin/capstone -t timeout -d directory -p port` 
where:


`timeout` is the number of seconds a client may stay authenticated to the server.   
`directory` is the highest level of the server's filesystem, beyond which no files may be placed.   
`port` is the port on which the server will listen.   

Once started, the server will silently wait for clients to connect to it on the given port number. Client activity is automatically printed to the screen for the user's convenience. To shutdown the running server, simply typing `exit` will cause the server to commence its rundown sequence.

## Client
The client source code is entirely comprised of Python code, and thus does not need to be compiled.
If the server is running, a client session may be started with the following syntax:

```
src/client/client.py localhost:port [run-once-commands...]
```
### Run Modes

The client has two modes of operation: **interactive mode** and **non-interactive mode**. In interactive mode, a command line interface will run indefinitely until the user exits the program. In non-interactive mode, the program executes a single provided command and exits. In both modes, the user will need to authenticate to the server with a username and password. To run the client in interactive mode, run the command above with `run-once-commands` omitted. For either mode, program requires a first argument of an Ip address/hostname and port number of the remote server. 

The following commands are available for the client program:
```
exit -- Exit the program.
help -- Get help on a particular command. 
l_ls -- List contents of a local directory. 
login -- Login to the remote server. 
mkdir -- Create a directory on the server filesystem. 
quit -- Alias for exit.
delete -- Delete a file on the server filesystem. 
get -- Fetch a file from the server filesystem. 
l_delete -- Delete a local file. 
l_mkdir -- Create a local directory. 
ls -- List contents of directory on the server filesystem. 
put -- Send a file for storage on the server filesystem. 
user create | delete -- Create or delete user.
```

Whatever mode the client is run in, one argument is always required: the IP address and port number of the remote server. 

# Known Issues
* At this time, the `ls` command listed in the client help directory is non-operatioonal, and does nothing.    

* There is currently a bug where the put command does not correctly overwrite files on the server filesystem when given the command to do so.

# Technicals 
The current version of this program does not make optimal use of multi-threading due to development timeline constraints. However, the ultimate goal is to achieve a multi-threaded, non-blocking architecture, where many worker threads support a single I/O thread whose only job is to read and write. The desired architecture is depicted [here](diagram.png). Ideally, the main "server" thread handles all reading and writing. Requests are handed off to background worker threads that process the raw request bytes by deserializing and processing them, performing authentication and authorization, executing opertions, and constructing and delivering response payloads back to the I/O thread. 

The current architecture lacks background worker threads, so that the server thread handles both I/O, and processing of the request/response cycle all the way through, making for an overall slower and less efficient program. However given the current wire protocol specifications, the current single-threaded approach is unlikely to expierence enough thoughput for problematic bottlenecks to emerge.
