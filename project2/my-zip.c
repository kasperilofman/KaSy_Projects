#include <stdio.h>
#include <stdlib.h>

// compress files with runlength encoding
// example: "aaabbb" -> 3a3b

// write one run: 4 byte count and 1 byte char
void write_run(int count, int current_char) {
    fwrite(&count, sizeof(int), 1, stdout);
    fputc(current_char, stdout);
}

// compress file and write to stdout
// add file to the current run, write runs that end
void compress_file(const char *filename, int *count, int *current_char) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("my-zip: cannot open file\n");
        exit(1);
    }

    int next_char;

    while ((next_char = fgetc(file)) != EOF) {
        if (next_char == *current_char) {
            (*count)++;                                 // same character, run lengthens
        } else {
            if (*count > 0) {                           // no run before the first character
                write_run(*count, *current_char);
            }
            *current_char = next_char;                  // get to next character
            *count = 1;
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    int count = 0;                                      // count of current_char in a row
    int current_char = EOF;

    for (int i = 1; i < argc; i++) {                    // compress files in turn
        compress_file(argv[i], &count, &current_char);
    }

    if (count > 0) {                                    // write the last run after the last file
        write_run(count, current_char);
    }

    return 0;
}