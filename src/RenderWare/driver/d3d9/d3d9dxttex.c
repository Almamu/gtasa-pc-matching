/* Direct3D 9 first, so that rwcore.h gives the driver's state-caching macros */
#include "../../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include "d3d9raster.h"

#include <string.h>

#include "../../src/plcore/baerr.h"

/* The D3D9 driver's DXT textures (the SDK's driver/d3d9/d3d9dxttex.obj in rwcore.lib, stamped 48 build 9044, which has
   the game's bytes but for RwD3D9RasterStreamReadDDS, which Rockstar changed). Partial: the DXT decompressors are drafts,
   and RwD3D9RasterStreamReadDDS is still in asm. Names are the SDK object's symbols. The decompressors are the usual DXT
   decoding: per 4x4 block, two 565 end colours and 2-bit indices, with DXT3's explicit and DXT5's interpolated alpha
   blocks before them */

/* osintf.c and baimage.c */
RwBool _rwpathisabsolute(const RwChar *path);
RwChar *RwImageGetPath(void);

/* A DXT colour block: two 565 end colours and 2-bit indices, four to a row */
typedef struct DXTColBlock DXTColBlock;
struct DXTColBlock
{
    RwUInt16 col0;
    RwUInt16 col1;
    RwUInt8 row[4];
};

/* DXT3's explicit alpha: a 4-bit alpha for each texel */
typedef struct DXTAlphaBlockExplicit DXTAlphaBlockExplicit;
struct DXTAlphaBlockExplicit
{
    RwUInt16 row[4];
};

/* DXT5's interpolated alpha: two end alphas and 3-bit indices */
typedef struct DXTAlphaBlock3BitLinear DXTAlphaBlock3BitLinear;
struct DXTAlphaBlock3BitLinear
{
    RwUInt8 alpha0;
    RwUInt8 alpha1;
    RwUInt8 stuff[6];
};

typedef struct Color8888 Color8888;
struct Color8888
{
    RwUInt8 r;
    RwUInt8 g;
    RwUInt8 b;
    RwUInt8 a;
};

typedef struct Color565 Color565;
struct Color565
{
    unsigned nBlue : 5;
    unsigned nGreen : 6;
    unsigned nRed : 5;
};

#ifdef NONMATCHING
/* Helpers the decompressors inline */
static __forceinline void
GetColorBlockColors(const DXTColBlock *pBlock, Color8888 *col_0, Color8888 *col_1, Color8888 *col_2, Color8888 *col_3,
                    RwUInt16 *wrd)
{
    const Color565 *pCol;

    pCol = (const Color565 *)&pBlock->col0;
    col_0->a = 0xff;
    col_0->r = (RwUInt8)pCol->nRed;
    col_0->r <<= 3;
    col_0->g = (RwUInt8)pCol->nGreen;
    col_0->g <<= 2;
    col_0->b = (RwUInt8)pCol->nBlue;
    col_0->b <<= 3;

    pCol = (const Color565 *)&pBlock->col1;
    col_1->a = 0xff;
    col_1->r = (RwUInt8)pCol->nRed;
    col_1->r <<= 3;
    col_1->g = (RwUInt8)pCol->nGreen;
    col_1->g <<= 2;
    col_1->b = (RwUInt8)pCol->nBlue;
    col_1->b <<= 3;

    if (pBlock->col0 > pBlock->col1)
    {
        /* Four colours: two interpolated */
        *wrd = (RwUInt16)(((RwUInt16)col_0->r * 2 + (RwUInt16)col_1->r) / 3);
        col_2->r = (RwUInt8)*wrd;
        *wrd = (RwUInt16)(((RwUInt16)col_0->g * 2 + (RwUInt16)col_1->g) / 3);
        col_2->g = (RwUInt8)*wrd;
        *wrd = (RwUInt16)(((RwUInt16)col_0->b * 2 + (RwUInt16)col_1->b) / 3);
        col_2->b = (RwUInt8)*wrd;
        col_2->a = 0xff;

        *wrd = (RwUInt16)(((RwUInt16)col_0->r + (RwUInt16)col_1->r * 2) / 3);
        col_3->r = (RwUInt8)*wrd;
        *wrd = (RwUInt16)(((RwUInt16)col_0->g + (RwUInt16)col_1->g * 2) / 3);
        col_3->g = (RwUInt8)*wrd;
        *wrd = (RwUInt16)(((RwUInt16)col_0->b + (RwUInt16)col_1->b * 2) / 3);
        col_3->b = (RwUInt8)*wrd;
        col_3->a = 0xff;
    }
    else
    {
        /* Three colours and transparent */
        *wrd = (RwUInt16)(((RwUInt16)col_0->r + (RwUInt16)col_1->r) / 2);
        col_2->r = (RwUInt8)*wrd;
        *wrd = (RwUInt16)(((RwUInt16)col_0->g + (RwUInt16)col_1->g) / 2);
        col_2->g = (RwUInt8)*wrd;
        *wrd = (RwUInt16)(((RwUInt16)col_0->b + (RwUInt16)col_1->b) / 2);
        col_2->b = (RwUInt8)*wrd;
        col_2->a = 0xff;

        col_3->r = 0x00;
        col_3->g = 0xff;
        col_3->b = 0xff;
        col_3->a = 0x00;
    }
}

