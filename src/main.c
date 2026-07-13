#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "chomp.h"


int main(int argc, char *argv[]){

    if (argc != 2){
        printf("Invalid use. Correct use: editor (file)\n");
        exit(EXIT_FAILURE);
    }

    FILE* file = fopen(argv[1], "rb");

    if (file == NULL){
        fprintf(stderr, "File opening failed\n");
        exit(EXIT_FAILURE);
    }

    parseChunks(file);

    fclose(file);
    return 0;
}