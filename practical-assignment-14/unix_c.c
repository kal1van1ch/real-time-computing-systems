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
