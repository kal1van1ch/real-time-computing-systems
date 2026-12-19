#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>


#define SOCKET_PATH "my_socket"


int main() {
    int server = socket(AF_UNIX, SOCK_STREAM, 0);

    struct sockaddr_un addr = {0};

    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    unlink(SOCKET_PATH);

    bind(server, (struct sockaddr *)&addr, sizeof(addr));

    listen(server, 5);

    printf("Waiting for client...\n");

    int client = accept(server, NULL, NULL);

    printf("Client connected\n");

    char buffer[1024];
    int n;

    while ((n = recv(client, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[n] = '\0';

        printf("Client: %s", buffer);

        char response[] = "Message received\n";

        send(client, response, strlen(response), 0);
    }

    close(client);
    close(server);

    unlink(SOCKET_PATH);

    return 0;
}
