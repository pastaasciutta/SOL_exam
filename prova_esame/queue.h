#ifndef QUEUE_H
#define QUEUE_H

typedef struct {
    int start;
    int end;
} Task;

typedef struct {
    Task *buffer;
    int capacity;
    int size;
    int front;
    int rear;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} Queue;

void queue_init(Queue *q, int capacity);
void queue_destroy(Queue *q);
void queue_push(Queue *q, Task task);
Task queue_pop(Queue *q);
int queue_is_empty(Queue *q);

#endif