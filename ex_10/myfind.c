#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>
#include <limits.h>
#include <errno.h>

/**
 * Realizzare il comando myfind ispirato al comando di shell find
 * myfind dir nomefile
 * che cerca ricorsivamente il file nomefile nel sottoalbero radicato nella directory dir.
 * Per ogni file nomefile trovato, stampa il path assoluto della directory
 * in cui e' stato trovato e la data dell'ultima modifica.
*/

void search(const char *dir, const char *filename) {

    DIR *dp;
    struct dirent *entry;
    struct stat statbuf;
    char path[PATH_MAX];

    dp = opendir(dir);

    if (dp == NULL) {
        fprintf(stderr, "Cannot open directory '%s': %s\n", dir, strerror(errno));
        return;
    }

    while ((entry = readdir(dp)) != NULL) {
        // Skip . and ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(path, sizeof(path), "%s/%s", dir, entry->d_name);

        if (lstat(path, &statbuf) == -1) {
            fprintf(stderr, "lstat error on '%s': %s\n", path, strerror(errno));
            continue;
        }

        if (S_ISDIR(statbuf.st_mode)) {
            // Recursive call for directories
            search(path, filename);
        } else if (S_ISREG(statbuf.st_mode)) {
            // Check if file matches
            if (strcmp(entry->d_name, filename) == 0) {
                char absdir[PATH_MAX];
                if (realpath(dir, absdir) == NULL) {
                    strcpy(absdir, dir); // fallback
                }
                char modtime[64];
                struct tm *tm_info = localtime(&statbuf.st_mtime);
                strftime(modtime, sizeof(modtime), "%Y-%m-%d %H:%M:%S", tm_info);
                printf("%s %s\n", absdir, modtime);
            }
        }
    }

    if (errno != 0) {
        perror("Error reading directory");
    }

    if (closedir(dp) == -1){
        perror("Error closing directory");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s dir filename\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    search(argv[1], argv[2]);
    return 0;
}