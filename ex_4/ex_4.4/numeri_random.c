#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DEFAULT_N   1000
#define DEFAULT_K1  100
#define DEFAULT_K2  120

/**
 * Generare N numeri casuali interi nell'intervallo [K1,K2[ utilizzando la funzione rand_r(). 
 * N, K1 e K2 sono passati come argomenti del main opzionali, e se non forniti dall'utente 
 * assumono valori di default sulla base di opportune #define (es. N=1000 K1=100 K2=120). 
 * Il programma deve restituire il numero di occorrenze di ciascun intero i nell'intervallo
 * [K1,K2[ e stamparle sullo standard output.
 */

int main(int argc, char *argv[]) {
    // Valori di default per N, K1 e K2
    int N = DEFAULT_N, K1 = DEFAULT_K1, K2 = DEFAULT_K2;

    if (argc > 1) N  = atoi(argv[1]);
    if (argc > 2) K1 = atoi(argv[2]);
    if (argc > 3) K2 = atoi(argv[3]);

    int range = K2 - K1;

    if ( range < 1 || N < 1 ) {
        fprintf(stderr, "Errore: K2 deve essere maggiore di K1.\n ed N deve essere maggiore di 0.\n" );

        printf("Usage: %s [N] [K1] [K2]\n", argv[0]);                
        return 1;
    }

    int *occorrenze = calloc(range, sizeof(int));

    if (!occorrenze) {
        perror("calloc");
        return 1;
    }

    unsigned int seed = (unsigned int)time(NULL);

    for (int i = 0; i < N; ++i) {
        // il numero effettivo equivale a K1 + num
        int num = rand_r(&seed) % range;
        occorrenze[num]++;
    }

    printf("Occorrenze di:\n");

    for (int i = 0; i < range; ++i) {
        double perc = 100.0 * occorrenze[i] / N;
        printf("%-3d : %8.2f%% \n", K1 + i, perc);
    }

    free(occorrenze);

    return 0;
}