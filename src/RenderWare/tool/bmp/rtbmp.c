#include <string.h>

#include <rwcore.h>
#include <rpcriter.h>
#include <rtbmp.h>

/* The BMP toolkit (the SDK's tool/bmp/rtbmp.obj in rtbmp.lib, which has the game's bytes). PC's toolkit isn't Android's:
   it writes 4- and 8-bit images with their palette, and reads 32-bit images and compressed 24-bit ones uncompressed,
   so the bodies come from the asm, and the names from Android and from rtbmp.obj's symbols. */

/* RenderWare's release RWERROR (rpdbgerr.h, which needs an rpplugin.h the SDK doesn't ship), with the toolkit's ID */
#define rwPLUGIN_ID rwID_BMPIMAGEPLUGIN

#define RWERROR(ecode)                                  \
do                                                      \
{                                                       \
    RwError _rwErrorCode;                               \
                                                        \
    _rwErrorCode.pluginID = rwPLUGIN_ID;                \
    _rwErrorCode.errorCode = _rwerror ecode;            \
                                                        \
    RwErrorSet(&_rwErrorCode);                          \
}                                                       \
while (0)

typedef struct RwBmpHeader RwBmpHeader;

struct RwBmpHeader
{
    RwUInt8 caDummy[2];
    RwInt32 nFileSize;
    RwInt16 nResv1;
    RwInt16 nResv2;
    RwInt32 nOffset;
    RwInt32 nHeadSize;
    RwInt32 width;
    RwInt32 height;
    RwInt16 nPlanes;
    RwInt16 nBitsPixel;
    RwInt32 nCompress;
    RwInt32 nSize;
    RwInt32 nPixMeterX;
    RwInt32 nPixMeterY;
    RwInt32 nColsUsed;
    RwInt32 nImportantCols;
};

#define BMPFILEHEADERSIZE 14
#define BMPINFOHEADERSIZE 40 /* a Windows BITMAPINFOHEADER: 4-byte palette entries */

/* names ours, not the original's (unconfirmed) */
#define BMPCOREHEADERSIZE 12 /* an OS/2 BITMAPCOREHEADER: 16-bit fields, 3-byte palette entries */
#define BMPMAGIC 0x4d42      /* "BM", read as a little-endian word */

/* FAKEMATCH (#457): BMPImageSetSpan and BMPWriteRow are static in Android and in the SDK's rtbmp.obj, whose compiler
 * still passes their arguments on the stack. cl 13 gives a static function that's only called a register convention of
 * its own, so they're external here. */
RwBool BMPImageSetSpan(RwImage *image, RwInt32 y, RwUInt8 *cpSpan, RwInt32 depth, RwBool bRGB);
RwInt32 BMPWriteRow(RwStream *stream, RwImage *image, RwInt32 y, RwInt32 depth, RwUInt8 *buffer);

#ifdef NONMATCHING
/* Not matching: the SDK's rtbmp.obj (48 build 9044) has the game's bytes, and that compiler gives each early
 * `RwStreamClose(stream, NULL); return NULL;` its own epilogue where cl 13 jumps to one shared copy
 * (docs/symptoms/*renderwares-compiler-saves-registers-and-returns-differently*), and keeps one local fewer on the
 * stack (0x454 bytes of frame where cl has 0x458). The header is read field by field, not with Android's memcpy: the
 * original copies only the fields it uses. */
