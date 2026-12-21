#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 

In order to start the program, use one of these comamnds
Käynnistääksesi ohjelman, käytä jotain näistä komennoista

./reverse
./reverse input.txt
./reverse input.txt output.txt

*/

// Define the maximum line length buffer
// Maksimi rivi määrä bufferissa
#define MAX_LINE_LEN 1024

// Function prototypes
// Funktio prototyyppejä
void reverse_lines(FILE *input, FILE *output);
void handle_error(const char *message, const char *filename);

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    FILE *output = stdout;

    // Handle too many arguments
    // Liian monta argumenttia
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    // Handle input file if provided
    // input tiedoston käsittely, jos annettu
    if (argc > 1) {
        input = fopen(argv[1], "r");
        if (input == NULL) {
            handle_error("error: cannot open file", argv[1]);
            // exit(1);
        }
    }

    // Handle output file if provided
    // Output tiedoston käsittely, jos annettu
    if (argc == 3) {
        // Check if input and output files are the same
        // Tarkista ovatko input ja output tiedostot samat
        if (strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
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
    // Rivien kääntö inputista outputtiin
    reverse_lines(input, output);

    // Close files if they are not standard input/output
    // Sulje tiedostot jos ne eivät ole standardi input/output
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
    // Lue kaikki rivit dynaaiseen taulukkoon
    while (getline(&line, &len, input) != -1) {
        // Check if we need to expand our lines array
        // Tarkista jos tarvitsee laajentaa rivien taulukkoa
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
    // Tulosta rivit käänteisessä järjestyksessä
    for (size_t i = line_count; i > 0; i--) {
        fprintf(output, "%s", lines[i - 1]);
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