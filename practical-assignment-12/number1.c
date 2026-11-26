#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>


#define MAX_ELEMS 30


void *f_write(void *arg);
void *f_read(void *arg);


int *arr;
int mes_count = 0;
int ids[3] = {1, 2, 3};
pthread_mutex_t mutex;
int can_read = 1;
int check;


int main()  {
    arr = malloc(MAX_ELEMS * sizeof(int));
    if (arr == NULL) {
        perror("malloc");
        return -1;
    }

    check = pthread_mutex_init(&mutex, NULL);
    if (check) {
        fprintf(stderr, "pthread_mutex_init");
        free(arr);
        arr = NULL;
        return -1;
    }

    pthread_t th1;
    pthread_t th2;
    pthread_t th3;
    pthread_t th4;

    pthread_create(&th1, NULL, f_write, &ids[0]);
    pthread_create(&th2, NULL, f_write, &ids[1]);
    pthread_create(&th3, NULL, f_write, &ids[2]);
    pthread_create(&th4, NULL, f_read, NULL);

    pthread_join(th1, NULL);
    pthread_join(th2, NULL);
    pthread_join(th3, NULL);

    pthread_mutex_lock(&mutex);
    can_read = 0;
    pthread_mutex_unlock(&mutex);

    pthread_join(th4, NULL);

    pthread_mutex_destroy(&mutex);
    free(arr);
    arr = NULL;

    printf("main thread\n");

    return 0;
}


void *f_write(void *arg) {
    int id = *(int *)arg;

    for (int i = 0; i < 10; i++) {
        pthread_mutex_lock(&mutex);

        if (mes_count < MAX_ELEMS) {
            printf("Write value %d\n", id);
            *(arr + mes_count) = id;
            mes_count++;
        }

        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return NULL;
}


void *f_read(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);

        if (can_read == 0 && mes_count == 0) {
            pthread_mutex_unlock(&mutex);
            return NULL;
        }

        if (mes_count > 0) {
            printf("Read value %d\n", *(arr + mes_count - 1));
            *(arr + mes_count - 1) = 0;
            mes_count--;
        }

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

