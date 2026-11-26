#define WAIT_TIME_TO_EAT 5
#define TIME_TO_ADD_FOOD 1
#define EAT_BY_DAY 100
#define MAX_FOOD_IN_FEEDER 1000
#define THREADS_COUNT 6


#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include <stdatomic.h>
#include <string.h>


pthread_mutex_t mutex;
atomic_int isRunning = 1;
int feeder = MAX_FOOD_IN_FEEDER;
int count = 0;


void *hostCheckFood(void *arg);
void *catEat(void *arg);


int main() {
    if (pthread_mutex_init(&mutex, NULL)) {
        perror("Mutex create error\n");
        return -1;
    }

    pthread_t arr[THREADS_COUNT];
    int ids[THREADS_COUNT];

    pthread_t host;
    if (pthread_create(&host, NULL, hostCheckFood, NULL)) {
        pthread_mutex_destroy(&mutex);
        fprintf(stderr, "Thread create error\n");
        return -1;
    }
    arr[0] = host;
    count++;

    for (int i = 1; i < THREADS_COUNT; i++) {
        pthread_t th;
        ids[i] = i;
        if (pthread_create(&th, NULL, catEat, &ids[i])) {
            isRunning = 0;
            for (int j = 0; j < count; j++) {
                pthread_join(arr[j], NULL);
            }
            pthread_mutex_destroy(&mutex);
            fprintf(stderr, "Thread create error\n");
            return -1;
        }

        arr[i] = th;
        count++;
    }

    for (int i = 0; i < THREADS_COUNT; i++) {
        pthread_join(arr[i], NULL);
    }
    pthread_mutex_destroy(&mutex);

    return 0;
}


void *hostCheckFood(void *arg) {
    while (isRunning) {
        pthread_mutex_lock(&mutex);
        if (feeder > 100) {
            printf("Enough food: %d\n", feeder);
        }
        else {
            printf("Not enough food: %d. Add to %d\n", feeder, MAX_FOOD_IN_FEEDER);
            feeder = MAX_FOOD_IN_FEEDER;
        }
        pthread_mutex_unlock(&mutex);

        sleep(TIME_TO_ADD_FOOD);
    }

    return NULL;
}


void *catEat(void *arg) {
    int num = *(int *)arg;
    unsigned int seed = (unsigned int)time(NULL) + num;

    while (isRunning) {
        int sec = rand_r(&seed) % WAIT_TIME_TO_EAT + 1;
        sleep(sec);

        pthread_mutex_lock(&mutex);

	if (feeder > 0){
            feeder -= EAT_BY_DAY;
            printf("Cat number %d eat. Left %d food in feeder\n", num, feeder);
	}
	else {
	    printf("Cat number %d call host\n", num);
	}

        pthread_mutex_unlock(&mutex);

        sleep(WAIT_TIME_TO_EAT - sec);
    }

    return NULL;
}
