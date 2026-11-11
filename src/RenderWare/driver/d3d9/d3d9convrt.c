#include "d3d9convrt.h"

#include <string.h>

/* The D3D9 driver's pixel, image and raster conversions (the SDK's driver/d3d9/d3d9convrt.obj in rwcore.lib, stamped 48
   build 9044, which has the game's bytes). Android's driver is OpenGL, so only RenderWare's names carry over: the names
   here are the SDK object's symbols, and the bodies come from the asm.

   Some drafts aren't in #ifdef NONMATCHING: the matching build only keeps a static that something compiled refers to,
   so the draft converters stay compiled for D3D9SelectConvertFn and D3D9Image32GetFromD3D9Raster, which refer to them.
   What's compiled but not accepted isn't linked: the asm's copy is still the one that's used */

/* RenderWare's release RWERROR, with the core's plugin ID as PC's core sets it */
#define RWERROR(ecode) \
    do \
    { \
        RwError _rwErrorCode; \
        _rwErrorCode.pluginID = rwID_COREPLUGIN; \
        _rwErrorCode.errorCode = _rwerror ecode; \
        RwErrorSet(&_rwErrorCode); \
    } while (0)

/* The luminance of a colour, as the driver weighs it */
#define D3D9LUMINANCE(rgba) (((rgba)->red * 30 + (rgba)->green * 59 + (rgba)->blue * 11) / 100)

typedef void (*D3D9ConvToRGBAFn)(RwRGBA *rgbOut, RwUInt32 pixIn);
typedef RwUInt32 (*D3D9ConvFromRGBAFn)(const RwRGBA *rgbIn);

