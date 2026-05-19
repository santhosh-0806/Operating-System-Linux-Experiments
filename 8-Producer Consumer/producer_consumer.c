#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_ITEMS   10

int buffer[BUFFER_SIZE];
int in = 0, out = 0;

sem_t empty;   /* Counts empty slots */
sem_t full;    /* Counts full slots  */
pthread_mutex_t mutex;

void *producer(void *arg) {
    for (int item = 1; item <= NUM_ITEMS; item++) {
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        buffer[in] = item;
        printf("[Producer] Produced item %2d -> buffer[%d]\n", item, in);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&full);

        usleep(100000); /* 100ms */
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        int item = buffer[out];
        printf("[Consumer] Consumed item %2d <- buffer[%d]\n", item, out);
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);

        usleep(150000); /* 150ms */
    }
    return NULL;
}

int main() {
    pthread_t prod_thread, cons_thread;

    printf("===== Producer-Consumer Problem =====\n");
    printf("Buffer Size : %d\n", BUFFER_SIZE);
    printf("Items       : %d\n\n", NUM_ITEMS);

    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full,  0, 0);
    pthread_mutex_init(&mutex, NULL);

    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("\nAll items produced and consumed successfully.\n");
    return 0;
}
