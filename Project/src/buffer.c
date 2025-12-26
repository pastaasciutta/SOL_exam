#include "buffer.h"
#include <stdlib.h>
#include <stdio.h>

// Inizializza la struttura Data Mutex allocando buffer di dimensione capacity
void data_init(data_mutex *data, int capacity) {
    data->capacity = capacity;
    data->size = 0;
    data->buffer = malloc(capacity * sizeof(int));
    if (data->buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    pthread_mutex_init(&data->mutex, NULL);
    pthread_cond_init(&data->not_empty, NULL);
    pthread_cond_init(&data->not_full, NULL);
}

void data_destroy(data_mutex *data) {
    free(data->buffer);
    pthread_mutex_destroy(&data->mutex);
    pthread_cond_destroy(&data->not_empty);
    pthread_cond_destroy(&data->not_full);
}

void writers_init(writers_mutex *writers) {
    writers->bufferOccupied = false;
    writers->HighWriters_counter = 0;
    pthread_mutex_init(&writers->mutex, NULL);
    pthread_cond_init(&writers->no_HighWriters, NULL);
}

void writers_destroy(writers_mutex *writers) {
    pthread_mutex_destroy(&writers->mutex);
    pthread_cond_destroy(&writers->no_HighWriters);
}

//codice scritto in classe
void pop(data_mutex *data, int *item) {
    pthread_mutex_lock(&data->mutex);
    while (data->size == 0)
        pthread_cond_wait(&data->not_empty, &data->mutex);
    *item = data->buffer[--data->size];
    pthread_cond_signal(&data->not_full);
    pthread_mutex_unlock(&data->mutex);
}

void push_high(writers_mutex *writers, data_mutex *data, int item) {
    pthread_mutex_lock(&writers->mutex);
    writers->HighWriters_counter++;
    pthread_mutex_unlock(&writers->mutex);

    pthread_mutex_lock(&data->mutex);
    while (data->size == data->capacity)
        pthread_cond_wait(&data->not_full, &data->mutex);
    data->buffer[data->size++] = item;
    pthread_cond_signal(&data->not_empty);
    pthread_mutex_unlock(&data->mutex);

    pthread_mutex_lock(&writers->mutex);
    writers->HighWriters_counter--;
    if (writers->HighWriters_counter == 0)
        pthread_cond_broadcast(&writers->no_HighWriters);
    pthread_mutex_unlock(&writers->mutex);
}

void push_low(writers_mutex *writers, data_mutex *data, int item) {
    pthread_mutex_lock(&writers->mutex);
    // aggiunta variabile bool bufferOccupied per evitare che piu di 1 low writer alla volta tenti di acquisire la lock del buffer
    while (writers->HighWriters_counter > 0 && writers->bufferOccupied)
        pthread_cond_wait(&writers->no_HighWriters, &writers->mutex);
    writers->bufferOccupied = true;
    pthread_mutex_unlock(&writers->mutex);

    pthread_mutex_lock(&data->mutex);
    while (data->size == data->capacity)
        pthread_cond_wait(&data->not_full, &data->mutex);
    data->buffer[data->size++] = item;
    pthread_cond_signal(&data->not_empty);
    pthread_mutex_unlock(&data->mutex);

    //aggiunto questo pezzo di codice per resesttare bufferOccupied
    pthread_mutex_lock(&writers->mutex);
    writers->bufferOccupied = false;
    pthread_mutex_unlock(&writers->mutex);
}