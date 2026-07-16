#ifndef DATASTRUCTURES_H_INCLUDED
#define DATASTRUCTURES_H_INCLUDED

#include <stdint.h>

typedef enum
{
    PNG_GRAYSCALE = 0,
    PNG_RGB = 2,
    PNG_INDEXED = 3,
    PNG_GRAYSCALE_ALPHA = 4,
    PNG_RGBA = 6
} PNGColorType;

typedef enum
{
    FILTER_NONE = 0,
    FILTER_SUB = 1,
    FILTER_UP = 2,
    FILTER_AVERAGE = 3,
    FILTER_PAETH = 4
} PNGFilter;

typedef struct PaletteEntry{
    uint8_t r;
    uint8_t g;
    uint8_t b;
} PaletteEntry;

typedef struct PNGImage{
    // Header values
    uint32_t height;
    uint32_t width;
    uint8_t colorDepth;
    uint8_t colorType;
    uint8_t compressionMethod;
    uint8_t filterMethod;
    uint8_t interlaceMethod;

    // Palette values
    PaletteEntry* palette;
    size_t paletteSize;
    uint8_t* paletteAlpha;
} PNGImage;

#endif