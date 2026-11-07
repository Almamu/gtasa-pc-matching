#include <rwcore.h>

/* The SDK's baresamp.obj (rwcore.lib, stamped 48 build 9044) has the same bytes as the game. Android's (baresamp.cpp) */

/* RenderWare's fixed point helpers (macros, not in the DWARF; Android's) */
#define rwFIXEDINTPART(f) ((f) >> 16)
#define rwFIXEDTOREAL(f) ((RwReal)(f) * ((RwReal)(1.0 / 65536.0)))
#define rwFIXEDONE 0x10000 /* 1 in 16.16 fixed point (Android's name, not the original's (unconfirmed)) */

#ifdef NONMATCHING
/* Drafts: the SDK's baresamp.obj has the game's bytes, but its compiler and cl 13 differ all through these.
   ImageResampleGetSpan: cl 13 gives the static function a register calling convention (its callers pass _nEndX and _nY
   in edx and ecx); made non-static it follows the original for 0x50 bytes, then the original keeps nArea in a stack slot
   (fst) and schedules the x87 code differently.
   RwImageResample: the original's frame is 0x70 bytes against 0x2c, with ImageResampleGetAvgPixel inlined differently.
   RwImageCreateResample: the original saves ebx, esi and edi on entry, where cl 13 saves ebx and esi only once the
   source's depth is tested, and the original shares the cleanup for a failed RwImageCreate of ipUse */
static void ImageResampleGetSpan(const RwImage *_image, RwFixed _nStartX, RwFixed _nEndX, RwFixed _nY,
                                 RwRGBAReal *_rrpCol)
{
    RwReal nArea;
    RwReal nScale;
    RwRGBA *rpSpan;

    nArea = rwFIXEDTOREAL(_nEndX - _nStartX);
    rpSpan = ((RwRGBA *)(_image->cpPixels + (rwFIXEDINTPART(_nY) * _image->stride))) + rwFIXEDINTPART(_nStartX);

    if (rwFIXEDINTPART(_nStartX) == rwFIXEDINTPART(_nEndX))
    {
        RwRGBARealFromRwRGBA(_rrpCol, rpSpan);
        nScale = nArea;
        RwRGBARealScale(_rrpCol, _rrpCol, nScale);
    }
    else
    {
        RwRGBAReal rrAdd;
        RwFixed nPos = (rwFIXEDINTPART(_nStartX) << 16) + rwFIXEDONE;

        RwRGBARealFromRwRGBA(_rrpCol, rpSpan);
        nScale = rwFIXEDTOREAL(nPos - _nStartX);
        RwRGBARealScale(_rrpCol, _rrpCol, nScale);

        rpSpan++;
        while (rwFIXEDINTPART(nPos) != rwFIXEDINTPART(_nEndX))
        {
            RwRGBARealFromRwRGBA(&rrAdd, rpSpan);
            RwRGBARealAdd(_rrpCol, _rrpCol, &rrAdd);
            rpSpan++;
            nPos += rwFIXEDONE;
        }

        RwRGBARealFromRwRGBA(&rrAdd, rpSpan);
        nScale = rwFIXEDTOREAL(_nEndX - nPos);
        RwRGBARealScale(&rrAdd, &rrAdd, nScale);
        RwRGBARealAdd(_rrpCol, _rrpCol, &rrAdd);
    }

    nScale = ((RwReal)1) / nArea;
    RwRGBARealScale(_rrpCol, _rrpCol, nScale);
}

/* the original inlines this into RwImageResample, and it has no address of its own, so the draft has to as well (cl 13
   doesn't on its own) */
static __forceinline void ImageResampleGetAvgPixel(const RwImage *_image, RwFixed _nXStart, RwFixed _nXEnd, RwFixed _nYStart,
                                     RwFixed __nYEnd, RwRGBAReal *_rrpCol)
{
    RwReal nArea;
    RwReal nScale;

    nArea = rwFIXEDTOREAL(__nYEnd - _nYStart);

    if (rwFIXEDINTPART(_nYStart) == rwFIXEDINTPART(__nYEnd))
    {
        ImageResampleGetSpan(_image, _nXStart, _nXEnd, _nYStart, _rrpCol);
        RwRGBARealScale(_rrpCol, _rrpCol, nArea);
    }
    else
    {
        RwRGBAReal rrAdd;
        RwFixed nPos;

        ImageResampleGetSpan(_image, _nXStart, _nXEnd, _nYStart, _rrpCol);
        nPos = (rwFIXEDINTPART(_nYStart) << 16) + rwFIXEDONE;
        RwRGBARealScale(_rrpCol, _rrpCol, rwFIXEDTOREAL(nPos - _nYStart));

        while (rwFIXEDINTPART(nPos) != rwFIXEDINTPART(__nYEnd))
        {
            ImageResampleGetSpan(_image, _nXStart, _nXEnd, nPos, &rrAdd);
            RwRGBARealAdd(_rrpCol, &rrAdd, _rrpCol);

            nPos += rwFIXEDONE;
        }

        ImageResampleGetSpan(_image, _nXStart, _nXEnd, nPos, &rrAdd);
        nScale = rwFIXEDTOREAL(__nYEnd - nPos);
        RwRGBARealScale(&rrAdd, &rrAdd, nScale);
        RwRGBARealAdd(_rrpCol, _rrpCol, &rrAdd);
    }

    nScale = ((RwReal)1) / nArea;
    RwRGBARealScale(_rrpCol, _rrpCol, nScale);
}

