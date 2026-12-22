
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "/tmp/uds_accept_socket"

int main()
{
    int client_fd;
    struct sockaddr_un server_addr;

    // Create Unix Domain Socket
    client_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (client_fd == -1)
    {
        perror("socket");
        return 1;
    }

    printf("Client socket created successfully!\n");

    // Configure server address //- Client: This is the address of the server I want to reach.
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, SOCKET_PATH);

    // Connect to server
    if (connect(client_fd, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) == -1)
    {
        perror("connect");
        close(client_fd);
        return 1;
    }

    printf("Connected to server successfully!\n");

    close(client_fd);

    return 0;
}
/*
Output:
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/unix_domain_sockets/04_accept_client$ ./uds_accept_server
Server socket created successfully!
Server socket bound successfully!
Server is listening...
Client connected successfully!
Listening socket FD : 3
Client socket FD    : 4
Server sockets closed successfully!
*/