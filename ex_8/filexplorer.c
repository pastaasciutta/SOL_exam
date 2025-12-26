#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_LEN 1024

/**
 * * @brief Estrae i nomi degli utenti dal file /etc/passwd e li scrive in un file di output.
 * * @param argv Array contenente gli argomenti della riga di comando > in questo caso il nome del file di output.
 * 
 * * @details Scrivere un programma C che legge il file testuale “/etc/passwd” e scrive in un file testuale 
 * la lista dei 'login name' del sistema, uno per riga. 
 * Il nome del file testuale di output viene passato come unico argomento al programma.
 * Il formato del file “/etc/passwd” è descritto nella sezione 5 del manuale entry 'passwd' (man 5 passwd) :
 * “/etc/passwd contains one line for each user account, with seven fields delimited by colons (”:“).”
 * Il primo campo è il 'login name'.
 * Suggerimento: usare fgets per leggere le righe del file;
 * usare strchr per trovare la prima occorrenza di ':' nella stringa letta dal file.
*/

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Uso: %s <file_output>\n", argv[0]);
        return 1;
    }

    // apertura del file di input
    FILE *fin;
    if ( (fin = fopen("/etc/passwd", "r")) == NULL) {
        perror("Impossibile aprire /etc/passwd");
        return -1;
    }

    FILE *fout;
    // fopen crea file con permessi 0666 -rw-rw-rw-
    if ( (fout = fopen(argv[1], "w")) == NULL) {
        perror("Impossibile aprire file di output");
        fclose(fin);
        return -1;
    }

    char *line = malloc(LINE_LEN * sizeof(char));
    if (line == NULL) {
        fclose(fin);
        fclose(fout);
        perror("malloc");
        return -1;
    }

    while (fgets(line, LINE_LEN, fin)) {
        // strchr trova la prima occorrenza di un carattere in una stringa.
        char *colon = strchr(line, ':');

        if (colon) {
            *colon = '\0'; // termina la stringa al primo ':'
            fprintf(fout, "%s\n", line);
        }
    }

    if (ferror(fin)) {
        perror("Errore di lettura dal file in input");
    }

    // chiusura dei file
    if (fclose(fin) == EOF) {
        perror("Errore nella chiusura del file di input");
    }
    if (fclose(fout) == EOF) {
        perror("Errore nella chiusura del file di output");
    }
    return 0;
}