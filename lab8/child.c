#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char **argv) {
    printf("Child process: PID = %d, exit.\n", getpid());
    exit(0);
}