RwImage *RtBMPImageRead(const RwChar *imageName)
{
    RwStream *stream;

    stream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, imageName);
    if (stream)
    {
        RwUInt32 marker;
        RwImage *image;
        RwBmpHeader bhHeader;
        RwUInt8 caClutBuffer[1024];
        RwInt32 position;
        RwInt32 stride;
        RwUInt8 *scanLineBuf;
        RwInt32 nX, y;
        RwUInt32 size;
        RwUInt32 targetDepth;

        if (RwStreamRead(stream, &marker, sizeof(marker)) != sizeof(marker))
        {
            RwStreamClose(stream, NULL);
            return NULL;
        }

        (void)RwMemNative32(&marker, sizeof(marker));

        if ((marker & 0xffff) != BMPMAGIC)
        {
            RwStreamClose(stream, NULL);
            return NULL;
        }

        if (RwStreamRead(stream, &caClutBuffer[2], 14) != 14)
        {
            RwStreamClose(stream, NULL);
            return NULL;
        }

        bhHeader.nOffset = *(RwInt32 *)&caClutBuffer[8];
        bhHeader.nHeadSize = *(RwInt32 *)&caClutBuffer[12];
        position = sizeof(marker) + 14;

        size = bhHeader.nHeadSize - 4;
        if (RwStreamRead(stream, caClutBuffer, size) != size)
        {
            RwStreamClose(stream, NULL);
            return NULL;
        }

        position += size;

        if (bhHeader.nHeadSize == BMPCOREHEADERSIZE)
        {
            bhHeader.width = *(RwInt16 *)&caClutBuffer[0];
            bhHeader.height = *(RwInt16 *)&caClutBuffer[2];
            bhHeader.nBitsPixel = *(RwInt16 *)&caClutBuffer[6];
            bhHeader.nCompress = 0;
            bhHeader.nColsUsed = 0;
        }
        else
        {
            bhHeader.width = *(RwInt32 *)&caClutBuffer[0];
            bhHeader.height = *(RwInt32 *)&caClutBuffer[4];
            bhHeader.nBitsPixel = *(RwInt16 *)&caClutBuffer[10];
            bhHeader.nCompress = *(RwInt32 *)&caClutBuffer[12];
            bhHeader.nColsUsed = *(RwInt32 *)&caClutBuffer[28];

            if (bhHeader.nCompress == 2)
            {
                RWERROR((E_RW_INVIMAGEFORMAT));
                RwStreamClose(stream, NULL);
                return NULL;
            }
        }

        if (bhHeader.nColsUsed <= 0 || bhHeader.nColsUsed > (1 << bhHeader.nBitsPixel))
        {
            bhHeader.nColsUsed = 1 << bhHeader.nBitsPixel;
        }

        switch (bhHeader.nBitsPixel)
        {
        case 1:
        case 4:
            targetDepth = 4;
            break;
        case 8:
            targetDepth = 8;
            break;
        default:
            targetDepth = 32;
            break;
        }

        image = RwImageCreate(bhHeader.width, bhHeader.height, targetDepth);
        if (!image)
        {
            RwStreamClose(stream, NULL);
            return NULL;
        }

        if (!RwImageAllocatePixels(image))
        {
            RwImageDestroy(image);
            RwStreamClose(stream, NULL);
            return NULL;
        }

        if (bhHeader.nBitsPixel <= 8)
        {
            RwRGBA *rpPal = image->palette;

            if (bhHeader.nHeadSize == BMPCOREHEADERSIZE)
            {
                size = 3 * bhHeader.nColsUsed;
                if (RwStreamRead(stream, caClutBuffer, size) != size)
                {
                    RwStreamClose(stream, NULL);
                    return NULL;
                }

                for (nX = 0; nX < bhHeader.nColsUsed; nX++)
                {
                    rpPal[nX].red = caClutBuffer[nX * 3 + 2];
                    rpPal[nX].green = caClutBuffer[nX * 3 + 1];
                    rpPal[nX].blue = caClutBuffer[nX * 3 + 0];
                    rpPal[nX].alpha = 0xff;
                }
            }
            else if (bhHeader.nHeadSize == BMPINFOHEADERSIZE)
            {
                size = 4 * bhHeader.nColsUsed;
                if (RwStreamRead(stream, caClutBuffer, size) != size)
                {
                    RwStreamClose(stream, NULL);
                    return NULL;
                }

                for (nX = 0; nX < bhHeader.nColsUsed; nX++)
                {
                    rpPal[nX].red = caClutBuffer[nX * 4 + 2];
                    rpPal[nX].green = caClutBuffer[nX * 4 + 1];
                    rpPal[nX].blue = caClutBuffer[nX * 4 + 0];
                    rpPal[nX].alpha = 0xff;
                }
            }
            else
            {
                RWERROR((E_RW_INVIMAGEFORMAT));
                RwStreamClose(stream, NULL);
                return NULL;
            }

            position += size;
        }

        if (!RwStreamSkip(stream, bhHeader.nOffset - position))
        {
            RwImageDestroy(image);
            RwStreamClose(stream, NULL);
            return NULL;
        }

        stride = (bhHeader.nBitsPixel * bhHeader.width + 7) / 8;
        stride = (stride + 3) & ~3;

        scanLineBuf = (RwUInt8 *)RwMalloc(((bhHeader.width + 7) & ~7) * ((bhHeader.nBitsPixel + 7) / 8),
                                          rwMEMHINTDUR_FUNCTION);
        if (!scanLineBuf)
        {
            RWERROR((E_RW_NOMEM, ((bhHeader.width + 7) & ~7) * ((bhHeader.nBitsPixel + 7) / 8)));
            RwImageDestroy(image);
            RwStreamClose(stream, NULL);
            return NULL;
        }

        if (bhHeader.nCompress == 0 || bhHeader.nBitsPixel == 24 || bhHeader.nBitsPixel == 32)
        {
            for (y = 0; y < bhHeader.height; y++)
            {
                if (RwStreamRead(stream, scanLineBuf, stride) != (RwUInt32)stride)
                {
                    RwFree(scanLineBuf);
                    RwImageDestroy(image);
                    RwStreamClose(stream, NULL);
                    return NULL;
                }

                BMPImageSetSpan(image, bhHeader.height - 1 - y, scanLineBuf, bhHeader.nBitsPixel, FALSE);
            }
        }
        else if (bhHeader.nCompress == 1)
        {
            for (y = 0; y < bhHeader.height; y++)
            {
                RwBool bEofLine = FALSE;

                nX = 0;

                while (!bEofLine)
                {
                    RwUInt8 caValues[2];

                    if (RwStreamRead(stream, caValues, 2) != 2)
                    {
                        RwFree(scanLineBuf);
                        RwImageDestroy(image);
                        RwStreamClose(stream, NULL);
                        return NULL;
                    }

                    if (caValues[0])
                    {
                        memset(&scanLineBuf[nX], caValues[1], caValues[0]);
                        nX += caValues[0];
                    }
                    else if (caValues[1] > 2)
                    {
                        size = caValues[1];
                        if (RwStreamRead(stream, &scanLineBuf[nX], size) != size)
                        {
                            RwFree(scanLineBuf);
                            RwImageDestroy(image);
                            RwStreamClose(stream, NULL);
                            return NULL;
                        }

                        nX += caValues[1];

                        if (caValues[1] & 1)
                        {
                            if (RwStreamRead(stream, caValues, 1) != 1)
                            {
                                RwFree(scanLineBuf);
                                RwImageDestroy(image);
                                RwStreamClose(stream, NULL);
                                return NULL;
                            }
                        }
                    }
                    else
                    {
                        switch (caValues[1])
                        {
                        case 0:
                            bEofLine = TRUE;
                            break;
                        case 1:
                            bEofLine = TRUE;
                            y = bhHeader.height - 1;
                            break;
                        default:
                            RwFree(scanLineBuf);
                            RwImageDestroy(image);
                            RwStreamClose(stream, NULL);
                            return NULL;
                        }
                    }
                }

                BMPImageSetSpan(image, bhHeader.height - 1 - y, scanLineBuf, bhHeader.nBitsPixel, TRUE);
            }
        }
        else
        {
            RWERROR((E_RW_INVIMAGEFORMAT));
            RwFree(scanLineBuf);
            RwImageDestroy(image);
            RwStreamClose(stream, NULL);
            return NULL;
        }

        RwFree(scanLineBuf);

        RwStreamClose(stream, NULL);

        return image;
    }

    return NULL;
}

