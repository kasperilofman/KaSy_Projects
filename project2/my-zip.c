#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("my-zip: cannot open file\n");
        exit(1);
    }

    int current_char = fgetc(file);
    if (current_char == EOF) {
        fclose(file);
        return;
    }

    int count = 1;
    int next_char;

    while ((next_char = fgetc(file)) != EOF) {
        if (next_char == current_char) {
            count++;
        } else {
            fwrite(&count, sizeof(int), 1, stdout);
            fputc(current_char, stdout);
            current_char = next_char;
            count = 1;
        }
    }

    // Write the last run
    fwrite(&count, sizeof(int), 1, stdout);
    fputc(current_char, stdout);

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {
        compress_file(argv[i]);
    }

    return 0;
}