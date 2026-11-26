#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>


#define WAIT_TIME 1


pthread_mutex_t mutex;
pthread_cond_t evenCond;
pthread_cond_t oddCond;
int randNum = 0;
int evenReady = 0;
int oddReady = 0;


void *genNum(void *arg);
void *squareOfNumber(void *arg);
void *cubeOfNumber(void *arg);


int main() {
	if (pthread_mutex_init(&mutex, NULL) != 0) {
		perror("Mutex create error\n");
		return -1;
	}

	if (pthread_cond_init(&evenCond, NULL) != 0) {
		pthread_mutex_destroy(&mutex);
		perror("Even cond create error\n");
		return -1;
	}

	if (pthread_cond_init(&oddCond, NULL) != 0) {
		pthread_mutex_destroy(&mutex);
		pthread_cond_destroy(&evenCond);
		perror("Odd cond create error\n");
		return -1;
	}

	pthread_t t1;
	pthread_t t2;
	pthread_t t3;

	pthread_create(&t1, NULL, genNum, NULL);
	pthread_create(&t2, NULL, squareOfNumber, NULL);
	pthread_create(&t3, NULL, cubeOfNumber, NULL);

	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	pthread_join(t3, NULL);

	pthread_mutex_destroy(&mutex);
	pthread_cond_destroy(&evenCond);
	pthread_cond_destroy(&oddCond);

	return 0;
}


void *genNum(void *arg) {
	srand(time(NULL));

	while (1) {
		pthread_mutex_lock(&mutex);

		randNum = rand() % 10;

		if (randNum % 2 == 0) {
			evenReady = 1;
			pthread_cond_signal(&evenCond);
		}
		else {
			oddReady = 1;
			pthread_cond_signal(&oddCond);
		}
		pthread_mutex_unlock(&mutex);

		sleep(WAIT_TIME);
	}
	return NULL;
}


void *squareOfNumber(void *arg) {
	while (1) {
		pthread_mutex_lock(&mutex);

		while (!evenReady) {
			pthread_cond_wait(&evenCond, &mutex);
		}

		evenReady = 0;
		int answer = randNum * randNum;
		printf("Second thread write square of a number %d: %d\n", randNum, answer);

		pthread_mutex_unlock(&mutex);
	}
	return NULL;
}


void *cubeOfNumber(void *arg) {
	while (1) {
		pthread_mutex_lock(&mutex);

		while (!oddReady) {
			pthread_cond_wait(&oddCond, &mutex);
		}

		oddReady = 0;
		int answer = randNum * randNum * randNum;
		printf("Third thread write cube of a number %d: %d\n", randNum, answer);

		pthread_mutex_unlock(&mutex);
	}
	return NULL;
}