static __forceinline void
DecodeColorBlock(RwUInt32 *pImPos, const DXTColBlock *pColorBlock, RwInt32 width,
                 const RwUInt32 *col_0, const RwUInt32 *col_1, const RwUInt32 *col_2, const RwUInt32 *col_3)
{
    RwUInt32 bits;
    RwInt32 r, n;

    for (r = 0; r < 4; r++, pImPos += width - 4)
    {
        bits = pColorBlock->row[r];

        for (n = 0; n < 4; n++)
        {
            switch (bits & 0x3)
            {
                case 0:
                    *pImPos = *col_0;
                    break;
                case 1:
                    *pImPos = *col_1;
                    break;
                case 2:
                    *pImPos = *col_2;
                    break;
                case 3:
                    *pImPos = *col_3;
                    break;
            }

            pImPos++;
            bits >>= 2;
        }
    }
}

static __forceinline void
DecodeAlphaExplicit(RwUInt32 *pImPos, const DXTAlphaBlockExplicit *pAlphaBlock, RwInt32 width, RwUInt32 alphazero)
{
    RwInt32 row, pix;
    RwUInt16 wrd;
    Color8888 col;

    col.r = col.g = col.b = 0;

    for (row = 0; row < 4; row++, pImPos += width - 4)
    {
        wrd = pAlphaBlock->row[row];

        /* a count down, which cl 13 doesn't unroll, as the original isn't */
        pix = 4;
        while (pix--)
        {
            *pImPos &= alphazero;

            col.a = (RwUInt8)(wrd & 0x000f);
            col.a = (RwUInt8)(col.a | (col.a << 4));

            *pImPos |= *((RwUInt32 *)&col);

            wrd >>= 4;
            pImPos++;
        }
    }
}

/* The frame: the original keeps col_2, col_3 and the block's first texel in the slots of the dead destPixels, height
   and srcPixels arguments (0x34 bytes of locals against cl's 0x40); cl doesn't put a local whose address is taken in
   an argument slot, so it spills the texel pointer in the four-colour loop, and its registers differ throughout. The
   shape is the original's: one loop per kind of block, the three-colour one noting the transparent texels */
