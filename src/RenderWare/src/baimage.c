#include "baimage.h"
#include "plcore/baerr.h"

#include <string.h>

#define RWIMAGEGLOBAL(var) (RWPLUGINOFFSET(rwImageGlobals, RwEngineInstance, imageModule.globalsOffset)->var)

/* sizeof(RwImage) is 0x1c here */
static RwPluginRegistry imageTKList = {sizeof(RwImage), sizeof(RwImage), 0, 0, NULL, NULL};

static RwInt32 _rwImageFreeListBlockSize = 128;
static RwInt32 _rwImageFreeListPreallocBlocks = 1;
static RwFreeList _rwImageFreeList;

/* _rwImageFormatFreeListBlockSize isn't in Android, which drops the block size: its name and value are the SDK's
   baimage.obj's (and the asm's) */
static RwInt32 _rwImageFormatFreeListBlockSize = 3;
static RwInt32 _rwImageFormatFreeListPreallocBlocks = 1;
static RwFreeList _rwImageFormatFreeList;

static RwModuleInfo imageModule;

void RwImageSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rwImageFreeListBlockSize = blockSize;
    _rwImageFreeListPreallocBlocks = numBlocksToPrealloc;
}

void RwImageFormatSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rwImageFormatFreeListBlockSize = blockSize;
    _rwImageFormatFreeListPreallocBlocks = numBlocksToPrealloc;
}

#ifdef NONMATCHING
/* Original bug, as in Android: the image formats' free list takes the images' block size.
   The SDK's baimage.obj (48 build 9044) has the game's bytes. The only difference is the first failure's return NULL:
   that compiler gives it its own epilogue in line (jne over xor eax, eax / pop ebx / ret), where cl 13 jumps to the
   identical tail of the last failure at the end of the function (docs/symptoms/*doesnt-merge-identical-tails*) */
void *_rwImageOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    imageModule.globalsOffset = offset;

    RWIMAGEGLOBAL(imageFreeList) = RwFreeListCreateAndPreallocateSpace(
        imageTKList.sizeOfStruct, _rwImageFreeListBlockSize, sizeof(RwUInt32), _rwImageFreeListPreallocBlocks,
        &_rwImageFreeList, rwID_IMAGE | rwMEMHINTDUR_GLOBAL);
    if (!RWIMAGEGLOBAL(imageFreeList))
    {
        return NULL;
    }

    RWIMAGEGLOBAL(imageFormatFreeList) = RwFreeListCreateAndPreallocateSpace(
        sizeof(rwImageFormat), _rwImageFreeListBlockSize, sizeof(RwUInt32), _rwImageFormatFreeListPreallocBlocks,
        &_rwImageFormatFreeList, rwID_IMAGEMODULE | rwMEMHINTDUR_GLOBAL);
    if (!RWIMAGEGLOBAL(imageFormatFreeList))
    {
        RwFreeListDestroy(RWIMAGEGLOBAL(imageFreeList));
        RWIMAGEGLOBAL(imageFreeList) = NULL;
        return NULL;
    }

    RWIMAGEGLOBAL(imagePathSize) = 256;
    RWIMAGEGLOBAL(imagePath) = (RwChar *)RwMalloc(RWIMAGEGLOBAL(imagePathSize),
                                                  rwID_IMAGEMODULE | rwMEMHINTDUR_GLOBAL | rwMEMHINTFLAG_RESIZABLE);
    if (!RWIMAGEGLOBAL(imagePath))
    {
        RwFreeListDestroy(RWIMAGEGLOBAL(imageFormatFreeList));
        RWIMAGEGLOBAL(imageFormatFreeList) = NULL;
        RwFreeListDestroy(RWIMAGEGLOBAL(imageFreeList));
        RWIMAGEGLOBAL(imageFreeList) = NULL;
        return NULL;
    }

    RWIMAGEGLOBAL(imagePath)[0] = '\0';

    imageModule.numInstances++;

    RwImageSetGamma((RwReal)1);

    RWIMAGEGLOBAL(imageFormats) = NULL;

    RWIMAGEGLOBAL(scratchMemSize) = 256;
    RWIMAGEGLOBAL(scratchMem) = (RwUInt8 *)RwMalloc(RWIMAGEGLOBAL(scratchMemSize),
                                                    rwID_IMAGE | rwMEMHINTDUR_GLOBAL | rwMEMHINTFLAG_RESIZABLE);
    if (!RWIMAGEGLOBAL(scratchMem))
    {
        RwFree(RWIMAGEGLOBAL(imagePath));
        RWIMAGEGLOBAL(imagePath) = NULL;
        RWIMAGEGLOBAL(imagePathSize) = 0;
        RwFreeListDestroy(RWIMAGEGLOBAL(imageFormatFreeList));
        RWIMAGEGLOBAL(imageFormatFreeList) = NULL;
        RwFreeListDestroy(RWIMAGEGLOBAL(imageFreeList));
        RWIMAGEGLOBAL(imageFreeList) = NULL;
        return NULL;
    }

    return instance;
}
#endif

