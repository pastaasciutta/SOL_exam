#include <stdio.h>
#include <stdlib.h>

/**
 * Scrivere un programma C che implementa una funzione somma con la seguente segnatura:
 * int somma(int x);
 * La funzione 'somma' aggiunge l'intero x letto dallo standard input (con scanf o fscanf)
 * al valore calcolato fino a quel momento, quindi ritorna la somma parziale.
 * Il numero di valori da leggere dallo standard input viene passato come argomento del main.
 * Il valore iniziale della somma deve essere 'INIT_VALUE' che viene definito a compilazione utilizzando
 * il flag del preprocessore -D (es. -DINIT_VALUE=100). 
 * Il programma non deve fare uso di variabili globali
 */

int somma(int x) {
    static int totale = 0;
    static int inizializzato = 0;
    if (!inizializzato) {
#ifdef INIT_VALUE
        totale = INIT_VALUE;
#else
        totale = 0;
#endif
        inizializzato = 1;
    }
    totale += x;
    return totale;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <numero_valori>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    for (int i = 0; i < n; ++i) {
        int x;
        if (scanf("%d", &x) != 1) {
            fprintf(stderr, "Errore nella lettura dell'input\n");
            return 1;
        }
        int risultato = somma(x);
        printf("%d\n", risultato);
    }
    return 0;
}