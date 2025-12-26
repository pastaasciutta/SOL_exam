#include <stdlib.h>
#include <pthread.h>
#include "queue.h"

void queue_init(Queue *q, int capacity) {
    q->capacity = capacity;
    q->size = q->front = q->rear = 0;
    q->buffer = malloc(capacity * sizeof(Task));
    pthread_mutex_init(&q->mutex, NULL);
    pthread_cond_init(&q->not_empty, NULL);
    pthread_cond_init(&q->not_full, NULL);
}

void queue_destroy(Queue *q) {
    free(q->buffer);
    pthread_mutex_destroy(&q->mutex);
    pthread_cond_destroy(&q->not_empty);
    pthread_cond_destroy(&q->not_full);
}

void queue_push(Queue *q, Task task) {
    pthread_mutex_lock(&q->mutex);
    while (q->size == q->capacity)
        pthread_cond_wait(&q->not_full, &q->mutex);
    q->buffer[q->rear] = task;
    q->rear = (q->rear + 1) % q->capacity;
    q->size++;
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mutex);
}

Task queue_pop(Queue *q) {
    pthread_mutex_lock(&q->mutex);
    while (q->size == 0)
        pthread_cond_wait(&q->not_empty, &q->mutex);
    Task task = q->buffer[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->size--;
    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->mutex);
    return task;
}

int queue_is_empty(Queue *q) {
    pthread_mutex_lock(&q->mutex);
    int empty = (q->size == 0);
    pthread_mutex_unlock(&q->mutex);
    return empty;
}
