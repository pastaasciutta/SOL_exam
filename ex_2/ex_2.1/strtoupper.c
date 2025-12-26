#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

/**
 * Scrivere una funzione C che prende in input come primo argomento una stringa,
 * come secondo argomento la lunghezza della stringa
 * e restituisca nel terzo argomento la stessa stringa con tutti i sui caratteri in maiuscolo
 */
void strtoupper(const char* in, size_t len, char* out) {
    for (size_t i = 0; i < len; ++i) {
        out[i] = toupper((unsigned char)in[i]);
    }
    // Null-terminate the output string
    out[len] = '\0';
}

/**
 * Scrivere il programma main di test per la funzione 'strtoupper' che prende la/le stringa/e
 * da passare alla funzione come argomenti da linea di comando. 
 * Per convertire una lettera in maiuscolo si può usare 'toupper' (man 3 toupper).
*/
int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Usage: %s <string1> [string2 ...]\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; ++i) {
        size_t len = strlen(argv[i]);
        // Allocate memory for the current output string
        char *out = malloc(len + 1);
        if (!out) {
            fprintf(stderr, "Memory allocation failed\n");
            return 1;
        }
        strtoupper(argv[i], len, out);
        printf("%s ", out);
        // Free the allocated memory for the current output string
        free(out);
    }
    printf("\n");

    return 0;
}