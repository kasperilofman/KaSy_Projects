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
    char **lines = NULL;        // all lines read, like in reverse
    size_t line_count = 0;
    size_t line_capacity = 0;
    char *line = NULL;
    size_t len = 0;

    // Read all lines into a dynamic array until Ctrl-D (end of input)
    while (getline(&line, &len, stdin) != -1) {
        // Make the array bigger when it is full
        if (line_count >= line_capacity) {
            line_capacity = line_capacity ? line_capacity * 2 : 1;
            char **temp = realloc(lines, line_capacity * sizeof(char *));
            if (temp == NULL) {
                free(line);
                printf("my-grep: out of memory\n");
                exit(1);
            }
            lines = temp;
        }
        lines[line_count] = strdup(line);       // keep a copy of the line
        if (lines[line_count] == NULL) {
            free(line);
            printf("my-grep: out of memory\n");
            exit(1);
        }
        line_count++;
    }
    free(line);

    // Now go through the saved lines and print the ones containing the term
    for (size_t i = 0; i < line_count; i++) {
        if (strstr(lines[i], search_term) != NULL) {
            printf("%s", lines[i]);
            // add a newline if the line did not have one
            if (lines[i][strlen(lines[i]) - 1] != '\n')
                printf("\n");
        }
        free(lines[i]);
    }
    free(lines);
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

    return 0;
}