/* Not matching: only stack slots differ. The SDK's compiler keeps the 1- and 4-bit to 32-bit cases' byte (cCur) in
 * cpSpan's argument slot and the count (i) in image's, where cl 13 puts cCur in image's slot and i in y's
 * (docs/symptoms/*renderwares-compiler-keeps-locals-in-argument-slots*). Copying cpSpan to a local at the top gets the
 * slots right but keeps it in one register for the whole function, which the original doesn't. */
RwBool BMPImageSetSpan(RwImage *image, RwInt32 y, RwUInt8 *cpSpan, RwInt32 depth, RwBool bRGB)
{
    RwUInt8 cCur;
    RwInt32 shift;
    RwRGBA *rpPal;
    RwInt32 i;
    RwInt32 j;
    RwUInt32 switchKey;
    RwUInt8 *cpDestin;
    RwRGBA *rpDestin;

    rpPal = image->palette;
    i = image->width;
    cpDestin = image->cpPixels + y * image->stride;
    rpDestin = (RwRGBA *)cpDestin;

    switchKey = (depth << 8) | image->depth;
    switch (switchKey)
    {
    case (1 << 8) | 4:
    case (1 << 8) | 8:
        shift = 7;
        cCur = *cpSpan++;
        while (i--)
        {
            *cpDestin++ = (cCur >> shift) & 1;
            if (--shift < 0)
            {
                shift = 7;
                cCur = *cpSpan++;
            }
        }
        break;
    case (4 << 8) | 4:
    case (4 << 8) | 8:
        shift = 4;
        cCur = *cpSpan++;
        while (i--)
        {
            *cpDestin++ = (cCur >> shift) & 15;
            if ((shift -= 4) < 0)
            {
                shift = 4;
                cCur = *cpSpan++;
            }
        }
        break;
    case (8 << 8) | 8:
        memcpy(cpDestin, cpSpan, i);
        break;
    case (1 << 8) | 32:
        shift = 7;
        cCur = *cpSpan++;
        while (i--)
        {
            *rpDestin++ = rpPal[(cCur >> shift) & 1];
            if (--shift < 0)
            {
                shift = 7;
                cCur = *cpSpan++;
            }
        }
        break;
    case (4 << 8) | 32:
        shift = 4;
        cCur = *cpSpan++;
        while (i--)
        {
            *rpDestin++ = rpPal[(cCur >> shift) & 15];
            if ((shift -= 4) < 0)
            {
                shift = 4;
                cCur = *cpSpan++;
            }
        }
        break;
    case (8 << 8) | 32:
        while (i--)
        {
            *rpDestin++ = rpPal[*cpSpan++];
        }
        break;
    case (15 << 8) | 32:
        /* 5:5:5 pixels, each channel's 5 bits as the top of a byte */
        while (i--)
        {
            j = *(RwUInt16 *)cpSpan;
            cpSpan += 2;

            rpDestin->red = (RwUInt8)((j >> 7) & 0xf8);
            rpDestin->green = (RwUInt8)((j >> 2) & 0xf8);
            rpDestin->blue = (RwUInt8)(j << 3);
            rpDestin->alpha = 0xff;
            rpDestin++;
        }
        break;
    case (16 << 8) | 32:
        /* 5:6:5 pixels */
        while (i--)
        {
            j = *(RwUInt16 *)cpSpan;
            cpSpan += 2;

            rpDestin->red = (RwUInt8)((j >> 8) & 0xf8);
            rpDestin->green = (RwUInt8)((j >> 3) & 0xfc);
            rpDestin->blue = (RwUInt8)(j << 3);
            rpDestin->alpha = 0xff;
            rpDestin++;
        }
        break;
    case (24 << 8) | 32:
        if (bRGB)
        {
            while (i--)
            {
                rpDestin->red = *cpSpan++;
                rpDestin->green = *cpSpan++;
                rpDestin->blue = *cpSpan++;
                rpDestin->alpha = 0xff;
                rpDestin++;
            }
        }
        else
        {
            while (i--)
            {
                rpDestin->blue = *cpSpan++;
                rpDestin->green = *cpSpan++;
                rpDestin->red = *cpSpan++;
                rpDestin->alpha = 0xff;
                rpDestin++;
            }
        }
        break;
    case (32 << 8) | 32:
        while (i--)
        {
            rpDestin->red = *cpSpan++;
            rpDestin->green = *cpSpan++;
            rpDestin->blue = *cpSpan++;
            rpDestin->alpha = 0xff;
            rpDestin++;
            cpSpan++;
        }
        break;
    default:
        RWERROR((E_RW_INVIMAGEDEPTH));
        return FALSE;
    }

    return TRUE;
}

