#ifndef MATMACROS_H
#define MATMACROS_H

#include <stdio.h>
#include <stdlib.h>

#define CHECK_PTR_EXIT(ptr, msg) \
    do { \
        if ((ptr) == NULL) { \
            perror(msg); \
            exit(EXIT_FAILURE); \
        } \
    } while(0)

#define ELEM(M, i, j)  (M)[(i) * dimM + (j)]

#define PRINTMAT(M, N, Mdim) \
    do { \
        for (size_t i = 0; i < (N); ++i) { \
            for (size_t j = 0; j < (Mdim); ++j) { \
                printf("%4ld ", ELEM(M, i, j)); \
            } \
            printf("\n"); \
        } \
    } while(0)

#endif // MATMACROS_H