RwBool
_rwD3D9DecompressDXT1(RwInt32 width, RwInt32 height, RwUInt32 *destPixels, const RwUInt16 *srcPixels)
{
    RwInt32 xblocks, yblocks;
    RwInt32 i, j, r, n;
    RwBool hasAlpha = FALSE;

    xblocks = width / 4;
    yblocks = height / 4;

    for (j = 0; j < yblocks; j++)
    {
        const DXTColBlock *pBlock = (const DXTColBlock *)srcPixels + j * xblocks;
        RwUInt32 *destRow = destPixels + j * 4 * width;

        for (i = 0; i < xblocks; i++, pBlock++)
        {
            Color8888 col_0, col_1, col_2, col_3;
            const Color565 *pCol;
            RwUInt32 *pImPos = destRow + i * 4;
            RwUInt32 bits;

            pCol = (const Color565 *)&pBlock->col0;
            col_0.r = (RwUInt8)(pCol->nRed << 3);
            col_0.g = (RwUInt8)(pCol->nGreen << 2);
            col_0.b = (RwUInt8)(pCol->nBlue << 3);
            col_0.a = 0xff;

            pCol = (const Color565 *)&pBlock->col1;
            col_1.r = (RwUInt8)(pCol->nRed << 3);
            col_1.g = (RwUInt8)(pCol->nGreen << 2);
            col_1.b = (RwUInt8)(pCol->nBlue << 3);
            col_1.a = 0xff;

            if (pBlock->col0 > pBlock->col1)
            {
                col_2.r = (RwUInt8)((2 * col_0.r + col_1.r) / 3);
                col_2.g = (RwUInt8)((2 * col_0.g + col_1.g) / 3);
                col_2.b = (RwUInt8)((2 * col_0.b + col_1.b) / 3);
                col_2.a = 0xff;

                col_3.r = (RwUInt8)((col_0.r + 2 * col_1.r) / 3);
                col_3.g = (RwUInt8)((col_0.g + 2 * col_1.g) / 3);
                col_3.b = (RwUInt8)((col_0.b + 2 * col_1.b) / 3);
                col_3.a = 0xff;

                for (r = 0; r < 4; r++)
                {
                    bits = pBlock->row[r];

                    for (n = 0; n < 4; n++)
                    {
                        switch (bits & 0x3)
                        {
                            case 0:
                                *(Color8888 *)pImPos = col_0;
                                break;
                            case 1:
                                *(Color8888 *)pImPos = col_1;
                                break;
                            case 2:
                                *(Color8888 *)pImPos = col_2;
                                break;
                            case 3:
                                *(Color8888 *)pImPos = col_3;
                                break;
                        }

                        pImPos++;
                        bits >>= 2;
                    }

                    pImPos += width - 4;
                }
            }
            else
            {
                RwBool usedAlpha = FALSE;

                col_2.r = (RwUInt8)((col_0.r + col_1.r) / 2);
                col_2.g = (RwUInt8)((col_0.g + col_1.g) / 2);
                col_2.b = (RwUInt8)((col_0.b + col_1.b) / 2);
                col_2.a = 0xff;

                col_3.r = 0;
                col_3.g = 0;
                col_3.b = 0;
                col_3.a = 0;

                for (r = 0; r < 4; r++)
                {
                    bits = pBlock->row[r];

                    for (n = 0; n < 4; n++)
                    {
                        switch (bits & 0x3)
                        {
                            case 0:
                                *(Color8888 *)pImPos = col_0;
                                break;
                            case 1:
                                *(Color8888 *)pImPos = col_1;
                                break;
                            case 2:
                                *(Color8888 *)pImPos = col_2;
                                break;
                            case 3:
                                *(Color8888 *)pImPos = col_3;
                                usedAlpha = TRUE;
                                break;
                        }

                        pImPos++;
                        bits >>= 2;
                    }

                    pImPos += width - 4;
                }

                hasAlpha |= usedAlpha;
            }
        }
    }

    return hasAlpha;
}

/* Six bytes under VC6: the inlined DecodeColorBlock keeps its row counter in esi and its texel count in edi, where
   the original has them the other way round (DecodeAlphaExplicit's are right). Declaration order, unsigned counters,
   while and count-down forms of either loop and an index or pointer read of the row change nothing. The increments in
   the three for statements give the original's order of the counter and pointer updates (27 bytes without them). */
void
_rwD3D9DecompressDXT3(RwInt32 width, RwInt32 height, RwUInt32 *destPixels, const RwUInt16 *srcPixels)
{
    RwInt32 xblocks, yblocks;
    RwInt32 i, j;
    const DXTColBlock *pBlock;
    const DXTAlphaBlockExplicit *pAlphaBlock;
    RwUInt32 *pImPos;
    Color8888 col_0, col_1, col_2, col_3;
    RwUInt16 wrd;
    RwUInt32 alphazero;

    xblocks = width / 4;
    yblocks = height / 4;

    /* ANDed with a texel to clear its alpha */
    col_0.a = 0;
    col_0.r = col_0.g = col_0.b = 0xff;
    alphazero = *((RwUInt32 *)&col_0);

    for (j = 0; j < yblocks; j++)
    {
        /* 16 bytes a block: the explicit alpha, then the colours */
        pBlock = (const DXTColBlock *)((RwUInt32)srcPixels + j * xblocks * 16);

        for (i = 0; i < xblocks; i++, pBlock++)
        {
            pAlphaBlock = (const DXTAlphaBlockExplicit *)pBlock;
            pBlock++;

            GetColorBlockColors(pBlock, &col_0, &col_1, &col_2, &col_3, &wrd);

            pImPos = (RwUInt32 *)((RwUInt32)destPixels + i * 16 + (j * 4) * width * 4);

            DecodeColorBlock(pImPos, pBlock, width, (RwUInt32 *)&col_0, (RwUInt32 *)&col_1, (RwUInt32 *)&col_2,
                             (RwUInt32 *)&col_3);

            DecodeAlphaExplicit(pImPos, pAlphaBlock, width, alphazero);
        }
    }
}