/* the palette's size in the file: 4-byte entries for a 4- or 8-bit image, none for a 24-bit one */
#define BMPLENPALETTE(_depth) (((_depth) <= 8) ? (1 << (_depth)) * 4 : 0)

/* Not matching: the frame differs. The original gives the header fields' locals 0x30 bytes of their own and keeps 'B',
 * 'M', the palette pointer and one palette entry in the arguments' slots, where cl 13 packs the locals into a few bytes
 * (docs/symptoms/*renderwares-compiler-keeps-locals-in-argument-slots*); Android's helpers (BMPWriteFileHeader,
 * BMPWriteInfoHeader, BMPWriteBits, BMPEncode) written out as static functions pack the same way. PC writes a 4- or
 * 8-bit image with its palette, which Android's toolkit doesn't. */
RwImage *RtBMPImageWrite(RwImage *image, const RwChar *imageName)
{
    RwStream *stream;

    stream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMWRITE, imageName);
    if (stream)
    {
        RwUInt32 depth = 24;
        RwInt32 y;
        RwUInt8 *buffer;

        if (image->palette)
        {
            depth = image->depth;
        }

        /* the file header */
        {
            RwUInt8 v = 'B';
            RwStreamWrite(stream, &v, sizeof(v));
        }
        {
            RwUInt8 v = 'M';
            RwStreamWrite(stream, &v, sizeof(v));
        }
        {
            RwUInt32 v = BMPFILEHEADERSIZE + BMPINFOHEADERSIZE + BMPLENPALETTE(depth) +
                         ((image->width * depth + 31) / 32) * 4 * image->height;
            RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
        }
        {
            RwInt16 v = 0;
            RwStreamWriteInt16(stream, &v, sizeof(v));
        }
        {
            RwInt16 v = 0;
            RwStreamWriteInt16(stream, &v, sizeof(v));
        }
        {
            RwUInt32 v = BMPFILEHEADERSIZE + BMPINFOHEADERSIZE + BMPLENPALETTE(depth);
            RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
        }

        /* the info header */
        {
            RwUInt32 v = BMPINFOHEADERSIZE;
            RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
        }
        {
            RwUInt32 v = image->width;
            RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
        }
        {
            RwUInt32 v = image->height;
            RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
        }
        {
            RwInt16 v = 1;
            RwStreamWriteInt16(stream, &v, sizeof(v));
        }
        {
            RwInt16 v = depth;
            RwStreamWriteInt16(stream, &v, sizeof(v));
        }
        {
            RwUInt32 v = 0;
            RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
        }
        {
            RwUInt32 v = 0;
            RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
        }
        {
            RwUInt32 v = 0;
            RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
        }
        {
            RwUInt32 v = 0;
            RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
        }

        if (depth <= 8)
        {
            RwInt32 numColors = 1 << depth;
            RwRGBA *rpPal = image->palette;
            RwInt32 i;

            {
                RwUInt32 v = numColors;
                RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
            }
            {
                RwUInt32 v = numColors;
                RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
            }

            for (i = 0; i < numColors; i++)
            {
                RwUInt8 quad[4];

                quad[0] = rpPal->blue;
                quad[1] = rpPal->green;
                quad[2] = rpPal->red;
                quad[3] = 0xff;
                RwStreamWrite(stream, quad, sizeof(quad));
                rpPal++;
            }
        }
        else
        {
            {
                RwUInt32 v = 0;
                RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
            }
            {
                RwUInt32 v = 0;
                RwStreamWriteInt32(stream, (RwInt32 *)&v, sizeof(v));
            }
        }

        /* the rows, bottom-up */
        buffer = (RwUInt8 *)RwMalloc(image->width * 3, rwMEMHINTDUR_FUNCTION);

        for (y = image->height - 1; y >= 0; y--)
        {
            BMPWriteRow(stream, image, y, depth, buffer);
        }

        RwFree(buffer);

        RwStreamClose(stream, NULL);

        return image;
    }

    return NULL;
}
#endif

