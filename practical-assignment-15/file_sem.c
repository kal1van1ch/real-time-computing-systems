#define COUNT 5


#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>


sem_t sem_a;
sem_t sem_b;
sem_t sem_c;
sem_t sem_module;


void *make_a(void *arg);
void *make_b(void *arg);
void *make_c(void *arg);
void *make_module(void *arg);
void *make_product(void *arg);


int main() {
    pthread_t threads[5];

    sem_init(&sem_a, 0, 0);
    sem_init(&sem_b, 0, 0);
    sem_init(&sem_c, 0, 0);
    sem_init(&sem_module, 0, 0);

    pthread_create(&threads[0], NULL, make_a, NULL);
    pthread_create(&threads[1], NULL, make_b, NULL);
    pthread_create(&threads[2], NULL, make_c, NULL);
    pthread_create(&threads[3], NULL, make_module, NULL);
    pthread_create(&threads[4], NULL, make_product, NULL);

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&sem_a);
    sem_destroy(&sem_b);
    sem_destroy(&sem_c);
    sem_destroy(&sem_module);

    return 0;
}


void *make_a(void *arg) {
    for (int i = 1; i <= COUNT; i++) {
        sleep(1);
        printf("Изготовлена деталь A №%d\n", i);
        sem_post(&sem_a);
    }

    return NULL;
}


void *make_b(void *arg) {
    for (int i = 1; i <= COUNT; i++) {
        sleep(2);
        printf("Изготовлена деталь B №%d\n", i);
        sem_post(&sem_b);
    }

    return NULL;
}


void *make_c(void *arg) {
    for (int i = 1; i <= COUNT; i++) {
        sleep(3);
        printf("Изготовлена деталь C №%d\n", i);
        sem_post(&sem_c);
    }

    return NULL;
}


void *make_module(void *arg) {
    for (int i = 1; i <= COUNT; i++) {
        sem_wait(&sem_a);
        sem_wait(&sem_b);

        printf("Собран модуль №%d (A + B)\n", i);
        sem_post(&sem_module);
    }

    return NULL;
}


void *make_product(void *arg) {
    for (int i = 1; i <= COUNT; i++) {
        sem_wait(&sem_module);
        sem_wait(&sem_c);

        printf("Готовое изделие №%d (Модуль + C)\n", i);
    }

    return NULL;
}
