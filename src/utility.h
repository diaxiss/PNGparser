#ifndef UTILITY_H_INCLUDED
#define UTILITY_H_INCLUDED

#include <stdint.h>
#include "dataStructures.h"

unsigned int readBigEndian(const uint8_t* source, size_t size);

void decompress(PNGImage* image, uint8_t** decompressed, uint8_t** compressed, size_t* compressed_size, uint8_t channels);

#endif