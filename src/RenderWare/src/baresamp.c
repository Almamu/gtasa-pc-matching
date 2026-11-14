#include <rwcore.h>

/* The SDK's baresamp.obj (rwcore.lib, stamped 48 build 9044) has the same bytes as the game. Android's (baresamp.cpp) */

/* RenderWare's fixed point helpers (macros, not in the DWARF; Android's) */
#define rwFIXEDINTPART(f) ((f) >> 16)
#define rwFIXEDTOREAL(f) ((RwReal)(f) * ((RwReal)(1.0 / 65536.0)))
#define rwFIXEDONE 0x10000 /* 1 in 16.16 fixed point (Android's name, not the original's (unconfirmed)) */

#ifdef NONMATCHING
/* (rwline, 2026-11-14) libGTASA's line table (the same SDK code as C++), each row's column reproduced with Android's
   clang (r15c): the statements are ours in order and nesting, the final reciprocal sits at column 27, which is
   `nScale = (((RwReal)1) / nArea);` (a bracket round the whole right-hand side), the loop body's conversion and add
   share line 104 (ours: two lines), and nPos's initialiser has its arithmetic at its first column. The bracketed
   reciprocal changes nothing under VC6 (13). */
/* (rwsched) ImageResampleGetSpan against rwcore.lib's own object (13 instructions off, 225 against 230): not a
   scheduling difference. The original stores nArea as it's made (fst [esp+24h] after the cmp), pops it at the start
   of the else arm (fstp st(0) after push ebx) and at the end of the first arm, so both arms join with an empty x87
   stack, and the tail reloads it (fld 1.0; fdiv [esp+24h]); ours keeps it on the stack through the else arm and
   joins on fdivr. nArea made at the start of each arm (46), the reciprocal taken at the end of each arm (13) and the
   first arm scaling by nArea directly (13) don't change it. */
/* (rw6a) ImageResampleGetSpan: nArea const or initialised where declared, nScale = nArea = ..., nScale declared
   first, the reciprocal scale written directly or with a return at the end of the first arm, rrAdd and nPos at
   function level, nScale = nArea before the first arm's read: VC6 still keeps nArea on the x87 stack (16). */
/* Drafts. ImageResampleGetSpan: VC6 (#1832) gives the original's code but for nArea, which the original also stores
   in a stack slot (fst) and reloads for the last scale, where VC6 keeps it on the x87 stack, so the else arm's x87 code
   is laid out differently. Scaling by nArea and 1 / nArea directly, nArea after rpSpan, initialised declarations and
   the reciprocal kept in nArea don't change it (rwp2a).
   RwImageResample: with rwplcore.h's RwRealToFixed and RwRGBAFromRwRGBAReal it's 0x40a bytes against 0x420, its frame
   0x6c against 0x70 and the registers of the first loads differ.
   (free3, 2026-11-13) 190 sequence-diff instructions. Both hoist the inlined GetAvgPixel's nArea out of the inner loop
   (fild/fmul/fstp once per row), but the original then copies it through edx twice per pixel: into a slot of its own
   just ahead of the first GetSpan call (mov [esp+5ch], edx between the pushes) and, in the one-row arm, into [esp+20h]
   which that arm's RwRGBARealScale reads (fld [esp+20h]); ours reads the hoisted slot directly. It also reloads
   srcImage from its argument slot for every call where ours keeps it in edx. `nScale = nArea;` and
   `nScale = rwFIXEDTOREAL(nPos - _nYStart);` ahead of the arms' scales are propagated away (185). */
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

/* the original inlines this into RwImageResample, and it has no address of its own (VC6 does so by itself) */
static void ImageResampleGetAvgPixel(const RwImage *_image, RwFixed _nXStart, RwFixed _nXEnd, RwFixed _nYStart,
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

    /* rwplcore.h's RwRealToFixed (int32fromreal), where Android casts */
    nXDelta = RwRealToFixed((RwReal)srcWidth / (RwReal)dstWidth);
    nYDelta = RwRealToFixed((RwReal)srcHeight / (RwReal)dstHeight);

    nYPos = 0;
    for (nY = 0; nY < dstHeight; nY++)
    {
        RwRGBA *const rpDstSpan = (RwRGBA *)((dstImage->stride * nY) + dstImage->cpPixels);

        nXPos = 0;
        for (nX = 0; nX < dstWidth; nX++)
        {
            RwRGBAReal rrCol;

            ImageResampleGetAvgPixel(srcImage, nXPos, nXPos + nXDelta - 1, nYPos, nYPos + nYDelta - 1, &rrCol);

            /* rwplcore.h's macro, whose RwInt32FromRealMacro is int32fromreal's fistp, where Android casts */
            RwRGBAFromRwRGBAReal(&rpDstSpan[nX], &rrCol);

            nXPos += nXDelta;
        }

        nYPos += nYDelta;
    }

    return dstImage;
}
#endif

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
