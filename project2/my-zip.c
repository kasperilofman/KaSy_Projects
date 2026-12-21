#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// compress files with runlength encoding
// example: "aaabbb" -> 3a3b


// compress file and write to stdout
void compress_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("my-zip: cannot open file\n");
        exit(1);
    }

    // read first character, End Of File means empty -> write nothing
    int current_char = fgetc(file);
    if (current_char == EOF) {
        fclose(file);
        return;
    }

    int count = 1;                                      // count of current_char in a row
    int next_char;

    while ((next_char = fgetc(file)) != EOF) {
        if (next_char == current_char) {
            count++;                                    // same character, run lengthens
        } else {
            fwrite(&count, sizeof(int), 1, stdout);     // run ended, write 4 byte count, and 1 byte char
            fputc(current_char, stdout);
            current_char = next_char;                   // get to next character
            count = 1;
        }
    }

    // loop end at EOF, so write the last run
    fwrite(&count, sizeof(int), 1, stdout);
    fputc(current_char, stdout);

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {        // compress files in turn 
        compress_file(argv[i]);
    }

    printf("\n");                           // Start from new line

    return 0;
}