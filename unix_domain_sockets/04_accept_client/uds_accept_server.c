
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "/tmp/uds_accept_socket"

int main()
{
    int server_fd, client_fd;
    struct sockaddr_un server_addr;

    // Create Unix Domain Socket
    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        return 1;
    }

    printf("Server socket created successfully!\n");

    // Remove an existing socket pathname, if present
    unlink(SOCKET_PATH);

    // Configure socket address   - Server: This is the address I want to use.
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, SOCKET_PATH);

    // Bind socket to pathname
    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) == -1)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    printf("Server socket bound successfully!\n");

    // Listen for client connections
    if (listen(server_fd, 5) == -1)
    {
        perror("listen");
        close(server_fd);
        unlink(SOCKET_PATH);
        return 1;
    }

    printf("Server is listening...\n");

    // Accept a client connection
    client_fd = accept(server_fd, NULL, NULL);

    if (client_fd == -1)
    {
        perror("accept");
        close(server_fd);
        unlink(SOCKET_PATH);
        return 1;
    }

    printf("Client connected successfully!\n");
    printf("Listening socket FD : %d\n", server_fd);
    printf("Client socket FD    : %d\n", client_fd);

    // Close client and server sockets
    close(client_fd);
    close(server_fd);

    // Remove socket pathname
    unlink(SOCKET_PATH);

    printf("Server sockets closed successfully!\n");

    return 0;
}

/*
 * ============================================================
 * UNIX DOMAIN SOCKETS - ACCEPT CLIENT (accept())
 * ============================================================
 *
 * 1. WHAT IS accept()?
 *
 * - accept() is a server-side system call.
 * - It accepts an incoming client connection.
 * - It blocks until a client connection is available
 *   when no connection is pending.
 *
 * Syntax:
 *
 * accept(server_fd, client_addr, addrlen);
 *
 *
 * 2. HOW DOES accept() WORK?
 *
 * - The server first creates a socket using socket().
 * - bind() assigns a pathname to the server socket.
 * - listen() marks the socket as passive and ready
 *   to accept incoming connection requests.
 * - accept() waits for a client connection.
 * - When a client connects, accept() returns a NEW
 *   socket file descriptor.
 *
 *
 * 3. WHY DOES accept() RETURN A NEW SOCKET FD?
 *
 * - The original server socket FD is the listening socket.
 * - It continues listening for new client connections.
 * - The newly returned FD is used to communicate
 *   with the connected client.
 *
 * Example:
 *
 * Listening socket FD : 3
 * Client socket FD    : 4
 *
 *
 * 4. WHAT IS BLOCKING BEHAVIOUR?
 *
 * - accept() is a blocking system call by default.
 * - If no client is connected, the server waits.
 * - Once a client connection becomes available,
 *   accept() returns the connected socket FD.
 *
 *
 * 5. FILE DESCRIPTOR ARGUMENTS
 *
 * server_fd:
 * - Listening socket FD created using socket().
 *
 * client_addr:
 * - Optional address structure to receive client details.
 * - Can be NULL if client address information is not needed.
 *
 * addrlen:
 * - Pointer to the size of the address structure.
 *
 *
 * 6. RETURN VALUE
 *
 * - Returns a new socket FD on success.
 * - Returns -1 on failure.
 *
 *
 * 7. DIFFERENCE BETWEEN LISTENING FD AND CLIENT FD
 *
 * Listening socket FD:
 * - Created using socket().
 * - Used for accepting incoming connections.
 * - Remains available for accepting other clients.
 *
 * Connected client FD:
 * - Returned by accept().
 * - Used for communication with a particular client.
 *
 *
 * 8. SOCKET CLEANUP
 *
 * - close(client_fd) closes the connected client socket.
 * - close(server_fd) closes the listening socket.
 * - unlink(SOCKET_PATH) removes the socket pathname.
 *
 *
 * 9. COMPLETE SERVER CONNECTION FLOW
 *
 * socket() -> bind() -> listen() -> accept()
 *
 * ============================================================
 */

