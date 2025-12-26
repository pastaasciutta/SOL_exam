#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "queue.h"
#include "barrier.h"
#include "worker.h"


int *array, N, P;
Queue q;

int main(int argc, char *argv[]) {

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <array_size> <num_threads>\\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    if ((N = atoi(argv[1])) <= 0 || (P = atoi(argv[2])) <= 0) {
        fprintf(stderr, "Invalid arguments. Both array size and number of threads must be positive integers.\n");
        exit(EXIT_FAILURE);
    }
    
    if (P < 1) P = 1;

    array = malloc(N * sizeof(int));

    if (!array) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    unsigned int seed = time(NULL);

    for (int i = 0; i < N; i++)
        array[i] = rand_r(&seed) % 1000;

    printf("Array iniziale:\n");
    for (int i = 0; i < N; i++) 
        printf("%d ", array[i]);
    printf("\n");

    queue_init(&q, P);
    barrier_init(P);

    pthread_t threads[P];

    for (long i = 0; i < P; i++)
        pthread_create(&threads[i], NULL, worker_func, (void *)i);

    for (int i = 0; i < P; i++)
        pthread_join(threads[i], NULL);

    barrier_destroy();
    queue_destroy(&q);

    printf("\nArray ordinato:\n");
    for (int i = 0; i < N; i++) 
        printf("%d ", array[i]);
    printf("\n");

    free(array);
    return 0;
}
