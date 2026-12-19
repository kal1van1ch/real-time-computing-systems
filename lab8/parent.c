#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CHLD_PROC_NUM 10

volatile sig_atomic_t child_exited = 0;

void child_exit_handler(int sig) {
    (void)sig;
    child_exited = 1;
}

void reap_children(void) {
    pid_t ret;
    int status;

    while ((ret = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) {
            printf(
                "Child process %d exited with code %d\n",
                ret,
                WEXITSTATUS(status)
            );
        } else if (WIFSIGNALED(status)) {
            printf(
                "Child process %d terminated by signal %d\n",
                ret,
                WTERMSIG(status)
            );
        }
    }
}

int main(int argc, char **argv) {
    pid_t pid[MAX_CHLD_PROC_NUM];

    struct sigaction sa = {0};
    sa.sa_handler = child_exit_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_NOCLDSTOP;

    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    // Создание десяти дочерних процессов
    for (int i = 0; i < MAX_CHLD_PROC_NUM; i++) {
        if ((pid[i] = fork()) == 0) {
            execl("./child", "child", (char *)NULL);

            perror("execl");
            _exit(1);
        }

        if (pid[i] < 0) {
            perror("fork");
            return 1;
        }
    }

    // Родитель продолжает выполнение
    while (1) {
        if (child_exited) {
            child_exited = 0;
            reap_children();
        }

        printf("Parent process is running\n");
        sleep(2);
    }

    return 0;
}
