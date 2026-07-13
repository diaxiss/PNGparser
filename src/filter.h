#ifndef FILTER_H_INCLUDED
#define FILTER_H_INCLUDED

unsigned char PaethPredictor(unsigned char a, unsigned char b, unsigned char c);


void reconstructScanline(unsigned short filter, unsigned char* decompressed, int offset, int length, unsigned int bytePerPixel);

#endif