#ifndef UTILITY_H_INCLUDED
#define UTILITY_H_INCLUDED

#include <stdlib.h>
#include "dataStructures.h"

unsigned int readBigEndian(const unsigned char* source, unsigned int size);

void decompress(PNGImage* image, unsigned char** decompressed, unsigned char** compressed, size_t* compressed_size, unsigned int channels);

#endif