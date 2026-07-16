#include <stdio.h>
#include <stdlib.h>
#include <zlib.h>
#include "utility.h"

uint32_t readBigEndian(const uint8_t* source, size_t size){
    uint32_t result = 0;
    for (size_t i = 0; i < size; i++){
        result |= ((unsigned int)source[i])<<8*(size-i-1);
    }
    return result;
}


void decompress(PNGImage* image, uint8_t** decompressed, uint8_t** compressed, size_t* compressed_size, uint8_t channels){

    unsigned long decompressed_size = image->height*(1+((image->width*channels*image->colorDepth)+7)/8);

    *decompressed = (uint8_t*)malloc(decompressed_size);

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