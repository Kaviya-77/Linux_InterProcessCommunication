
/*
 ============================================================================
                 LINUX IPC - PHASE 2
                    UNIX DOMAIN SOCKETS (UDS)
 ============================================================================
 
 1. WHAT IS A SOCKET?
 --------------------
 - A socket is an endpoint used for communication between processes.
 - It allows processes to exchange data.
 - A socket is identified by its communication domain, type and address.
 - A socket is represented by a file descriptor in Linux.
 - Processes communicate using functions such as send(), recv(),
   read() and write().

 2. WHAT IS A UNIX DOMAIN SOCKET (UDS)?
 --------------------------------------
 - Unix Domain Socket is an IPC mechanism used for communication
   between processes running on the same machine.
 - It allows related and unrelated processes to communicate.
 - UDS communication does not require a network connection.
 - It uses the local operating system to transfer data.
 - It supports bidirectional communication.
 - It can provide connection-oriented or connectionless communication,
   depending on the socket type.
 - SOCK_STREAM is commonly used for connection-oriented communication.

 3. SOCKET ADDRESS STRUCTURE
 ----------------------------
 - A socket address specifies the address used for communication.
 - Unix Domain Sockets use the struct sockaddr_un structure.
 - It is defined in <sys/un.h>.
 - Important members:

      struct sockaddr_un {
          sa_family_t sun_family;
          char sun_path[108];
      };

 - sun_family specifies the address family.
 - sun_path stores the pathname of the socket.
 - The address structure is passed to functions such as bind()
   and connect().
 - struct sockaddr is commonly used as a generic address type
   when passing socket addresses to system calls.

 4. AF_UNIX AND SOCK_STREAM
 --------------------------
 - AF_UNIX specifies the Unix Domain Socket address family.
 - AF_LOCAL is another name for AF_UNIX.
 - SOCK_STREAM specifies a reliable, connection-oriented byte stream.
 - SOCK_STREAM provides an ordered stream of data.
 - It does not preserve individual message boundaries.
 - socket(AF_UNIX, SOCK_STREAM, 0) creates a stream-based
   Unix Domain Socket.

 5. SERVER-SIDE SOCKET FUNCTIONS
 --------------------------------
 - socket():
   Creates a socket and returns a socket file descriptor.

 - bind():
   Assigns a local address or pathname to the socket.

 - listen():
   Marks the socket as a passive socket that waits for client
   connection requests.
   It also specifies the pending connection queue limit.

 - accept():
   Accepts a pending client connection.
   Returns a new file descriptor for communication with that client.
   The original listening socket remains available for other clients.

 6. CLIENT-SIDE SOCKET FUNCTIONS
 --------------------------------
 - socket():
   Creates a socket for the client.

 - connect():
   Requests a connection to the server socket address.

 - send():
   Sends data through a connected socket.

 - recv():
   Receives data from a connected socket.

 - read() and write() can also be used for SOCK_STREAM sockets.

 7. CONNECTION-ORIENTED COMMUNICATION
 -------------------------------------
 - Connection-oriented communication establishes a connection
   before data exchange.
 - The server creates a socket, binds an address, listens
   and accepts client connections.
 - The client creates a socket and connects to the server.
 - Once connected, both processes can exchange data.
 - SOCK_STREAM provides reliable and ordered byte-stream delivery.

 8. BIDIRECTIONAL COMMUNICATION
 -------------------------------
 - Unix Domain Stream Sockets support bidirectional communication.
 - Both client and server can send and receive data using
   the same connected socket.
 - Unlike anonymous pipes, two separate communication channels
   are not required for a basic bidirectional socket connection.
 - Both processes can use send()/recv() or write()/read().

 9. MESSAGE BOUNDARIES
 ----------------------
 - SOCK_STREAM provides a continuous stream of bytes.
 - It does not preserve the boundaries of individual write()
   or send() operations.
 - A single send() may be received through multiple recv() calls.
 - Multiple sends() may be received together in one recv().
 - Applications must define a message-framing mechanism.
 - Common approaches include fixed-size messages, delimiters
   and length-prefixed messages.

 10. SOCKET FILE PATH
 ---------------------
 - A pathname-based Unix Domain Socket uses a filesystem path
   to identify the server socket.
 - The path is stored in sun_path.
 - Example: /tmp/uds_socket
 - The server uses bind() to associate the socket with the path.
 - Clients use the same path with connect().
 - The socket pathname is different from an ordinary data file.
 - After the socket is closed, the pathname may still exist.
 - unlink() removes the pathname from the filesystem.

 11. BLOCKING AND NON-BLOCKING SOCKETS
 --------------------------------------
 - Sockets are blocking by default.
 - A blocking operation waits until it can make progress.
 - accept() blocks when no client connection is pending.
 - recv() blocks when no data is available and the connection
   is still open.
 - Non-blocking sockets return immediately when an operation
   cannot proceed.
 - fcntl() can be used with O_NONBLOCK to enable non-blocking mode.
 - In non-blocking mode, EAGAIN or EWOULDBLOCK may indicate
   that the operation would block.

 12. MULTIPLE-CLIENT HANDLING
 -----------------------------
 - A UDS server can communicate with multiple clients.
 - listen() maintains a queue of pending connection requests.
 - accept() accepts one pending connection at a time.
 - The server can handle clients sequentially or concurrently.
 - Sequential handling means serving one client at a time.
 - Concurrent handling allows multiple clients to be served
   without waiting for each client to finish before accepting others.
 - Each accepted client connection has its own socket descriptor.

 13. CLIENT DISCONNECTION
 -------------------------
 - A client can close its socket using close().
 - When the peer performs an orderly shutdown and all pending
   data has been read, recv() returns 0.
 - A return value of 0 indicates that the peer has closed
   its sending side of the connection.
 - A connection may also terminate because of an error.
 - send() to a disconnected socket can fail with EPIPE
   and may generate SIGPIPE.

 14. SOCKET CLEANUP
 -------------------
 - close() releases a socket file descriptor.
 - Both client and server should close their socket descriptors
   when communication is finished.
 - The server should close accepted client descriptors.
 - The server should close its listening socket during shutdown.
 - unlink() removes the pathname associated with a pathname-based
   Unix Domain Socket.
 - Proper cleanup prevents descriptor leaks and stale socket paths.

 15. ERROR HANDLING
 ------------------
 - Socket system calls can fail and return -1.
 - errno stores the error code associated with a failed call.
 - perror() displays an error message based on errno.
 - Important functions requiring error checking:
       socket()
       bind()
       listen()
       accept()
       connect()
       send()
       recv()
       close()
       unlink()
 - Common errors include:
       EADDRINUSE  - Socket address is already in use.
       ENOENT      - Socket pathname does not exist.
       ECONNREFUSED - Connection was refused.
       EACCES      - Permission denied.
       EAGAIN      - Operation would block in non-blocking mode.
 - Always check system call return values and handle errors.

 ============================================================================
                       END OF UDS THEORY
 ============================================================================
*/
