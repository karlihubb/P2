#include "node.h"
#include "scanner.h"
#include "parser.h"
#include "tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#define FILE_SIZE 1000
#define EXTENSION ".fs25s2"

void makeFilename(const char* basename, const char* extension, char* out, size_t outSize);

int main(int argc, char* argv[]) {

    // process command line arguments first and error if improper arguments

    if (argc > 2){ // if more than 2 args, then too many args
        printf("ERROR: too many arguments\n");
        return 1;
    } 

    if (argc == 2) { // ./P2 filename given, check if file exists, if not then create it
    
        // add extension to file
        char fullFileName[100];
        makeFilename(argv[1], "fs25s2", fullFileName, sizeof(fullFileName));
        printf("\nFilename is: %s\n", fullFileName);

        // read contents of the file
        FILE *file = fopen(fullFileName, "r");

        if (file != NULL) {
            printf("\nFile exists\n\n");
            printf("Checking file contents...\n\n");
            if (file == NULL) {
                perror("Error opening file");
                return 1;
            }

            // read file contents
            char buffer[256];
            printf("File contents: \n\n");
            while (fgets(buffer, sizeof(buffer), file) != NULL) {
                // process or check the input here
                printf("      %s", buffer);
            }
            printf("\n");

            // closing the file
            fclose(file);
        } else { 
            // if file is null, then file does not exist
            printf("\nERROR: File does not exist...\n\n");
            return 1;
        } 
    }

    if (argc != 2) { // some other number of args given, error
        printf("Usage: %s <inputfile>\n", argv[0]);
        return 1;
    }

    // call the lexer
    char fullFileName[100];
    makeFilename(argv[1], "fs25s2", fullFileName, sizeof(fullFileName));
    lexer(fopen(fullFileName, "r"));

    // call parser and get parse tree root
    Node* root = parser();

    // print the parse tree for testing
    testTree(root);
    printf("\nPROGRAM EXIT SUCCESS\n\n");

    return 0;
}

// function to add extension to file name
void makeFilename(const char* basename, const char* extension, char* out, size_t outSize) {
    snprintf(out, outSize, "%s.%s", basename, extension);
}


