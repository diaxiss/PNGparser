#ifndef CHOMP_H_INCLUDED
#define CHOMP_H_INCLUDED

#include <stdio.h>
#include "dataStructures.h"

void chomptRNS(const unsigned char* chunkDataArr, unsigned int size, PNGImage *image);

void chompIHDR(const unsigned char* chunkDataArr, unsigned int size, PNGImage *image, unsigned short* channels, unsigned short* byteSize, unsigned short* bytePerPixel);

void chompPLTE(const unsigned char* chunkDataArr, unsigned int size, PNGImage* image);

void chompIDAT(const unsigned char* chunkDataArr, unsigned int size, unsigned char** compressed, size_t* allocated_compressed, size_t* compressed_size);

void parseChunks(FILE* file);

#endif