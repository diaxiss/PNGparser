#include <stdio.h>
#include "dataStructures.h"

unsigned int getValueByDepth(unsigned char *row, int pixel, int depth);

void outputImagePLTE(FILE* output, PNGImage* image, unsigned int bytePerPixel, unsigned char* decompressed);

void outputImageTrue(FILE* output, PNGImage* image, unsigned int bytePerPixel, unsigned char* decompressed);

void outputImage(PNGImage* image, unsigned int channels, unsigned int bytePerPixel, unsigned char* decompressed);