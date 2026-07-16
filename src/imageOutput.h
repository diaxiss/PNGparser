#include <stdio.h>
#include <stdint.h>
#include "dataStructures.h"

uint32_t getValueByDepth(uint8_t *row, size_t pixel, uint8_t depth);

void outputImagePLTE(FILE* output, PNGImage* image, uint8_t bytesPerPixel, uint8_t* decompressed);

void outputImageTrue(FILE* output, PNGImage* image, uint8_t bytesPerPixel, uint8_t* decompressed);

void outputImageGrayscale(FILE* output, PNGImage* image, uint8_t bytesPerPixel, uint8_t* decompressed);

void outputImage(PNGImage* image, uint8_t channels, uint8_t bytesPerPixel, uint8_t* decompressed);