#ifdef NONMATCHING
static void D3D9Image32GetFromRaster(RwImage *image, RwRaster *raster);
#endif
void D3D9Image32GetFromD3D9Raster(RwImage *image, RwRaster *raster); /* FAKEMATCH (#457): static in the SDK */
static RwUInt32 D3D9ConvR8G8B8A8ToR5G5B5(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToR5G6B5(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToA1R5G5B5(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToA4R4G4B4(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToA8R3G3B2(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToR4G4B4(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToL6V5U5(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToX8R8G8B8(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToX8B8G8R8(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToA8R8G8B8(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToA8B8G8R8(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToV8U8(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToL8(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToA8L8(const RwRGBA *rgbIn);
static RwUInt32 D3D9ConvR8G8B8A8ToL16(const RwRGBA *rgbIn);
#ifdef NONMATCHING
static void D3D9RasterPalletizedSetFromImage(RwRaster *raster, RwImage *image);
static void D3D9Raster24_32LinearSetFromImage(RwRaster *raster, RwImage *image);
#endif
/* FAKEMATCH (#457): static in the SDK's object, whose compiler still passes its argument on the stack, where cl gives a
   static that's only called a register of its own */
D3D9ConvFromRGBAFn D3D9SelectConvertFn(D3DFORMAT format);

RwInt32
_rwD3D9FindMSB(RwInt32 num)
{
    RwInt32 pos = -1;

    while (num)
    {
        pos++;
        num >>= 1;
    }

    return pos;
}

void
_rwD3D9CheckRasterSize(RwInt32 *width, RwInt32 *height, RwUInt32 rasterFlags)
{
    if (*width > (RwInt32)_RwD3D9DeviceCaps.MaxTextureWidth)
    {
        *width = _RwD3D9DeviceCaps.MaxTextureWidth;
    }

    if (*height > (RwInt32)_RwD3D9DeviceCaps.MaxTextureHeight)
    {
        *height = _RwD3D9DeviceCaps.MaxTextureHeight;
    }

    if ((rasterFlags & rwRASTERTYPEMASK) && (rasterFlags & rwRASTERFORMATMIPMAP))
    {
        if (_RwD3D9DeviceCaps.TextureCaps & D3DPTEXTURECAPS_POW2)
        {
            *width = 1 << _rwD3D9FindMSB(*width);
            *height = 1 << _rwD3D9FindMSB(*height);
        }
    }
    else if ((_RwD3D9DeviceCaps.TextureCaps & D3DPTEXTURECAPS_POW2) &&
             !(_RwD3D9DeviceCaps.TextureCaps & D3DPTEXTURECAPS_NONPOW2CONDITIONAL))
    {
        *width = 1 << _rwD3D9FindMSB(*width);
        *height = 1 << _rwD3D9FindMSB(*height);
    }

    if (_RwD3D9DeviceCaps.TextureCaps & D3DPTEXTURECAPS_SQUAREONLY)
    {
        if (*width < *height)
        {
            *height = *width;
        }
        else
        {
            *width = *height;
        }
    }
}

#ifdef NONMATCHING
/* The original (48 build 9044) saves esi on entry for the LUM8 case and jumps from 555 into 1555's tail; cl saves no
   esi and lays the cases out with other registers */
RwBool
_rwD3D9RGBToPixel(void *pixelOut, void *colIn, RwInt32 format)
{
    RwRGBA *col = (RwRGBA *)colIn;
    RwUInt32 *pixel = (RwUInt32 *)pixelOut;

    switch (format & rwRASTERFORMATPIXELFORMATMASK)
    {
    case rwRASTERFORMATDEFAULT:
    {
        RwUInt32 pixel8888;

        if (!_rwD3D9RGBToPixel(&pixel8888, colIn, rwRASTERFORMAT8888))
        {
            return FALSE;
        }

        *pixel = pixel8888;

        break;
    }

    case rwRASTERFORMAT1555:
        *pixel = (((col->alpha & 0x80) << 8) | ((col->red & 0xf8) << 7) | ((col->green & 0xf8) << 2) |
                  (col->blue >> 3));
        break;

    case rwRASTERFORMAT555:
        *pixel = (((col->red & 0xf8) << 7) | ((col->green & 0xf8) << 2) | (col->blue >> 3));
        break;

    case rwRASTERFORMAT565:
        *pixel = (((col->red & 0xf8) << 8) | ((col->green & 0xfc) << 3) | (col->blue >> 3));
        break;

    case rwRASTERFORMAT4444:
        *pixel = (((col->alpha & 0xf0) << 8) | ((col->red & 0xf0) << 4) | (col->green & 0xf0) | (col->blue >> 4));
        break;

    case rwRASTERFORMATLUM8:
        *pixel = (RwUInt32)D3D9LUMINANCE(col) * col->alpha / 255;
        break;

    case rwRASTERFORMAT8888:
        *pixel = ((col->alpha << 24) | (col->red << 16) | (col->green << 8) | col->blue);
        break;

    case rwRASTERFORMAT888:
        *pixel = ((0xff << 24) | (col->red << 16) | (col->green << 8) | col->blue);
        break;

    default:
        RWERROR((E_RW_INVRASTERFORMAT));
        return FALSE;
    }

    return TRUE;
}
#endif

#ifdef NONMATCHING
/* cl makes 1555's alpha branchless (neg, sbb) where the original tests ah and branches, and merges 555's and 1555's
   identical tails, which the original keeps apart */
RwBool
_rwD3D9PixelToRGB(void *rgbOut, void *pixelIn, RwInt32 format)
{
    RwRGBA *rgb = (RwRGBA *)rgbOut;
    RwUInt32 pixel;

    if (format & rwRASTERFORMATPAL8)
    {
        *(RwUInt32 *)rgbOut = *(RwUInt32 *)pixelIn;

        return TRUE;
    }

    switch (format & rwRASTERFORMATPIXELFORMATMASK)
    {
    case rwRASTERFORMAT1555:
        pixel = *(RwUInt32 *)pixelIn;
        if (pixel & 0x8000)
        {
            rgb->alpha = 0xff;
        }
        else
        {
            rgb->alpha = 0;
        }
        rgb->red = (RwUInt8)((pixel >> 7) & 0xf8);
        rgb->green = (RwUInt8)((pixel >> 2) & 0xf8);
        rgb->blue = (RwUInt8)(pixel << 3);
        break;

    case rwRASTERFORMAT555:
        pixel = *(RwUInt32 *)pixelIn;
        rgb->alpha = 0xff;
        rgb->red = (RwUInt8)((pixel >> 7) & 0xf8);
        rgb->green = (RwUInt8)((pixel >> 2) & 0xf8);
        rgb->blue = (RwUInt8)(pixel << 3);
        break;

    case rwRASTERFORMAT565:
        pixel = *(RwUInt32 *)pixelIn;
        rgb->alpha = 0xff;
        rgb->red = (RwUInt8)((pixel >> 8) & 0xf8);
        rgb->green = (RwUInt8)((pixel >> 3) & 0xfc);
        rgb->blue = (RwUInt8)(pixel << 3);
        break;

    case rwRASTERFORMAT4444:
        pixel = *(RwUInt32 *)pixelIn;
        if ((pixel & 0xf000) == 0xf000)
        {
            rgb->alpha = 0xff;
        }
        else
        {
            rgb->alpha = (RwUInt8)((pixel >> 8) & 0xf0);
        }
        rgb->red = (RwUInt8)((pixel >> 4) & 0xf0);
        rgb->green = (RwUInt8)(pixel & 0xf0);
        rgb->blue = (RwUInt8)(pixel << 4);
        break;

    case rwRASTERFORMATLUM8:
        pixel = *(RwUInt32 *)pixelIn;
        rgb->alpha = 0xff;
        rgb->red = (RwUInt8)pixel;
        rgb->green = (RwUInt8)pixel;
        rgb->blue = (RwUInt8)pixel;
        break;

    case rwRASTERFORMAT8888:
        pixel = *(RwUInt32 *)pixelIn;
        rgb->red = (RwUInt8)(pixel >> 16);
        rgb->green = (RwUInt8)(pixel >> 8);
        rgb->blue = (RwUInt8)pixel;
        rgb->alpha = (RwUInt8)(pixel >> 24);
        break;

    case rwRASTERFORMAT888:
        pixel = *(RwUInt32 *)pixelIn;
        rgb->red = (RwUInt8)(pixel >> 16);
        rgb->green = (RwUInt8)(pixel >> 8);
        rgb->blue = (RwUInt8)pixel;
        rgb->alpha = 0xff;
        break;

    default:
        RWERROR((E_RW_INVRASTERFORMAT));
        return FALSE;
    }

    return TRUE;
}
#endif

#ifdef NONMATCHING
/* The original keeps TRUE in edi for the lock flags and the result and pushes ebx and edi only once past the compressed
   check (9044's late saves); cl keeps the flags in other registers */
RwBool
_rwD3D9ImageGetFromRaster(void *imageIn, void *rasterIn, RwInt32 flags)
{
    RwImage *image = (RwImage *)imageIn;
    RwRaster *raster = (RwRaster *)rasterIn;
    RwBool unlockPixels = FALSE;
    RwBool unlockPalette = FALSE;

    if (RASTEREXTFROMRASTER(raster)->compressed)
    {
        RWERROR((E_RW_DEVICEERROR, "Conversion from compressed rasters is not supported."));
        return FALSE;
    }

    if (!(raster->privateFlags & rwRASTERPIXELLOCKEDREAD))
    {
        RwRasterLock(raster, 0, rwRASTERLOCKREAD);
        unlockPixels = TRUE;
    }

    if ((raster->cFormat & ((rwRASTERFORMATPAL4 | rwRASTERFORMATPAL8) >> 8)) &&
        !(raster->privateFlags & rwRASTERPALETTELOCKEDREAD))
    {
        RwRasterLockPalette(raster, rwRASTERLOCKREAD);
        unlockPalette = TRUE;
    }

    switch (image->depth)
    {
    case 32:
        D3D9Image32GetFromRaster(image, raster);
        break;

    case 8:
        if (raster->depth == 8 && (raster->cFormat & (rwRASTERFORMATPIXELFORMATMASK >> 8)))
        {
            if (image->stride == raster->stride && raster->width == raster->stride)
            {
                memcpy(image->cpPixels, raster->cpPixels, raster->height * raster->width);
            }
            else
            {
                RwInt32 y;

                for (y = 0; y < raster->height; y++)
                {
                    memcpy(image->cpPixels + image->stride * y, raster->cpPixels + raster->stride * y, raster->width);
                }
            }

            if (raster->palette)
            {
                memcpy(image->palette, raster->palette, 256 * sizeof(RwRGBA));
            }
            else
            {
                RwInt32 i;

                for (i = 0; i < 256; i++)
                {
                    image->palette[i].red = (RwUInt8)i;
                    image->palette[i].green = (RwUInt8)i;
                    image->palette[i].blue = (RwUInt8)i;
                    image->palette[i].alpha = 0xff;
                }
            }
        }
        else
        {
            RWERROR((E_RW_DEVICEERROR, "Conversion from non palettised rasters to 8bit images is not supported."));
        }
        break;

    default:
        RWERROR((E_RW_DEVICEERROR, "Conversion from rasters to 4bit images is not supported."));
        break;
    }

    if (unlockPalette)
    {
        RwRasterUnlockPalette(raster);
    }

    if (unlockPixels)
    {
        RwRasterUnlock(raster);
    }

    return TRUE;
}
#endif

#ifdef NONMATCHING
/* The original saves all four registers first and has one call of D3D9Image32GetFromD3D9Raster, which the default
   format and the 32-bit formats' default both go to; cl keeps the two calls apart, saves only esi before the first and
   swaps eax and ecx in the loops (made external, it's no closer) */
static void
D3D9Image32GetFromRaster(RwImage *image, RwRaster *raster)
{
    RwInt32 format = RwRasterGetFormat(raster) & rwRASTERFORMATPIXELFORMATMASK;
    RwInt32 x, y;

    if (format == rwRASTERFORMATDEFAULT)
    {
        D3D9Image32GetFromD3D9Raster(image, raster);
        return;
    }

    switch (raster->depth)
    {
    case 4:
    case 8:
    {
        RwRGBA *palette = (RwRGBA *)raster->palette;

        if (palette)
        {
            for (y = 0; y < raster->height; y++)
            {
                RwUInt8 *srcPixel = raster->cpPixels + raster->stride * y;
                RwUInt32 *dstPixel = (RwUInt32 *)(image->cpPixels + image->stride * y);

                x = raster->width;
                do
                {
                    *dstPixel++ = ((RwUInt32 *)palette)[*srcPixel++];
                } while (--x);
            }
        }
        else
        {
            for (y = 0; y < raster->height; y++)
            {
                RwUInt8 *srcPixel = raster->cpPixels + raster->stride * y;
                RwUInt32 *dstPixel = (RwUInt32 *)(image->cpPixels + image->stride * y);

                x = raster->width;
                do
                {
                    RwUInt32 lum = *srcPixel++;

                    *dstPixel++ = (0xff << 24) | (lum << 16) | (lum << 8) | lum;
                } while (--x);
            }
        }
        break;
    }

    case 16:
        switch (format)
        {
        case rwRASTERFORMAT1555:
            for (y = 0; y < raster->height; y++)
            {
                RwUInt16 *srcPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);
                RwRGBA *dstPixel = (RwRGBA *)(image->cpPixels + image->stride * y);

                x = raster->width;
                do
                {
                    RwUInt16 pixel = *srcPixel++;

                    dstPixel->red = (RwUInt8)((pixel >> 7) & 0xf8);
                    dstPixel->green = (RwUInt8)((pixel >> 2) & 0xf8);
                    dstPixel->blue = (RwUInt8)(pixel << 3);
                    dstPixel->alpha = (pixel & 0x8000) ? 0xff : 0;
                    dstPixel++;
                } while (--x);
            }
            break;

        case rwRASTERFORMAT565:
            for (y = 0; y < raster->height; y++)
            {
                RwUInt16 *srcPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);
                RwRGBA *dstPixel = (RwRGBA *)(image->cpPixels + image->stride * y);

                x = raster->width;
                do
                {
                    RwUInt16 pixel = *srcPixel++;

                    dstPixel->red = (RwUInt8)((pixel >> 8) & 0xf8);
                    dstPixel->green = (RwUInt8)((pixel >> 3) & 0xfc);
                    dstPixel->blue = (RwUInt8)(pixel << 3);
                    dstPixel->alpha = 0xff;
                    dstPixel++;
                } while (--x);
            }
            break;

        case rwRASTERFORMAT4444:
            for (y = 0; y < raster->height; y++)
            {
                RwUInt16 *srcPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);
                RwRGBA *dstPixel = (RwRGBA *)(image->cpPixels + image->stride * y);

                x = raster->width;
                do
                {
                    RwUInt16 pixel = *srcPixel++;

                    dstPixel->red = (RwUInt8)((pixel >> 4) & 0xf0);
                    dstPixel->green = (RwUInt8)(pixel & 0xf0);
                    dstPixel->blue = (RwUInt8)(pixel << 4);
                    if ((pixel & 0xf000) == 0xf000)
                    {
                        dstPixel->alpha = 0xff;
                    }
                    else
                    {
                        dstPixel->alpha = (RwUInt8)((pixel >> 8) & 0xf0);
                    }
                    dstPixel++;
                } while (--x);
            }
            break;

        case rwRASTERFORMAT555:
            for (y = 0; y < raster->height; y++)
            {
                RwUInt16 *srcPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);
                RwRGBA *dstPixel = (RwRGBA *)(image->cpPixels + image->stride * y);

                x = raster->width;
                do
                {
                    RwUInt16 pixel = *srcPixel++;

                    dstPixel->red = (RwUInt8)((pixel >> 7) & 0xf8);
                    dstPixel->green = (RwUInt8)((pixel >> 2) & 0xf8);
                    dstPixel->blue = (RwUInt8)(pixel << 3);
                    dstPixel->alpha = 0xff;
                    dstPixel++;
                } while (--x);
            }
            break;
        }
        break;

    case 24:
    case 32:
        switch (RASTEREXTFROMRASTER(raster->parent)->d3dFormat)
        {
        case D3DFMT_X8R8G8B8:
            for (y = 0; y < raster->height; y++)
            {
                RwUInt32 *srcPixel = (RwUInt32 *)(raster->cpPixels + raster->stride * y);
                RwRGBA *dstPixel = (RwRGBA *)(image->cpPixels + image->stride * y);

                x = raster->width;
                do
                {
                    RwUInt32 pixel = *srcPixel++;

                    dstPixel->red = (RwUInt8)(pixel >> 16);
                    dstPixel->green = (RwUInt8)(pixel >> 8);
                    dstPixel->blue = (RwUInt8)pixel;
                    dstPixel->alpha = 0xff;
                    dstPixel++;
                } while (--x);
            }
            break;

        case D3DFMT_A8R8G8B8:
            for (y = 0; y < raster->height; y++)
            {
                RwUInt32 *srcPixel = (RwUInt32 *)(raster->cpPixels + raster->stride * y);
                RwRGBA *dstPixel = (RwRGBA *)(image->cpPixels + image->stride * y);

                x = raster->width;
                do
                {
                    RwUInt32 pixel = *srcPixel++;

                    dstPixel->red = (RwUInt8)(pixel >> 16);
                    dstPixel->green = (RwUInt8)(pixel >> 8);
                    dstPixel->blue = (RwUInt8)pixel;
                    dstPixel->alpha = (RwUInt8)(pixel >> 24);
                    dstPixel++;
                } while (--x);
            }
            break;

        case D3DFMT_A2R10G10B10:
            for (y = 0; y < raster->height; y++)
            {
                RwUInt32 *srcPixel = (RwUInt32 *)(raster->cpPixels + raster->stride * y);
                RwRGBA *dstPixel = (RwRGBA *)(image->cpPixels + image->stride * y);

                x = raster->width;
                do
                {
                    RwUInt32 pixel = *srcPixel++;

                    dstPixel->red = (RwUInt8)(pixel >> 22);
                    dstPixel->green = (RwUInt8)(pixel >> 12);
                    dstPixel->blue = (RwUInt8)(pixel >> 2);
                    dstPixel->alpha = (RwUInt8)((pixel >> 30) * 0x55);
                    dstPixel++;
                } while (--x);
            }
            break;

        default:
            D3D9Image32GetFromD3D9Raster(image, raster);
            break;
        }
        break;

    default:
        RWERROR((E_RW_INVRASTERDEPTH));
        break;
    }
}
#endif

/* From a pixel of each format to RwRGBA */

static void
D3D9ConvR5G5B5ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)((pixIn >> 7) & 0xf8);
    rgbOut->green = (RwUInt8)((pixIn >> 2) & 0xf8);
    rgbOut->blue = (RwUInt8)(pixIn << 3);
    rgbOut->alpha = 0xff;
}

static void
D3D9ConvR5G6B5ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)((pixIn >> 8) & 0xf8);
    rgbOut->green = (RwUInt8)((pixIn >> 3) & 0xfc);
    rgbOut->blue = (RwUInt8)(pixIn << 3);
    rgbOut->alpha = 0xff;
}

static void
D3D9ConvL6V5U5ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)(pixIn << 3);
    rgbOut->green = (RwUInt8)((pixIn >> 2) & 0xf8);
    rgbOut->blue = (RwUInt8)((pixIn >> 8) & 0xfc);
    rgbOut->alpha = 0xff;
}

/* cl makes the alpha branchless (and, neg, sbb) where the original tests ah and branches; the sign test, (x >> 15) & 1
   and == 0x8000 forms all came out branchless or longer */
static void
D3D9ConvA1R5G5B5ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    if (pixIn & 0x8000)
    {
        rgbOut->alpha = 0xff;
    }
    else
    {
        rgbOut->alpha = 0;
    }
    rgbOut->red = (RwUInt8)((pixIn >> 7) & 0xf8);
    rgbOut->green = (RwUInt8)((pixIn >> 2) & 0xf8);
    rgbOut->blue = (RwUInt8)(pixIn << 3);
}

static void
D3D9ConvA4R4G4B4ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    if ((pixIn & 0xf000) == 0xf000)
    {
        rgbOut->alpha = 0xff;
    }
    else
    {
        rgbOut->alpha = (RwUInt8)((pixIn >> 8) & 0xf0);
    }
    rgbOut->red = (RwUInt8)((pixIn >> 4) & 0xf0);
    rgbOut->green = (RwUInt8)(pixIn & 0xf0);
    rgbOut->blue = (RwUInt8)(pixIn << 4);
}

static void
D3D9ConvA8R3G3B2ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)(pixIn & 0xe0);
    rgbOut->green = (RwUInt8)((pixIn & 0x1c) << 3);
    rgbOut->blue = (RwUInt8)(pixIn << 6);
    rgbOut->alpha = (RwUInt8)(pixIn >> 8);
}

