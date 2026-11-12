#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_KEY 0x1234

int main() {
    int shmid = shmget(SHM_KEY, sizeof(int), 0666);

    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    int *shared = shmat(shmid, NULL, SHM_RDONLY);

    if (shared == (void *)-1) {
        perror("shmat");
        return 1;
    }

    int number = *shared;

    printf("Reader: received number %d\n", number);
    printf("Reader: square = %d\n", number * number);

    if (shmdt(shared) == -1) {
        perror("shmdt");
        return 1;
    }

    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        return 1;
    }

    return 0;
}
