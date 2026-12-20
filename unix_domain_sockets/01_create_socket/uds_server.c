#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

int main()
{
    int server_fd;

    // Create Unix Domain Socket
    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket creation failed");
        return 1;
    }

    printf("Unix Domain Socket created successfully!\n");
    printf("Server Socket FD: %d\n", server_fd);

    close(server_fd);

    printf("Socket closed successfully.\n");

    return 0;
}

/*
 ============================================================================
       PRACTICAL 01 - CREATE A BASIC UNIX DOMAIN SOCKET
 ============================================================================

 1. WHAT IS A SOCKET?
 --------------------
 - A socket is an endpoint used for communication between processes.
 - It allows processes to exchange data.
 - A socket is represented by a file descriptor in Linux.
 - It is created using the socket() system call.

 2. WHAT IS A UNIX DOMAIN SOCKET?
 ---------------------------------
 - Unix Domain Socket (UDS) is an IPC mechanism.
 - It enables communication between processes running on the
   same machine.
 - It does not require a network connection.
 - It supports bidirectional communication.
 - It supports related and unrelated processes.

 3. SOCKET() SYSTEM CALL
 ------------------------
 - socket() creates a communication endpoint.
 - It returns a socket file descriptor on success.
 - It returns -1 if an error occurs.

 Syntax:

      int socket(int domain, int type, int protocol);

 Arguments:

 - domain:
   Specifies the communication address family.

 - type:
   Specifies the communication type.

 - protocol:
   Specifies the protocol.
   0 selects the default protocol for the given domain and type.

 4. AF_UNIX
 -----------
 - AF_UNIX specifies the Unix Domain Socket address family.
 - It is used for communication between processes on the same
   machine.
 - AF_LOCAL is another name for AF_UNIX.

 5. SOCK_STREAM
 ---------------
 - SOCK_STREAM provides connection-oriented communication.
 - It provides a reliable and ordered byte stream.
 - It supports bidirectional data transfer.
 - It does not preserve individual message boundaries.

 6. FILE DESCRIPTOR
 -------------------
 - A file descriptor is a non-negative integer used to identify
   an open resource in a process.
 - socket() returns a file descriptor.
 - The descriptor is used in subsequent socket operations.

 Standard file descriptors:

      0 - STDIN  (Standard Input)
      1 - STDOUT (Standard Output)
      2 - STDERR (Standard Error)

 - The first available file descriptor is normally 3.
 - socket() returns the lowest available file descriptor.
 - The returned descriptor is not always 3.

 7. SOCKET CREATION
 -------------------
 - socket(AF_UNIX, SOCK_STREAM, 0) creates a Unix Domain
   Stream Socket.
 - The socket exists in the kernel after creation.
 - At this stage, it is not associated with a pathname.
 - It is not yet listening for client connections.
 - bind(), listen() and accept() are required for the
   subsequent server operations.

 8. ERROR HANDLING
 ------------------
 - socket() returns -1 when creation fails.
 - perror() displays the error message.
 - Always check the return value of socket().

 9. CLOSE SOCKET
 ----------------
 - close() releases the socket file descriptor.
 - It prevents file descriptor leaks.
 - The socket should be closed when it is no longer required.

 10. IMPORTANT HEADER FILES
 ---------------------------
 - <stdio.h>       : printf(), perror()
 - <stdlib.h>      : General utility functions
 - <sys/socket.h>  : socket() and socket constants
 - <sys/un.h>      : Unix Domain Socket definitions
 - <unistd.h>      : close()

 11. IMPORTANT DIFFERENCE
 -------------------------
 - Creating a socket does not establish a connection.
 - socket() creates the communication endpoint.
 - bind() assigns an address to the socket.
 - listen() prepares the server to accept connections.
 - accept() accepts a client connection.

 ============================================================================
                    END OF PRACTICAL 01 NOTES
 ============================================================================
*/
/*Output:
Unix Domain Socket created successfully!
Server Socket FD: 3
Socket closed successfully.
*/
