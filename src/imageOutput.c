#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "dataStructures.h"
#include "filter.h"

unsigned int getValueByDepth(unsigned char *row, int pixel, int depth)
{
    // index of starting bit for subbyte depths
    int bitIndex = pixel * depth;
    int byteIndex = bitIndex / 8;
    // shift from start of byte
    int shift = 8 - depth - (bitIndex % 8);
    // 
    return (row[byteIndex] >> shift) & ((1 << depth)-1);

    // ex. 0xAB42
    // 1. bitIndex = 0 byteIndex = 0 shift = 6 -> 1010 1011 >> 6 = 0000 0010 & 0000 0011 = 0000 0010 = 2
    // 2. bitIndex = 2 byteIndex = 0 shift = 4 -> 1010 1011 >> 4 = 0000 1010 & 0000 0011 = 0000 0010 = 2
    // 3. bitIndex = 4 byteIndex = 0 shift = 2 -> 1010 1011 >> 2 = 0010 1010 & 0000 0011 = 0000 0010 = 2
    // 4. bitIndex = 6 byteIndex = 0 shift = 0 -> 1010 1011 >> 0 = 1010 1011 & 0000 0011 = 0000 0011 = 3
}

void outputImagePLTE(FILE* output, PNGImage* image, unsigned int bytePerPixel, unsigned char* decompressed){
    unsigned int rowBytes = (image->width * image->sizeOfColor + 7) / 8;
    unsigned int scanline = rowBytes+1;  
    
    unsigned char *row;
    unsigned short filter;
    unsigned int index;

    for (int i = 0; i < image->height; i++){

        filter = decompressed[i*scanline];
        reconstructScanline(filter, decompressed, i*scanline+1, rowBytes, bytePerPixel);
        
        row = decompressed + i*scanline + 1;
        
        for (int j = 0; j < image->width; j++){
            
            index = getValueByDepth(row, j, image->sizeOfColor);
            
            if (index >= image->paletteSize){
                fprintf(stderr, "Palette index out of range\n");
                exit(EXIT_FAILURE);
            }

            fputc(image->palette[index].r, output);
            fputc(image->palette[index].g, output);
            fputc(image->palette[index].b, output);
            fputc(image->paletteAlpha[index], output);
        }
    }
    fclose(output);
}

void outputImageTrue(FILE* output, PNGImage* image, unsigned int bytePerPixel, unsigned char* decompressed){

    unsigned int scanline = image->width*bytePerPixel+1;

    unsigned short filter;
    unsigned int offset;
    unsigned short r,g,b,a;

    for (int i = 0; i < image->height; i++){

        filter = decompressed[scanline*i];
        reconstructScanline(filter, decompressed, i*scanline+1, scanline-1, bytePerPixel);
        for (int j = 0; j < image->width; j++){
            offset = scanline*i+1+j*bytePerPixel;
            fwrite(decompressed+offset, 1, bytePerPixel, output);
        }
    }
}

void outputImageGrayscale(FILE* output, PNGImage* image, unsigned int bytePerPixel, unsigned char* decompressed){

    int scanline = (1+image->width*bytePerPixel);
    unsigned short filter, value;

    unsigned char* row;

    for(int i = 0; i< image->height; i++){
        filter = decompressed[scanline*i];
        reconstructScanline(filter, decompressed, scanline*i+1, scanline-1, bytePerPixel);
        
        row = decompressed + scanline*i+1;
        for (int j = 0; j<image->width; j++){
            value = getValueByDepth(row, j, image->sizeOfColor);
            fwrite(&value, bytePerPixel, 1, output);
        }
    }
}

void outputImage(PNGImage* image, unsigned short channels, unsigned int bytePerPixel, unsigned char* decompressed){
    FILE* output = fopen("./output/result.pam", "wb");

    if (output == NULL){
        fprintf(stderr, "Output file opening failed\n");
        exit(EXIT_FAILURE);
    }

    fprintf(output, "P7\nWIDTH %d\nHEIGHT %d\nDEPTH %u\nMAXVAL %.0f\n", image->width, image->height, channels, pow(2, image->sizeOfColor)-1);
    switch(image->colorType){
        case 0:
            fprintf(output, "TUPLTYPE GRAYSCALE\nENDHDR\n");
            outputImageGrayscale(output, image, bytePerPixel, decompressed);
            break;
        case 2:
            fprintf(output, "TUPLTYPE RGB\nENDHDR\n");
            outputImageTrue(output, image, bytePerPixel, decompressed);
            break;
        case 3:
            fprintf(output, "TUPLTYPE RGB_ALPHA\nENDHDR\n");
            outputImagePLTE(output, image, bytePerPixel, decompressed);
            break;
        case 4:
            fprintf(stderr, "Grayscale palette images not yet supported.\n");
            exit(EXIT_FAILURE);
            break;
        case 6:
            fprintf(output, "TUPLTYPE RGB_ALPHA\nENDHDR\n");
            outputImageTrue(output, image, bytePerPixel, decompressed);
            break;
    }
    fclose(output);
}