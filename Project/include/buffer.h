#ifndef BUFFER_H
#define BUFFER_H
#include <pthread.h>
#include <stdbool.h>

typedef struct {
    int capacity;
    int size;
    int *buffer;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} data_mutex;

typedef struct {
    bool bufferOccupied;
    int HighWriters_counter;
    pthread_mutex_t mutex;
    pthread_cond_t no_HighWriters;
} writers_mutex; 
// avrei dovuto scrivere producers invece di writers, ma per 'compatibilità' con il codice scritto all'esame lascio cosi

void data_init(data_mutex *data, int capacity);
void data_destroy(data_mutex *data);

void writers_init(writers_mutex *writers);
void writers_destroy(writers_mutex *writers);

void pop(data_mutex *data, int *item);

void push_high(writers_mutex *writers, data_mutex *data, int item);
void push_low(writers_mutex *writers, data_mutex *data, int item);

#endif // BUFFER_H