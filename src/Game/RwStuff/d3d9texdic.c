#include "RenderWare/driver/d3d9/d3d9raster.h"
#include "RenderWare/driver/d3d9/d3d9rendst.h"

#include <string.h>

/* The D3D9 driver's native textures in texture dictionaries (the SDK's driver/d3d9/d3d9texdic.c). Like d3d9raster.c, the
   game's copy was changed and built with the game's own compiler, right after it (4cd360-4cdddf), so it isn't rwcore.lib's
   d3d9texdic.obj. The names are the SDK object's symbols, and the bodies come from the asm */

/* A native texture's header in the stream, after its struct chunk's header */
typedef struct _rwD3D9NativeTexture _rwD3D9NativeTexture;

struct _rwD3D9NativeTexture
{
    RwInt32 id; /* rwID_PCD3D9 */
    RwInt32 filterAndAddress; /* the filter mode in the low byte, then the U and V addressing modes, 4 bits each */
    RwChar name[rwTEXTUREBASENAMELENGTH];
    RwChar mask[rwTEXTUREBASENAMELENGTH];
};

/* Its raster's, after it */
typedef struct _rwD3D9NativeRaster _rwD3D9NativeRaster;

struct _rwD3D9NativeRaster
{
    RwInt32 format; /* RwRasterFormat */
    D3DFORMAT d3dFormat;
    RwUInt16 width;
    RwUInt16 height;
    RwUInt8 depth;
    RwUInt8 numMipLevels;
    RwUInt8 type; /* RwRasterType */
    RwUInt8 flags; /* 1: alpha, 2: a cube texture, 4: automatic mip levels, 8: compressed */
};

RwBool _rwD3D9NativeTextureGetSize(void *sizeOut, void *textureIn, RwInt32 unused3);

/* (tri2, 2026-11-13) Triage, first difference by the stage that decides it: frame alignment, then the allocator. With
   the aligned ebp frame the allocator has no ebp (`free: esi edi ebx`), so size and faceSize go to memory; the
   original's 0x28 frame is exactly desc + lockedRect, both in registers. The frame log shows every variable with
   align=4, so the 8-byte alignment comes from elsewhere in C2; what must change is whatever asks for it [67/357] */
/* (gp3e, 2026-11-12) The aligned frame doesn't come from lockedRect or desc: both replaced by plain structs of the
   same fields (as a test) keep the 'and esp, -8', and lockedRect declared first, last, before desc or in each loop
   changes nothing (59 normalised). The format read into a local first is 55. The original reads the format with 'xor
   ecx, ecx; mov ch, [eax + 23h]'. */
/* A draft, not linked, but compiled for _rwD3D9NativeTextureWrite (matching), which calls it. cl gives the 8-byte
   D3DLOCKED_RECT local 8-byte alignment, so its frame is ebp-based and aligned (and esp, 0FFFFFFF8h); the original has
   a plain 0x28-byte frame with the locked rectangle at its bottom. The body is otherwise the same */
