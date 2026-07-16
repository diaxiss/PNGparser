#ifndef parse_H_INCLUDED
#define parse_H_INCLUDED

#include <stdio.h>
#include <stdint.h>
#include "dataStructures.h"

void parsetRNS(const uint8_t* chunkDataArr, size_t size, PNGImage *image);

void parseIHDR(const uint8_t* chunkDataArr, size_t size, PNGImage *image, uint8_t* channels, uint8_t* byteSize, uint8_t* bytesPerPixel);

void parsePLTE(const uint8_t* chunkDataArr, size_t size, PNGImage* image);

void parseIDAT(const uint8_t* chunkDataArr, size_t size, uint8_t** compressed, size_t* allocated_compressed, size_t* compressed_size);

void parseChunks(FILE* file);

#endif