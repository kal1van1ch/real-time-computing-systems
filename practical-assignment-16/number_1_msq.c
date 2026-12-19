#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <errno.h>


#define CAPACITY 10
#define MSG_SIZE 80
#define MESSAGES 10


typedef struct {
    char data[CAPACITY][MSG_SIZE + 1];
    int head;
    int tail;
    int dropped;
    int waiting_put;
    int waiting_get;
    sem_t slots;
    sem_t items;
    pthread_mutex_t mutex;
} queue;


queue q;


void mymsginit(queue *q);
void mymsgdrop(queue *q);
void mymsgdestroy(queue *q);
int mymsgput(queue *q, char *msg);
int mymsgget(queue *q, char *buf, size_t bufsize);
void *producer(void *arg);
void *consumer(void *arg);


int main(void) {
    pthread_t producers[2];
    pthread_t consumers[2];

    int ids[] = {1, 2};

    mymsginit(&q);

    for (int i = 0; i < 2; i++) {
        pthread_create(&producers[i], NULL, producer, &ids[i]);
        pthread_create(&consumers[i], NULL, consumer, &ids[i]);
    }

    for (int i = 0; i < 2; i++)
        pthread_join(producers[i], NULL);

    for (int i = 0; i < CAPACITY; i++) {
        while (sem_wait(&q.slots) == -1) {
            if (errno != EINTR)
                exit(EXIT_FAILURE);
        }
    }

    mymsgdrop(&q);

    for (int i = 0; i < 2; i++)
        pthread_join(consumers[i], NULL);

    mymsgdestroy(&q);

    return 0;
}


void mymsginit(queue *q) {
    q->head = 0;
    q->tail = 0;
    q->dropped = 0;
    q->waiting_put = 0;
    q->waiting_get = 0;

    sem_init(&q->slots, 0, CAPACITY);
    sem_init(&q->items, 0, 0);

    pthread_mutex_init(&q->mutex, NULL);
}


void mymsgdrop(queue *q) {
    pthread_mutex_lock(&q->mutex);

    if (!q->dropped) {
        q->dropped = 1;

        for (int i = 0; i < q->waiting_put; i++)
            sem_post(&q->slots);

        for (int i = 0; i < q->waiting_get; i++)
            sem_post(&q->items);
    }

    pthread_mutex_unlock(&q->mutex);
}


void mymsgdestroy(queue *q) {
    sem_destroy(&q->slots);
    sem_destroy(&q->items);

    pthread_mutex_destroy(&q->mutex);
}


int mymsgput(queue *q, char *msg) {
    pthread_mutex_lock(&q->mutex);

    if (q->dropped) {
        pthread_mutex_unlock(&q->mutex);
        return 0;
    }

    q->waiting_put++;

    pthread_mutex_unlock(&q->mutex);

    while (sem_wait(&q->slots) == -1) {
        if (errno != EINTR)
            exit(EXIT_FAILURE);
    }

    pthread_mutex_lock(&q->mutex);

    q->waiting_put--;

    if (q->dropped) {
        pthread_mutex_unlock(&q->mutex);
        return 0;
    }

    size_t len = strlen(msg);

    if (len > MSG_SIZE)
        len = MSG_SIZE;

    memcpy(q->data[q->tail], msg, len);
    q->data[q->tail][len] = '\0';

    q->tail = (q->tail + 1) % CAPACITY;

    sem_post(&q->items);

    pthread_mutex_unlock(&q->mutex);

    return (int)len;
}


int mymsgget(queue *q, char *buf, size_t bufsize) {
    pthread_mutex_lock(&q->mutex);

    if (q->dropped) {
        pthread_mutex_unlock(&q->mutex);
        return 0;
    }

    q->waiting_get++;

    pthread_mutex_unlock(&q->mutex);

    while (sem_wait(&q->items) == -1) {
        if (errno != EINTR)
            exit(EXIT_FAILURE);
    }

    pthread_mutex_lock(&q->mutex);

    q->waiting_get--;

    if (q->dropped) {
        pthread_mutex_unlock(&q->mutex);
        return 0;
    }

    size_t len = strlen(q->data[q->head]);

    if (bufsize == 0) {
        len = 0;
    } else {
        if (len >= bufsize)
            len = bufsize - 1;

        memcpy(buf, q->data[q->head], len);
        buf[len] = '\0';
    }

    q->head = (q->head + 1) % CAPACITY;

    sem_post(&q->slots);

    pthread_mutex_unlock(&q->mutex);

    return (int)len;
}


void *producer(void *arg) {
    int id = *(int *)arg;
    char msg[MSG_SIZE + 1];

    for (int i = 0; i < MESSAGES; i++) {
        snprintf(msg, sizeof(msg), "Producer %d: message %d", id, i + 1);

        if (mymsgput(&q, msg) == 0)
            break;

        printf("Sent: %s\n", msg);
    }

    return NULL;
}


void *consumer(void *arg) {
    int id = *(int *)arg;
    char buf[MSG_SIZE + 1];

    while (mymsgget(&q, buf, sizeof(buf)) > 0)
        printf("Consumer %d received: %s\n", id, buf);

    return NULL;
}
