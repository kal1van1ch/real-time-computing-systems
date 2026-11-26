
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_HANDLER_THREADS 3
#define NUM_REQUESTS 600

pthread_mutex_t request_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t cond_mutex = PTHREAD_MUTEX_INITIALIZER;

pthread_cond_t got_request = PTHREAD_COND_INITIALIZER;

int num_requests = 0;
int available_requests = 0;
int finished = 0;

struct request {
    int number;
    struct request *next;
};

struct request *requests = NULL;
struct request *last_request = NULL;


void add_request(int request_num) {
    struct request *a_request = malloc(sizeof(struct request));

    if (a_request == NULL) {
        fprintf(stderr, "add_request: out of memory\n");
        exit(1);
    }

    a_request->number = request_num;
    a_request->next = NULL;

    pthread_mutex_lock(&request_mutex);

    if (num_requests == 0) {
        requests = a_request;
        last_request = a_request;
    } else {
        last_request->next = a_request;
        last_request = a_request;
    }

    num_requests++;

    pthread_mutex_unlock(&request_mutex);

    pthread_mutex_lock(&cond_mutex);

    available_requests++;
    pthread_cond_signal(&got_request);

    pthread_mutex_unlock(&cond_mutex);
}


struct request *get_request(void) {
    struct request *a_request;

    pthread_mutex_lock(&request_mutex);

    if (num_requests > 0) {
        a_request = requests;
        requests = a_request->next;

        if (requests == NULL) {
            last_request = NULL;
        }

        num_requests--;
    } else {
        a_request = NULL;
    }

    pthread_mutex_unlock(&request_mutex);

    return a_request;
}


void handle_request(struct request *a_request, int thread_id) {
    if (a_request != NULL) {
        printf("Thread '%d' handled request '%d'\n",
               thread_id, a_request->number);

        fflush(stdout);
    }
}


void *handle_requests_loop(void *data) {
    int thread_id = *(int *)data;

    while (1) {
        pthread_mutex_lock(&cond_mutex);

        while (available_requests == 0 && !finished) {
            pthread_cond_wait(&got_request, &cond_mutex);
        }

        if (available_requests == 0 && finished) {
            pthread_mutex_unlock(&cond_mutex);
            return NULL;
        }

        available_requests--;

        pthread_mutex_unlock(&cond_mutex);

        struct request *a_request = get_request();

        if (a_request != NULL) {
            handle_request(a_request, thread_id);
            free(a_request);
        }
    }

    return NULL;
}


int main(void) {
    int thr_id[NUM_HANDLER_THREADS];
    pthread_t p_threads[NUM_HANDLER_THREADS];
    struct timespec delay;

    for (int i = 0; i < NUM_HANDLER_THREADS; i++) {
        thr_id[i] = i;

        pthread_create(
            &p_threads[i],
            NULL,
            handle_requests_loop,
            &thr_id[i]
        );
    }

    sleep(3);

    for (int i = 0; i < NUM_REQUESTS; i++) {
        add_request(i);

        if (rand() > 3 * (RAND_MAX / 4)) {
            delay.tv_sec = 0;
            delay.tv_nsec = 10;

            nanosleep(&delay, NULL);
        }
    }

    pthread_mutex_lock(&cond_mutex);

    finished = 1;
    pthread_cond_broadcast(&got_request);

    pthread_mutex_unlock(&cond_mutex);

    for (int i = 0; i < NUM_HANDLER_THREADS; i++) {
        pthread_join(p_threads[i], NULL);
    }

    pthread_cond_destroy(&got_request);
    pthread_mutex_destroy(&cond_mutex);
    pthread_mutex_destroy(&request_mutex);

    printf("Glory, we are done.\n");

    return 0;
}
