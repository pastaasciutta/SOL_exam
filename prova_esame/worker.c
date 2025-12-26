#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include "queue.h"
#include "barrier.h"

extern int *array;
extern Queue q;
extern int P, N;

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void merge(int start1, int end1, int start2, int end2) {
    int size1 = end1 - start1 + 1;
    int size2 = end2 - start2 + 1;
    int *temp = malloc((size1 + size2) * sizeof(int));
    int i = start1, j = start2, k = 0;

    while (i <= end1 && j <= end2)
        temp[k++] = (array[i] < array[j]) ? array[i++] : array[j++];
    while (i <= end1) temp[k++] = array[i++];
    while (j <= end2) temp[k++] = array[j++];

    for (i = start1, k = 0; i <= end2; i++, k++)
        array[i] = temp[k];

    free(temp);
}

void *worker_func(void *arg) {
    long id = (long)arg;

    // Worker 0: partiziona array e inserisce task nella coda
    if (id == 0) {
        int partition_size = N / P;
        for (int i = 0; i < P; i++) {
            Task t;
            t.start = i * partition_size;
            t.end = (i == P - 1) ? N - 1 : t.start + partition_size - 1;
            queue_push(&q, t);
        }
    }

    // Fase di ordinamento
    while (!queue_is_empty(&q)) {
        Task t = queue_pop(&q);
        qsort(array + t.start, t.end - t.start + 1, sizeof(int), compare);
    }

    barrier_wait(); // sincronizzazione fine ordinamento

    // Fase di merge
    int step = 1;
    while ((P / step) >= 1) {
        if (id < P / (step * 2)) {
            int start1 = id * (N / (P / step));
            int end1   = start1 + (N / (P / step)) / 2 - 1;
            int start2 = end1 + 1;
            int end2   = start2 + (N / (P / step)) / 2 - 1;
            if (end2 >= N) end2 = N - 1;
            merge(start1, end1, start2, end2);
        }
        barrier_wait();
        step = step* 2;
    }

    return NULL;
}