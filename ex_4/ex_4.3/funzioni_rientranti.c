#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
	fprintf(stderr, "use: %s stringa1 stringa2\n", argv[0]);
	return -1;
    }
    //Tokenizza la prima stringa
    char *saveptr1 = NULL;
    char *token1 = strtok_r(argv[1], " ", &saveptr1);

    // char* token1 = strtok(argv[1], " ");

    // Tokenizza la seconda stringa
    char * saveptr2 = NULL;
    char * token2 = strtok_r(argv[2], " ", &saveptr2);

    while (token1) {
	printf("%s\n", token1);

	// char* token2 = strtok(argv[2], " ");

	while(token2) {
	    printf("%s\n", token2);
        token2 = strtok_r(NULL, " ", &saveptr2);
	    // token2 = strtok(NULL, " ");
	}

    token1 = strtok_r(NULL, " ", &saveptr1);
	// token1 = strtok(NULL, " ");
    }
    return 0;
}