static void
D3D9ConvR3G3B2ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)(pixIn & 0xe0);
    rgbOut->green = (RwUInt8)((pixIn & 0x1c) << 3);
    rgbOut->blue = (RwUInt8)(pixIn << 6);
    rgbOut->alpha = 0xff;
}

static void
D3D9ConvX4R4G4B4ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)((pixIn >> 4) & 0xf0);
    rgbOut->green = (RwUInt8)(pixIn & 0xf0);
    rgbOut->blue = (RwUInt8)(pixIn << 4);
    rgbOut->alpha = 0xff;
}

static void
D3D9ConvX8R8G8B8ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)(pixIn >> 16);
    rgbOut->green = (RwUInt8)(pixIn >> 8);
    rgbOut->blue = (RwUInt8)pixIn;
    rgbOut->alpha = 0xff;
}

static void
D3D9ConvX8B8G8R8ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)pixIn;
    rgbOut->green = (RwUInt8)(pixIn >> 8);
    rgbOut->blue = (RwUInt8)(pixIn >> 16);
    rgbOut->alpha = 0xff;
}

static void
D3D9ConvV8U8ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)pixIn;
    rgbOut->green = (RwUInt8)(pixIn >> 8);
    rgbOut->blue = 0;
    rgbOut->alpha = 0xff;
}

