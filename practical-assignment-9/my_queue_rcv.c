#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_KEY 0x5678

struct message {
    long mtype;
    int number;
};

int main() {
    int msgid = msgget(MSG_KEY, 0666);

    if (msgid == -1) {
        perror("msgget");
        return 1;
    }

    struct message msg;

    while (1) {
        if (msgrcv(msgid, &msg, sizeof(msg.number), 0, 0) == -1) {
            perror("msgrcv");
            return 1;
        }

        if (msg.mtype == 2) {
            printf("Receiving completed\n");
            break;
        }

        printf("Received: %d, square: %d\n",
               msg.number, msg.number * msg.number);
    }

    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        return 1;
    }

    return 0;
}