/* Two bytes: the original reloads the row stride from its slot into edx at the end of the last loop, cl into ebx. It's
   static in the SDK object (storage class 3), but cl 13 gives a static that's only called a register convention of its
   own, so it's external here; and the original keeps its loops, which cl unrolls as for loops, so they're do/while */
void
DecodeAlpha3BitLinear(RwUInt32 *pImPos, const DXTAlphaBlock3BitLinear *pAlphaBlock, RwInt32 width, RwUInt32 alphazero)
{
    RwUInt16 gAlphas[8];
    RwUInt8 gBits[4][4];
    RwUInt8 gACol[4][4];
    RwUInt32 bits;
    RwInt32 i, j;

    gAlphas[0] = pAlphaBlock->alpha0;
    gAlphas[1] = pAlphaBlock->alpha1;

    if (gAlphas[0] > gAlphas[1])
    {
        /* 8-alpha block: six interpolated */
        gAlphas[2] = (RwUInt16)((6 * gAlphas[0] + 1 * gAlphas[1]) / 7);
        gAlphas[3] = (RwUInt16)((5 * gAlphas[0] + 2 * gAlphas[1]) / 7);
        gAlphas[4] = (RwUInt16)((4 * gAlphas[0] + 3 * gAlphas[1]) / 7);
        gAlphas[5] = (RwUInt16)((3 * gAlphas[0] + 4 * gAlphas[1]) / 7);
        gAlphas[6] = (RwUInt16)((2 * gAlphas[0] + 5 * gAlphas[1]) / 7);
        gAlphas[7] = (RwUInt16)((1 * gAlphas[0] + 6 * gAlphas[1]) / 7);
    }
    else
    {
        /* 6-alpha block: four interpolated, then 0 and 255 */
        gAlphas[2] = (RwUInt16)((4 * gAlphas[0] + 1 * gAlphas[1]) / 5);
        gAlphas[3] = (RwUInt16)((3 * gAlphas[0] + 2 * gAlphas[1]) / 5);
        gAlphas[4] = (RwUInt16)((2 * gAlphas[0] + 3 * gAlphas[1]) / 5);
        gAlphas[5] = (RwUInt16)((1 * gAlphas[0] + 4 * gAlphas[1]) / 5);
        gAlphas[6] = 0;
        gAlphas[7] = 255;
    }

    /* The first 24 bits: rows 0 and 1 */
    bits = *((const RwUInt32 *)&pAlphaBlock->stuff[0]);
    gBits[0][0] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[0][1] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[0][2] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[0][3] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[1][0] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[1][1] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[1][2] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[1][3] = (RwUInt8)(bits & 0x7);

    /* The second 24 bits: rows 2 and 3 */
    bits = *((const RwUInt32 *)&pAlphaBlock->stuff[3]);
    gBits[2][0] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[2][1] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[2][2] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[2][3] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[3][0] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[3][1] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[3][2] = (RwUInt8)(bits & 0x7);
    bits >>= 3;
    gBits[3][3] = (RwUInt8)(bits & 0x7);

    for (j = 0; j < 4; j++)
    {
        i = 0;
        do
        {
            gACol[j][i] = (RwUInt8)gAlphas[gBits[j][i]];
        }
        while (++i < 4);
    }

    for (j = 0; j < 4; j++)
    {
        i = 0;
        do
        {
            *pImPos = (*pImPos & alphazero) | ((RwUInt32)gACol[j][i] << 24);
            pImPos++;
        }
        while (++i < 4);

        pImPos += width - 4;
    }
}

/* The frame and registers, as in _rwD3D9DecompressDXT3 */
void
_rwD3D9DecompressDXT5(RwInt32 width, RwInt32 height, RwUInt32 *destPixels, const RwUInt16 *srcPixels)
{
    RwInt32 xblocks, yblocks;
    RwInt32 i, j;
    const DXTColBlock *pBlock;
    const DXTAlphaBlock3BitLinear *pAlphaBlock;
    RwUInt32 *pImPos;
    Color8888 col_0, col_1, col_2, col_3;
    RwUInt16 wrd;
    RwUInt32 alphazero;

    xblocks = width / 4;
    yblocks = height / 4;

    /* ANDed with a texel to clear its alpha */
    col_0.a = 0;
    col_0.r = col_0.g = col_0.b = 0xff;
    alphazero = *((RwUInt32 *)&col_0);

    for (j = 0; j < yblocks; j++)
    {
        /* 16 bytes a block: the interpolated alpha, then the colours */
        pBlock = (const DXTColBlock *)((RwUInt32)srcPixels + j * xblocks * 16);

        for (i = 0; i < xblocks; i++)
        {
            pAlphaBlock = (const DXTAlphaBlock3BitLinear *)pBlock;
            pBlock++;

            GetColorBlockColors(pBlock, &col_0, &col_1, &col_2, &col_3, &wrd);

            pImPos = (RwUInt32 *)((RwUInt32)destPixels + i * 16 + (j * 4) * width * 4);

            DecodeColorBlock(pImPos, pBlock, width, (RwUInt32 *)&col_0, (RwUInt32 *)&col_1, (RwUInt32 *)&col_2,
                             (RwUInt32 *)&col_3);

            DecodeAlpha3BitLinear(pImPos, pAlphaBlock, width, alphazero);

            pBlock++;
        }
    }
}

