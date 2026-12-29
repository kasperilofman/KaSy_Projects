#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

// maximum line length buffer
#define MAX_LINE_LEN 1024

void reverse_lines(FILE *input, FILE *output);
void handle_error(const char *message, const char *filename);

// Method for comparing files
int same_file(const char *a, const char *b) {                   // from Claude, Sonnet 5.6 - medium
    struct stat sa, sb;                                         // empty forms
    return stat(a, &sa) == 0 && stat(b, &sb) == 0 &&            // stat() looks up a name and fills the form, o success, 1 failure
           sa.st_dev == sb.st_dev && sa.st_ino == sb.st_ino;    // st_dev is the device, st_ino is the inode number, check both
}

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    FILE *output = stdout;

    // too many arguments
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    // input file if provided
    if (argc > 1) {
        input = fopen(argv[1], "r");
        if (input == NULL) {
            handle_error("error: cannot open file", argv[1]);
            // exit(1);
        }
    }

    // output file if provided
    if (argc == 3) {
        // Check if input and output files are the same

        // if (strcmp(argv[1], argv[2]) == 0) {                                     // old method used with strcmp()
        //     fprintf(stderr, "reverse: input and output file must differ\n");
        //     if (input != stdin) fclose(input);
        //     exit(1);
        // }

        if (same_file(argv[1], argv[2])) {                                      
            fprintf(stderr, "reverse: input and output file must differ\n");
            if (input != stdin) fclose(input);
            exit(1);
        }  
        
        output = fopen(argv[2], "w");
        if (output == NULL) {
            handle_error("error: cannot open file", argv[2]);
            // exit(1);
        }
    }

    // Reverse lines from input to output
    reverse_lines(input, output);

    // Close files if not standard input/output
    if (input != stdin) fclose(input);
    if (output != stdout) fclose(output);

    return 0;
}

void reverse_lines(FILE *input, FILE *output) {
    char **lines = NULL;
    size_t line_count = 0;
    size_t line_capacity = 0;
    char *line = NULL;
    size_t len = 0;

    // Read all lines into a dynamic array
    while (getline(&line, &len, input) != -1) {
        // Check if need to expand lines array
        if (line_count >= line_capacity) {
            line_capacity = line_capacity ? line_capacity * 2 : 1;
            char **temp = realloc(lines, line_capacity * sizeof(char *));
            if (temp == NULL) {
                free(line);
                handle_error("malloc failed", NULL);
            }
            lines = temp;
        }
        lines[line_count++] = strdup(line);
        if (lines[line_count-1] == NULL) {
            free(line);
            handle_error("malloc failed", NULL);
        }
    }
    free(line);

    // Print lines in reverse order
    for (size_t i = line_count; i > 0; i--) {
        fprintf(output, "%s", lines[i - 1]);
        // if no newline at the end of the last line, add one
        size_t l = strlen(lines[i - 1]);
        if (l > 0 && lines[i - 1][l - 1] != '\n') fputc('\n', output);

        free(lines[i - 1]);
    }
    free(lines);
}

void handle_error(const char *message, const char *filename) {
    if (filename) {
        fprintf(stderr, "%s '%s'\n", message, filename);
    } else {
        fprintf(stderr, "%s\n", message);
    }
    exit(1);
}