static void
D3D9ConvA8R8G8B8ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)(pixIn >> 16);
    rgbOut->green = (RwUInt8)(pixIn >> 8);
    rgbOut->blue = (RwUInt8)pixIn;
    rgbOut->alpha = (RwUInt8)(pixIn >> 24);
}

static void
D3D9ConvA8B8G8R8ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)pixIn;
    rgbOut->green = (RwUInt8)(pixIn >> 8);
    rgbOut->blue = (RwUInt8)(pixIn >> 16);
    rgbOut->alpha = (RwUInt8)(pixIn >> 24);
}

static void
D3D9ConvL8ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)pixIn;
    rgbOut->green = (RwUInt8)pixIn;
    rgbOut->blue = (RwUInt8)pixIn;
    rgbOut->alpha = 0xff;
}

static void
D3D9ConvA8ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = 0xff;
    rgbOut->green = 0xff;
    rgbOut->blue = 0xff;
    rgbOut->alpha = (RwUInt8)pixIn;
}

static void
D3D9ConvA4L4ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)(pixIn << 4);
    rgbOut->green = (RwUInt8)(pixIn << 4);
    rgbOut->blue = (RwUInt8)(pixIn << 4);
    if (pixIn >= 0xf0)
    {
        rgbOut->alpha = 0xff;
    }
    else
    {
        rgbOut->alpha = (RwUInt8)(pixIn & 0xf0);
    }
}

static void
D3D9ConvA8L8ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)pixIn;
    rgbOut->green = (RwUInt8)pixIn;
    rgbOut->blue = (RwUInt8)pixIn;
    rgbOut->alpha = (RwUInt8)(pixIn >> 8);
}

static void
D3D9ConvL16ToR8G8B8A8(RwRGBA *rgbOut, RwUInt32 pixIn)
{
    rgbOut->red = (RwUInt8)(pixIn >> 8);
    rgbOut->green = (RwUInt8)(pixIn >> 8);
    rgbOut->blue = (RwUInt8)(pixIn >> 8);
    rgbOut->alpha = 0xff;
}

/* FAKEMATCH (#457): static in the SDK's object, whose compiler still passes its arguments on the stack, where cl gives
   a static that's only called registers of its own (the raster in ebx) */
void
D3D9Image32GetFromD3D9Raster(RwImage *image, RwRaster *raster)
{
    D3D9ConvToRGBAFn convFn = NULL;
    RwInt32 x, y;

    switch (RASTEREXTFROMRASTER(raster->parent)->d3dFormat)
    {
    case D3DFMT_X1R5G5B5:
        convFn = D3D9ConvR5G5B5ToR8G8B8A8;
        break;
    case D3DFMT_R5G6B5:
        convFn = D3D9ConvR5G6B5ToR8G8B8A8;
        break;
    case D3DFMT_A1R5G5B5:
        convFn = D3D9ConvA1R5G5B5ToR8G8B8A8;
        break;
    case D3DFMT_A4R4G4B4:
        convFn = D3D9ConvA4R4G4B4ToR8G8B8A8;
        break;
    case D3DFMT_L8:
        convFn = D3D9ConvL8ToR8G8B8A8;
        break;
    case D3DFMT_A8:
        convFn = D3D9ConvA8ToR8G8B8A8;
        break;
    case D3DFMT_X8R8G8B8:
        convFn = D3D9ConvX8R8G8B8ToR8G8B8A8;
        break;

    case D3DFMT_A8R8G8B8:
        convFn = D3D9ConvA8R8G8B8ToR8G8B8A8;
        break;
    case D3DFMT_A8R3G3B2:
        convFn = D3D9ConvA8R3G3B2ToR8G8B8A8;
        break;
    case D3DFMT_R3G3B2:
        convFn = D3D9ConvR3G3B2ToR8G8B8A8;
        break;
    case D3DFMT_X4R4G4B4:
        convFn = D3D9ConvX4R4G4B4ToR8G8B8A8;
        break;
    case D3DFMT_A4L4:
        convFn = D3D9ConvA4L4ToR8G8B8A8;
        break;
    case D3DFMT_A8L8:
        convFn = D3D9ConvA8L8ToR8G8B8A8;
        break;
    case D3DFMT_L16:
        convFn = D3D9ConvL16ToR8G8B8A8;
        break;    case D3DFMT_V8U8:
    case D3DFMT_CxV8U8:
        convFn = D3D9ConvV8U8ToR8G8B8A8;
        break;
    case D3DFMT_L6V5U5:
        convFn = D3D9ConvL6V5U5ToR8G8B8A8;
        break;
    case D3DFMT_A8B8G8R8:
    case D3DFMT_Q8W8V8U8:
        convFn = D3D9ConvA8B8G8R8ToR8G8B8A8;
        break;
    case D3DFMT_X8B8G8R8:
    case D3DFMT_X8L8V8U8:
        convFn = D3D9ConvX8B8G8R8ToR8G8B8A8;
        break;

    }

    switch (raster->depth)
    {
    case 4:
    case 8:
        for (y = 0; y < raster->height; y++)
        {
            RwUInt8 *srcPixel = raster->cpPixels + raster->stride * y;
            RwRGBA *dstPixel = (RwRGBA *)(image->cpPixels + image->stride * y);

            x = raster->width;
            do
            {
                convFn(dstPixel, *srcPixel);
                srcPixel++;
                dstPixel++;
            } while (--x);
        }
        break;

    case 16:
        for (y = 0; y < raster->height; y++)
        {
            RwUInt16 *srcPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);
            RwRGBA *dstPixel = (RwRGBA *)(image->cpPixels + image->stride * y);

            x = raster->width;
            do
            {
                convFn(dstPixel, *srcPixel);
                srcPixel++;
                dstPixel++;
            } while (--x);
        }
        break;

    case 32:
        for (y = 0; y < raster->height; y++)
        {
            RwUInt32 *srcPixel = (RwUInt32 *)(raster->cpPixels + raster->stride * y);
            RwRGBA *dstPixel = (RwRGBA *)(image->cpPixels + image->stride * y);

            x = raster->width;
            do
            {
                convFn(dstPixel, *srcPixel);
                srcPixel++;
                dstPixel++;
            } while (--x);
        }
        break;

    default:
        RWERROR((E_RW_INVRASTERDEPTH));
        break;
    }
}

