#include <stdlib.h>
#include <stdio.h>


unsigned char PaethPredictor(unsigned char a, unsigned char b, unsigned char c){
    int p, pa, pb, pc;
    p = (int)a+(int)b-(int)c;
    pa = abs(p-a);
    pb = abs(p-b);
    pc = abs(p-c);
    if (pa<=pb && pa<=pc) return a;
    else if (pb <= pc) return b;
    else return c;
}


void reconstructScanline(unsigned short filter, unsigned char* decompressed, unsigned int offset, unsigned length, unsigned short bytePerPixel){
    
    unsigned char left, up, upLeft;

    switch(filter){
        case 0:
            return;
        case 1:
            for(int i = 0; i<length; i++){
                left = i-bytePerPixel < 0 ? 0 : decompressed[offset+i-bytePerPixel];
                decompressed[offset+i] += left;
            }
            return;
        case 2:
            for(int i = 0; i<length; i++){
                up = offset < length ? 0 : decompressed[offset-(length+1)+i];
                decompressed[offset+i] += up;
            }
            return;
        case 3:
            for(int i = 0; i<length; i++){
                left = i-bytePerPixel < 0 ? 0 : decompressed[offset+i-bytePerPixel];
                up = offset < length ? 0 : decompressed[offset-(length+1)+i];
                decompressed[offset+i] += (left+up)/2;
            }
            return;
        case 4:
            for (int i = 0; i < length; i++){
                left = i-bytePerPixel < 0 ? 0 : decompressed[offset+i-bytePerPixel];
                up = offset < length ? 0 : decompressed[offset-(length+1)+i];
                upLeft = (offset < length || i-bytePerPixel < 0) ? 0 : decompressed[offset-(length+1)+i-bytePerPixel];
                decompressed[offset+i] += PaethPredictor(left, up, upLeft);
            }
            return;
        default:
            fprintf(stderr, "Invalid PNG filter: %d\n", filter);
            exit(EXIT_FAILURE);
    }
}