RwBool
_rwD3D9NativeTextureGetSize(void *sizeOut, void *textureIn, RwInt32 unused3 __RWUNUSED__)
{
    RwTexture *texture = (RwTexture *)textureIn;
    RwRaster *raster = texture->raster;
    _rwD3D9RasterExt *rasExt;
    RwUInt32 size;
    RwUInt32 levels;
    D3DSURFACE_DESC desc;
    D3DLOCKED_RECT lockedRect;

    if (raster == NULL)
    {
        *(RwUInt32 *)sizeOut = sizeof(_rwD3D9NativeTexture) + rwCHUNKHEADERSIZE;

        return TRUE;
    }

    size = sizeof(_rwD3D9NativeTexture) + sizeof(_rwD3D9NativeRaster) + rwCHUNKHEADERSIZE;

    if (RwRasterGetFormat(raster) & rwRASTERFORMATPAL4)
    {
        size += 32 * sizeof(RwRGBA);
    }
    else if (RwRasterGetFormat(raster) & rwRASTERFORMATPAL8)
    {
        size += 256 * sizeof(RwRGBA);
    }

    rasExt = RASTEREXTFROMRASTER(raster);

    if (rasExt->cube)
    {
        LPDIRECT3DCUBETEXTURE9 cubeTexture = (LPDIRECT3DCUBETEXTURE9)rasExt->texture;
        RwUInt32 faceSize = 0;

        if (rasExt->autoMipmap)
        {
            levels = 1;
        }
        else
        {
            levels = IDirect3DCubeTexture9_GetLevelCount(cubeTexture);
        }

        while (levels)
        {
            levels--;

            IDirect3DCubeTexture9_GetLevelDesc(cubeTexture, levels, &desc);

            IDirect3DCubeTexture9_LockRect(cubeTexture, D3DCUBEMAP_FACE_POSITIVE_X, levels, &lockedRect, NULL,
                                           D3DLOCK_NOSYSLOCK | D3DLOCK_READONLY | D3DLOCK_NO_DIRTY_UPDATE);
            IDirect3DCubeTexture9_UnlockRect(cubeTexture, D3DCUBEMAP_FACE_POSITIVE_X, levels);

            if (rasExt->compressed)
            {
                faceSize += sizeof(RwUInt32) + (desc.Height >> 2) * lockedRect.Pitch;
            }
            else
            {
                faceSize += sizeof(RwUInt32) + lockedRect.Pitch * desc.Height;
            }
        }

        size += faceSize * 6;
    }
    else
    {
        if (rasExt->autoMipmap)
        {
            levels = 1;
        }
        else
        {
            levels = IDirect3DTexture9_GetLevelCount((LPDIRECT3DTEXTURE9)rasExt->texture);
        }

        while (levels)
        {
            levels--;

            IDirect3DTexture9_GetLevelDesc((LPDIRECT3DTEXTURE9)rasExt->texture, levels, &desc);

            IDirect3DTexture9_LockRect((LPDIRECT3DTEXTURE9)rasExt->texture, levels, &lockedRect, NULL,
                                       D3DLOCK_NOSYSLOCK | D3DLOCK_READONLY | D3DLOCK_NO_DIRTY_UPDATE);
            IDirect3DTexture9_UnlockRect((LPDIRECT3DTEXTURE9)rasExt->texture, levels);

            if (rasExt->compressed)
            {
                size += sizeof(RwUInt32) + (desc.Height >> 2) * lockedRect.Pitch;
            }
            else
            {
                size += sizeof(RwUInt32) + lockedRect.Pitch * desc.Height;
            }
        }
    }

    *(RwUInt32 *)sizeOut = size;

    return TRUE;
}

