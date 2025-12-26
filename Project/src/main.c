#include "buffer.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

data_mutex data;
writers_mutex product;
int total_tasks;
int consumed = 0; // variabile condivisa per tenere traccia degli elementi consumati
// macro per evitare di inizializzare mutex a runtime
pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int id;
    int tasks_to_produce;
} ThreadArgs;

void random_sleep(unsigned int *seed) {
    int ms = rand_r(seed) % 11; // 0-10 ms
    // struttura dati usata per rappresentare un intervallo di tempo con precisione fino ai nanosecondi
    struct timespec ts = {0, ms * 1000000};
    nanosleep(&ts, NULL);
}

// fun passata ad ogni thread high worker 
void *producer_high(void *arg) {
    ThreadArgs *args = (ThreadArgs *)arg;
    int id = args->id;
    int tasks = args->tasks_to_produce;

    unsigned int seed = time(NULL) + id; 

    for (int i = 0; i < tasks; i++) {
        int item = rand_r(&seed) % 100;
        random_sleep(&seed);
        push_high(&product, &data, item);
        printf("[HIGH %d] Produced %d\n", id, item);
    }
    return NULL;
}

// fun passata ad ogni thread low worker 
void *producer_low(void *arg) {
    ThreadArgs *args = (ThreadArgs *)arg;
    int id = args->id;
    int tasks = args->tasks_to_produce;

    unsigned int seed = time(NULL) + id;

    for (int i = 0; i < tasks; i++) {
        int item = rand_r(&seed) % 100;
        random_sleep(&seed);
        push_low(&product, &data, item);
        printf("[LOW %d] Produced %d\n", id, item);
    }
    return NULL;
}

// fun passata ad ogni thread consumer
void *consumer(void *arg) {
    ThreadArgs *args = (ThreadArgs *)arg;
    int id = args->id;

    unsigned int seed = time(NULL) + id;
    
    while (1) {
        pthread_mutex_lock(&count_mutex);
        if (consumed >= total_tasks) {
            pthread_mutex_unlock(&count_mutex);
            break;
        }
        consumed++;
        pthread_mutex_unlock(&count_mutex);

        int item;
        pop(&data, &item);
        random_sleep(&seed);
        printf("[CONSUMER %d] Consumed %d\n", id, item);
    }
    return NULL;
}

int main(int argc, char *argv[]) {

    if (argc != 6) {
        fprintf(stderr, "Usage: %s <highWriters> <lowWriters> <consumers> <total_tasks> <buffer_size>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int high = atoi(argv[1]);
    int low = atoi(argv[2]);
    int consumers = atoi(argv[3]);
    total_tasks = atoi(argv[4]);
    int buffer_size = atoi(argv[5]);

    if (high <= 0 || low < 0 || consumers <= 0 || total_tasks <= 0 || buffer_size <= 0) {
        fprintf(stderr, "Error: All arguments must be positive integers.\n");
        exit(EXIT_FAILURE);
    }

    data_init(&data, buffer_size);
    writers_init(&product);

    pthread_t high_threads[high];
    pthread_t low_threads[low];
    pthread_t consumer_threads[consumers];
    ThreadArgs args[high + low + consumers];
    
    for (int i = 0; i < high; i++) {
        args[i].id = i + 1;
        args[i].tasks_to_produce = total_tasks / (high + low) + (i < total_tasks % (high + low) ? 1 : 0);
        pthread_create(&high_threads[i], NULL, producer_high, &args[i]);
    }
    for (int i = 0; i < low; i++) {
        args[high + i].id = high + i + 1;
        args[high + i].tasks_to_produce = total_tasks / (high + low) + ((i + high) < total_tasks % (high + low) ? 1 : 0);
        pthread_create(&low_threads[i], NULL, producer_low, &args[high + i]);
    }
    for (int i = 0; i < consumers; i++) {
        args[high + low + i].id = high + low + i + 1;
        args[high + low + i].tasks_to_produce = 0;
        pthread_create(&consumer_threads[i], NULL, consumer, &args[high + low + i]);
    }

    for (int i = 0; i < high; i++) pthread_join(high_threads[i], NULL);
    for (int i = 0; i < low; i++) pthread_join(low_threads[i], NULL);
    for (int i = 0; i < consumers; i++) pthread_join(consumer_threads[i], NULL);

    data_destroy(&data);
    writers_destroy(&product);
    pthread_mutex_destroy(&count_mutex);

    return 0;
}