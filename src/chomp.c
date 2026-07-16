#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <zlib.h>
#include "chomp.h"
#include "utility.h"
#include "imageOutput.h"

void parsetRNS(const uint8_t* chunkDataArr, size_t size, PNGImage *image){

    if(size > 256){
        fprintf(stderr, "Invalid tRNS size: %zu\n", size);
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i<size; i++){
        image->paletteAlpha[i] = readBigEndian(chunkDataArr+i, 1);
    }
}

void parseIHDR(const uint8_t* chunkDataArr, size_t size, PNGImage *image, uint8_t* channels, uint8_t* byteSize, uint8_t* bytesPerPixel){

    if (size != 13){
        fprintf(stderr, "Invalid IHDR size");
        exit(EXIT_FAILURE);
    }

    image->width = readBigEndian(chunkDataArr, 4);
    image->height = readBigEndian(chunkDataArr+4, 4);
    image->colorDepth = readBigEndian(chunkDataArr+8, 1);
    image->colorType = readBigEndian(chunkDataArr+9, 1);
    image->compressionMethod = readBigEndian(chunkDataArr+10, 1);
    image->filterMethod = readBigEndian(chunkDataArr+11, 1);
    image->interlaceMethod = readBigEndian(chunkDataArr+12, 1);

    if (image->compressionMethod != 0) {
        fprintf(stderr, "Unsupported compression method: %u\n", image->compressionMethod);
        exit(EXIT_FAILURE);
    }

    if (image->filterMethod != 0) {
        fprintf(stderr, "Unsupported filter method: %u\n", image->filterMethod);
        exit(EXIT_FAILURE);
    }

    if (image->interlaceMethod > 0) {
        fprintf(stderr, "Unsupported interlace method: %u\n", image->interlaceMethod);
        exit(EXIT_FAILURE);
    }

    switch(image->colorType)
    {
        case PNG_GRAYSCALE: *channels = 1; break;
        case PNG_RGB: *channels = 3; break;
        case PNG_INDEXED: *channels = 1; break;
        case PNG_GRAYSCALE_ALPHA: *channels = 2; break;
        case PNG_RGBA: *channels = 4; break;
        default:
            fprintf(stderr, "Unsupported color type: %u\n", image->colorType);
            exit(EXIT_FAILURE);
    }
    *byteSize = (image->colorDepth+7)/8;
    *bytesPerPixel = (image->colorDepth * (*channels) + 7) / 8;;
}


void parsePLTE(const uint8_t* chunkDataArr, size_t size, PNGImage* image){

    if (size%3 != 0){
        fprintf(stderr, "Invalid PLTE size: %zu\n", size);
        exit(EXIT_FAILURE);
    }

    image->paletteSize = size/3;
    image->palette = (PaletteEntry*)malloc(sizeof(PaletteEntry)*image->paletteSize);
    image->paletteAlpha = (uint8_t*) malloc(sizeof(uint8_t)*image->paletteSize);
    
    for (uint8_t i = 0; i < image->paletteSize; i++){
        image->palette[i].r = readBigEndian(chunkDataArr+3*i, 1);
        image->palette[i].g = readBigEndian(chunkDataArr+(3*i+1), 1);
        image->palette[i].b = readBigEndian(chunkDataArr+(3*i+2), 1);
        image->paletteAlpha[i] = (1u << image->colorDepth)-1;
    }
}

void parseIDAT(const uint8_t* chunkDataArr, size_t size, uint8_t** compressed, size_t* allocated_compressed, size_t* compressed_size){

    if (*compressed == NULL){
        *allocated_compressed = size;
        *compressed = (unsigned char*)malloc(*allocated_compressed);
        if (*compressed == NULL){
            fprintf(stderr, "Memory allocation for compressed failed");
            exit(EXIT_FAILURE);
        }
    }
    uint8_t reallocated = 0;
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

    PNGImage image = {0};

    uint8_t* compressed = NULL;
    uint8_t* decompressed = NULL;
    size_t allocated_compressed;
    size_t compressed_size = 0;

    uint8_t byteSize, bytesPerPixel, channels;

    uint8_t header[8], chunkSizeArr[4], CRCArr[4];
    char chunkTypeArr[5] = {0};
    
    uint32_t chunkSize;
    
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
        chunkSize = readBigEndian((unsigned char*)chunkSizeArr, 4);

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
            parseIHDR(chunkDataArr, chunkSize, &image, &channels, &byteSize, &bytesPerPixel);
        }
        else if (strncmp(chunkTypeArr, "tRNS", 4) == 0){
            parsetRNS(chunkDataArr, chunkSize, &image);
        }
        else if (strncmp(chunkTypeArr, "IDAT", 4) == 0){
            parseIDAT(chunkDataArr, chunkSize, &compressed, &allocated_compressed, &compressed_size);
        }
        else if (strncmp(chunkTypeArr, "PLTE", 4) == 0){
            parsePLTE(chunkDataArr, chunkSize, &image);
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
    printf("Size of color: %u, Color type: %u, Compression method: %u, Filter method: %u, Interlace method: %u\n", image.colorDepth, image.colorType, image.compressionMethod, image.filterMethod, image.interlaceMethod);


    outputImage(&image, channels, bytesPerPixel, decompressed);
    printf("Conversion successful!\n");

    free(image.palette);
    free(image.paletteAlpha);
    free(compressed);
    free(decompressed);
}