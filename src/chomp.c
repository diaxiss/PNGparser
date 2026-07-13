#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "dataStructures.h"
#include "utility.h"
#include "imageOutput.h"

void chomptRNS(const unsigned char* chunkDataArr, unsigned int size, PNGImage *image){

    if(size > 256){
        fprintf(stderr, "Invalid tRNS size: %u\n", size);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i<size; i++){
        image->paletteAlpha[i] = readBigEndian(chunkDataArr+i,1);
    }
}

void chompIHDR(const unsigned char* chunkDataArr, unsigned int size, PNGImage *image, unsigned short* channels, unsigned short* byteSize, unsigned short* bytePerPixel){

    if (size != 13){
        fprintf(stderr, "Invalid IHDR size");
        exit(EXIT_FAILURE);
    }

    image->width = readBigEndian(chunkDataArr, 4);
    image->height = readBigEndian(chunkDataArr+4, 4);
    image->sizeOfColor = readBigEndian(chunkDataArr+8, 1);
    image->colorType = readBigEndian(chunkDataArr+9, 1);
    image->compressionMethod = readBigEndian(chunkDataArr+10, 1);
    image->filterMethod = readBigEndian(chunkDataArr+11, 1);
    image->enlacementMethod = readBigEndian(chunkDataArr+12, 1);

    if (image->compressionMethod != 0) {
        fprintf(stderr, "Unsupported compression method\n");
        exit(EXIT_FAILURE);
    }

    if (image->filterMethod != 0) {
        fprintf(stderr, "Unsupported filter method\n");
        exit(EXIT_FAILURE);
    }

    if (image->enlacementMethod > 0) {
        fprintf(stderr, "Unsupported interlace method\n");
        exit(EXIT_FAILURE);
    }

    switch(image->colorType)
    {
        case 0: *channels = 1; break;
        case 2: *channels = 3; break;
        case 3: *channels = 1; break;
        case 4: *channels = 2; break;
        case 6: *channels = 4; break;
        default:
            fprintf(stderr, "Unsupported color type %d\n", image->colorType);
            exit(EXIT_FAILURE);
    }
    *byteSize = (image->sizeOfColor+7)/8;
    *bytePerPixel = (image->sizeOfColor * (*channels) + 7) / 8;;
}


void chompPLTE(const unsigned char* chunkDataArr, unsigned int size, PNGImage* image){

    if (size%3 != 0){
        fprintf(stderr, "Invalid PLTE size: %u\n", size);
        exit(EXIT_FAILURE);
    }

    image->paletteSize = size/3;
    image->palette = (PaletteEntry*)malloc(sizeof(PaletteEntry)*image->paletteSize);
    image->paletteAlpha = (unsigned int*) malloc(sizeof(unsigned int)*image->paletteSize);
    
    for (int i = 0; i < image->paletteSize; i++){
        image->palette[i].r = readBigEndian(chunkDataArr+3*i, 1);
        image->palette[i].g = readBigEndian(chunkDataArr+(3*i+1), 1);
        image->palette[i].b = readBigEndian(chunkDataArr+(3*i+2), 1);
        image->paletteAlpha[i] = pow(2, image->sizeOfColor)-1;
    }
}

void chompIDAT(const unsigned char* chunkDataArr, unsigned int size, unsigned char** compressed, size_t* allocated_compressed, size_t* compressed_size){

    if (*compressed == NULL){
        *allocated_compressed = size;
        *compressed = (unsigned char*)malloc(*allocated_compressed);
        if (*compressed == NULL){
            fprintf(stderr, "Memory allocation for compressed failed");
            exit(EXIT_FAILURE);
        }
    }
    int reallocated = 0;
    while(*allocated_compressed<size+*compressed_size){
        *allocated_compressed *= 2;
        reallocated = 1;
    }
    if (reallocated){
        *compressed = (unsigned char*)realloc(*compressed, *allocated_compressed);
        if (*compressed == NULL){
            fprintf(stderr, "Memory reallocation for compressed failed");
            exit(EXIT_FAILURE);
        }
    }
    memcpy(*compressed+(*compressed_size), chunkDataArr, size);
    *compressed_size += size;
}


void parseChunks(FILE* file){

    const char PNG_SIG[8] = {137,80,78,71,13,10,26,10};

    PNGImage image;

    unsigned char* compressed = NULL;
    unsigned char* decompressed = NULL;
    size_t allocated_compressed;
    size_t compressed_size = 0;

    unsigned short byteSize, bytePerPixel, channels;

    unsigned char header[9], chunkSizeArr[5], CRCArr[5], chunkTypeArr[5];
    
    unsigned int chunkSize;
    
    if(fread(header, 1, 8, file) != 8){
        fprintf(stderr, "Error reading header\n");
        exit(EXIT_FAILURE);
    }

    if (memcmp(header, PNG_SIG, 8) != 0){
        fprintf(stderr, "Not a PNG header\n");
        exit(EXIT_FAILURE);
    }

    do{
        // Chunk size data
        if (fread(chunkSizeArr, 1, 4, file) != 4){
            fprintf(stderr, "Error reading chunk size data\n");
            exit(EXIT_FAILURE);
        }
        chunkSize = readBigEndian(chunkSizeArr, 4);

        // Chunk type data
        if (fread(chunkTypeArr, 1, 4, file) != 4){
            fprintf(stderr, "Error reading chunk type data\n");
            exit(EXIT_FAILURE);
        }

        // Chunk data
        unsigned char* chunkDataArr = malloc(chunkSize);
        if (chunkDataArr == NULL){
            fprintf(stderr, "Memory allocation for chunkDataArr failed\n");
            exit(EXIT_FAILURE);
        }

        if (fread(chunkDataArr, 1, chunkSize, file) != chunkSize){
            fprintf(stderr, "Error reading chunk data\n");
            exit(EXIT_FAILURE);
        }

        // TODO: CRC validation
        if (fread(&(CRCArr[0]), 1, 4, file) != 4){
            fprintf(stderr, "Error reading CRC\n");
            exit(EXIT_FAILURE);
        }

        // Chunk type branching
        if (strncmp(chunkTypeArr, "IHDR", 4) == 0){
            chompIHDR(chunkDataArr, chunkSize, &image, &channels, &byteSize, &bytePerPixel);
        }
        else if (strncmp(chunkTypeArr, "tRNS", 4) == 0){
            chomptRNS(chunkDataArr, chunkSize, &image);
        }
        else if (strncmp(chunkTypeArr, "IDAT", 4) == 0){
            chompIDAT(chunkDataArr, chunkSize, &compressed, &allocated_compressed, &compressed_size);
        }
        else if (strncmp(chunkTypeArr, "PLTE", 4) == 0){
            chompPLTE(chunkDataArr, chunkSize, &image);
        }
        else if(strncmp(chunkTypeArr, "IEND", 4) == 0){
            decompress(&image, &decompressed, &compressed, &compressed_size, channels);
            free(chunkDataArr);
            break;
        }
        else{
            fprintf(stderr, "Chunk not supported: %s\n", chunkTypeArr);
        }
        free(chunkDataArr);
    }while(1);

    printf("Width: %u, Height: %u\n", image.width, image.height);
    printf("Size of color: %u, Color type: %u, Compression method: %u, Filter method: %u, Interlace method: %u\n", image.sizeOfColor, image.colorType, image.compressionMethod, image.filterMethod, image.enlacementMethod);


    outputImage(&image, channels, bytePerPixel, decompressed);
    printf("Conversion successful!\n");

    free(image.palette);
    free(image.paletteAlpha);
    free(compressed);
    free(decompressed);
}