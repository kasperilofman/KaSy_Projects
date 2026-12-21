#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void search_in_file(const char *search_term, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("my-grep: cannot open file\n");
        exit(1);
    }

    char *line = NULL;
    size_t len = 0;
    long read;


    while ((read = getline(&line, &len, file)) != -1) {
        if (strstr(line, search_term) != NULL) {
            printf("%s", line);
        }
    }

    free(line);
    fclose(file);
}

void search_in_stdin(const char *search_term) {
    char *line = NULL;
    size_t len = 0;
    long read;

    while ((read = getline(&line, &len, stdin)) != -1) {
        if (strstr(line, search_term) != NULL) {
            printf("%s", line);
        }
    }

    free(line);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }

    const char *search_term = argv[1];

    if (argc == 2) {
        search_in_stdin(search_term);
    } else {
        for (int i = 2; i < argc; i++) {
            search_in_file(search_term, argv[i]);
        }
    }

    return 0;
}