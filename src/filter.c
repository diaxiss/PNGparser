#include <stdlib.h>
#include <stdio.h>
#include "filter.h"
#include "dataStructures.h"


uint8_t PaethPredictor(uint8_t a, uint8_t b, uint8_t c){
    int p, pa, pb, pc;
    p = a+b-c;
    pa = abs(p-a);
    pb = abs(p-b);
    pc = abs(p-c);
    if (pa<=pb && pa<=pc) return a;
    else if (pb <= pc) return b;
    else return c;
}


void reconstructScanline(uint8_t filter, uint8_t* decompressed, size_t offset, size_t length, uint8_t bytePerPixel){
    
    uint8_t left, up, upLeft;

    switch(filter){
        case FILTER_NONE:
            return;
        case FILTER_SUB:
            for(size_t i = 0; i<length; i++){ 
                left = i < bytePerPixel ? 0 : decompressed[offset+i-bytePerPixel];
                decompressed[offset+i] += left;
            }
            return;
        case FILTER_UP:
            for(size_t i = 0; i<length; i++){
                up = offset < length ? 0 : decompressed[offset-(length+1)+i];
                decompressed[offset+i] += up;
            }
            return;
        case FILTER_AVERAGE:
            for(size_t i = 0; i<length; i++){
                left = i < bytePerPixel ? 0 : decompressed[offset+i-bytePerPixel];
                up = offset < length ? 0 : decompressed[offset-(length+1)+i];
                decompressed[offset+i] += (left+up)/2;
            }
            return;
        case FILTER_PAETH:
            for (size_t i = 0; i < length; i++){
                left = i < bytePerPixel ? 0 : decompressed[offset+i-bytePerPixel];
                up = offset < length ? 0 : decompressed[offset-(length+1)+i];
                upLeft = (offset < length || i < bytePerPixel) ? 0 : decompressed[offset-(length+1)+i-bytePerPixel];
                decompressed[offset+i] += PaethPredictor(left, up, upLeft);
            }
            return;
        default:
            fprintf(stderr, "Invalid PNG filter: %d\n", filter);
            exit(EXIT_FAILURE);
    }
}