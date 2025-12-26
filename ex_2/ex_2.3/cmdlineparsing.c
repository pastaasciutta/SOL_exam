#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Verifica se la stringa s rappresenta un numero intero valido.
// Se sì, restituisce il valore numerico convertito (long).
// Se no, restituisce -1.
long isNumber(const char* s) {
    char* e = NULL;
    //strtol -> string to long conversion
    long val = strtol(s, &e, 0);
    // *e == (char)0 é uguale a *e == '\0'
    if (e != NULL && *e == (char)0) return val;
    return -1;
}

void print_usage(const char* progname) {
    printf("%s -n <numero> -s <stringa> -m <numero> -h\n", progname);
}

int main(int argc, char* argv[]) {
    int i = 1;
    int help_flag = 0;

    while (i < argc && help_flag == 0) {

        if (argv[i][0] == '-') {
            char opt = argv[i][1];
            char *arg = NULL;
            // Check if argument is attached (e.g., -n10)
            if (argv[i][2] != '\0') {
                // Se hai -n123, allora:
                // argv[i] è la stringa "-n123"
                // argv[i][2] è '1'
                // &argv[i][2] è il puntatore alla sottostringa "123"
                // Quindi, arg = &argv[i][2]; farà sì che arg punti a tutta la parte dopo l’opzione, 
                // qualunque sia la sua lunghezza ("123", "ciao", ecc.).
                arg = &argv[i][2];
            }

            switch (opt) {
                case 'h':
                    help_flag = 1;
                    break;
                case 'n':
                    // se l'arg non è attaccato all'opzione,
                    if (!arg) {
                        // controlla se il prossimo argomento esiste
                        if (i + 1 < argc && argv[i + 1][0] != '-') {
                            // se si associalo ad arg
                            arg = argv[i + 1];
                            i++;
                        }
                    }
                    // se l'arg è attaccato all'opzione oppure se è stato gia parsato nell'if precedente
                    if (arg) {
                        // verifica sia un numero
                        long n = isNumber(arg);
                        if (n == -1)
                            printf("Argomento non valido per -n: %s\n", arg);
                        else
                            printf("Opzione -%c con argomento: %ld\n", opt, n);
                    } else {
                        printf("Argomento mancante per -%c\n", opt);
                    }
                    break;
                case 's':
                    // se l'arg non è attaccato all'opzione,
                    // controlla se il prossimo argomento esiste
                    if (!arg) {
                        if (i + 1 < argc && argv[i + 1][0] != '-') {
                            arg = argv[i + 1];
                            i++;
                        }
                    }

                    if (arg) {
                        printf("Opzione -s con argomento: %s\n", arg);
                    } else {
                        printf("Argomento mancante per -%c\n", opt);
                    }
                    break;
                case 'm':
                    // se l'arg non è attaccato all'opzione,
                    // controlla se il prossimo argomento esiste
                    if (!arg) {
                        if (i + 1 < argc && argv[i + 1][0] != '-') {
                            arg = argv[i + 1];
                            i++;
                        }
                    }
                    // se l'arg è attaccato all'opzione oppure se è stato gia parsato nell'if precedente
                    if (arg) {
                        long n = isNumber(arg);
                        if (n == -1)
                            printf("Argomento non valido per -n: %s\n", arg);
                        else
                            printf("Opzione -%c con argomento: %ld\n", opt, n);
                    } else {
                        printf("Argomento mancante per -%c\n", opt);
                    }
                    break;    
                default:
                    printf("opzione %s non riconosciuta\n", argv[i]);
                    i++;
                    break;
            }
            i++;
        } else {
            i++;
        }
    }

    if (help_flag) {
        print_usage(argv[0]);
    }

    return 0;
}