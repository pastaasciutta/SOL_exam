/**
 * Estendere l'esercizio 1 (getopt.c) associando ad ogni opzione del main
 * una funzione che ne faccia la gestione e la stampa sullo standard output. 
 * Ad esempio, la gestione dell'opzione '-n' viene fatta dalla funzione 'arg_n(const char*)' 
 * la quale convertirà l'argomento associato all'opzione ad intero e farà la stampa
 * sullo standard output, ritornado -1 in caso di errore e 0 in caso di successo.
 * Memorizzare tali funzioni in un vettore con nome 'V'. 
 * Utilizzare completando il seguente frammento di codice main.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_OPC 4

// Funzioni di gestione per ogni opzione
int arg_n(const char *s) {
    // Controllo se l'argomento è NULL
    if (!s) return -1;

    // ascii to long convertion
    char *endptr;
    int val = strtol(s, &endptr, 10);

    if (*endptr != '\0')
        return -1; // Errore se non è un numero valido

    printf("Opzione -n, valore: %d\n", val);
    return 0;
}

int arg_m(const char *s) {

    if (!s) return -1;

    char *endptr;
    int val = strtol(s, &endptr, 10);

    if (*endptr != '\0')
        return -1;

    printf("Opzione -m, valore: %d\n", val);
    return 0;
}

int arg_o(const char *s) {
    if (!s) return -1;

    printf("Opzione -o, valore: %s\n", s);
    return 0;
}

int arg_h(const char *s) {
    printf("Uso: %s -n <num intero> -m <num intero> -o <stringa> -h\n", s);
    printf("  -n <num intero> : specifica un numero intero\n");
    printf("  -m <num intero> : specifica un altro numero intero\n");
    printf("  -o <stringa>    : specifica una stringa\n");
    printf("  -h              : mostra questo messaggio di aiuto\n");
    return 0;
}


int main(int argc, char* argv[]) {
 
    // controllo di argc ed inizializzazione del vettore V con i puntatori a funzione
    if (argc < 2) {
        printf("Numero di argomenti insufficiente.\n");
        return -1;
    }

    // creazione ed inizializzazione del vettore di puntatori a funzione
    int (*array[MAX_OPC]) (const char*) = {arg_h, arg_m, arg_n, arg_o};
    
    int opt;
    while ((opt = getopt(argc,argv, "n:m:o:h")) != -1) {

        switch(opt) {
        case '?':
            // gestione parametro non riconosciuto
            printf("Errore opzione non riconosciuta: %c\n", opt);
            break;
        default:
            // invocazione della funzione di gestione passando come parametro l'argomento restituito da getopt
            if (array[opt%4]( (optarg==NULL ? argv[0] : optarg) ) == -1) {
                // gestione errore
                printf("Errore nella gestione dell'opzione: %c\n", opt);
            }
        }
    }
    return 0; 
}