void *_rwImageClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (RWIMAGEGLOBAL(scratchMem))
    {
        RwFree(RWIMAGEGLOBAL(scratchMem));
        RWIMAGEGLOBAL(scratchMem) = NULL;
        RWIMAGEGLOBAL(scratchMemSize) = 0;
    }

    if (RWIMAGEGLOBAL(imagePath))
    {
        RwFree(RWIMAGEGLOBAL(imagePath));
        RWIMAGEGLOBAL(imagePath) = NULL;
        RWIMAGEGLOBAL(imagePathSize) = 0;
    }

    while (RWIMAGEGLOBAL(imageFormats))
    {
        rwImageFormat *formatToDestroy = RWIMAGEGLOBAL(imageFormats);

        RWIMAGEGLOBAL(imageFormats) = formatToDestroy->nextFormat;
        RwFreeListFree(RWIMAGEGLOBAL(imageFormatFreeList), formatToDestroy);
    }

    if (RWIMAGEGLOBAL(imageFormatFreeList))
    {
        RwFreeListDestroy(RWIMAGEGLOBAL(imageFormatFreeList));
        RWIMAGEGLOBAL(imageFormatFreeList) = NULL;
    }

    if (RWIMAGEGLOBAL(imageFreeList))
    {
        RwFreeListDestroy(RWIMAGEGLOBAL(imageFreeList));
        RWIMAGEGLOBAL(imageFreeList) = NULL;
    }

    imageModule.numInstances--;

    return instance;
}

void _rwImageGammaUnCorrectArrayOfRGBA(RwRGBA *rgbaOut, RwRGBA *rgbaIn, RwInt32 numEls)
{
    RwUInt8 *gammaTab = RWIMAGEGLOBAL(invGammaTable);

    while (numEls--)
    {
        rgbaOut->red = gammaTab[rgbaIn->red];
        rgbaOut->green = gammaTab[rgbaIn->green];
        rgbaOut->blue = gammaTab[rgbaIn->blue];
        rgbaOut->alpha = rgbaIn->alpha;

        /* rgbaOut first: the original adds 4 to it before rgbaIn */
        rgbaOut++;
        rgbaIn++;
    }
}

void _rwImageGammaCorrectArrayOfRGBA(RwRGBA *rgbaOut, RwRGBA *rgbaIn, RwInt32 numEls)
{
    RwUInt8 *gammaTab = RWIMAGEGLOBAL(gammaTable);

    while (numEls--)
    {
        rgbaOut->red = gammaTab[rgbaIn->red];
        rgbaOut->green = gammaTab[rgbaIn->green];
        rgbaOut->blue = gammaTab[rgbaIn->blue];
        rgbaOut->alpha = rgbaIn->alpha;

        /* rgbaOut first: the original adds 4 to it before rgbaIn */
        rgbaOut++;
        rgbaIn++;
    }
}

