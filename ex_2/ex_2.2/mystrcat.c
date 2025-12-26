#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Scrivere una funzione con nome 'mystrcat' con il seguente prototipo:
    char *mystrcat(char* buffer, size_t buffer_size, char *prima, ...);
    La funzione prende come parametri un buffer,
    la lunghezza del buffer in bytes 
    ed almeno una stringa (il parametro formale 'prima').
    Le stringhe possono essere in numero variabile (>1).
    La funzione concatena tutte le stringhe passate come argomento all'interno del 'buffer'
    e ritorna il buffer stesso. ATTENZIONE alla gestione della memoria!*/

const int REALLOC_INC=16;

void RIALLOCA(char** buf, size_t newsize) {
    if (*buf == NULL) {
        *buf = (char*)malloc(newsize);
    } else {
        *buf = (char*)realloc(*buf, newsize);
    }
}

char* mystrcat(char *buf, size_t sz, char *first, ...) {
    
    // dichiara una variabile di tipo va_list 
    // utile per gestire una lista di argomenti variabili in una funzione
    va_list args;
    // calcola la lunghezza della stringa attualmente contenuta nel buffer, quidi all'inizio 0
    // (numero di caratteri validi, escluso il terminatore '\0')
    size_t len = strlen(buf);
    // assegna a bufsize la dimensione totale del buffer in byte (qauanti byte sono stati allocati)
    // (quanti caratteri può contenere in totale, incluso il terminatore
    size_t bufsize = sz;
    char *str = first;

    va_start(args, first);
    while (str != NULL) {
        // lunghezza della nuova stringa da aggiungere
        size_t slen = strlen(str);
        // Check if buffer is not large enough -> reallocate
        // +1 for the null terminator
        if (len + slen + 1 > bufsize) {
            bufsize = len + slen + 1;
            // Round up to next multiple of REALLOC_INC
            if (bufsize % REALLOC_INC != 0)
                bufsize += REALLOC_INC - (bufsize % REALLOC_INC);
            RIALLOCA(&buf, bufsize);
        }
        // copia la stringa str (di lunghezza slen) all’interno del buffer buf,
        // a partire dalla posizione len.
        memcpy(buf + len, str, slen);
        // aggiorna la lunghezza del buffer
        // aggiungendo la lunghezza della nuova stringa
        len += slen;
        // formatta correttamente il buffer
        buf[len] = '\0';
        // prendi il prossimo argomento della va_list
        str = va_arg(args, char*);
    }
    va_end(args);
    return buf;
}

int main(int argc, char *argv[]) {
    // Controllo il numero di argomenti
    if (argc < 7) { printf("troppi pochi argomenti\n"); return -1; }
    // Definisco il buffer che conterrà la stringa concatenata
    // Inizializzo il buffer a NULL
    char *buffer=NULL;
    // effettua l'allocazione del 'buffer'
    RIALLOCA(&buffer, REALLOC_INC);
    // mi assicuro che il buffer contenga una stringa
    buffer[0]='\0';
    // uso la funzione mystrcat per concatenare gli argomenti
    buffer = mystrcat(buffer, REALLOC_INC, argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], NULL);

    printf("%s\n", buffer);
    // Libero la memoria allocata per il buffer   
    free(buffer);
    return 0;
}