#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_KEY 0x5678

struct message {
    long mtype;
    int number;
};

int main() {
    int msgid = msgget(MSG_KEY, IPC_CREAT | 0666);

    if (msgid == -1) {
        perror("msgget");
        return 1;
    }

    struct message msg;
    msg.mtype = 1;

    for (int i = 1; i <= 5; i++) {
        msg.number = i;

        if (msgsnd(msgid, &msg, sizeof(msg.number), 0) == -1) {
            perror("msgsend");
            return 1;
        }

        printf("Sent number: %d\n", msg.number);
    }

    msg.mtype = 2;
    msg.number = 0;

    if (msgsnd(msgid, &msg, sizeof(msg.number), 0) == -1) {
        perror("msgsend");
        return 1;
    }

    printf("All numbers sent\n");

    return 0;
}