#ifdef NONMATCHING
/* The original's compiler threads the alpha search's break straight to the 8-bit alpha result and knows alphaBits < 8
   when the rows run out; cl tests alphaBits again after the loops. It also keeps the image in ebx, the depth in ebp and
   width, palette and height in a 12-byte frame, y in the image's argument slot, where cl keeps the image in ebp and has
   a 4-byte frame. With the palette search setting a flag (i isn't used after the loops), cl no longer unrolls the
   16-entry loop by 8 (581 bytes to 385). The original's 4-bit search returns 0x4600 directly and the rest test depth
   with a return each, where cl makes the last return branchless (neg, sbb); written as `if (depth != 4) return ...;
   return ...;` cl has the original's direct 0x4600 but picks the other with a jne between two movs (392), and
   `depth == 4` first, with or without an else, is 397 */
RwInt32
_rwD3D9ImageFindFormat(RwImage *image)
{
    RwInt32 depth = image->depth;
    RwInt32 width, height, x, y;

    if (depth == 4 || depth == 8)
    {
        RwRGBA *palette;
        RwUInt8 *pixels;
        RwBool paletteHasAlpha = FALSE;
        RwInt32 i;

        width = image->width;
        palette = image->palette;
        height = image->height;
        pixels = image->cpPixels;

        if (depth == 4)
        {
            for (i = 0; i < 16; i++)
            {
                if (palette[i].alpha != 0xff)
                {
                    paletteHasAlpha = TRUE;
                    break;
                }
            }
        }
        else
        {
            for (i = 0; i < 256; i++)
            {
                if (palette[i].alpha != 0xff)
                {
                    paletteHasAlpha = TRUE;
                    break;
                }
            }
        }

        if (paletteHasAlpha)
        {
            for (y = 0; y < height; y++)
            {
                RwUInt8 *pixel = pixels;

                for (x = 0; x < width; x++)
                {
                    if (palette[*pixel].alpha != 0xff)
                    {
                        return (depth == 4) ? (rwRASTERFORMATPAL4 | rwRASTERFORMAT8888)
                                            : (rwRASTERFORMATPAL8 | rwRASTERFORMAT8888);
                    }
                    pixel++;
                }
                pixels += image->stride;
            }
        }

        return (depth == 4) ? (rwRASTERFORMATPAL4 | rwRASTERFORMAT888) : (rwRASTERFORMATPAL8 | rwRASTERFORMAT888);
    }
    else
    {
        RwInt32 alphaBits = 0;
        RwUInt8 *pixels = image->cpPixels;

        width = image->width;

        for (y = 0; y < image->height; y++)
        {
            RwRGBA *pixel = (RwRGBA *)pixels;

            for (x = 0; x < width; x++)
            {
                if (pixel->alpha < 0xff)
                {
                    if (pixel->alpha > 0xf)
                    {
                        alphaBits = 8;
                        break;
                    }
                    alphaBits = 1;
                }
                pixel++;
            }

            if (alphaBits >= 8)
            {
                break;
            }

            pixels += image->stride;
        }

        if (alphaBits >= 8)
        {
            if (_RwD3D9AdapterInformation.colorDepth > 16 && _rwD3D9CheckValidTextureFormat(D3DFMT_A8R8G8B8))
            {
                return rwRASTERFORMAT8888;
            }

            return _rwD3D9CheckValidTextureFormat(D3DFMT_A4R4G4B4) ? rwRASTERFORMAT4444 : rwRASTERFORMAT1555;
        }
        else if (alphaBits)
        {
            if (_RwD3D9AdapterInformation.colorDepth > 16)
            {
                return _rwD3D9CheckValidTextureFormat(D3DFMT_A8R8G8B8) ? rwRASTERFORMAT8888 : rwRASTERFORMAT1555;
            }

            return rwRASTERFORMAT1555;
        }
        else
        {
            if (_RwD3D9AdapterInformation.colorDepth > 16)
            {
                return _rwD3D9CheckValidTextureFormat(D3DFMT_X8R8G8B8) ? rwRASTERFORMAT888 : rwRASTERFORMAT565;
            }

            return rwRASTERFORMAT565;
        }
    }
}
#endif

#ifdef NONMATCHING
/* Register allocation: the original keeps the raster in ebx and the type in edi, cl the other way round, whatever order
   type is computed in */
RwBool
_rwD3D9ImageFindRasterFormat(void *rasterIn, void *imageIn, RwInt32 flags)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    RwImage *image = (RwImage *)imageIn;
    RwInt32 type = flags & rwRASTERTYPEMASK;
    RwInt32 format;

    raster->width = image->width;
    raster->depth = 0;
    raster->height = image->height;

    switch (type)
    {
    case rwRASTERTYPENORMAL:
        _rwD3D9CheckRasterSize(&raster->width, &raster->height, flags);
        format = _rwD3D9ImageFindFormat(image);
        return _rwD3D9CheckRasterFormat(raster, (flags & ~(rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP)) | format);

    case rwRASTERTYPETEXTURE:
    case rwRASTERTYPECAMERATEXTURE:
        _rwD3D9CheckRasterSize(&raster->width, &raster->height, flags);
        format = _rwD3D9ImageFindFormat(image);
        return _rwD3D9CheckRasterFormat(raster,
                                        type | format | (flags & (rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP)));

    case rwRASTERTYPEZBUFFER:
    case rwRASTERTYPECAMERA:
        return _rwD3D9CheckRasterFormat(raster, flags);

    default:
        RWERROR((E_RW_INVRASTERFORMAT));
        return FALSE;
    }
}
#endif

#ifdef NONMATCHING
/* The original inlines the 16-bit converters with 9044's registers and keeps the result of the lock tests in other
   slots; cl's frame and registers differ throughout */