RwBool
_rwD3D9NativeTextureWrite(void *streamIn, void *textureIn, RwInt32 unused3 __RWUNUSED__)
{
    RwStream *stream = (RwStream *)streamIn;
    RwTexture *texture = (RwTexture *)textureIn;
    RwRaster *raster;
    _rwD3D9RasterExt *rasExt;
    RwInt32 size;
    _rwD3D9NativeTexture nativeTexture;
    _rwD3D9NativeRaster nativeRaster;
    RwInt32 numFaces;
    RwInt32 i;
    RwUInt32 levelSize;
    D3DSURFACE_DESC desc;
    RwUInt8 *palette;

    _rwD3D9NativeTextureGetSize(&size, texture, 0);

    size -= rwCHUNKHEADERSIZE;

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, size))
    {
        return FALSE;
    }

    nativeTexture.id = rwID_PCD3D9;
    nativeTexture.filterAndAddress = ((((texture->filterAddressing >> 12) & 0x0F) << 4 |
                                       ((texture->filterAddressing >> 8) & 0x0F))
                                      << 8) |
                                     (texture->filterAddressing & 0xFF);
    memcpy(nativeTexture.name, texture->name, rwTEXTUREBASENAMELENGTH);
    memcpy(nativeTexture.mask, texture->mask, rwTEXTUREBASENAMELENGTH);

    if (!RwStreamWrite(stream, &nativeTexture, sizeof(nativeTexture)))
    {
        return FALSE;
    }

    size -= sizeof(nativeTexture);

    raster = texture->raster;
    rasExt = RASTEREXTFROMRASTER(raster);

    nativeRaster.width = (RwUInt16)raster->width;
    nativeRaster.height = (RwUInt16)raster->height;
    nativeRaster.format = RwRasterGetFormat(raster);
    nativeRaster.depth = (RwUInt8)raster->depth;
    nativeRaster.numMipLevels = (RwUInt8)RwRasterGetNumLevels(raster);
    nativeRaster.type = raster->cType;
    nativeRaster.flags = 0;

    if (rasExt->alpha)
    {
        nativeRaster.flags = 1;
    }

    if (rasExt->cube)
    {
        nativeRaster.flags |= 2;
    }

    if (rasExt->autoMipmap)
    {
        nativeRaster.flags |= 4;
    }

    if (rasExt->compressed)
    {
        nativeRaster.flags |= 8;
    }

    nativeRaster.d3dFormat = rasExt->d3dFormat;

    if (!RwStreamWrite(stream, &nativeRaster, sizeof(nativeRaster)))
    {
        return FALSE;
    }

    size -= sizeof(nativeRaster);

    if (nativeRaster.format & rwRASTERFORMATPAL4)
    {
        palette = RwRasterLockPalette(raster, rwRASTERLOCKREAD);

        if (!RwStreamWrite(stream, palette, 32 * sizeof(RwRGBA)))
        {
            return FALSE;
        }

        RwRasterUnlockPalette(raster);

        size -= 32 * sizeof(RwRGBA);
    }
    else if (nativeRaster.format & rwRASTERFORMATPAL8)
    {
        palette = RwRasterLockPalette(raster, rwRASTERLOCKREAD);

        if (!RwStreamWrite(stream, palette, 256 * sizeof(RwRGBA)))
        {
            return FALSE;
        }

        RwRasterUnlockPalette(raster);

        size -= 256 * sizeof(RwRGBA);
    }

    numFaces = rasExt->cube ? 6 : 1;
    rasExt->face = 0;

    do
    {
        for (i = 0; i < nativeRaster.numMipLevels; i++)
        {
            RwUInt8 *pixels;
            RwUInt32 numBlocks;

            pixels = RwRasterLock(raster, (RwUInt8)i, rwRASTERLOCKREAD);
            if (pixels == NULL)
            {
                return FALSE;
            }

            if (rasExt->cube)
            {
                IDirect3DCubeTexture9_GetLevelDesc((LPDIRECT3DCUBETEXTURE9)rasExt->texture, i, &desc);
            }
            else
            {
                IDirect3DTexture9_GetLevelDesc((LPDIRECT3DTEXTURE9)rasExt->texture, i, &desc);
            }

            if (rasExt->compressed)
            {
                levelSize = (desc.Height >> 2) * rasExt->lockedRect.Pitch;
            }
            else
            {
                levelSize = rasExt->lockedRect.Pitch * desc.Height;
            }

            if (!RwStreamWrite(stream, &levelSize, sizeof(levelSize)))
            {
                return FALSE;
            }

            size -= sizeof(levelSize);

            /* In blocks of 1KB */
            numBlocks = levelSize >> 10;
            while (numBlocks)
            {
                numBlocks--;

                if (!RwStreamWrite(stream, pixels, 1024))
                {
                    return FALSE;
                }

                pixels += 1024;
                levelSize -= 1024;
                size -= 1024;
            }

            if (levelSize)
            {
                if (!RwStreamWrite(stream, pixels, levelSize))
                {
                    return FALSE;
                }

                size -= levelSize;
            }

            RwRasterUnlock(raster);

            if (rasExt->autoMipmap)
            {
                break;
            }
        }

        if (rasExt->cube)
        {
            rasExt->face++;
        }
    }
    while (--numFaces);

    return TRUE;
}

