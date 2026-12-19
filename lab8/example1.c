#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>


int main(int argc, char **argv) {
    pid_t pid = fork();

    // Дочерний процесс, PID равен 0, ШАГ 5
    if (pid == 0) {
        // exec-функции вызываются для запуска исполняемой программы
        printf("child process: PID = %d\n", getpid());
        proc_child();
        exit(0);
    }

    // Родительский процесс, PID > 0, ШАГ 4
    // Родительский процесс продолжается
    printf("родительский процесс: PID = %d\n", getpid());
    proc_parent();
    exit(0);
}