RwImage *RwImageResample(RwImage *dstImage, const RwImage *srcImage)
{
    RwInt32 nX, nY;
    RwFixed nXPos;
    RwFixed nXDelta;
    RwFixed nYPos;
    RwFixed nYDelta;
    RwInt32 dstWidth, dstHeight;
    RwInt32 srcWidth, srcHeight;

    dstWidth = dstImage->width;
    dstHeight = dstImage->height;
    srcWidth = srcImage->width;
    srcHeight = srcImage->height;

    dstImage->flags |= (srcImage->flags & rwIMAGEGAMMACORRECTED);

    nXDelta = (RwInt32)(((RwReal)srcWidth / (RwReal)dstWidth) * ((RwReal)65536));
    nYDelta = (RwInt32)(((RwReal)srcHeight / (RwReal)dstHeight) * ((RwReal)65536));

    nYPos = 0;
    for (nY = 0; nY < dstHeight; nY++)
    {
        RwRGBA *const rpDstSpan = (RwRGBA *)((dstImage->stride * nY) + dstImage->cpPixels);

        nXPos = 0;
        for (nX = 0; nX < dstWidth; nX++)
        {
            RwRGBAReal rrCol;

            ImageResampleGetAvgPixel(srcImage, nXPos, nXPos + nXDelta - 1, nYPos, nYPos + nYDelta - 1, &rrCol);

            {
                RwInt32 quantize;

                quantize = (RwInt32)(rrCol.red * ((RwReal)255) + ((RwReal)0.5));
                rpDstSpan[nX].red = (RwUInt8)quantize;
                quantize = (RwInt32)(rrCol.green * ((RwReal)255) + ((RwReal)0.5));
                rpDstSpan[nX].green = (RwUInt8)quantize;
                quantize = (RwInt32)(rrCol.blue * ((RwReal)255) + ((RwReal)0.5));
                rpDstSpan[nX].blue = (RwUInt8)quantize;
                quantize = (RwInt32)(rrCol.alpha * ((RwReal)255) + ((RwReal)0.5));
                rpDstSpan[nX].alpha = (RwUInt8)quantize;
            }

            nXPos += nXDelta;
        }

        nYPos += nYDelta;
    }

    return dstImage;
}

RwImage *RwImageCreateResample(const RwImage *srcImage, RwInt32 width, RwInt32 height)
{
    RwImage *dstImage;

    dstImage = RwImageCreate(width, height, 32);
    if (!dstImage)
    {
        return NULL;
    }

    if (!RwImageAllocatePixels(dstImage))
    {
        RwImageDestroy(dstImage);
        return NULL;
    }

    if (srcImage->depth != 32)
    {
        RwImage *ipUse;

        ipUse = RwImageCreate(srcImage->width, srcImage->height, 32);
        if (!ipUse)
        {
            RwImageFreePixels(dstImage);
            RwImageDestroy(dstImage);
            return NULL;
        }

        if (!RwImageAllocatePixels(ipUse))
        {
            RwImageDestroy(ipUse);
            RwImageFreePixels(dstImage);
            RwImageDestroy(dstImage);
            return NULL;
        }

        RwImageCopy(ipUse, srcImage);
        if (!RwImageResample(dstImage, ipUse))
        {
            RwImageFreePixels(ipUse);
            RwImageDestroy(ipUse);
            RwImageFreePixels(dstImage);
            RwImageDestroy(dstImage);
            return NULL;
        }

        RwImageFreePixels(ipUse);
        RwImageDestroy(ipUse);
    }
    else
    {
        if (!RwImageResample(dstImage, srcImage))
        {
            RwImageFreePixels(dstImage);
            RwImageDestroy(dstImage);
            return NULL;
        }
    }

    return dstImage;
}
#endif
