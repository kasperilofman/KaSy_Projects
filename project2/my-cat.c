#include <stdio.h>
#include <stdlib.h>

// prints the contents of files to standard output.


// open and print a file line by line
void print_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {                                     // check file
        printf("my-cat: cannot open file\n");
        exit(1);
    }


    char buffer[1024];                                      // read and print in pieces of 1023 at most
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {                                         // if no files, exit
        return 0;
    }

    for (int i = 1; i < argc; i++) {                        // print every file in order
        print_file(argv[i]);
    }

    printf("\n");                                           // Start the next program from new line

    return 0;
}