#pragma once

#include <rwcore.h>

typedef struct rwImageFormat rwImageFormat;

struct rwImageFormat
{
    RwChar lcExtension[20];
    RwChar ucExtension[20];
    RwImageCallBackRead readImage;
    RwImageCallBackWrite writeImage;
    rwImageFormat *nextFormat;
};

typedef struct rwImageGlobals rwImageGlobals;

struct rwImageGlobals
{
    RwFreeList *imageFreeList;
    RwChar *imagePath;
    RwInt32 imagePathSize;
    RwUInt8 gammaTable[256];
    RwUInt8 invGammaTable[256];
    RwReal gammaVal;
    RwUInt8 *scratchMem;
    RwInt32 scratchMemSize;
    RwFreeList *imageFormatFreeList;
    rwImageFormat *imageFormats;
};

typedef RwChar *rwPathCallBack(RwChar *, void *);

typedef struct _imageReadData imageReadData;

struct _imageReadData
{
    RwImageCallBackRead readImage;
    RwImage *image;
};

typedef struct __rwImage _rwImage;

struct __rwImage
{
    RwInt32 width;
    RwInt32 height;
    RwInt32 depth;
    RwInt32 stride;
};

/* functions (defined in baimage.c); the rest are declared in rwcore.h */
void *_rwImageOpen(void *instance, RwInt32 offset, RwInt32 size);

void *_rwImageClose(void *instance, RwInt32 offset, RwInt32 size);

void _rwImageGammaUnCorrectArrayOfRGBA(RwRGBA *rgbaOut, RwRGBA *rgbaIn, RwInt32 numEls);

void _rwImageGammaCorrectArrayOfRGBA(RwRGBA *rgbaOut, RwRGBA *rgbaIn, RwInt32 numEls);