#ifdef NONMATCHING
/* The SDK's d3d9raster.c functions, which the game's copy of it has (src/Game/RwStuff/d3d9raster.c) */
RwBool _rwD3D9CheckAutoMipmapGenTextureFormat(D3DFORMAT format);
RwBool _rwD3D9CheckAutoMipmapGenCubeTextureFormat(D3DFORMAT format);

/* The game's textures (RwCam.cpp's range of functions.csv, as d3d9raster.c declares it) */
HRESULT gtaD3D9CreateTexture(RwInt32 width, RwInt32 height, RwUInt32 levels, D3DFORMAT format, void **texture);

/* Unlike rwcore.lib's, a compressed texture that isn't a cube is made with gtaD3D9CreateTexture, not
   IDirect3DDevice9_CreateTexture, and the addressing modes aren't masked to 4 bits before they're set.
   (jd1, 2026-11-13) A draft: 4 bytes long (0x5c4). From the palette reads to the end it's the original's code apart from
   the stream, reloaded from its argument here, and the loops' alignment; before that the registers differ, and the
   compressed branch's shared tail comes after its non-cube half (the original's after its cube half). The original keeps the stream in ebp from the start to the
   palette reads, except in the compressed branch, where ebp holds the D3D format and the stream is reloaded from its
   argument at the branch's end, and the mip level count is in ebx; rwcore.lib's d3d9texdic.obj (VC6) does the same.
   Here the allocator log (tools/logging-cl.py) has the stream's first range end after the first reads (esi), the level
   count take ebp and the format ebx, with one colouring pass and no split. Without the d3dFormat local (the format read
   from nativeRaster each time) the stream is in ebx all through and the format isn't kept in a register (1117 bytes
   differ, against 1280 with it). Also tried: the level count as a ternary or assigned before rasExt, the format local at
   the function's top, the stream used as the void * argument directly: no change. The original's outer do/while
   head isn't aligned (here it gets a jmp and a 3-byte nop) */
