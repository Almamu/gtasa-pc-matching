#include "RenderWare/driver/d3d9/d3d9raster.h"
#include "RenderWare/driver/d3d9/d3d9rendst.h"

/* The D3D9 driver's rasters (the SDK's driver/d3d9/d3d9raster.c). The game's copy isn't rwcore.lib's d3d9raster.obj: it
   was changed and built with the game's own compiler, among the game's objects (4c9a60-4cdddf). Android's driver is
   OpenGL, so only RenderWare's names carry over: the names of functions and globals here are the SDK object's symbols,
   and the bodies come from the asm */

#include <rpworld.h>

extern RwRaster *_RwD3D9CurrentRasterTarget;

/* The game's index buffers (RwCam.cpp's range of functions.csv) */
HRESULT gtaD3D9IndexBufferCreate(RwUInt32 numIndices, D3DFORMAT format, void **indexBuffer);
void sub_730d30(void *indexBuffer);

/* The game's own, in place of the SDK's (d3d9device.obj's, which isn't linked). Its index buffers come from the game */
RwBool
RwD3D9IndexBufferCreate(RwUInt32 numIndices, void **indexBuffer)
{
    return SUCCEEDED(gtaD3D9IndexBufferCreate(numIndices, D3DFMT_INDEX16, indexBuffer));
}

/* The game's own, in place of D3D9pipe.obj's */
void
_rwD3D9ResourceEntryInstanceDataDestroy(RwResEntry *repEntry)
{
    RxD3D9ResEntryHeader *resEntryHeader = (RxD3D9ResEntryHeader *)(repEntry + 1);
    void *owner = repEntry->owner;
    RwUInt32 i;

    if (owner != NULL && !RWD9DOBJECTISWORLDSECTOR(owner))
    {
        for (i = 0; i < RWD3D9_MAX_VERTEX_STREAMS; i++)
        {
            if (!resEntryHeader->vertexStream[i].managed)
            {
                if (RWD9DOBJECTISGEOMETRY(owner))
                {
                    _rpD3D9RemoveDynamicGeometry((RpGeometry *)owner);
                }
                else if (RWD9DOBJECTISATOMIC(owner))
                {
                    _rpD3D9RemoveDynamicGeometry(RpAtomicGetGeometry((RpAtomic *)owner));
                }

                break;
            }
        }
    }

    if (resEntryHeader->indexBuffer != NULL)
    {
        sub_730d30(resEntryHeader->indexBuffer);
        resEntryHeader->indexBuffer = NULL;
    }

    if (resEntryHeader->vertexDeclaration != NULL)
    {
        RwD3D9DeleteVertexDeclaration(resEntryHeader->vertexDeclaration);
        resEntryHeader->vertexDeclaration = NULL;
    }

    for (i = 0; i < RWD3D9_MAX_VERTEX_STREAMS; i++)
    {
        void *vertexBuffer = resEntryHeader->vertexStream[i].vertexBuffer;

        if (vertexBuffer != NULL)
        {
            if (resEntryHeader->vertexStream[i].managed)
            {
                RwD3D9DestroyVertexBuffer(resEntryHeader->vertexStream[i].stride,
                                          resEntryHeader->vertexStream[i].stride * resEntryHeader->totalNumVertex,
                                          vertexBuffer, resEntryHeader->vertexStream[i].offset);
            }
            else if (resEntryHeader->vertexStream[i].offset == 0 && !resEntryHeader->vertexStream[i].dynamicLock)
            {
                RwD3D9DynamicVertexBufferDestroy(vertexBuffer);
            }

            resEntryHeader->vertexStream[i].vertexBuffer = NULL;
        }

        resEntryHeader->vertexStream[i].offset = 0;
        resEntryHeader->vertexStream[i].stride = 0;
        resEntryHeader->vertexStream[i].geometryFlags = 0;
        resEntryHeader->vertexStream[i].managed = FALSE;
        resEntryHeader->vertexStream[i].dynamicLock = FALSE;
    }
}

static void *
rwD3D9RasterCtor(void *object, RwInt32 offsetInObject __RWUNUSED__, RwInt32 sizeInObject __RWUNUSED__)
{
    _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(object);

    rasExt->swapChain = NULL;

    return object;
}

RwBool
_rwD3D9RasterHasAlpha(const RwRaster *raster)
{
    return RASTEREXTFROMRASTER(raster)->alpha;
}

RwBool
_rwD3D9TextureHasAlpha(const RwTexture *texture)
{
    if (texture->raster)
    {
        return RASTEREXTFROMRASTER(texture->raster)->alpha;
    }

    return FALSE;
}

void
_rwD3D9RasterRemoveAlphaFlag(RwRaster *raster)
{
    RASTEREXTFROMRASTER(raster)->alpha = 0;
}

RwBool
_rwD3D9CubeRasterCreate(RwRaster *raster, D3DFORMAT format, RwInt32 mipmapLevels)
{
    _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);
    RwInt32 levels;

    rasExt->cube = 1;
    rasExt->d3dFormat = format;

    if (_RwD3D9DeviceCaps.CubeTextureFilterCaps & (D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR))
    {
        levels = mipmapLevels;
    }
    else
    {
        levels = 1;
    }

    if (FAILED(IDirect3DDevice9_CreateCubeTexture(_RwD3DDevice, raster->width, levels, 0, format,
                                                  D3DPOOL_MANAGED, (LPDIRECT3DCUBETEXTURE9 *)&rasExt->texture, NULL)))
    {
        return FALSE;
    }

    raster->cFlags &= ~rwRASTERDONTALLOCATE;

    return TRUE;
}

void
_rwD3D9CubeRasterSelectFace(RwRaster *raster, RwUInt32 face)
{
    _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);

    rasExt->face = face;
}

RwBool
_rwD3D9RasterIsCubeRaster(const RwRaster *raster)
{
    return RASTEREXTFROMRASTER(raster)->cube;
}

RwBool
_rwD3D9SetRasterContext(void *out __RWUNUSED__, void *rasterIn, RwInt32 flags __RWUNUSED__)
{
    _RwD3D9CurrentRasterTarget = (RwRaster *)rasterIn;

    return TRUE;
}
