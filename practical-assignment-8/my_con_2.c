#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int to_child[2];
    int to_parent[2];
    int number = 5;

    pipe(to_child);
    pipe(to_parent);

    if (fork() == 0) {
        close(to_child[1]);
        close(to_parent[0]);

        read(to_child[0], &number, sizeof(number));
        number = number * 2;
        write(to_parent[1], &number, sizeof(number));

        close(to_child[0]);
        close(to_parent[1]);
    } else {
        close(to_child[0]);
        close(to_parent[1]);

        printf("Parent sent: %d\n", number);
        write(to_child[1], &number, sizeof(number));
        read(to_parent[0], &number, sizeof(number));
        printf("Parent received: %d\n", number);

        close(to_child[1]);
        close(to_parent[0]);
        wait(NULL);
    }
    return 0;
}
