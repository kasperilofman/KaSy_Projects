#include <stdio.h>
#include <stdlib.h>

// decompress files made by my-zip
// example: 3a3b -> "aaabbb"


// decompress file and write to stdout
void decompress_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("my-unzip: cannot open file\n");
        exit(1);
    }

    int count;                                          // length of the run
    int current_char;

    // every entry is 4 byte count, then 1 byte char
    // empty file has no entries -> write nothing
    while (fread(&count, sizeof(int), 1, file) == 1) {
        current_char = fgetc(file);
        if (current_char == EOF) {                      // count without char, file is cut off
            break;
        }

        for (int i = 0; i < count; i++) {               // write the char count times
            printf("%c", current_char);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {        // decompress files in turn
        decompress_file(argv[i]);
    }

    return 0;
}