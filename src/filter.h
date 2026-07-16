#ifndef FILTER_H_INCLUDED
#define FILTER_H_INCLUDED

#include <stdint.h>

uint8_t PaethPredictor(uint8_t a, uint8_t b, uint8_t c);

void reconstructScanline(uint8_t filter, uint8_t* decompressed, size_t offset, size_t length, uint8_t bytesPerPixel);

#endif