#endif

/* Still in asm (sub_81f360) */
RwRaster *RwD3D9RasterStreamReadDDS(RwStream *stream);

#ifdef NONMATCHING
/* The frame: cl gives fullPathName 8-byte alignment for the inlined memcpy into it (the variable-length rep movsd), with
   an ebp frame and and esp, -8, where the original has a plain sub esp, 108h. Without the memcpy (rwstrncpy or memmove
   instead) the frame is the original's, so the rest can't be compared until that's solved */
RwTexture *RwD3D9DDSTextureRead(const RwChar *name, const RwChar *maskname)
{
    RwChar fullPathName[256];
    const RwChar *path = RwImageGetPath();
    RwStream *stream;
    RwRaster *raster;
    RwTexture *texture;

    if (_rwpathisabsolute(name) != TRUE && path != NULL && path[0] != '\0')
    {
        /* Each element of the image path in turn */
        while (path != NULL && path[0] != '\0')
        {
            const RwChar *nextPath;
            RwInt32 pathLength;

            /* searched twice, as in baimage.c's path loop */
            nextPath = rwstrchr(path, ';');
            nextPath = rwstrchr(path, ';');
            if (nextPath != NULL)
            {
                pathLength = nextPath - path;
                nextPath++;
            }
            else
            {
                pathLength = rwstrlen(path);
            }

            memcpy(fullPathName, path, pathLength);
            rwstrcpy(&fullPathName[pathLength], name);
            rwstrcat(fullPathName, RWSTRING(".dds"));

            if (RWSRCGLOBAL(fileFuncs).rwfexist(fullPathName))
            {
                stream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, fullPathName);
                if (stream == NULL)
                {
                    return NULL;
                }

                raster = RwD3D9RasterStreamReadDDS(stream);

                RwStreamClose(stream, NULL);

                if (raster == NULL)
                {
                    return NULL;
                }

                texture = RwTextureCreate(raster);
                if (texture == NULL)
                {
                    return NULL;
                }

                if (RwRasterGetFormat(raster) & rwRASTERFORMATMIPMAP)
                {
                    RwTextureSetFilterMode(texture, rwFILTERLINEARMIPLINEAR);
                }
                else
                {
                    RwTextureSetFilterMode(texture, rwFILTERLINEAR);
                }

                RwTextureSetName(texture, name);

                return texture;
            }

            path = nextPath;
        }
    }
    else
    {
        /* An absolute path: the texture's name is the file's, past the last backslash */
        const RwChar *baseName = name + rwstrlen(name);

        while (--baseName >= name && *baseName != '\\')
        {
        }

        rwstrcpy(fullPathName, name);
        rwstrcat(fullPathName, RWSTRING(".dds"));

        if (RWSRCGLOBAL(fileFuncs).rwfexist(fullPathName))
        {
            stream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, fullPathName);
            if (stream == NULL)
            {
                return NULL;
            }

            raster = RwD3D9RasterStreamReadDDS(stream);

            RwStreamClose(stream, NULL);

            if (raster == NULL)
            {
                return NULL;
            }

            texture = RwTextureCreate(raster);
            if (texture == NULL)
            {
                return NULL;
            }

            if (RwRasterGetFormat(raster) & rwRASTERFORMATMIPMAP)
            {
                RwTextureSetFilterMode(texture, rwFILTERLINEARMIPLINEAR);
            }
            else
            {
                RwTextureSetFilterMode(texture, rwFILTERLINEAR);
            }

            RwTextureSetName(texture, baseName + 1);

            return texture;
        }
    }

    RWERRORCORE((E_RW_READTEXMASK, name, RWSTRING("(null)")));

    return NULL;
}
#endif

RwBool RwD3D9RasterIsCompressed(const RwRaster *raster)
{
    const _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);

    return (rasExt->compressed != 0);
}