RwBool
_rwD3D9RasterSetFromImage(void *rasterIn, void *imageIn, RwInt32 flags)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    RwImage *image = (RwImage *)imageIn;
    _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);
    RwInt32 format;
    RwInt32 palettised;
    RwBool pixelsLocked = FALSE;
    RwBool paletteLocked = FALSE;
    RwUInt16 palette[256];
    RwInt32 x, y;

    if (rasExt->compressed)
    {
        RWERROR((E_RW_DEVICEERROR, "Conversion to compressed rasters is not supported."));
        return FALSE;
    }

    format = RwRasterGetFormat(raster);

    if (raster->cType == rwRASTERTYPENORMAL)
    {
        rasExt->alpha = _rwRasterConvTable[(_rwD3D9ImageFindFormat(image) >> 8) & 0xf].alpha;
    }
    else if (rasExt->d3dFormat == D3DFMT_P8)
    {
        if ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMAT8888)
        {
            rasExt->alpha = TRUE;
        }
        else
        {
            rasExt->alpha = FALSE;
        }
    }
    else
    {
        rasExt->alpha = _rwD3D9PixelFormatInfo[rasExt->d3dFormat].alpha;
    }

    if (rasExt->alpha && raster->parent != raster)
    {
        RASTEREXTFROMRASTER(raster->parent)->alpha = TRUE;
    }

    if (raster->width != image->width || raster->height != image->height)
    {
        image = RwImageCreateResample(image, raster->width, raster->height);
    }

    if (raster->privateFlags & rwRASTERPIXELLOCKEDWRITE)
    {
        pixelsLocked = TRUE;
    }
    else if (!RwRasterLock(raster, 0, rwRASTERLOCKWRITE | rwRASTERLOCKNOFETCH))
    {
        return FALSE;
    }

    palettised = format & (rwRASTERFORMATPAL4 | rwRASTERFORMATPAL8);

    if (palettised)
    {
        if (raster->privateFlags & rwRASTERPALETTELOCKEDWRITE)
        {
            paletteLocked = TRUE;
        }
        else if (!RwRasterLockPalette(raster, rwRASTERLOCKWRITE | rwRASTERLOCKNOFETCH))
        {
            return FALSE;
        }
    }

    switch (raster->depth)
    {
    case 4:
    case 8:
        D3D9RasterPalletizedSetFromImage(raster, image);
        break;

    case 16:
        if (image->depth == 4 || image->depth == 8)
        {
            D3D9ConvFromRGBAFn convFn = D3D9SelectConvertFn(rasExt->d3dFormat);
            RwInt32 i;

            if (image->depth == 4)
            {
                for (i = 0; i < 16; i++)
                {
                    palette[i] = (RwUInt16)convFn(&image->palette[i]);
                }
            }
            else
            {
                for (i = 0; i < 256; i++)
                {
                    palette[i] = (RwUInt16)convFn(&image->palette[i]);
                }
            }

            for (y = 0; y < raster->height; y++)
            {
                RwUInt8 *srcPixel = image->cpPixels + image->stride * y;
                RwUInt16 *dstPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);

                for (x = 0; x < raster->width; x++)
                {
                    *dstPixel++ = palette[*srcPixel++];
                }
            }
        }
        else if (image->depth == 32)
        {
            switch (rasExt->d3dFormat)
            {
            case D3DFMT_R5G6B5:
                for (y = 0; y < raster->height; y++)
                {
                    RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                    RwUInt16 *dstPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = (RwUInt16)(((srcPixel->red & 0xf8) << 8) | ((srcPixel->green & 0xfc) << 3) |
                                                 (srcPixel->blue >> 3));
                        srcPixel++;
                    }
                }
                break;

            case D3DFMT_X1R5G5B5:
                for (y = 0; y < raster->height; y++)
                {
                    RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                    RwUInt16 *dstPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = (RwUInt16)(((srcPixel->red & 0xf8) << 7) | ((srcPixel->green & 0xf8) << 2) |
                                                 (srcPixel->blue >> 3));
                        srcPixel++;
                    }
                }
                break;

            case D3DFMT_A1R5G5B5:
                for (y = 0; y < raster->height; y++)
                {
                    RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                    RwUInt16 *dstPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = (RwUInt16)(((srcPixel->alpha & 0x80) << 8) | ((srcPixel->red & 0xf8) << 7) |
                                                 ((srcPixel->green & 0xf8) << 2) | (srcPixel->blue >> 3));
                        srcPixel++;
                    }
                }
                break;

            case D3DFMT_A4R4G4B4:
                for (y = 0; y < raster->height; y++)
                {
                    RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                    RwUInt16 *dstPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = (RwUInt16)(((srcPixel->alpha & 0xf0) << 8) | ((srcPixel->red & 0xf0) << 4) |
                                                 (srcPixel->green & 0xf0) | (srcPixel->blue >> 4));
                        srcPixel++;
                    }
                }
                break;

            default:
            {
                D3D9ConvFromRGBAFn convFn = D3D9SelectConvertFn(rasExt->d3dFormat);

                for (y = 0; y < raster->height; y++)
                {
                    RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                    RwUInt16 *dstPixel = (RwUInt16 *)(raster->cpPixels + raster->stride * y);

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = (RwUInt16)convFn(srcPixel++);
                    }
                }
                break;
            }
            }
        }
        break;

    case 24:
    case 32:
        D3D9Raster24_32LinearSetFromImage(raster, image);
        break;

    case 64:
    case 128:
        break;

    default:
        RWERROR((E_RW_INVRASTERDEPTH));
        break;
    }

    if (palettised && !paletteLocked)
    {
        RwRasterUnlockPalette(raster);
    }

    if (!pixelsLocked)
    {
        RwRasterUnlock(raster);
    }

    if (image != (RwImage *)imageIn)
    {
        RwImageDestroy(image);
    }

    return TRUE;
}
#endif

/* FAKEMATCH (#457): external, see its declaration */
D3D9ConvFromRGBAFn
D3D9SelectConvertFn(D3DFORMAT format)
{
    D3D9ConvFromRGBAFn convFn = NULL;

    switch (format)
    {
    case D3DFMT_X1R5G5B5:
        convFn = D3D9ConvR8G8B8A8ToR5G5B5;
        break;
    case D3DFMT_R5G6B5:
        convFn = D3D9ConvR8G8B8A8ToR5G6B5;
        break;
    case D3DFMT_A1R5G5B5:
        convFn = D3D9ConvR8G8B8A8ToA1R5G5B5;
        break;
    case D3DFMT_A4R4G4B4:
        convFn = D3D9ConvR8G8B8A8ToA4R4G4B4;
        break;
    case D3DFMT_A8R3G3B2:
        convFn = D3D9ConvR8G8B8A8ToA8R3G3B2;
        break;
    case D3DFMT_L8:
        convFn = D3D9ConvR8G8B8A8ToL8;
        break;
    case D3DFMT_X8R8G8B8:
        convFn = D3D9ConvR8G8B8A8ToX8R8G8B8;
        break;

    case D3DFMT_A8R8G8B8:
        convFn = D3D9ConvR8G8B8A8ToA8R8G8B8;
        break;
    case D3DFMT_X4R4G4B4:
        convFn = D3D9ConvR8G8B8A8ToR4G4B4;
        break;
    case D3DFMT_A8L8:
        convFn = D3D9ConvR8G8B8A8ToA8L8;
        break;
    case D3DFMT_L16:
        convFn = D3D9ConvR8G8B8A8ToL16;
        break;    case D3DFMT_V8U8:
    case D3DFMT_CxV8U8:
        convFn = D3D9ConvR8G8B8A8ToV8U8;
        break;
    case D3DFMT_L6V5U5:
        convFn = D3D9ConvR8G8B8A8ToL6V5U5;
        break;
    case D3DFMT_A8B8G8R8:
    case D3DFMT_Q8W8V8U8:
        convFn = D3D9ConvR8G8B8A8ToA8B8G8R8;
        break;
    case D3DFMT_X8B8G8R8:
    case D3DFMT_X8L8V8U8:
        convFn = D3D9ConvR8G8B8A8ToX8B8G8R8;
        break;

    }

    return convFn;
}