/* FAKEMATCH (#674): image is copied to a local only so its argument slot is free for the padding byte, as the
 * original has it (docs/symptoms/*copying-an-argument-frees-its-slot*) */
RwInt32 BMPWriteRow(RwStream *stream, RwImage *imageArg, RwInt32 y, RwInt32 depth, RwUInt8 *buffer)
{
    RwImage *image = imageArg;
    RwInt32 nbyte;
    RwInt32 x;

    if (depth == 4)
    {
        RwUInt8 *cpSource = image->cpPixels + y * image->stride;

        for (x = 0; x < image->width; x += 2)
        {
            buffer[x >> 1] = (cpSource[x] << 4) | cpSource[x + 1];
        }
        nbyte = image->width >> 1;
    }
    else if (depth == 8)
    {
        RwUInt8 *cpSource = image->cpPixels + y * image->stride;

        memcpy(buffer, cpSource, image->width);
        nbyte = image->width;
    }
    else
    {
        RwUInt8 *cpSource = image->cpPixels + y * image->stride;

        for (x = 0; x < image->width; x++)
        {
            buffer[x * 3 + 2] = cpSource[x * 4 + 0];
            buffer[x * 3 + 1] = cpSource[x * 4 + 1];
            buffer[x * 3 + 0] = cpSource[x * 4 + 2];
        }
        nbyte = image->width * 3;
    }

    RwStreamWrite(stream, buffer, nbyte);

    while (nbyte & 3)
    {
        RwUInt8 zero = 0;

        RwStreamWrite(stream, &zero, sizeof(zero));
        nbyte++;
    }

    return nbyte;
}
