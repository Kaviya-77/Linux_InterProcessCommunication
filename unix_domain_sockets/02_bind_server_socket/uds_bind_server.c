#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "/tmp/uds_bind_socket"

int main()
{
    int server_fd;
    struct sockaddr_un server_addr;

    // Create Unix Domain Socket
    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        return 1;
    }

    printf("Socket created successfully!\n");

    // Remove an existing socket file, if present
    unlink(SOCKET_PATH);

    // Configure socket address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, SOCKET_PATH);

    // Bind socket to the pathname
    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) == -1)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    printf("Socket bound successfully!\n");
    printf("Socket path: %s\n", SOCKET_PATH);

    close(server_fd);
    unlink(SOCKET_PATH);

    printf("Socket closed and pathname removed.\n");

    return 0;
}
/*
Output:
Socket created successfully!
Socket bound successfully!
Socket path: /tmp/uds_bind_socket
Socket closed and pathname removed.
*/