/* From RwRGBA to a pixel of each format */

static RwUInt32
D3D9ConvR8G8B8A8ToR5G5B5(const RwRGBA *rgbIn)
{
    return ((rgbIn->red & 0xf8) << 7) | ((rgbIn->green & 0xf8) << 2) | (rgbIn->blue >> 3);
}

static RwUInt32
D3D9ConvR8G8B8A8ToR5G6B5(const RwRGBA *rgbIn)
{
    return ((rgbIn->red & 0xf8) << 8) | ((rgbIn->green & 0xfc) << 3) | (rgbIn->blue >> 3);
}

static RwUInt32
D3D9ConvR8G8B8A8ToA1R5G5B5(const RwRGBA *rgbIn)
{
    return ((rgbIn->alpha & 0x80) << 8) | ((rgbIn->red & 0xf8) << 7) | ((rgbIn->green & 0xf8) << 2) |
           (rgbIn->blue >> 3);
}

/* The original holds rgbIn in esi (pushing it) where cl uses ecx and no save */
static RwUInt32
D3D9ConvR8G8B8A8ToA4R4G4B4(const RwRGBA *rgbIn)
{
    return (((rgbIn->alpha & 0xf0) << 8) | ((rgbIn->red & 0xf0) << 4) | (rgbIn->green & 0xf0)) | (rgbIn->blue >> 4);
}

/* cl ORs red in before alpha whatever order the source gives; the original loads alpha into dh first */
static RwUInt32
D3D9ConvR8G8B8A8ToA8R3G3B2(const RwRGBA *rgbIn)
{
    return (rgbIn->red & 0xe0) | (rgbIn->alpha << 8) | ((rgbIn->green & 0xe0) >> 3) | (rgbIn->blue >> 6);
}

/* The original ORs 0xf00 into red before the shift (or ah, 0xf); cl folds the constant in last, whatever order the
   source gives */
static RwUInt32
D3D9ConvR8G8B8A8ToR4G4B4(const RwRGBA *rgbIn)
{
    return 0xf000 | ((rgbIn->red & 0xf0) << 4) | (rgbIn->green & 0xf0) | (rgbIn->blue >> 4);
}

static RwUInt32
D3D9ConvR8G8B8A8ToL6V5U5(const RwRGBA *rgbIn)
{
    return ((rgbIn->blue & 0xfc) << 8) | ((rgbIn->green & 0xf8) << 2) | (rgbIn->red >> 3);
}

static RwUInt32
D3D9ConvR8G8B8A8ToX8R8G8B8(const RwRGBA *rgbIn)
{
    return (0xff << 24) | (rgbIn->red << 16) | (rgbIn->green << 8) | rgbIn->blue;
}

static RwUInt32
D3D9ConvR8G8B8A8ToX8B8G8R8(const RwRGBA *rgbIn)
{
    return (0xff << 24) | (rgbIn->blue << 16) | (rgbIn->green << 8) | rgbIn->red;
}

static RwUInt32
D3D9ConvR8G8B8A8ToA8R8G8B8(const RwRGBA *rgbIn)
{
    return (rgbIn->alpha << 24) | (rgbIn->red << 16) | (rgbIn->green << 8) | rgbIn->blue;
}

static RwUInt32
D3D9ConvR8G8B8A8ToA8B8G8R8(const RwRGBA *rgbIn)
{
    return (rgbIn->alpha << 24) | (rgbIn->blue << 16) | (rgbIn->green << 8) | rgbIn->red;
}

static RwUInt32
D3D9ConvR8G8B8A8ToV8U8(const RwRGBA *rgbIn)
{
    return (rgbIn->green << 8) | rgbIn->red;
}

/* The original holds rgbIn in esi (pushing it) where cl uses ecx */
static RwUInt32
D3D9ConvR8G8B8A8ToL8(const RwRGBA *rgbIn)
{
    return (RwUInt32)D3D9LUMINANCE(rgbIn) * rgbIn->alpha / 255;
}

/* The original holds rgbIn in esi (pushing it) where cl uses ecx */
static RwUInt32
D3D9ConvR8G8B8A8ToA8L8(const RwRGBA *rgbIn)
{
    return (rgbIn->alpha << 8) | D3D9LUMINANCE(rgbIn);
}

/* The original computes the luminance's terms in other registers (esi for the blue term) */
static RwUInt32
D3D9ConvR8G8B8A8ToL16(const RwRGBA *rgbIn)
{
    return ((rgbIn->red * 30 + rgbIn->green * 59 + rgbIn->blue * 11) * rgbIn->alpha / 25500) * 255;
}

#ifdef NONMATCHING
/* The original adds the plugin offset before saving esi and edi and its loops have 9044's registers and scheduling;
   cl's comes out 0x1c bytes shorter */
