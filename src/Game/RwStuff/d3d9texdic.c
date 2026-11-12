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
