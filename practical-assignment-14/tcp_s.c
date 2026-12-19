#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>


#define PORT 8080


int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr = {0};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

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

    return 0;
}