RwBool
_rwD3D9NativeTextureRead(void *streamIn, void *textureIn, RwInt32 unused3 __RWUNUSED__)
{
    RwStream *stream = (RwStream *)streamIn;
    RwRaster *raster;
    RwTexture *texture;
    _rwD3D9RasterExt *rasExt;
    RwUInt32 length;
    RwUInt32 version;
    _rwD3D9NativeTexture nativeTexture;
    _rwD3D9NativeRaster nativeRaster;
    RwUInt32 levels;
    RwUInt32 numLevels;
    RwInt32 numFaces;
    RwUInt32 autoMipmap;
    RwUInt32 size;
    RwUInt32 i;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &length, &version))
    {
        return FALSE;
    }

    if (version < rwLIBRARYBASEVERSION || version > rwLIBRARYCURRENTVERSION)
    {
        return FALSE;
    }

    if (RwStreamRead(stream, &nativeTexture, sizeof(nativeTexture)) != sizeof(nativeTexture))
    {
        return FALSE;
    }

    if (nativeTexture.id != rwID_PCD3D9)
    {
        return FALSE;
    }

    if (RwStreamRead(stream, &nativeRaster, sizeof(nativeRaster)) != sizeof(nativeRaster))
    {
        return FALSE;
    }

    if (nativeRaster.flags & 8)
    {
        D3DFORMAT d3dFormat = nativeRaster.d3dFormat;

        if (!_rwD3D9CheckValidTextureFormat(d3dFormat))
        {
            return FALSE;
        }

        raster = RwRasterCreate(nativeRaster.width, nativeRaster.height, nativeRaster.depth,
                                nativeRaster.type | rwRASTERDONTALLOCATE | nativeRaster.format);
        if (raster == NULL)
        {
            return FALSE;
        }

        levels = (RwRasterGetFormat(raster) & rwRASTERFORMATMIPMAP) ? nativeRaster.numMipLevels : 1;

        rasExt = RASTEREXTFROMRASTER(raster);

        if (nativeRaster.flags & 2)
        {
            if (!(_RwD3D9DeviceCaps.CubeTextureFilterCaps & (D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR)) &&
                levels > 1)
            {
                RwRasterDestroy(raster);

                return FALSE;
            }

            rasExt->cube = TRUE;

            if ((nativeRaster.format & (rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP)) ==
                    (rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP) &&
                _rwD3D9CheckAutoMipmapGenCubeTextureFormat(d3dFormat))
            {
                rasExt->autoMipmap = TRUE;
            }

            if (FAILED(IDirect3DDevice9_CreateCubeTexture(_RwD3DDevice, raster->width, levels,
                                                          rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0,
                                                          d3dFormat, D3DPOOL_MANAGED,
                                                          (LPDIRECT3DCUBETEXTURE9 *)&rasExt->texture, NULL)))
            {
                RwRasterDestroy(raster);

                return FALSE;
            }

            raster->cFlags &= ~rwRASTERDONTALLOCATE;

            rasExt->alpha = nativeRaster.flags & 1;
            rasExt->cube = TRUE;
        }
        else
        {
            if ((nativeRaster.format & (rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP)) ==
                    (rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP) &&
                _rwD3D9CheckAutoMipmapGenTextureFormat(d3dFormat))
            {
                rasExt->autoMipmap = TRUE;
            }

            if (FAILED(gtaD3D9CreateTexture(raster->width, raster->height, levels, d3dFormat,
                                            &rasExt->texture)))
            {
                RwRasterDestroy(raster);

                return FALSE;
            }

            raster->cFlags &= ~rwRASTERDONTALLOCATE;

            rasExt->alpha = nativeRaster.flags & 1;
        }

        rasExt->compressed = TRUE;
        rasExt->d3dFormat = d3dFormat;
    }
    else if (nativeRaster.flags & 2)
    {
        raster = RwRasterCreate(nativeRaster.width, nativeRaster.height, nativeRaster.depth,
                                nativeRaster.type | rwRASTERDONTALLOCATE | nativeRaster.format);
        if (raster == NULL)
        {
            return FALSE;
        }

        levels = (RwRasterGetFormat(raster) & rwRASTERFORMATMIPMAP) ? nativeRaster.numMipLevels : 1;

        rasExt = RASTEREXTFROMRASTER(raster);

        if (!(_RwD3D9DeviceCaps.CubeTextureFilterCaps & (D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR)) &&
            levels > 1)
        {
            RwRasterDestroy(raster);

            return FALSE;
        }

        rasExt->cube = TRUE;

        if ((nativeRaster.format & (rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP)) ==
                (rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP) &&
            _rwD3D9CheckAutoMipmapGenCubeTextureFormat(nativeRaster.d3dFormat))
        {
            rasExt->autoMipmap = TRUE;
        }

        if (FAILED(IDirect3DDevice9_CreateCubeTexture(_RwD3DDevice, raster->width, levels,
                                                      rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0,
                                                      nativeRaster.d3dFormat, D3DPOOL_MANAGED,
                                                      (LPDIRECT3DCUBETEXTURE9 *)&rasExt->texture, NULL)))
        {
            RwRasterDestroy(raster);

            return FALSE;
        }

        raster->cFlags &= ~rwRASTERDONTALLOCATE;

        rasExt->alpha = nativeRaster.flags & 1;
    }
    else if (nativeRaster.format & ~(rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP))
    {
        raster = RwRasterCreate(nativeRaster.width, nativeRaster.height, nativeRaster.depth,
                                nativeRaster.type | nativeRaster.format);
        if (raster == NULL)
        {
            return FALSE;
        }

        rasExt = RASTEREXTFROMRASTER(raster);
        rasExt->compressed = FALSE;
    }
    else
    {
        raster = RwD3D9RasterCreate(nativeRaster.width, nativeRaster.height, nativeRaster.d3dFormat,
                                    nativeRaster.type |
                                        (nativeRaster.format & (rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP)));
        if (raster == NULL)
        {
            return FALSE;
        }

        rasExt = RASTEREXTFROMRASTER(raster);
    }

    if ((nativeRaster.flags & 4) && !rasExt->autoMipmap)
    {
        RwRasterDestroy(raster);

        return FALSE;
    }

    if (nativeRaster.format != RwRasterGetFormat(raster) || nativeRaster.d3dFormat != rasExt->d3dFormat ||
        nativeRaster.width != raster->width || nativeRaster.height != raster->height)
    {
        RwRasterDestroy(raster);

        return FALSE;
    }

    if (nativeRaster.format & rwRASTERFORMATPAL4)
    {
        RwUInt8 *palette = RwRasterLockPalette(raster, rwRASTERLOCKWRITE);

        if (RwStreamRead(stream, palette, 32 * sizeof(RwRGBA)) != 32 * sizeof(RwRGBA))
        {
            RwRasterUnlockPalette(raster);
            RwRasterDestroy(raster);

            return FALSE;
        }

        RwRasterUnlockPalette(raster);
    }
    else if (nativeRaster.format & rwRASTERFORMATPAL8)
    {
        RwUInt8 *palette = RwRasterLockPalette(raster, rwRASTERLOCKWRITE);

        if (RwStreamRead(stream, palette, 256 * sizeof(RwRGBA)) != 256 * sizeof(RwRGBA))
        {
            RwRasterUnlockPalette(raster);
            RwRasterDestroy(raster);

            return FALSE;
        }

        RwRasterUnlockPalette(raster);
    }

    /* The raster's automatic mip levels are off while its levels are read */
    autoMipmap = raster->cFormat & (rwRASTERFORMATAUTOMIPMAP >> 8);
    raster->cFormat &= ~autoMipmap;

    numFaces = rasExt->cube ? 6 : 1;

    if (rasExt->autoMipmap)
    {
        numLevels = 1;
    }
    else
    {
        numLevels = nativeRaster.numMipLevels;
    }

    rasExt->face = 0;

    do
    {
        for (i = 0; i < numLevels; i++)
        {
            RwUInt8 *pixels = RwRasterLock(raster, (RwUInt8)i, rwRASTERLOCKWRITE);

            if (RwStreamRead(stream, &size, sizeof(size)) != sizeof(size))
            {
                RwRasterUnlock(raster);
                RwRasterDestroy(raster);

                return FALSE;
            }

            if (RwStreamRead(stream, pixels, size) != size)
            {
                RwRasterUnlock(raster);
                RwRasterDestroy(raster);

                return FALSE;
            }

            RwRasterUnlock(raster);
        }

        if (rasExt->cube)
        {
            rasExt->face++;
        }
    }
    while (--numFaces);

    raster->cFormat |= autoMipmap;

    texture = RwTextureCreate(raster);
    if (texture == NULL)
    {
        RwRasterDestroy(raster);

        return FALSE;
    }

    RwTextureSetFilterMode(texture, nativeTexture.filterAndAddress & 0xFF);
    RwTextureSetAddressingU(texture, nativeTexture.filterAndAddress >> 8);
    RwTextureSetAddressingV(texture, nativeTexture.filterAndAddress >> 12);
    RwTextureSetName(texture, nativeTexture.name);
    RwTextureSetMaskName(texture, nativeTexture.mask);

    *(RwTexture **)textureIn = texture;

    return TRUE;
}
#endif
