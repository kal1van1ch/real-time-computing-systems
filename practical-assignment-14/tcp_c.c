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

    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    if (connect(server, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        close(server);
        return 1;
    }

    printf("Connected to server\n");

    char buffer[1024];
    int n;

    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        send(server, buffer, strlen(buffer), 0);

        n = recv(server, buffer, sizeof(buffer) - 1, 0);

        if (n <= 0) {
            break;
        }

        buffer[n] = '\0';

        printf("Server: %s", buffer);
    }

    close(server);

    return 0;
}
