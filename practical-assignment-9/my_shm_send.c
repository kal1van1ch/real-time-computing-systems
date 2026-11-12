#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_KEY 0x1234

int main() {
    int shmid = shmget(SHM_KEY, sizeof(int), IPC_CREAT | 0666);

    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    int *shared = shmat(shmid, NULL, 0);

    if (shared == (void *)-1) {
        perror("shmat");
        return 1;
    }

    *shared = 7;

    printf("Writer: wrote number %d\n", *shared);

    if (shmdt(shared) == -1) {
        perror("shmdt");
        return 1;
    }

    return 0;
}
