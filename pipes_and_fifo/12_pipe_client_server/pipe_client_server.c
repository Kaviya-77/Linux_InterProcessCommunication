#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main()
{
    int client_to_server[2];
    int server_to_client[2];

    char request[] = "Hello Server!";
    char response[] = "Hello Client!";

    char buffer[100];

    // Create two pipes
    if (pipe(client_to_server) == -1 ||
        pipe(server_to_client) == -1)
    {
        perror("pipe failed");
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1)
    {
        perror("fork failed");
        return 1;
    }

    if (pid == 0)
    {
        // Server Process (Child)

        close(client_to_server[1]);
        close(server_to_client[0]);

        ssize_t bytes_read = read(
            client_to_server[0],
            buffer,
            sizeof(buffer) - 1
        );

        if (bytes_read == -1)
        {
            perror("server read failed");
            exit(1);
        }

        buffer[bytes_read] = '\0';

        printf("Server: Received request: %s\n", buffer);

        write(
            server_to_client[1],
            response,
            strlen(response)
        );

        printf("Server: Response sent to client.\n");

        close(client_to_server[0]);
        close(server_to_client[1]);
    }
    else
    {
        // Client Process (Parent)

        close(client_to_server[0]);
        close(server_to_client[1]);

        write(
            client_to_server[1],
            request,
            strlen(request)
        );

        printf("Client: Request sent to server.\n");

        close(client_to_server[1]);

        ssize_t bytes_read = read(
            server_to_client[0],
            buffer,
            sizeof(buffer) - 1
        );

        if (bytes_read == -1)
        {
            perror("client read failed");
            close(server_to_client[0]);
            wait(NULL);
            return 1;
        }

        buffer[bytes_read] = '\0';

        printf("Client: Received response: %s\n", buffer);

        close(server_to_client[0]);

        wait(NULL);
    }

    return 0;
}
/*
 * Pipe-Based Client-Server Communication:
 *
 * - Client and server communicate using two pipes.
 * - First pipe: Client sends request to server.
 * - Second pipe: Server sends response to client.
 * - fork() creates the server child process.
 * - read() receives data from a pipe.
 * - write() sends data through a pipe.
 * - close() releases unused file descriptors.
 * - wait() waits for the child process to finish.
 */

 /*
 Output:
Client: Request sent to server.
Server: Received request: Hello Server!
Server: Response sent to client.
Client: Received response: Hello Client!
 */