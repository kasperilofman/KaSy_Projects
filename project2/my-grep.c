#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// prints the lines containing search term
// with no file, read from standard input


// search one file, print lines containing the term
void search_in_file(const char *search_term, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("my-grep: cannot open file\n");
        exit(1);
    }

    char *line = NULL;          // getline grows this buffer
    size_t len = 0;             // current size of buffer
    long read;                  // length of the line, -1 if at the end


    // getline reasds whole line
    while ((read = getline(&line, &len, file)) != -1) {
        if (strstr(line, search_term) != NULL) {            // returns NULL if term not found in line
            printf("%s", line);
        }
    }

    free(line);
    fclose(file);
}

// same but from standard input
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
    if (argc < 2) {                                     // search term is required
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }

    const char *search_term = argv[1];

    if (argc == 2) {
        search_in_stdin(search_term);                   // if only search term, read from stdin
    } else {
        for (int i = 2; i < argc; i++) {                // searh each file given
            search_in_file(search_term, argv[i]);   
        }
    }

    printf("\n");                                       // Start a new line
    return 0;
}