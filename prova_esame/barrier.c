#include <pthread.h>
#include "barrier.h"

static pthread_barrier_t barrier;

void barrier_init(int count) {
    pthread_barrier_init(&barrier, NULL, count);
}

void barrier_wait() {
    pthread_barrier_wait(&barrier);
}

void barrier_destroy() {
    pthread_barrier_destroy(&barrier);
}