static void
D3D9RasterPalletizedSetFromImage(RwRaster *raster, RwImage *image)
{
    _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);
    RwUInt8 palette[256];
    RwPalQuant palQuant;
    RwInt32 x, y, i;

    if ((raster->cFormat & (rwRASTERFORMATPIXELFORMATMASK >> 8)) == (rwRASTERFORMATLUM8 >> 8))
    {
        RwInt32 numColors;

        if (rasExt->d3dFormat == D3DFMT_R3G3B2)
        {
            if (image->depth == 4 || image->depth == 8)
            {
                numColors = 1 << image->depth;
                for (i = 0; i < numColors; i++)
                {
                    RwRGBA *color = &image->palette[i];

                    palette[i] = (RwUInt8)((color->red & 0xe0) | ((color->green & 0xe0) >> 3) | (color->blue >> 6));
                }

                for (y = 0; y < raster->height; y++)
                {
                    RwUInt8 *srcPixel = image->cpPixels + image->stride * y;
                    RwUInt8 *dstPixel = raster->cpPixels + raster->stride * y;

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = palette[*srcPixel++];
                    }
                }
            }
            else
            {
                for (y = 0; y < raster->height; y++)
                {
                    RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                    RwUInt8 *dstPixel = raster->cpPixels + raster->stride * y;

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = (RwUInt8)((srcPixel->red & 0xe0) | ((srcPixel->green & 0xe0) >> 3) |
                                                (srcPixel->blue >> 6));
                        srcPixel++;
                    }
                }
            }
        }
        else if (rasExt->d3dFormat == D3DFMT_A4L4)
        {
            if (image->depth == 4 || image->depth == 8)
            {
                numColors = 1 << image->depth;
                for (i = 0; i < numColors; i++)
                {
                    RwRGBA *color = &image->palette[i];

                    palette[i] = (RwUInt8)((D3D9LUMINANCE(color) >> 4) | (color->alpha & 0xf0));
                }

                for (y = 0; y < raster->height; y++)
                {
                    RwUInt8 *srcPixel = image->cpPixels + image->stride * y;
                    RwUInt8 *dstPixel = raster->cpPixels + raster->stride * y;

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = palette[*srcPixel++];
                    }
                }
            }
            else
            {
                for (y = 0; y < raster->height; y++)
                {
                    RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                    RwUInt8 *dstPixel = raster->cpPixels + raster->stride * y;

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = (RwUInt8)((D3D9LUMINANCE(srcPixel) >> 4) | (srcPixel->alpha & 0xf0));
                        srcPixel++;
                    }
                }
            }
        }
        else if (rasExt->d3dFormat == D3DFMT_A8)
        {
            if (image->depth == 4 || image->depth == 8)
            {
                numColors = 1 << image->depth;
                for (i = 0; i < numColors; i++)
                {
                    palette[i] = image->palette[i].alpha;
                }

                for (y = 0; y < raster->height; y++)
                {
                    RwUInt8 *srcPixel = image->cpPixels + image->stride * y;
                    RwUInt8 *dstPixel = raster->cpPixels + raster->stride * y;

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = palette[*srcPixel++];
                    }
                }
            }
            else
            {
                for (y = 0; y < raster->height; y++)
                {
                    RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                    RwUInt8 *dstPixel = raster->cpPixels + raster->stride * y;

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = srcPixel->alpha;
                        srcPixel++;
                    }
                }
            }
        }
        else
        {
            if (image->depth == 4 || image->depth == 8)
            {
                numColors = 1 << image->depth;
                for (i = 0; i < numColors; i++)
                {
                    RwRGBA *color = &image->palette[i];

                    palette[i] = (RwUInt8)((RwUInt32)D3D9LUMINANCE(color) * color->alpha / 255);
                }

                for (y = 0; y < raster->height; y++)
                {
                    RwUInt8 *srcPixel = image->cpPixels + image->stride * y;
                    RwUInt8 *dstPixel = raster->cpPixels + raster->stride * y;

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = palette[*srcPixel++];
                    }
                }
            }
            else
            {
                for (y = 0; y < raster->height; y++)
                {
                    RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                    RwUInt8 *dstPixel = raster->cpPixels + raster->stride * y;

                    for (x = 0; x < raster->width; x++)
                    {
                        *dstPixel++ = (RwUInt8)((RwUInt32)D3D9LUMINANCE(srcPixel) * srcPixel->alpha / 255);
                        srcPixel++;
                    }
                }
            }
        }
    }
    else if (image->depth == 4 || image->depth == 8)
    {
        if (image->stride == raster->stride && raster->width == raster->stride)
        {
            memcpy(raster->cpPixels, image->cpPixels, raster->height * raster->width);
        }
        else
        {
            for (y = 0; y < raster->height; y++)
            {
                memcpy(raster->cpPixels + raster->stride * y, image->cpPixels + image->stride * y, raster->width);
            }
        }

        if (!rasExt->lockedMipLevel && raster->palette)
        {
            memcpy(raster->palette, image->palette, (1 << image->depth) * sizeof(RwRGBA));
        }
    }
    else
    {
        RwImage *palImage = RwImageCreate(image->width, image->height, raster->depth);

        if (palImage)
        {
            RwImageAllocatePixels(palImage);

            if (RwPalQuantInit(&palQuant))
            {
                RwPalQuantAddImage(&palQuant, image, 1.0f);
                RwPalQuantResolvePalette(palImage->palette, 1 << raster->depth, &palQuant);
                RwPalQuantMatchImage(palImage->cpPixels, palImage->stride, palImage->depth, FALSE, &palQuant, image);
                RwPalQuantTerm(&palQuant);

                if (rasExt->alpha &&
                    (_rwD3D9ImageFindFormat(palImage) & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMAT888)
                {
                    raster->cFormat &= ~(rwRASTERFORMAT8888 >> 8);
                    raster->cFormat |= rwRASTERFORMAT888 >> 8;
                    rasExt->alpha = FALSE;
                }

                D3D9RasterPalletizedSetFromImage(raster, palImage);
                RwImageDestroy(palImage);
            }
        }
    }
}
#endif

#ifdef NONMATCHING
/* cl gives this static, which is only called, register arguments; the original inlines D3D9SelectConvertFn twice and
   has 9044's registers */
static void
D3D9Raster24_32LinearSetFromImage(RwRaster *raster, RwImage *image)
{
    _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);
    RwUInt32 palette[256];
    RwInt32 format = RwRasterGetFormat(raster) & rwRASTERFORMATPIXELFORMATMASK;
    RwUInt8 alpha;
    RwInt32 x, y, i;

    if (image->depth == 4 || image->depth == 8)
    {
        if (format == rwRASTERFORMAT888)
        {
            alpha = 0xff;
            for (i = 0; i < (1 << image->depth); i++)
            {
                const RwRGBA *color = &image->palette[i];

                palette[i] = (0xff << 24) | (color->red << 16) | (color->green << 8) | color->blue;
            }
        }
        else if (format == rwRASTERFORMAT8888)
        {
            alpha = 0;
            for (i = 0; i < (1 << image->depth); i++)
            {
                const RwRGBA *color = &image->palette[i];

                palette[i] = (color->alpha << 24) | (color->red << 16) | (color->green << 8) | color->blue;
            }
        }
        else
        {
            D3D9ConvFromRGBAFn convFn = D3D9SelectConvertFn(rasExt->d3dFormat);

            alpha = _rwD3D9PixelFormatInfo[rasExt->d3dFormat].alpha;
            for (i = 0; i < (1 << image->depth); i++)
            {
                palette[i] = convFn(&image->palette[i]);
            }
        }

        for (y = 0; y < raster->height; y++)
        {
            RwUInt8 *srcPixel = image->cpPixels + image->stride * y;
            RwUInt32 *dstPixel = (RwUInt32 *)(raster->cpPixels + raster->stride * y);

            for (x = 0; x < raster->width; x++)
            {
                *dstPixel++ = palette[*srcPixel++];
            }
        }
    }
    else if (image->depth == 32)
    {
        if (format == rwRASTERFORMAT888)
        {
            for (y = 0; y < raster->height; y++)
            {
                RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                RwUInt32 *dstPixel = (RwUInt32 *)(raster->cpPixels + raster->stride * y);

                for (x = 0; x < raster->width; x++)
                {
                    *dstPixel++ = (0xff << 24) | (srcPixel->red << 16) | (srcPixel->green << 8) | srcPixel->blue;
                    srcPixel++;
                }
            }

            rasExt->alpha = FALSE;
            return;
        }
        else if (format == rwRASTERFORMAT8888)
        {
            for (y = 0; y < raster->height; y++)
            {
                RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                RwUInt32 *dstPixel = (RwUInt32 *)(raster->cpPixels + raster->stride * y);

                for (x = 0; x < raster->width; x++)
                {
                    *dstPixel++ = (srcPixel->alpha << 24) | (srcPixel->red << 16) | (srcPixel->green << 8) |
                                  srcPixel->blue;
                    srcPixel++;
                }
            }
        }
        else
        {
            D3D9ConvFromRGBAFn convFn = D3D9SelectConvertFn(rasExt->d3dFormat);

            alpha = _rwD3D9PixelFormatInfo[rasExt->d3dFormat].alpha;
            for (y = 0; y < raster->height; y++)
            {
                RwRGBA *srcPixel = (RwRGBA *)(image->cpPixels + image->stride * y);
                RwUInt32 *dstPixel = (RwUInt32 *)(raster->cpPixels + raster->stride * y);

                for (x = 0; x < raster->width; x++)
                {
                    *dstPixel++ = convFn(srcPixel++);
                }
            }

            if (alpha >= 0xff)
            {
                rasExt->alpha = FALSE;
                return;
            }
        }
    }

    rasExt->alpha = TRUE;
    if (raster->parent != raster)
    {
        RASTEREXTFROMRASTER(raster->parent)->alpha = TRUE;
    }
}
#endif
