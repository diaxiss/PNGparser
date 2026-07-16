#include <stdlib.h>
#include <math.h>
#include "imageOutput.h"
#include "filter.h"

uint32_t getValueByDepth(uint8_t *row, size_t pixel, uint8_t depth){

    if (depth == 16) {
        size_t byteIndex = pixel * 2;
        // big endian conversion
        return ((uint16_t)row[byteIndex] << 8) | row[byteIndex + 1];
    }
    // index of starting bit for subbyte depths
    size_t bitIndex = pixel * depth;
    size_t byteIndex = bitIndex / 8;
    // shift from start of byte
    uint8_t shift = 8 - depth - (bitIndex % 8);

    return (row[byteIndex] >> shift) & ((1 << depth)-1);

}

void writeSample(FILE *output, uint16_t sample, uint8_t depth){
    if (depth == 16) {
        uint8_t bytes[2] = {
            sample >> 8,
            sample & 0xFF
        };
        fwrite(bytes, 2, 1, output);
    } else {
        uint8_t b = sample;
        fwrite(&b, 1, 1, output);
    }
}

void outputImagePLTE(FILE* output, PNGImage* image, uint8_t bytesPerPixel, uint8_t* decompressed){

    size_t rowBytes = (image->width * image->colorDepth + 7) / 8;
    size_t scanline = rowBytes+1;
    
    uint8_t* row;
    uint8_t filter;
    size_t index;

    for (uint32_t i = 0; i < image->height; i++){

        filter = decompressed[i*scanline];
        reconstructScanline(filter, decompressed, i*scanline+1, rowBytes, bytesPerPixel);
        
        row = decompressed + i*scanline + 1;
        
        for (uint32_t j = 0; j < image->width; j++){
            
            index = getValueByDepth(row, j, image->colorDepth);
            
            if (index >= image->paletteSize){
                fprintf(stderr, "Palette index out of range\n");
                exit(EXIT_FAILURE);
            }

            fwrite(&image->palette[index].r, 1, 1, output);
            fwrite(&image->palette[index].g, 1, 1, output);
            fwrite(&image->palette[index].b, 1, 1, output);
            fwrite(&image->paletteAlpha[index], 1, 1, output);
        }
    }
}

void outputImageTrue(FILE* output, PNGImage* image, uint8_t bytesPerPixel, uint8_t* decompressed){

    uint8_t filter;
    size_t offset;
    uint16_t r,g,b,a;

    size_t scanline = image->width*bytesPerPixel+1;

    for (uint32_t i = 0; i < image->height; i++){

        filter = decompressed[scanline*i];
        reconstructScanline(filter, decompressed, i*scanline+1, scanline-1, bytesPerPixel);
        
        for (uint32_t j = 0; j < image->width; j++){
            offset = scanline*i+1+j*bytesPerPixel;

            r = getValueByDepth(decompressed+offset, 0, image->colorDepth);
            writeSample(output, r, image->colorDepth);
            g = getValueByDepth(decompressed+offset, 1, image->colorDepth);
            writeSample(output, g, image->colorDepth);
            b = getValueByDepth(decompressed+offset, 2, image->colorDepth);
            writeSample(output, b, image->colorDepth);
            if (image->colorType == PNG_RGBA){
                a = getValueByDepth(decompressed+offset, 3, image->colorDepth);
                writeSample(output, a, image->colorDepth);
            }
        }
    }
}

void outputImageGrayscale(FILE* output, PNGImage* image, uint8_t bytesPerPixel, uint8_t* decompressed){

    uint8_t filter;
    uint8_t* row;
    uint16_t value;

    size_t scanline = (1+image->width*bytesPerPixel);

    /*
    unsigned short r,g,b,a;
    // this line is set only if the grayscale image doesn't have an alpha channel
    a = (1u << image->colorDepth)-1;
    */

    for(uint32_t i = 0; i< image->height; i++){
        filter = decompressed[scanline*i];
        reconstructScanline(filter, decompressed, scanline*i+1, scanline-1, bytesPerPixel);
        
        row = decompressed + scanline*i+1;
        for (uint32_t j = 0; j<image->width; j++){
            // single grayscale value: can be outputed as RGB by repeating the value 3 times
            value = getValueByDepth(row, j, image->colorDepth);
            writeSample(output, value, image->colorDepth);       
            /*
            // can be outputed as RGB instead by repeating the value
            r = g = b = value;
            writeSample(output, r, image->colorDepth)            
            writeSample(output, g, image->colorDepth)            
            writeSample(output, b, image->colorDepth)            
            */
        }
    }
}

void outputImage(PNGImage* image, uint8_t channels, uint8_t bytesPerPixel, uint8_t* decompressed){

    FILE* output = fopen("./output/result.pam", "wb");

    if (output == NULL){
        fprintf(stderr, "Output file opening failed\n");
        exit(EXIT_FAILURE);
    }

    fprintf(output, "P7\nWIDTH %d\nHEIGHT %d\nDEPTH %u\nMAXVAL %u\n", image->width, image->height, channels, (1u << image->colorDepth)-1);
    switch(image->colorType){
        case PNG_GRAYSCALE:
            fprintf(output, "TUPLTYPE GRAYSCALE\nENDHDR\n");
            outputImageGrayscale(output, image, bytesPerPixel, decompressed);
            break;
        case PNG_RGB:
            fprintf(output, "TUPLTYPE RGB\nENDHDR\n");
            outputImageTrue(output, image, bytesPerPixel, decompressed);
            break;
        case PNG_INDEXED:
            fprintf(output, "TUPLTYPE RGB_ALPHA\nENDHDR\n");
            outputImagePLTE(output, image, bytesPerPixel, decompressed);
            break;
        case PNG_GRAYSCALE_ALPHA:
            fprintf(stderr, "Grayscale palette images not yet supported.\n");
            exit(EXIT_FAILURE);
            break;
        case PNG_RGBA:
            fprintf(output, "TUPLTYPE RGB_ALPHA\nENDHDR\n");
            outputImageTrue(output, image, bytesPerPixel, decompressed);
            break;
    }
    fclose(output);
}