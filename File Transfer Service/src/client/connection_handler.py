""" This module handles all networking and I/O functionality. """

TIMEOUT_SECONDS = 1.0

import socket

from protocol import MAX_MESSAGE_SIZE

class Session:
    """ A class to represent the connection and logicl session with the server.

    Attributes:
        session_id (int): Number issued by the server to ID this client. 
        _socket_data (tuple): Ip address and port number to bind to a socket.
        _serv_socket (socket): Socket object to read/write to/from the server.
        _connection_active(bool): A TCP connection has been established.
    """

    def __init__(self, ipaddr, port):
        """ Initializes a session with the server by attempting to connect. 

        Args:
            socket_info tuple[str, str]: IP address, port
        
        """
        socket_info = (ipaddr, port)
        self._socket_data = socket_info 
        self._serv_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self._connection_active = False
        self.session_id = 0
 
    def send_request(self, ser_request):
        """ Send a request to the server. Return a response. """
        try:

            ser_response = self._query_server(ser_request)

        except Exception as exc:
            raise Exception((" [!]-- Unkown fatal exception occured when "
                            f"querying server: \n{exc}\n"))

        if ser_response is None:
            raise ConnectionError(" [!]--  Connection dropped unexpectedly\n")
 
        return ser_response
    
    def close_connection(self):
        """"""
        self._serv_socket.close()
        print("Connection closed.")
 
    def _estab_connection(self):
        """ Attempt to establish a network connection to the server. """
        print(" * Attempting to connect to server... \n")
        try:
            self._serv_socket.settimeout(TIMEOUT_SECONDS)
            self._serv_socket.connect(self._socket_data)
            self._connection_active = True
            print(" * Successfully established connection with server.\n")
            return True

        except ConnectionRefusedError:
            print(" [!] Connection refused.\n")
            return False

        except TimeoutError:
            print(" [!] Connection timed out.\n")
            return False

        except ConnectionError as con_err:
            print((f" [!] An unkown error occurred. {con_err}\n"
                   "Connection dropped: {e}\n"))
            return False

    def _query_server(self, request):
        """ Attempts to authenticate the client to the server.

        Send raw request bytes to the server, then listen for a response.

        Returns True if the server issued a session ID
        """
        response = None

        if self._connection_active == False:
            connection_established = self._estab_connection()
            if not connection_established:
                print("Can't query. Connection dropped.\n")
                return response
            self._connection_active = True

        try:
            bytes_sent = self._serv_socket.send(request)
            print(f"Sent {bytes_sent} bytes to server:\n{request}\n")
            request_size = len(request)

            if request_size != bytes_sent:
                print("Failed to send the entire request\n")
                return bytes_sent 

            response = self._serv_socket.recv(MAX_MESSAGE_SIZE)
            bytes_read = len(response)
        
            if bytes_read == 0:
                self._connection_active = False
                return None
            else:
                print(f"Received {bytes_read} bytes from server:\n{response}\n")

        except Exception:
            print("Failed to receive full request.\n")
            return None

        return response 
