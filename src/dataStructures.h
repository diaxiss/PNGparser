#ifndef DATASTRUCTURES_H_INCLUDED
#define DATASTRUCTURES_H_INCLUDED

typedef struct PaletteEntry{
    unsigned int r;
    unsigned int g;
    unsigned int b;
} PaletteEntry;

typedef struct PNGImage{
    // Header values
    unsigned int height;
    unsigned int width;
    unsigned short sizeOfColor;
    unsigned short colorType;
    unsigned short compressionMethod;
    unsigned short filterMethod;
    unsigned short enlacementMethod;

    // Palette values
    PaletteEntry* palette;
    unsigned int paletteSize;
    unsigned int* paletteAlpha;
} PNGImage;

#endif