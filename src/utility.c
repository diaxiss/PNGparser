#include <stdio.h>
#include <stdlib.h>
#include <zlib.h>
#include "dataStructures.h"

unsigned int readBigEndian(const unsigned char* source, unsigned int size){
    unsigned int result = 0;
    for (unsigned int i = 0; i < size; i++){
        result |= ((unsigned int)source[i])<<8*(size-i-1);
    }
    return result;
}


void decompress(PNGImage* image, unsigned char** decompressed, unsigned char** compressed, size_t* compressed_size, unsigned int channels){

    unsigned long decompressed_size = image->height*(1+((image->width*channels*image->sizeOfColor)+7)/8);

    *decompressed = (unsigned char*)malloc(decompressed_size);

    if (*decompressed == NULL){
        fprintf(stderr, "Memory allocation for decompressed failed\n");
        exit(EXIT_FAILURE);
    }

    int ret = uncompress(*decompressed, &decompressed_size, *compressed, *compressed_size);

    if (ret != Z_OK){
        fprintf(stderr, "zlib error %d\n", ret);
        exit(EXIT_FAILURE);
    }
}