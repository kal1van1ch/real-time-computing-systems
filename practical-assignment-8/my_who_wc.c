#include <stdio.h>
#include <unistd.h>

int main(void) {
    int fd[2];

    pipe(fd);
    if (fork() == 0) {
        dup2(fd[1], 1);
        close(fd[0]);
        close(fd[1]);
        execlp("who", "who", NULL);
        perror("who");
    } else {
        dup2(fd[0], 0);
        close(fd[0]);
        close(fd[1]);
        execlp("wc", "wc", "-l", NULL);
        perror("wc");
    }
    return 1;
}
