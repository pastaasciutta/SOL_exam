#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * Scrivere un programma C che prende in ingresso 4 opzioni da linea di comando
 * codificate con '-n', '-m', '-o', '-h' nel modo seguente:
 * nome-programma -n <num. intero> -m <num. intero> -o <stringa> -h
 * 
 * Il programma dovrà stampare sullo standard output le opzioni riconosciute valide con il relativo argomento.
 * L'opzione '-h' non ha argomento e corrisponde al messaggio di uso.
 * Effettuare il parsing della command line utilizzando la funzione di libreria getopt (man 3 getopt).
*/

void print_usage(const char *progname) {
    printf("Uso: %s -n <num intero> -m <num intero> -o <stringa> -h\n", progname);
    printf("  -n <num intero> : specifica un numero intero\n");
    printf("  -m <num intero> : specifica un altro numero intero\n");
    printf("  -o <stringa>    : specifica una stringa\n");
    printf("  -h              : mostra questo messaggio di aiuto\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int n_flag = 0, m_flag = 0, o_flag = 0;
    int n_value = 0, m_value = 0;
    char *o_value = NULL;

    /** GETOPT: 
     * prende in INPUT:
     * argc: Numero di argomenti (come passato a main).
     * argv: Array di stringhe con gli argomenti (come passato a main).
     * optstring: Stringa che definisce quali opzioni sono accettate. 
     * Ogni lettera rappresenta un'opzione. 
     * Se una lettera è seguita da :, quell'opzione richiede un argomento.
     * 
     * Restituisce in OUTPUT:
     * il carattere dell'opzione trovata (es: 'a' per -a).
     * -1 quando non ci sono più opzioni da processare.
     * '?' se trova un'opzione non valida.
     * 
     * Variabili globali:
     * optarg: Se l'opzione richiede un argomento, qui trovi il valore.
     * optind: Indice del prossimo elemento da processare in argv.
     * */ 
    while ((opt = getopt(argc, argv, "n:m:o:h")) != -1) {
        switch (opt) {
            case 'n':
                n_flag = 1;
                // atoi from ascii to integer
                n_value = atoi(optarg);
                printf("Opzione -n riconosciuta con argomento: %d\n", n_value);
                break;
            case 'm':
                m_flag = 1;
                m_value = atoi(optarg);
                printf("Opzione -m riconosciuta con argomento: %d\n", m_value);
                break;
            case 'o':
                o_flag = 1;
                o_value = optarg;
                printf("Opzione -o riconosciuta con argomento: %s\n", o_value);
                break;
            case 'h':
                print_usage(argv[0]);
                return 0;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }

    if (!n_flag || !m_flag || !o_flag) {
        fprintf(stderr, "Errore: tutte le opzioni -n, -m, -o sono obbligatorie.\n");
        print_usage(argv[0]);
        return 1;
    }

    return 0;
}