RwImage *RwImageCreate(RwInt32 width, RwInt32 height, RwInt32 depth)
{
    RwImage *image;

    image = (RwImage *)RwFreeListAlloc(RWIMAGEGLOBAL(imageFreeList), rwMEMHINTDUR_EVENT | rwID_IMAGE);
    if (!image)
    {
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->depth = depth;
    image->cpPixels = NULL;
    image->palette = NULL;
    image->flags = 0;

    _rwPluginRegistryInitObject(&imageTKList, image);

    return image;
}

RwImage *RwImageFreePixels(RwImage *image)
{
    RwFree(image->cpPixels);
    image->cpPixels = NULL;
    image->palette = NULL;
    image->flags &= ~rwIMAGEALLOCATED;

    return image;
}

RwBool RwImageDestroy(RwImage *image)
{
    if (image->flags & rwIMAGEALLOCATED)
    {
        RwImageFreePixels(image);
    }

    _rwPluginRegistryDeInitObject(&imageTKList, image);
    RwFreeListFree(RWIMAGEGLOBAL(imageFreeList), image);

    return TRUE;
}

#ifdef NONMATCHING
/* The original gives each arm of the palette test its own copy of the tail, and doesn't set the palette's size to 0 until after
   the pushes, as in docs/symptoms/2026-11-06-1805-renderwares-compiler-doesnt-merge-identical-tails.md */
RwImage *RwImageAllocatePixels(RwImage *image)
{
    RwBool hasPalette = FALSE;
    RwInt32 paletteSize = 0;
    RwInt32 pixelsSize;
    RwInt32 total;

    if (image->depth == 4 || image->depth == 8)
    {
        hasPalette = TRUE;
        paletteSize = (1 << image->depth) * sizeof(RwRGBA);
    }

    image->stride = (((image->depth + 7) >> 3) * image->width + 3) & ~3;
    pixelsSize = image->height * image->stride;
    total = pixelsSize + paletteSize;

    image->cpPixels = (RwUInt8 *)RwMalloc(total, rwMEMHINTDUR_EVENT | rwID_IMAGE);
    if (!image->cpPixels)
    {
        RWERRORCORE((E_RW_NOMEM, total));
        return NULL;
    }

    if (hasPalette)
    {
        image->palette = (RwRGBA *)(image->cpPixels + pixelsSize);
    }
    else
    {
        image->palette = NULL;
    }

    image->flags |= rwIMAGEALLOCATED;

    return image;
}
#endif

const RwChar *RwImageSetPath(const RwChar *path)
{
    RwInt32 size = rwstrlen(path) + 1;

    if (size > RWIMAGEGLOBAL(imagePathSize))
    {
        RwChar *newPath;

        newPath = (RwChar *)RwRealloc(RWIMAGEGLOBAL(imagePath), size, 0x01040406);
        if (!newPath)
        {
            RWERRORCORE((E_RW_NOMEM, size));
            return NULL;
        }

        RWIMAGEGLOBAL(imagePath) = newPath;
        RWIMAGEGLOBAL(imagePathSize) = size;
    }

    memcpy(RWIMAGEGLOBAL(imagePath), path, size);

    return path;
}

RwChar *RwImageGetPath(void)
{
    return RWIMAGEGLOBAL(imagePath);
}

void _rwImageSwapPath(RwChar **path, RwInt32 *size)
{
    *path = RWIMAGEGLOBAL(imagePath);
    *size = RWIMAGEGLOBAL(imagePathSize);
    RWIMAGEGLOBAL(imagePath) = *path;
    RWIMAGEGLOBAL(imagePathSize) = *size;
}

RwImage *RwImageWrite(RwImage *image, const RwChar *imageName)
{
    const RwChar *extender;

    extender = rwstrrchr(imageName, '.');
    if (extender)
    {
        rwImageFormat *format = RWIMAGEGLOBAL(imageFormats);

        while (format)
        {
            if (!rwstrcmp(format->lcExtension, extender) || !rwstrcmp(format->ucExtension, extender))
            {
                if (format->writeImage)
                {
                    return format->writeImage(image, imageName);
                }
            }

            format = format->nextFormat;
        }
    }

    return NULL;
}

RwInt32 RwImageRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                              RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    return _rwPluginRegistryAddPlugin(&imageTKList, size, pluginID, constructCB, destructCB, copyCB);
}

RwInt32 RwImageGetPluginOffset(RwUInt32 pluginID)
{
    return _rwPluginRegistryGetPluginOffset(&imageTKList, pluginID);
}

RwBool RwImageValidatePlugins(const RwImage *image)
{
    return TRUE;
}

RwUInt32 RwImageStreamGetSize(const RwImage *image)
{
    RwUInt32 size = image->stride * image->height + 0x1c;

    if (image->depth <= 8)
    {
        size += (1 << image->depth) * sizeof(RwRGBA);
    }

    return size;
}

RwRGBA *RwRGBAGammaCorrect(RwRGBA *rgb)
{
    rgb->red = RWIMAGEGLOBAL(gammaTable)[rgb->red];
    rgb->green = RWIMAGEGLOBAL(gammaTable)[rgb->green];
    rgb->blue = RWIMAGEGLOBAL(gammaTable)[rgb->blue];

    return rgb;
}

RwReal RwImageGetGamma(void)
{
    return RWIMAGEGLOBAL(gammaVal);
}

#ifdef NONMATCHING
/* Both keep the pixel in an argument's slot: pixelValue's, which the original copies to itself first, and rasterFormat's in
   RwRGBAToPixel, as in docs/symptoms/2026-11-06-1628-renderwares-compiler-keeps-locals-in-argument-slots.md */
RwRGBA *RwRGBASetFromPixel(RwRGBA *rgbOut, RwUInt32 pixelValue, RwInt32 rasterFormat)
{
    RWSRCGLOBAL(stdFunc[rwSTANDARDPIXELTORGB])(rgbOut, &pixelValue, rasterFormat);

    return rgbOut;
}

RwUInt32 RwRGBAToPixel(RwRGBA *rgbIn, RwInt32 rasterFormat)
{
    RwUInt32 pixelValue;

    RWSRCGLOBAL(stdFunc[rwSTANDARDRGBTOPIXEL])(&pixelValue, rgbIn, rasterFormat);

    return pixelValue;
}
#endif
