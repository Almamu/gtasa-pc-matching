#include "RenderWare/driver/d3d9/d3d9raster.h"
#include "RenderWare/driver/d3d9/d3d9rendst.h"
#include "RenderWare/driver/d3d9/d3d9convrt.h"

/* The D3D9 driver's rasters (the SDK's driver/d3d9/d3d9raster.c). The game's copy isn't rwcore.lib's d3d9raster.obj: it
   was changed and built with the game's own compiler, among the game's objects (4c9970-4cd35f). Android's driver is
   OpenGL, so only RenderWare's names carry over: the names of functions and globals here are the SDK object's symbols,
   and the bodies come from the asm */

#include <rpworld.h>

#include <string.h>

/* A RwRasterFormat's entry in _rwRasterConvTable */
#define FMT2TBL(_format) (((_format) & rwRASTERFORMATPIXELFORMATMASK) >> 8)

#define MAX_PIXEL_FORMATS 128 /* _rwD3D9PixelFormatInfo's entries, one per D3DFORMAT below the FOURCC ones */

extern RwRaster *_RwD3D9CurrentRasterTarget;
extern LPDIRECT3DSURFACE9 _RwD3D9RenderSurface;
extern LPDIRECT3DSURFACE9 _RwD3D9DepthStencilSurface;
extern RwIm2DVertex _RwD3D9QuadVerts[4];

void _rwD3D9SetDepthStencilSurface(void *surface);
RwBool _rwD3D9SetRenderTarget(RwUInt32 index, void *surface);
RwBool _rwD3D9BeginScene(void);
RwBool _rwD3D9RWGetRenderState(RwRenderState state, void *param);
RwBool _rwD3D9RWSetRenderState(RwRenderState state, void *param);
RwBool _rwD3D9RWSetRasterStage(RwRaster *raster, RwUInt32 stage);
RwBool _rwD3D9RenderStateVertexAlphaEnable(RwBool enable);
RwBool _rwD3D9RenderStateSrcBlend(RwBlendFunction srcBlend);
RwBool _rwD3D9RenderStateDestBlend(RwBlendFunction dstBlend);
RwBool _rwD3D9Im2DRenderPrimitive(RwPrimitiveType primType, RwIm2DVertex *verts, RwInt32 numVerts);

/* The rasters with video memory, to release and restore with the device (an RwFreeList entry) */
typedef struct _rxD3D9VideoMemoryRaster _rxD3D9VideoMemoryRaster;

struct _rxD3D9VideoMemoryRaster
{
    RwRaster *raster;
    _rxD3D9VideoMemoryRaster *next;
};

static _rxD3D9VideoMemoryRaster *VideoMemoryRasters;
static RwFreeList *VideoMemoryRastersFreeList;

/* The palette indexes D3D9 is given, and those given back for reuse */
static RwUInt32 MaxPaletteIndex;
static RwUInt16 *PaletteIndexFree;
static RwUInt32 MaxPaletteIndexFree;
static RwUInt32 NumPaletteIndexFree;
static RwFreeList *PaletteFreeList;

extern D3DDEVTYPE _RwD3DAdapterType;
extern LPDIRECT3D9 _RwDirect3DObject;
extern RwUInt32 _RwD3DAdapterIndex;
extern D3DPRESENT_PARAMETERS Present;
extern RwUInt32 _RwD3D9ZBufferDepth;
extern HWND WindowHandle;

/* A palette's entries, as D3D9's PALETTEENTRYs, and its number with D3D9 (rasExt->palette) */
typedef struct _rwD3D9Palette _rwD3D9Palette;

struct _rwD3D9Palette
{
    PALETTEENTRY entries[256];
    RwUInt32 globalindex;
};

RwBool _rwD3D9RasterLock(void *pixelsIn, void *rasterIn, RwInt32 accessMode);
RwBool _rwD3D9RasterUnlock(void *unused1, void *rasterIn, RwInt32 unused3);

/* The game's index buffers (RwCam.cpp's range of functions.csv) */
HRESULT gtaD3D9IndexBufferCreate(RwUInt32 numIndices, D3DFORMAT format, void **indexBuffer);
void sub_730d30(void *indexBuffer);

/* The game's textures (also RwCam.cpp's range) */
HRESULT gtaD3D9CreateTexture(RwInt32 width, RwInt32 height, RwUInt32 levels, D3DFORMAT format, void **texture);
void sub_730b70(void *texture);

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

static void *
rwD3D9RasterDtor(void *object, RwInt32 offsetInObject __RWUNUSED__, RwInt32 sizeInObject __RWUNUSED__)
{
    _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(object);

    if (rasExt->swapChain != NULL)
    {
        IDirect3DSwapChain9_Release(rasExt->swapChain);
        rasExt->swapChain = NULL;
    }

    return object;
}

#define SETFORMATINFO(_format, _alpha, _depth, _rwformat)                                                            \
    _rwD3D9PixelFormatInfo[_format].alpha = _alpha;                                                                  \
    _rwD3D9PixelFormatInfo[_format].depth = _depth;                                                                  \
    _rwD3D9PixelFormatInfo[_format].rasterFormat = _rwformat

RwBool
_rwD3D9RasterPluginAttach(void)
{
    _RwD3D9RasterExtOffset = RwRasterRegisterPlugin(sizeof(_rwD3D9RasterExt), rwID_DEVICEMODULE, rwD3D9RasterCtor,
                                                    rwD3D9RasterDtor, NULL);
    if (_RwD3D9RasterExtOffset < 0)
    {
        return FALSE;
    }

    memset(_rwD3D9PixelFormatInfo, 0, sizeof(_rwD3D9FormatInfo) * MAX_PIXEL_FORMATS);

    SETFORMATINFO(D3DFMT_R8G8B8, FALSE, 24, 0);
    SETFORMATINFO(D3DFMT_A8R8G8B8, TRUE, 32, rwRASTERFORMAT8888);
    SETFORMATINFO(D3DFMT_X8R8G8B8, FALSE, 32, rwRASTERFORMAT888);
    SETFORMATINFO(D3DFMT_R5G6B5, FALSE, 16, rwRASTERFORMAT565);
    SETFORMATINFO(D3DFMT_X1R5G5B5, FALSE, 16, rwRASTERFORMAT555);
    SETFORMATINFO(D3DFMT_A1R5G5B5, TRUE, 16, rwRASTERFORMAT1555);
    SETFORMATINFO(D3DFMT_A4R4G4B4, TRUE, 16, rwRASTERFORMAT4444);
    SETFORMATINFO(D3DFMT_R3G3B2, FALSE, 8, 0);
    SETFORMATINFO(D3DFMT_A8, TRUE, 8, 0);
    SETFORMATINFO(D3DFMT_A8R3G3B2, TRUE, 16, 0);
    SETFORMATINFO(D3DFMT_X4R4G4B4, FALSE, 16, 0);
    SETFORMATINFO(D3DFMT_A2B10G10R10, TRUE, 32, 0);
    SETFORMATINFO(D3DFMT_A8B8G8R8, TRUE, 32, 0);
    SETFORMATINFO(D3DFMT_X8B8G8R8, FALSE, 32, 0);
    SETFORMATINFO(D3DFMT_G16R16, FALSE, 32, 0);
    SETFORMATINFO(D3DFMT_A2R10G10B10, TRUE, 32, 0);
    SETFORMATINFO(D3DFMT_A16B16G16R16, TRUE, 64, 0);
    SETFORMATINFO(D3DFMT_A8P8, TRUE, 16, 0);
    SETFORMATINFO(D3DFMT_P8, FALSE, 8, rwRASTERFORMATPAL8);
    SETFORMATINFO(D3DFMT_L8, FALSE, 8, rwRASTERFORMATLUM8);
    SETFORMATINFO(D3DFMT_A8L8, TRUE, 16, 0);
    SETFORMATINFO(D3DFMT_A4L4, TRUE, 8, 0);
    SETFORMATINFO(D3DFMT_V8U8, FALSE, 16, 0);
    SETFORMATINFO(D3DFMT_L6V5U5, FALSE, 16, 0);
    SETFORMATINFO(D3DFMT_X8L8V8U8, FALSE, 32, 0);
    SETFORMATINFO(D3DFMT_Q8W8V8U8, FALSE, 32, 0);
    SETFORMATINFO(D3DFMT_V16U16, FALSE, 32, 0);
    SETFORMATINFO(D3DFMT_A2W10V10U10, TRUE, 32, 0);
    SETFORMATINFO(D3DFMT_D16_LOCKABLE, FALSE, 16, rwRASTERFORMAT16);
    SETFORMATINFO(D3DFMT_D32, FALSE, 32, rwRASTERFORMAT32);
    SETFORMATINFO(D3DFMT_D15S1, FALSE, 16, rwRASTERFORMAT16);
    SETFORMATINFO(D3DFMT_D24S8, FALSE, 32, rwRASTERFORMAT32);
    SETFORMATINFO(D3DFMT_D24X8, FALSE, 32, rwRASTERFORMAT32);
    SETFORMATINFO(D3DFMT_D24X4S4, FALSE, 32, rwRASTERFORMAT32);
    SETFORMATINFO(D3DFMT_D16, FALSE, 16, rwRASTERFORMAT16);
    SETFORMATINFO(D3DFMT_D32F_LOCKABLE, FALSE, 32, rwRASTERFORMAT32);
    SETFORMATINFO(D3DFMT_D24FS8, FALSE, 32, rwRASTERFORMAT32);
    SETFORMATINFO(D3DFMT_L16, FALSE, 16, 0);
    SETFORMATINFO(D3DFMT_Q16W16V16U16, FALSE, 64, 0);
    SETFORMATINFO(D3DFMT_R16F, FALSE, 16, 0);
    SETFORMATINFO(D3DFMT_G16R16F, FALSE, 32, 0);
    SETFORMATINFO(D3DFMT_A16B16G16R16F, TRUE, 64, 0);
    SETFORMATINFO(D3DFMT_R32F, FALSE, 32, 0);
    SETFORMATINFO(D3DFMT_G32R32F, FALSE, 64, 0);
    SETFORMATINFO(D3DFMT_A32B32G32R32F, TRUE, 128, 0);
    SETFORMATINFO(D3DFMT_CxV8U8, FALSE, 16, 0);

    return TRUE;
}

/* A D3D format's RwRasterFormat */
static RwUInt32
sub_4c9e80(D3DFORMAT format)
{
    return _rwD3D9PixelFormatInfo[format].rasterFormat;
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

#ifdef NONMATCHING
// Also tried (gp3b, 2026-11-12, batch variants, ~480 compiled): every gen.py generator (break/return, case splits, else
// forms, arm flips, sinks/hoists, tail merges, swaps, every statement moved within 10 of its place, call brackets): no
// variant below 39 normalised instructions.
/* The original lays the camera case out with its GetSurfaceLevel and swap chain blocks after the main path, returning
   FALSE through one shared epilogue, and loads the locked surface before the test for a sub-raster in both LockRect
   pairs; cl keeps those blocks in place and its own epilogues, so it's 0x2f0 bytes against 0x300. Tried: the swap
   chain and cube tests the other way round, and the locals scoped to their cases */
RwBool
_rwD3D9RasterLock(void *pixelsIn, void *rasterIn, RwInt32 accessMode)
{
    RwUInt8 **pixels = (RwUInt8 **)pixelsIn;
    RwRaster *raster = (RwRaster *)rasterIn;
    RwRaster *topRaster;
    _rwD3D9RasterExt *rasExt;
    _rwD3D9RasterExt *topRasExt;
    RwUInt8 mipLevel;
    DWORD flags;
    HRESULT hr;

    /* Can't lock it twice */
    if (raster->cpPixels != NULL)
    {
        return FALSE;
    }

    rasExt = RASTEREXTFROMRASTER(raster);

    /* The top level raster is the only one with a texture */
    topRaster = raster;
    do
    {
        topRaster = topRaster->parent;
    }
    while (topRaster != topRaster->parent);

    topRasExt = RASTEREXTFROMRASTER(topRaster);

    mipLevel = (RwUInt8)(accessMode >> 8);

    flags = D3DLOCK_NOSYSLOCK;
    if (!(accessMode & rwRASTERLOCKWRITE))
    {
        flags |= D3DLOCK_READONLY | D3DLOCK_NO_DIRTY_UPDATE;
    }

    switch (raster->cType & rwRASTERTYPEMASK)
    {
    case rwRASTERTYPENORMAL:
    case rwRASTERTYPETEXTURE:
        if (topRasExt->cube)
        {
            hr = IDirect3DCubeTexture9_GetCubeMapSurface((LPDIRECT3DCUBETEXTURE9)topRasExt->texture,
                                                         (D3DCUBEMAP_FACES)topRasExt->face, mipLevel,
                                                         &rasExt->lockedSurface);
        }
        else
        {
            hr = IDirect3DTexture9_GetSurfaceLevel((LPDIRECT3DTEXTURE9)topRasExt->texture, mipLevel,
                                                   &rasExt->lockedSurface);
        }

        if (FAILED(hr))
        {
            return FALSE;
        }

        if (topRaster == raster)
        {
            hr = IDirect3DSurface9_LockRect(rasExt->lockedSurface, &rasExt->lockedRect, NULL, flags);
        }
        else
        {
            RECT rect;

            rect.left = raster->nOffsetX;
            rect.top = raster->nOffsetY;
            rect.right = raster->nOffsetX + raster->width;
            rect.bottom = raster->nOffsetY + raster->height;

            hr = IDirect3DSurface9_LockRect(rasExt->lockedSurface, &rasExt->lockedRect, &rect, flags);
        }

        if (FAILED(hr))
        {
            return FALSE;
        }

        if (accessMode & rwRASTERLOCKREAD)
        {
            raster->privateFlags |= rwRASTERPIXELLOCKEDREAD;
        }

        if (accessMode & rwRASTERLOCKWRITE)
        {
            raster->privateFlags |= rwRASTERPIXELLOCKEDWRITE;
        }

        break;

    case rwRASTERTYPECAMERA:
    case rwRASTERTYPECAMERATEXTURE:
    {
        LPDIRECT3DSURFACE9 surface;
        D3DSURFACE_DESC desc;

        if ((raster->cType & rwRASTERTYPEMASK) == rwRASTERTYPECAMERATEXTURE)
        {
            if (topRasExt->cube)
            {
                hr = IDirect3DCubeTexture9_GetCubeMapSurface((LPDIRECT3DCUBETEXTURE9)topRasExt->texture,
                                                             (D3DCUBEMAP_FACES)topRasExt->face, mipLevel, &surface);
            }
            else
            {
                hr = IDirect3DTexture9_GetSurfaceLevel((LPDIRECT3DTEXTURE9)topRasExt->texture, mipLevel, &surface);
            }

            if (FAILED(hr))
            {
                return FALSE;
            }
        }
        else if (topRasExt->swapChain != NULL)
        {
            surface = (LPDIRECT3DSURFACE9)topRasExt->texture;
        }
        else
        {
            surface = _RwD3D9RenderSurface;
        }

        IDirect3DSurface9_GetDesc(surface, &desc);

        hr = IDirect3DDevice9_CreateOffscreenPlainSurface(_RwD3DDevice, desc.Width, desc.Height, desc.Format,
                                                          D3DPOOL_SYSTEMMEM, &rasExt->lockedSurface, NULL);
        if (SUCCEEDED(hr))
        {
            if (accessMode & rwRASTERLOCKREAD)
            {
                IDirect3DDevice9_GetRenderTargetData(_RwD3DDevice, surface, rasExt->lockedSurface);
            }

            if (topRaster == raster)
            {
                hr = IDirect3DSurface9_LockRect(rasExt->lockedSurface, &rasExt->lockedRect, NULL, flags);
            }
            else
            {
                RECT rect;

                rect.left = raster->nOffsetX;
                rect.top = raster->nOffsetY;
                rect.right = raster->nOffsetX + raster->width;
                rect.bottom = raster->nOffsetY + raster->height;

                hr = IDirect3DSurface9_LockRect(rasExt->lockedSurface, &rasExt->lockedRect, &rect, flags);
            }

            if (SUCCEEDED(hr))
            {
                if (accessMode & rwRASTERLOCKREAD)
                {
                    raster->privateFlags |= rwRASTERPIXELLOCKEDREAD;
                }

                if (accessMode & rwRASTERLOCKWRITE)
                {
                    raster->privateFlags |= rwRASTERPIXELLOCKEDWRITE;
                }
            }
            else
            {
                IDirect3DSurface9_Release(rasExt->lockedSurface);
            }
        }

        if ((raster->cType & rwRASTERTYPEMASK) == rwRASTERTYPECAMERATEXTURE)
        {
            IDirect3DSurface9_Release(surface);
        }

        if (FAILED(hr))
        {
            return FALSE;
        }

        break;
    }

    default:
        return FALSE;
    }

    raster->cpPixels = (RwUInt8 *)rasExt->lockedRect.pBits;

    raster->originalWidth = raster->width;
    raster->originalHeight = raster->height;

    raster->width >>= mipLevel;
    raster->height >>= mipLevel;

    if (raster->width == 0)
    {
        raster->width = 1;
    }

    if (raster->height == 0)
    {
        raster->height = 1;
    }

    raster->stride = rasExt->lockedRect.Pitch;

    rasExt->lockedMipLevel = mipLevel;

    *pixels = raster->cpPixels;

    return TRUE;
}
#endif

#ifdef NONMATCHING
// Also tried (gp3b, 2026-11-12, batch variants, ~450 compiled): every gen.py generator (break/return, case splits, else
// forms, arm flips, sinks/hoists, tail merges, swaps, every statement moved within 10 of its place, call brackets): no
// variant below 28 normalised instructions.
/* The original pushes ebp with esi and edi before the switch; cl pushes it only in the camera case, the one that uses
   it, and then picks other registers for the update rectangle's temporaries */
RwBool
_rwD3D9RasterUnlock(void *unused1 __RWUNUSED__, void *rasterIn, RwInt32 unused3 __RWUNUSED__)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    RwRaster *topRaster;
    _rwD3D9RasterExt *rasExt;
    _rwD3D9RasterExt *topRasExt;
    LPDIRECT3DSURFACE9 surface;
    HRESULT hr;
    RECT rect;
    POINT point;

    if (raster->cpPixels == NULL)
    {
        return FALSE;
    }

    rasExt = RASTEREXTFROMRASTER(raster);

    switch (raster->cType & rwRASTERTYPEMASK)
    {
    case rwRASTERTYPENORMAL:
    case rwRASTERTYPETEXTURE:
        IDirect3DSurface9_UnlockRect(rasExt->lockedSurface);
        IDirect3DSurface9_Release(rasExt->lockedSurface);

        raster->width = raster->originalWidth;
        raster->height = raster->originalHeight;
        raster->stride = 0;
        raster->cpPixels = NULL;

        if ((raster->privateFlags & rwRASTERPIXELLOCKEDWRITE) && (raster->cFormat & (rwRASTERFORMATAUTOMIPMAP >> 8)) &&
            rasExt->lockedMipLevel == 0 && !rasExt->autoMipmap)
        {
            raster->privateFlags &= ~(rwRASTERPIXELLOCKEDREAD | rwRASTERPIXELLOCKEDWRITE);

            rasExt->lockedMipLevel = 0xFF;

            topRaster = raster;
            do
            {
                topRaster = topRaster->parent;
            }
            while (topRaster != topRaster->parent);

            RwTextureRasterGenerateMipmaps(topRaster, NULL);

            return TRUE;
        }

        break;

    case rwRASTERTYPECAMERA:
    case rwRASTERTYPECAMERATEXTURE:
        raster->width = raster->originalWidth;
        raster->height = raster->originalHeight;
        raster->stride = 0;
        raster->cpPixels = NULL;

        IDirect3DSurface9_UnlockRect(rasExt->lockedSurface);

        if (raster->privateFlags & rwRASTERPIXELLOCKEDWRITE)
        {
            topRaster = raster;
            do
            {
                topRaster = topRaster->parent;
            }
            while (topRaster != topRaster->parent);

            topRasExt = RASTEREXTFROMRASTER(topRaster);

            if ((raster->cType & rwRASTERTYPEMASK) == rwRASTERTYPECAMERATEXTURE)
            {
                if (topRasExt->cube)
                {
                    hr = IDirect3DCubeTexture9_GetCubeMapSurface((LPDIRECT3DCUBETEXTURE9)topRasExt->texture,
                                                                 (D3DCUBEMAP_FACES)topRasExt->face,
                                                                 rasExt->lockedMipLevel, &surface);
                }
                else
                {
                    hr = IDirect3DTexture9_GetSurfaceLevel((LPDIRECT3DTEXTURE9)topRasExt->texture,
                                                           rasExt->lockedMipLevel, &surface);
                }
            }
            else
            {
                if (topRasExt->swapChain != NULL)
                {
                    surface = (LPDIRECT3DSURFACE9)topRasExt->texture;
                }
                else
                {
                    surface = _RwD3D9RenderSurface;
                }

                hr = D3D_OK;
            }

            if (SUCCEEDED(hr))
            {
                if (topRaster == raster)
                {
                    IDirect3DDevice9_UpdateSurface(_RwD3DDevice, rasExt->lockedSurface, NULL, surface, NULL);
                }
                else
                {
                    rect.left = raster->nOffsetX;
                    rect.top = raster->nOffsetY;
                    rect.right = raster->nOffsetX + raster->width;
                    rect.bottom = raster->nOffsetY + raster->height;

                    point.x = raster->nOffsetX;
                    point.y = raster->nOffsetY;

                    IDirect3DDevice9_UpdateSurface(_RwD3DDevice, rasExt->lockedSurface, &rect, surface, &point);
                }

                if ((raster->cType & rwRASTERTYPEMASK) == rwRASTERTYPECAMERATEXTURE)
                {
                    IDirect3DSurface9_Release(surface);
                }
            }

            IDirect3DSurface9_Release(rasExt->lockedSurface);

            raster->privateFlags &= ~(rwRASTERPIXELLOCKEDREAD | rwRASTERPIXELLOCKEDWRITE);

            if ((raster->cType & rwRASTERTYPEMASK) == rwRASTERTYPECAMERATEXTURE &&
                (raster->cFormat & (rwRASTERFORMATAUTOMIPMAP >> 8)) && rasExt->lockedMipLevel == 0)
            {
                rasExt->lockedMipLevel = 0xFF;

                RwTextureRasterGenerateMipmaps(topRaster, NULL);
            }

            return TRUE;
        }

        IDirect3DSurface9_Release(rasExt->lockedSurface);

        break;

    default:
        return FALSE;
    }

    raster->privateFlags &= ~(rwRASTERPIXELLOCKEDREAD | rwRASTERPIXELLOCKEDWRITE);

    return TRUE;
}
#endif

RwBool
_rwD3D9RasterLockPalette(void *paletteInOut, void *rasterIn, RwInt32 accessMode)
{
    RwUInt8 **palette = (RwUInt8 **)paletteInOut;
    RwRaster *raster = (RwRaster *)rasterIn;
    RwUInt8 *rasterPalette;

    switch (raster->cType & rwRASTERTYPEMASK)
    {
    case rwRASTERTYPENORMAL:
    case rwRASTERTYPETEXTURE:
    case rwRASTERTYPECAMERATEXTURE:
        rasterPalette = (RwUInt8 *)RASTEREXTFROMRASTER(raster)->palette;

        raster->palette = rasterPalette;

        if (accessMode & rwRASTERLOCKWRITE)
        {
            raster->privateFlags |= rwRASTERPALETTELOCKEDREAD | rwRASTERPALETTELOCKEDWRITE;
        }
        else
        {
            raster->privateFlags |= rwRASTERPALETTELOCKEDREAD;
        }

        *palette = rasterPalette;

        return TRUE;
    }

    return FALSE;
}

RwBool
_rwD3D9RasterUnlockPalette(void *unused1 __RWUNUSED__, void *rasterIn, RwInt32 unused3 __RWUNUSED__)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    _rwD3D9RasterExt *rasExt;

    switch (raster->cType & rwRASTERTYPEMASK)
    {
    case rwRASTERTYPENORMAL:
    case rwRASTERTYPETEXTURE:
    case rwRASTERTYPECAMERATEXTURE:
        if (raster->privateFlags & rwRASTERPALETTELOCKEDWRITE)
        {
            rasExt = RASTEREXTFROMRASTER(raster);

            IDirect3DDevice9_SetPaletteEntries(_RwD3DDevice, rasExt->palette->globalindex,
                                               (const PALETTEENTRY *)rasExt->palette->entries);
        }

        raster->privateFlags &= ~(rwRASTERPALETTELOCKEDREAD | rwRASTERPALETTELOCKEDWRITE);
        raster->palette = NULL;

        return TRUE;
    }

    return FALSE;
}

/* Draws the raster on a quad, onto the current target */
static void
rwD3D9RasterRenderQuad(RwRaster *raster, const RwRect *rect, RwBool scale, RwBool alpha)
{
    RwRaster *topRaster;
    _rwD3D9RasterExt *topRasExt;
    RwBool renderTargetSet = FALSE;
    D3DVIEWPORT9 viewport;

    topRaster = raster;
    do
    {
        topRaster = topRaster->parent;
    }
    while (topRaster != topRaster->parent);

    topRasExt = RASTEREXTFROMRASTER(topRaster);

    if (_RwD3D9CurrentRasterTarget->cType != rwRASTERTYPECAMERA)
    {
        renderTargetSet = RwD3D9SetRenderTarget(0, _RwD3D9CurrentRasterTarget);
    }

    if (!renderTargetSet)
    {
        _rwD3D9SetRenderTarget(0, _RwD3D9RenderSurface);
    }

    _rwD3D9SetDepthStencilSurface(NULL);

    viewport.X = _RwD3D9CurrentRasterTarget->nOffsetX;
    viewport.Y = _RwD3D9CurrentRasterTarget->nOffsetY;
    viewport.Width = _RwD3D9CurrentRasterTarget->width;
    viewport.Height = _RwD3D9CurrentRasterTarget->height;
    viewport.MinZ = 0.0f;
    viewport.MaxZ = 1.0f;

    IDirect3DDevice9_SetViewport(_RwD3DDevice, &viewport);

    if (_rwD3D9BeginScene())
    {
        RwInt32 srcBlend, destBlend, vertexAlpha, fog, textureFilter, addressU, addressV;
        RwRaster *textureRaster;
        RwUInt32 zEnable, cullMode;

        _RwD3D9QuadVerts[0].x = (RwReal)rect->x;
        _RwD3D9QuadVerts[0].y = (RwReal)rect->y;
        _RwD3D9QuadVerts[1].x = (RwReal)rect->x;

        if (scale)
        {
            _RwD3D9QuadVerts[1].y = (RwReal)(rect->y + rect->h);
            _RwD3D9QuadVerts[2].x = (RwReal)(rect->x + rect->w);
            _RwD3D9QuadVerts[2].y = (RwReal)rect->y;
            _RwD3D9QuadVerts[3].x = (RwReal)(rect->x + rect->w);
            _RwD3D9QuadVerts[3].y = (RwReal)(rect->y + rect->h);
        }
        else
        {
            _RwD3D9QuadVerts[1].y = (RwReal)(rect->y + raster->height);
            _RwD3D9QuadVerts[2].x = (RwReal)(rect->x + raster->width);
            _RwD3D9QuadVerts[2].y = (RwReal)rect->y;
            _RwD3D9QuadVerts[3].x = (RwReal)(rect->x + raster->width);
            _RwD3D9QuadVerts[3].y = (RwReal)(rect->y + raster->height);
        }

        _RwD3D9QuadVerts[0].z = 0.0f;
        _RwD3D9QuadVerts[0].rhw = 1.0f;
        _RwD3D9QuadVerts[0].emissiveColor = 0xFFFFFFFF;
        _RwD3D9QuadVerts[0].u = (RwReal)raster->nOffsetX / topRaster->width;
        _RwD3D9QuadVerts[0].v = (RwReal)raster->nOffsetY / topRaster->height;

        _RwD3D9QuadVerts[1].z = 0.0f;
        _RwD3D9QuadVerts[1].rhw = 1.0f;
        _RwD3D9QuadVerts[1].emissiveColor = 0xFFFFFFFF;
        _RwD3D9QuadVerts[1].u = (RwReal)raster->nOffsetX / topRaster->width;
        _RwD3D9QuadVerts[1].v = (RwReal)(raster->nOffsetY + raster->height) / topRaster->height;

        _RwD3D9QuadVerts[2].z = 0.0f;
        _RwD3D9QuadVerts[2].rhw = 1.0f;
        _RwD3D9QuadVerts[2].emissiveColor = 0xFFFFFFFF;
        _RwD3D9QuadVerts[2].u = (RwReal)(raster->nOffsetX + raster->width) / topRaster->width;
        _RwD3D9QuadVerts[2].v = (RwReal)raster->nOffsetY / topRaster->height;

        _RwD3D9QuadVerts[3].z = 0.0f;
        _RwD3D9QuadVerts[3].rhw = 1.0f;
        _RwD3D9QuadVerts[3].emissiveColor = 0xFFFFFFFF;
        _RwD3D9QuadVerts[3].u = (RwReal)(raster->nOffsetX + raster->width) / topRaster->width;
        _RwD3D9QuadVerts[3].v = (RwReal)(raster->nOffsetY + raster->height) / topRaster->height;

        _rwD3D9RWGetRenderState(rwRENDERSTATESRCBLEND, &srcBlend);
        _rwD3D9RWGetRenderState(rwRENDERSTATEDESTBLEND, &destBlend);
        _rwD3D9RWGetRenderState(rwRENDERSTATEVERTEXALPHAENABLE, &vertexAlpha);
        _rwD3D9RWGetRenderState(rwRENDERSTATEFOGENABLE, &fog);
        _rwD3D9RWGetRenderState(rwRENDERSTATETEXTUREFILTER, &textureFilter);
        _rwD3D9RWGetRenderState(rwRENDERSTATETEXTUREADDRESSU, &addressU);
        _rwD3D9RWGetRenderState(rwRENDERSTATETEXTUREADDRESSV, &addressV);
        _rwD3D9RWGetRenderState(rwRENDERSTATETEXTURERASTER, &textureRaster);
        RwD3D9GetRenderState(D3DRS_ZENABLE, &zEnable);
        RwD3D9GetRenderState(D3DRS_CULLMODE, &cullMode);

        _rwD3D9RWSetRasterStage(topRaster, 0);

        if (alpha && topRasExt->alpha)
        {
            _rwD3D9RenderStateVertexAlphaEnable(TRUE);
            _rwD3D9RenderStateSrcBlend(rwBLENDSRCALPHA);
            _rwD3D9RenderStateDestBlend(rwBLENDINVSRCALPHA);
        }
        else
        {
            _rwD3D9RenderStateVertexAlphaEnable(FALSE);
        }

        _rwD3D9RWSetRenderState(rwRENDERSTATEFOGENABLE, (void *)FALSE);
        _rwD3D9RWSetRenderState(rwRENDERSTATETEXTUREFILTER, (void *)(scale ? rwFILTERLINEAR : rwFILTERNEAREST));
        _rwD3D9RWSetRenderState(rwRENDERSTATETEXTUREADDRESS, (void *)rwTEXTUREADDRESSCLAMP);
        RwD3D9SetRenderState(D3DRS_ZENABLE, FALSE);
        RwD3D9SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

        _rwD3D9Im2DRenderPrimitive(rwPRIMTYPETRISTRIP, _RwD3D9QuadVerts, 4);

        RwD3D9SetRenderState(D3DRS_ZENABLE, zEnable);
        RwD3D9SetRenderState(D3DRS_CULLMODE, cullMode);

        _rwD3D9RWSetRenderState(rwRENDERSTATESRCBLEND, (void *)srcBlend);
        _rwD3D9RWSetRenderState(rwRENDERSTATEDESTBLEND, (void *)destBlend);
        _rwD3D9RWSetRenderState(rwRENDERSTATEVERTEXALPHAENABLE, (void *)vertexAlpha);
        _rwD3D9RWSetRenderState(rwRENDERSTATEFOGENABLE, (void *)fog);
        _rwD3D9RWSetRenderState(rwRENDERSTATETEXTUREFILTER, (void *)textureFilter);
        _rwD3D9RWSetRasterStage(textureRaster, 0);
        _rwD3D9RWSetRenderState(rwRENDERSTATETEXTUREADDRESSU, (void *)addressU);
        _rwD3D9RWSetRenderState(rwRENDERSTATETEXTUREADDRESSV, (void *)addressV);
    }

    if (_RwD3D9CurrentRasterTarget->cType != rwRASTERTYPECAMERA)
    {
        if (!renderTargetSet)
        {
            LPDIRECT3DSURFACE9 surface;
            RECT srcRect;
            RECT dstRect;
            D3DTEXTUREFILTERTYPE filter;

            /* It was drawn on the back buffer: copy it to the raster */
            if (topRasExt->cube)
            {
                IDirect3DCubeTexture9_GetCubeMapSurface((LPDIRECT3DCUBETEXTURE9)topRasExt->texture,
                                                        (D3DCUBEMAP_FACES)topRasExt->face, 0, &surface);
            }
            else
            {
                IDirect3DTexture9_GetSurfaceLevel((LPDIRECT3DTEXTURE9)topRasExt->texture, 0, &surface);
            }

            srcRect.left = _RwD3D9CurrentRasterTarget->nOffsetX;
            srcRect.top = _RwD3D9CurrentRasterTarget->nOffsetY;
            srcRect.right = srcRect.left + _RwD3D9CurrentRasterTarget->width;
            srcRect.bottom = srcRect.top + _RwD3D9CurrentRasterTarget->height;

            dstRect.left = raster->nOffsetX;
            dstRect.top = raster->nOffsetY;
            dstRect.right = dstRect.left + raster->width;
            dstRect.bottom = dstRect.top + raster->height;

            filter = D3DTEXF_NONE;

            if (scale)
            {
                if (_RwD3D9DeviceCaps.StretchRectFilterCaps & (D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MAGFLINEAR))
                {
                    filter = D3DTEXF_LINEAR;
                }
            }
            else
            {
                if (_RwD3D9DeviceCaps.StretchRectFilterCaps & (D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MAGFPOINT))
                {
                    filter = D3DTEXF_POINT;
                }
            }

            IDirect3DDevice9_StretchRect(_RwD3DDevice, _RwD3D9RenderSurface, &srcRect, surface, &dstRect, filter);

            IDirect3DSurface9_Release(surface);
        }
        else
        {
            _rwD3D9SetRenderTarget(0, _RwD3D9RenderSurface);
            _rwD3D9SetDepthStencilSurface(_RwD3D9DepthStencilSurface);
        }
    }
}

/* (gp3e, 2026-11-12) Statement generators compiled in place (break/return, case splits, sink, hoist, tails, else,
   flipped arms; 175 normalised) found nothing: the raster stays in ebp. */
/* A draft, not linked: the original takes the raster in eax and keeps it in edi, the target's top raster in ebp and
   a 0x34-byte frame; cl keeps the raster in ebp, so it can't pass it in a register and takes all three arguments on
   the stack. It stays compiled for rwD3D9RasterRenderGeneric, which rwD3D9RasterRenderQuad (matching) needs. The
   original also pushes ebx and ebp only once the source surface is fetched. Computing srcRect first or giving the
   target its own extension pointer doesn't move the raster out of ebp (n5a) */
static RwBool
rwD3D9RasterCopyQuad(RwRaster *raster, const RwRect *rect, RwBool scale)
{
    RwRaster *srcTopRaster;
    RwRaster *dstTopRaster;
    _rwD3D9RasterExt *topRasExt;
    LPDIRECT3DSURFACE9 srcSurface;
    LPDIRECT3DSURFACE9 dstSurface;
    RECT srcRect;
    RECT dstRect;
    POINT point;
    D3DTEXTUREFILTERTYPE filter;
    HRESULT hr;

    /* The source's surface */
    srcTopRaster = raster;
    while (srcTopRaster->parent != srcTopRaster)
    {
        srcTopRaster = srcTopRaster->parent;
    }

    topRasExt = RASTEREXTFROMRASTER(srcTopRaster);

    if (srcTopRaster->cType != rwRASTERTYPECAMERA)
    {
        if (topRasExt->cube)
        {
            IDirect3DCubeTexture9_GetCubeMapSurface((LPDIRECT3DCUBETEXTURE9)topRasExt->texture,
                                                    (D3DCUBEMAP_FACES)topRasExt->face, 0, &srcSurface);
        }
        else
        {
            IDirect3DTexture9_GetSurfaceLevel((LPDIRECT3DTEXTURE9)topRasExt->texture, 0, &srcSurface);
        }
    }
    else if (topRasExt->swapChain != NULL)
    {
        srcSurface = (LPDIRECT3DSURFACE9)topRasExt->texture;
    }
    else
    {
        srcSurface = _RwD3D9RenderSurface;
    }

    /* The target's surface */
    dstTopRaster = _RwD3D9CurrentRasterTarget;
    while (dstTopRaster->parent != dstTopRaster)
    {
        dstTopRaster = dstTopRaster->parent;
    }

    topRasExt = RASTEREXTFROMRASTER(dstTopRaster);

    if (dstTopRaster->cType != rwRASTERTYPECAMERA)
    {
        if (topRasExt->cube)
        {
            IDirect3DCubeTexture9_GetCubeMapSurface((LPDIRECT3DCUBETEXTURE9)topRasExt->texture,
                                                    (D3DCUBEMAP_FACES)topRasExt->face, 0, &dstSurface);
        }
        else
        {
            IDirect3DTexture9_GetSurfaceLevel((LPDIRECT3DTEXTURE9)topRasExt->texture, 0, &dstSurface);
        }
    }
    else if (topRasExt->swapChain != NULL)
    {
        dstSurface = (LPDIRECT3DSURFACE9)topRasExt->texture;
    }
    else
    {
        dstSurface = _RwD3D9RenderSurface;
    }

    srcRect.left = raster->nOffsetX;
    srcRect.top = raster->nOffsetY;
    srcRect.right = srcRect.left + raster->width;
    srcRect.bottom = srcRect.top + raster->height;

    if (scale)
    {
        dstRect.left = _RwD3D9CurrentRasterTarget->nOffsetX + rect->x;
        dstRect.top = _RwD3D9CurrentRasterTarget->nOffsetY + rect->y;
        dstRect.right = dstRect.left + rect->w;
        dstRect.bottom = dstRect.top + rect->h;
    }
    else
    {
        dstRect.left = _RwD3D9CurrentRasterTarget->nOffsetX + rect->x;
        dstRect.top = _RwD3D9CurrentRasterTarget->nOffsetY + rect->y;
        dstRect.right = dstRect.left + raster->width;
        dstRect.bottom = dstRect.top + raster->height;
    }

    if (dstTopRaster->cType == rwRASTERTYPECAMERA || dstTopRaster->cType == rwRASTERTYPECAMERATEXTURE)
    {
        if (srcTopRaster->cType == rwRASTERTYPECAMERA || srcTopRaster->cType == rwRASTERTYPECAMERATEXTURE)
        {
            filter = D3DTEXF_NONE;

            if (scale)
            {
                if (_RwD3D9DeviceCaps.StretchRectFilterCaps & (D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MAGFLINEAR))
                {
                    filter = D3DTEXF_LINEAR;
                }
            }
            else
            {
                if (_RwD3D9DeviceCaps.StretchRectFilterCaps & (D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MAGFPOINT))
                {
                    filter = D3DTEXF_POINT;
                }
            }

            hr = IDirect3DDevice9_StretchRect(_RwD3DDevice, srcSurface, &srcRect, dstSurface, &dstRect, filter);
        }
        else
        {
            point.x = srcRect.left;
            point.y = srcRect.top;

            hr = IDirect3DDevice9_UpdateSurface(_RwD3DDevice, srcSurface, &srcRect, dstSurface, &point);
        }
    }
    else
    {
        if (srcTopRaster->cType == rwRASTERTYPECAMERA || srcTopRaster->cType == rwRASTERTYPECAMERATEXTURE)
        {
            hr = IDirect3DDevice9_GetRenderTargetData(_RwD3DDevice, srcSurface, dstSurface);
        }
        else
        {
            point.x = srcRect.left;
            point.y = srcRect.top;

            hr = IDirect3DDevice9_UpdateSurface(_RwD3DDevice, srcSurface, &srcRect, dstSurface, &point);
        }
    }

    if (dstTopRaster->cType != rwRASTERTYPECAMERA)
    {
        IDirect3DSurface9_Release(dstSurface);
    }

    if (srcTopRaster->cType != rwRASTERTYPECAMERA)
    {
        IDirect3DSurface9_Release(srcSurface);
    }

    return SUCCEEDED(hr);
}

/* A draft, not linked: as rwD3D9RasterCopyQuad takes no register here, cl passes this one's arguments in edx, ecx and
   eax where the original has eax, edx and ecx, which moves the three callers below by 3 bytes each. It stays
   compiled as the only caller of rwD3D9RasterRenderQuad, which matches */
static RwBool
rwD3D9RasterRenderGeneric(RwRaster *raster, const RwRect *rect, RwBool scale, RwBool alpha)
{
    if (raster == NULL)
    {
        return FALSE;
    }

    switch (_RwD3D9CurrentRasterTarget->cType)
    {
    case rwRASTERTYPENORMAL:
    case rwRASTERTYPETEXTURE:
        switch (raster->cType)
        {
        case rwRASTERTYPENORMAL:
        case rwRASTERTYPECAMERA:
        case rwRASTERTYPETEXTURE:
        case rwRASTERTYPECAMERATEXTURE:
            if (!rwD3D9RasterCopyQuad(raster, rect, scale))
            {
                return FALSE;
            }
            break;

        case rwRASTERTYPEZBUFFER:
            return FALSE;
        }
        break;

    case rwRASTERTYPECAMERA:
    case rwRASTERTYPECAMERATEXTURE:
        switch (raster->cType)
        {
        case rwRASTERTYPENORMAL:
        case rwRASTERTYPETEXTURE:
        case rwRASTERTYPECAMERATEXTURE:
            rwD3D9RasterRenderQuad(raster, rect, scale, alpha);
            break;

        case rwRASTERTYPECAMERA:
            if (!rwD3D9RasterCopyQuad(raster, rect, scale))
            {
                return FALSE;
            }
            break;

        case rwRASTERTYPEZBUFFER:
            return FALSE;
        }
        break;

    default:
        return FALSE;
    }

    return TRUE;
}

/* (tri, 2026-11-13) Triage, first difference by the stage that decides it: allocator of the callee: the
   register-argument static rwD3D9RasterRenderGeneric takes raster/rect/scale in edx/ecx/eax where the original has
   eax/edx/ecx; the wrappers can't change it. */
/* _rwD3D9RasterRender, ...Fast and ...Scaled are drafts only for rwD3D9RasterRenderGeneric's registers */
/* (tiny6, 2026-11-12) Each is 3 instructions off and nothing in them can move it: the original passes Generic raster,
   rect and scale in eax, edx and ecx (alpha on the stack), cl here edx, ecx and eax. Generic takes the raster in eax only
   if rwD3D9RasterCopyQuad takes it in eax, as the original's CopyQuad does (its RenderQuad call already matches with
   esi), so these wait on CopyQuad (4caae0, 177 normalised instructions off). Not worked further. */
RwBool
_rwD3D9RasterRender(void *rasterIn, void *rectIn, RwInt32 flags __RWUNUSED__)
{
    return rwD3D9RasterRenderGeneric((RwRaster *)rasterIn, (const RwRect *)rectIn, FALSE, TRUE);
}

RwBool
_rwD3D9RasterRenderFast(void *rasterIn, void *rectIn, RwInt32 flags __RWUNUSED__)
{
    return rwD3D9RasterRenderGeneric((RwRaster *)rasterIn, (const RwRect *)rectIn, FALSE, FALSE);
}

RwBool
_rwD3D9RasterRenderScaled(void *rasterIn, void *rectIn, RwInt32 flags __RWUNUSED__)
{
    return rwD3D9RasterRenderGeneric((RwRaster *)rasterIn, (const RwRect *)rectIn, TRUE, TRUE);
}

/* (ddiff, 2026-11-13) No Android source for the D3D9 driver to diff locals against. The frame is 0x5c bytes against
   the original's 0x50, so the original has fewer stack slots, not more: the 5-or-more unused locals hit of #2105's
   screen (375 -> 371 normalised instructions) is a count effect, not missing locals. */
/* A draft, not linked, but compiled: _rwD3D9RasterClearRect and _rwD3D9RasterClear (matching) need its convention
   (the rectangle in esi). Most of it differs in registers and block order: the original unrolls the palette search
   by four, as cl does, but keeps the target in ebp and shares the ColorFill tail between the texture and camera
   texture cases */
static RwBool
D3D9RasterClearGeneric(const RwRect *rect, RwInt32 packedColor)
{
    RwRaster *topRaster;
    _rwD3D9RasterExt *rasExt;
    RwRGBA color;
    RwUInt32 d3dColor;
    LPDIRECT3DSURFACE9 surface;
    D3DSURFACE_DESC desc;
    D3DRECT rectClear;
    RwUInt8 *pixels;
    RwBool result;
    RwInt32 x, y;

    switch (_RwD3D9CurrentRasterTarget->cType)
    {
    case rwRASTERTYPECAMERA:
        if (_RwD3D9CurrentRasterTarget->depth != 32)
        {
            _rwD3D9PixelToRGB(&color, &packedColor, _RwD3D9CurrentRasterTarget->cFormat << 8);
            _rwD3D9RGBToPixel(&d3dColor, &color, rwRASTERFORMAT8888);
        }
        else
        {
            d3dColor = packedColor;
        }

        _rwD3D9SetRenderTarget(0, _RwD3D9RenderSurface);
        _rwD3D9SetDepthStencilSurface(_RwD3D9DepthStencilSurface);

        rectClear.x1 = _RwD3D9CurrentRasterTarget->nOffsetX + rect->x;
        rectClear.y1 = _RwD3D9CurrentRasterTarget->nOffsetY + rect->y;
        rectClear.x2 = rectClear.x1 + rect->w;
        rectClear.y2 = rectClear.y1 + rect->h;

        IDirect3DDevice9_Clear(_RwD3DDevice, 1, &rectClear, D3DCLEAR_TARGET, d3dColor, 1.0f, 0);

        return TRUE;

    case rwRASTERTYPENORMAL:
    case rwRASTERTYPETEXTURE:
        rasExt = RASTEREXTFROMRASTER(_RwD3D9CurrentRasterTarget->parent);

        if (rasExt->cube)
        {
            IDirect3DCubeTexture9_GetLevelDesc((LPDIRECT3DCUBETEXTURE9)rasExt->texture, 0, &desc);
        }
        else
        {
            IDirect3DTexture9_GetLevelDesc((LPDIRECT3DTEXTURE9)rasExt->texture, 0, &desc);
        }

        if (desc.Pool == D3DPOOL_DEFAULT)
        {
            _rwD3D9PixelToRGB(&color, &packedColor, _RwD3D9CurrentRasterTarget->cFormat << 8);
            _rwD3D9RGBToPixel(&d3dColor, &color, rwRASTERFORMAT8888);

            if (rasExt->cube)
            {
                IDirect3DCubeTexture9_GetCubeMapSurface((LPDIRECT3DCUBETEXTURE9)rasExt->texture,
                                                        (D3DCUBEMAP_FACES)rasExt->face, 0, &surface);
            }
            else
            {
                IDirect3DTexture9_GetSurfaceLevel((LPDIRECT3DTEXTURE9)rasExt->texture, 0, &surface);
            }

            rectClear.x1 = _RwD3D9CurrentRasterTarget->nOffsetX + rect->x;
            rectClear.y1 = _RwD3D9CurrentRasterTarget->nOffsetY + rect->y;
            rectClear.x2 = rectClear.x1 + rect->w;
            rectClear.y2 = rectClear.y1 + rect->h;

            IDirect3DDevice9_ColorFill(_RwD3DDevice, surface, (const RECT *)&rectClear, d3dColor);

            IDirect3DSurface9_Release(surface);

            return TRUE;
        }

        result = FALSE;

        if (!_rwD3D9RasterLock(&pixels, _RwD3D9CurrentRasterTarget, rwRASTERLOCKWRITE))
        {
            return FALSE;
        }

        if (_RwD3D9CurrentRasterTarget->depth == 32)
        {
            for (y = 0; y < rect->h; y++)
            {
                RwUInt32 *pixel = (RwUInt32 *)(pixels + (rect->y + y) * _RwD3D9CurrentRasterTarget->stride) +
                                  rect->x;

                for (x = 0; x < rect->w; x++)
                {
                    *pixel++ = packedColor;
                }
            }

            result = TRUE;
        }
        else if (_RwD3D9CurrentRasterTarget->depth == 16)
        {
            for (y = 0; y < rect->h; y++)
            {
                RwUInt16 *pixel = (RwUInt16 *)(pixels + (rect->y + y) * _RwD3D9CurrentRasterTarget->stride) +
                                  rect->x;

                for (x = 0; x < rect->w; x++)
                {
                    *pixel++ = (RwUInt16)packedColor;
                }
            }

            result = TRUE;
        }
        else if (_RwD3D9CurrentRasterTarget->depth == 8)
        {
            const RwRGBA *palette;
            const RwRGBA *packed = (const RwRGBA *)&packedColor;
            RwUInt32 minDistance = 0xFFFFFFFF;
            RwUInt8 index = 0;
            RwUInt32 i;

            topRaster = _RwD3D9CurrentRasterTarget;
            do
            {
                topRaster = topRaster->parent;
            }
            while (topRaster != topRaster->parent);

            palette = (const RwRGBA *)RASTEREXTFROMRASTER(topRaster)->palette->entries;

            /* The palette's entry nearest to the colour */
            for (i = 0; i < 256; i++)
            {
                RwInt32 dr = palette[i].red - packed->red;
                RwInt32 dg = palette[i].green - packed->green;
                RwInt32 db = palette[i].blue - packed->blue;
                RwInt32 da = palette[i].alpha - packed->alpha;
                RwUInt32 distance = dr * dr + dg * dg + db * db + da * da;

                if (distance < minDistance)
                {
                    index = (RwUInt8)i;
                    minDistance = distance;

                    if (distance == 0)
                    {
                        break;
                    }
                }
            }

            for (y = 0; y < rect->h; y++)
            {
                RwUInt8 *pixel = pixels + (rect->y + y) * _RwD3D9CurrentRasterTarget->stride + rect->x;

                for (x = 0; x < rect->w; x++)
                {
                    *pixel++ = index;
                }
            }

            result = TRUE;
        }

        _rwD3D9RasterUnlock(pixels, _RwD3D9CurrentRasterTarget, rwRASTERLOCKWRITE);

        return result;

    case rwRASTERTYPECAMERATEXTURE:
        if (_RwD3D9CurrentRasterTarget->depth != 32)
        {
            _rwD3D9PixelToRGB(&color, &packedColor, _RwD3D9CurrentRasterTarget->cFormat << 8);
            _rwD3D9RGBToPixel(&d3dColor, &color, rwRASTERFORMAT8888);
        }
        else
        {
            d3dColor = packedColor;
        }

        topRaster = _RwD3D9CurrentRasterTarget;
        do
        {
            topRaster = topRaster->parent;
        }
        while (topRaster != topRaster->parent);

        rasExt = RASTEREXTFROMRASTER(topRaster);

        if (rasExt->cube)
        {
            IDirect3DCubeTexture9_GetCubeMapSurface((LPDIRECT3DCUBETEXTURE9)rasExt->texture,
                                                    (D3DCUBEMAP_FACES)rasExt->face, 0, &surface);
        }
        else
        {
            IDirect3DTexture9_GetSurfaceLevel((LPDIRECT3DTEXTURE9)rasExt->texture, 0, &surface);
        }

        rectClear.x1 = _RwD3D9CurrentRasterTarget->nOffsetX + rect->x;
        rectClear.y1 = _RwD3D9CurrentRasterTarget->nOffsetY + rect->y;
        rectClear.x2 = rectClear.x1 + rect->w;
        rectClear.y2 = rectClear.y1 + rect->h;

        IDirect3DDevice9_ColorFill(_RwD3DDevice, surface, (const RECT *)&rectClear, d3dColor);

        IDirect3DSurface9_Release(surface);

        return TRUE;

    case rwRASTERTYPEZBUFFER:
        topRaster = _RwD3D9CurrentRasterTarget;
        do
        {
            topRaster = topRaster->parent;
        }
        while (topRaster != topRaster->parent);

        _rwD3D9SetDepthStencilSurface(RASTEREXTFROMRASTER(topRaster)->texture);

        rectClear.x1 = _RwD3D9CurrentRasterTarget->nOffsetX + rect->x;
        rectClear.y1 = _RwD3D9CurrentRasterTarget->nOffsetY + rect->y;
        rectClear.x2 = rectClear.x1 + rect->w;
        rectClear.y2 = rectClear.y1 + rect->h;

        IDirect3DDevice9_Clear(_RwD3DDevice, 1, &rectClear, D3DCLEAR_ZBUFFER, 0, 1.0f, 0);

        _rwD3D9SetDepthStencilSurface(_RwD3D9DepthStencilSurface);

        return TRUE;
    }

    return FALSE;
}

RwBool
_rwD3D9RasterClearRect(void *unused1 __RWUNUSED__, void *rectIn, RwInt32 packedColor)
{
    return D3D9RasterClearGeneric((const RwRect *)rectIn, packedColor);
}

RwBool
_rwD3D9RasterClear(void *unused1 __RWUNUSED__, void *unused2 __RWUNUSED__, RwInt32 packedColor)
{
    RwRect rect;

    rect.x = 0;
    rect.y = 0;
    rect.w = _RwD3D9CurrentRasterTarget->width;
    rect.h = _RwD3D9CurrentRasterTarget->height;

    return D3D9RasterClearGeneric(&rect, packedColor);
}

RwBool
_rwD3D9SetRasterContext(void *out __RWUNUSED__, void *rasterIn, RwInt32 flags __RWUNUSED__)
{
    _RwD3D9CurrentRasterTarget = (RwRaster *)rasterIn;

    return TRUE;
}

static void
rxD3D9VideoMemoryRasterListAdd(RwRaster *raster)
{
    _rxD3D9VideoMemoryRaster *videoRaster;

    videoRaster = (_rxD3D9VideoMemoryRaster *)RwFreeListAlloc(VideoMemoryRastersFreeList,
                                                              rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);

    videoRaster->raster = raster;
    videoRaster->next = VideoMemoryRasters;

    VideoMemoryRasters = videoRaster;
}

static void
sub_4cb560(RwRaster *raster)
{
    _rxD3D9VideoMemoryRaster *videoRaster = VideoMemoryRasters;
    _rxD3D9VideoMemoryRaster *prev = NULL;

    while (videoRaster != NULL)
    {
        if (videoRaster->raster == raster)
        {
            if (prev != NULL)
            {
                prev->next = videoRaster->next;
            }
            else if (VideoMemoryRasters == videoRaster)
            {
                VideoMemoryRasters = videoRaster->next;
            }

            RwFreeListFree(VideoMemoryRastersFreeList, videoRaster);

            return;
        }

        prev = videoRaster;
        videoRaster = videoRaster->next;
    }
}

static RwBool
sub_4cb5b0(void)
{
    VideoMemoryRastersFreeList = RwFreeListCreate(sizeof(_rxD3D9VideoMemoryRaster), 127, 4,
                                                  rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);

    return (VideoMemoryRastersFreeList != NULL);
}

static void
_rwD3D9VideoMemoryRastersClose(void)
{
    while (VideoMemoryRasters != NULL)
    {
        _rxD3D9VideoMemoryRaster *next = VideoMemoryRasters->next;

        RwFreeListFree(VideoMemoryRastersFreeList, VideoMemoryRasters);

        VideoMemoryRasters = next;
    }

    if (VideoMemoryRastersFreeList != NULL)
    {
        RwFreeListDestroy(VideoMemoryRastersFreeList);
        VideoMemoryRastersFreeList = NULL;
    }
}

void
_rxD3D9VideoMemoryRasterListRelease(void)
{
    _rxD3D9VideoMemoryRaster *videoRaster = VideoMemoryRasters;

    while (videoRaster != NULL)
    {
        RwRaster *raster = videoRaster->raster;
        _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);
        _rxD3D9VideoMemoryRaster *next = videoRaster->next;

        if (raster->parent == raster)
        {
            switch (raster->cType)
            {
            case rwRASTERTYPENORMAL:
            case rwRASTERTYPETEXTURE:
                if (rasExt->texture != NULL && rasExt->d3dFormat >= D3DFMT_D16_LOCKABLE &&
                    rasExt->d3dFormat <= D3DFMT_D16)
                {
                    IDirect3DTexture9_Release((LPDIRECT3DTEXTURE9)rasExt->texture);
                    rasExt->texture = NULL;
                }
                break;

            case rwRASTERTYPECAMERATEXTURE:
                if (rasExt->texture != NULL)
                {
                    IDirect3DTexture9_Release((LPDIRECT3DTEXTURE9)rasExt->texture);
                    rasExt->texture = NULL;
                }
                break;

            case rwRASTERTYPEZBUFFER:
                if (rasExt->texture != NULL && rasExt->texture != _RwD3D9DepthStencilSurface)
                {
                    IDirect3DSurface9_Release((LPDIRECT3DSURFACE9)rasExt->texture);
                    rasExt->texture = NULL;
                }
                break;

            case rwRASTERTYPECAMERA:
                if (rasExt->swapChain != NULL)
                {
                    IDirect3DSwapChain9_Release(rasExt->swapChain);
                }
                break;
            }
        }

        videoRaster = next;
    }
}

static RwUInt32
ReleasePalette(void)
{
    if (MaxPaletteIndexFree)
    {
        return PaletteIndexFree[--MaxPaletteIndexFree];
    }

    return MaxPaletteIndex++;
}

static void
AddAvailablePaletteIndex(RwUInt32 index)
{
    if (MaxPaletteIndexFree >= NumPaletteIndexFree)
    {
        NumPaletteIndexFree += 512;

        if (PaletteIndexFree == NULL)
        {
            PaletteIndexFree = (RwUInt16 *)RwMalloc(NumPaletteIndexFree * sizeof(RwUInt16),
                                                   rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);
        }
        else
        {
            PaletteIndexFree = (RwUInt16 *)RwRealloc(PaletteIndexFree, NumPaletteIndexFree * sizeof(RwUInt16),
                                                    rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT |
                                                        rwID_DRIVERMODULE);
        }
    }

    PaletteIndexFree[MaxPaletteIndexFree++] = (RwUInt16)index;
}

static RwBool
rwD3D9CreateTextureRaster(RwRaster *raster, _rwD3D9RasterExt *rasExt)
{
    RwUInt32 rasFormat = RwRasterGetFormat(raster);
    RwUInt32 pixelFormat = rasFormat & rwRASTERFORMATPIXELFORMATMASK;
    HRESULT hr;

    if (!(rasFormat & (rwRASTERFORMATPAL4 | rwRASTERFORMATPAL8)))
    {
        rasExt->d3dFormat = _rwRasterConvTable[FMT2TBL(rasFormat)].format;
    }
    else
    {
        if (pixelFormat != rwRASTERFORMAT888 && pixelFormat != rwRASTERFORMAT8888)
        {
            return FALSE;
        }

        if (PaletteFreeList == NULL)
        {
            PaletteFreeList = RwFreeListCreate(sizeof(_rwD3D9Palette), 64, 4, rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);
        }

        rasExt->palette = RwFreeListAlloc(PaletteFreeList, rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);
        if (rasExt->palette != NULL)
        {
            rasExt->palette->globalindex = ReleasePalette();
        }

        rasExt->d3dFormat = D3DFMT_P8;
    }

    rasExt->alpha = _rwRasterConvTable[FMT2TBL(rasFormat)].alpha;

    _rwD3D9CheckRasterSize(&raster->width, &raster->height, raster->cType | rasFormat);

    if (rasExt->cube)
    {
        hr = IDirect3DDevice9_CreateCubeTexture(_RwD3DDevice, raster->width,
                                                (rasFormat & rwRASTERFORMATMIPMAP) ? 0 : 1,
                                                rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0, rasExt->d3dFormat,
                                                D3DPOOL_MANAGED, (LPDIRECT3DCUBETEXTURE9 *)&rasExt->texture, NULL);
    }
    else if (rasExt->d3dFormat >= D3DFMT_D16_LOCKABLE && rasExt->d3dFormat <= D3DFMT_D16)
    {
        hr = IDirect3DDevice9_CreateTexture(_RwD3DDevice, raster->width, raster->height, 1, D3DUSAGE_DEPTHSTENCIL,
                                            rasExt->d3dFormat, D3DPOOL_DEFAULT,
                                            (LPDIRECT3DTEXTURE9 *)&rasExt->texture, NULL);
        if (SUCCEEDED(hr))
        {
            rxD3D9VideoMemoryRasterListAdd(raster);
        }
    }
    else
    {
        hr = gtaD3D9CreateTexture(raster->width, raster->height, (rasFormat & rwRASTERFORMATMIPMAP) ? 0 : 1,
                                  rasExt->d3dFormat, &rasExt->texture);
    }

    if (FAILED(hr))
    {
        if (rasExt->d3dFormat == D3DFMT_P8 && rasExt->palette != NULL)
        {
            AddAvailablePaletteIndex(rasExt->palette->globalindex);

            RwFreeListFree(PaletteFreeList, rasExt->palette);
            rasExt->palette = NULL;
        }

        return FALSE;
    }

    if (rasExt->palette != NULL)
    {
        rxD3D9VideoMemoryRasterListAdd(raster);
    }

    return TRUE;
}

static RwBool
rwD3D9CreateCameraTextureRaster(RwRaster *raster, _rwD3D9RasterExt *rasExt)
{
    RwUInt32 rasFormat = RwRasterGetFormat(raster);
    RwUInt32 levels;
    HRESULT hr;

    if (!(rasFormat & (rwRASTERFORMATPAL4 | rwRASTERFORMATPAL8)))
    {
        rasExt->d3dFormat = _rwRasterConvTable[FMT2TBL(rasFormat)].format;
        rasExt->alpha = _rwRasterConvTable[FMT2TBL(rasFormat)].alpha;

        _rwD3D9CheckRasterSize(&raster->width, &raster->height, raster->cType | rasFormat);

        IDirect3DDevice9_EvictManagedResources(_RwD3DDevice);

        levels = (rasFormat & rwRASTERFORMATMIPMAP) ? 0 : 1;

        if (rasExt->cube)
        {
            hr = IDirect3DDevice9_CreateCubeTexture(_RwD3DDevice, raster->width, levels,
                                                    (rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0) |
                                                        D3DUSAGE_RENDERTARGET,
                                                    rasExt->d3dFormat, D3DPOOL_DEFAULT,
                                                    (LPDIRECT3DCUBETEXTURE9 *)&rasExt->texture, NULL);
        }
        else
        {
            hr = IDirect3DDevice9_CreateTexture(_RwD3DDevice, raster->width, raster->height, levels,
                                                (rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0) |
                                                    D3DUSAGE_RENDERTARGET,
                                                rasExt->d3dFormat, D3DPOOL_DEFAULT,
                                                (LPDIRECT3DTEXTURE9 *)&rasExt->texture, NULL);
        }

        if (hr != D3DERR_OUTOFVIDEOMEMORY)
        {
            if (SUCCEEDED(hr))
            {
                return TRUE;
            }

            /* Try again in the display's format */
            if (rasExt->cube)
            {
                hr = IDirect3DDevice9_CreateCubeTexture(_RwD3DDevice, raster->width, levels,
                                                        rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0,
                                                        Present.BackBufferFormat, D3DPOOL_DEFAULT,
                                                        (LPDIRECT3DCUBETEXTURE9 *)&rasExt->texture, NULL);
            }
            else
            {
                hr = IDirect3DDevice9_CreateTexture(_RwD3DDevice, raster->width, raster->height, levels,
                                                    rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0,
                                                    Present.BackBufferFormat, D3DPOOL_DEFAULT,
                                                    (LPDIRECT3DTEXTURE9 *)&rasExt->texture, NULL);
            }

            if (SUCCEEDED(hr))
            {
                raster->cFormat = _rwD3D9PixelFormatInfo[Present.BackBufferFormat].rwFormat;
                raster->depth = _RwD3D9AdapterInformation.colorDepth;

                return TRUE;
            }
        }
    }

    return FALSE;
}

RwBool
_rwD3D9RasterDestroy(void *unused1 __RWUNUSED__, void *rasterIn, RwInt32 unused3 __RWUNUSED__)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);
    RwUInt32 i;

    /* It can't stay set as a texture */
    for (i = 0; i < 8; i++)
    {
        if (_rwD3D9RWGetRasterStage(i) == raster)
        {
            _rwD3D9RWSetRasterStage(NULL, i);
        }
    }

    if (raster->parent == raster)
    {
        switch (raster->cType)
        {
        case rwRASTERTYPENORMAL:
            if (!(raster->cFlags & rwRASTERDONTALLOCATE))
            {
                if (rasExt->palette != NULL)
                {
                    sub_4cb560(raster);

                    AddAvailablePaletteIndex(rasExt->palette->globalindex);

                    RwFreeListFree(PaletteFreeList, rasExt->palette);
                    rasExt->palette = NULL;
                }
                else if (rasExt->d3dFormat >= D3DFMT_D16_LOCKABLE && rasExt->d3dFormat <= D3DFMT_D16)
                {
                    sub_4cb560(raster);
                }

                if (rasExt->texture != NULL)
                {
                    IDirect3DTexture9_Release((LPDIRECT3DTEXTURE9)rasExt->texture);
                }
            }
            break;

        case rwRASTERTYPETEXTURE:
            if (!(raster->cFlags & rwRASTERDONTALLOCATE))
            {
                if (rasExt->palette != NULL)
                {
                    sub_4cb560(raster);

                    AddAvailablePaletteIndex(rasExt->palette->globalindex);

                    RwFreeListFree(PaletteFreeList, rasExt->palette);
                    rasExt->palette = NULL;
                }
                else if (rasExt->d3dFormat >= D3DFMT_D16_LOCKABLE && rasExt->d3dFormat <= D3DFMT_D16)
                {
                    sub_4cb560(raster);
                }

                if (rasExt->texture != NULL)
                {
                    sub_730b70(rasExt->texture);
                }
            }
            break;

        case rwRASTERTYPECAMERATEXTURE:
            if (!(raster->cFlags & rwRASTERDONTALLOCATE))
            {
                sub_4cb560(raster);

                if (rasExt->texture != NULL)
                {
                    IDirect3DTexture9_Release((LPDIRECT3DTEXTURE9)rasExt->texture);
                }
            }
            break;

        case rwRASTERTYPEZBUFFER:
            if (!(raster->cFlags & rwRASTERDONTALLOCATE))
            {
                sub_4cb560(raster);

                if (rasExt->texture != _RwD3D9DepthStencilSurface && rasExt->texture != NULL)
                {
                    IDirect3DSurface9_Release((LPDIRECT3DSURFACE9)rasExt->texture);
                }
            }
            break;

        case rwRASTERTYPECAMERA:
            sub_4cb560(raster);
            break;

        default:
            return FALSE;
        }
    }
    else if (raster->cType == rwRASTERTYPECAMERA)
    {
        sub_4cb560(raster);
    }

    return TRUE;
}

RwBool
_rwD3D9RasterGetMipLevels(void *out, void *rasterIn, RwInt32 unused3 __RWUNUSED__)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    _rwD3D9RasterExt *rasExt;
    RwInt32 size, levels;

    while (raster != raster->parent)
    {
        raster = raster->parent;
    }

    if (raster->cType == rwRASTERTYPETEXTURE || raster->cType == rwRASTERTYPECAMERATEXTURE ||
        raster->cType == rwRASTERTYPENORMAL)
    {
        rasExt = RASTEREXTFROMRASTER(raster);

        if (rasExt->texture != NULL)
        {
            *(RwInt32 *)out = IDirect3DTexture9_GetLevelCount((LPDIRECT3DTEXTURE9)rasExt->texture);

            return TRUE;
        }

        levels = 0;
        size = (raster->width > raster->height) ? raster->width : raster->height;

        while (size)
        {
            size = (RwUInt32)size >> 1;
            levels++;
        }

        *(RwInt32 *)out = levels;

        return TRUE;
    }

    *(RwInt32 *)out = 1;

    return TRUE;
}

RwBool
_rwD3D9TextureSetRaster(void *textureIn, void *rasterIn, RwInt32 unused3 __RWUNUSED__)
{
    ((RwTexture *)textureIn)->raster = (RwRaster *)rasterIn;

    return TRUE;
}

RwBool
_rwD3D9RasterSubRaster(void *rasterIn, void *parentRasterIn, RwInt32 unused3 __RWUNUSED__)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    RwRaster *parentRaster = (RwRaster *)parentRasterIn;

    raster->stride = parentRaster->stride;
    raster->depth = parentRaster->depth;
    raster->cType = parentRaster->cType;
    raster->cFormat = parentRaster->cFormat;
    raster->cpPixels = NULL;

    return TRUE;
}

RwBool
_rwD3D9CheckValidZBufferFormat(D3DFORMAT format)
{
    const D3DFORMAT adapterFormat = _RwD3D9AdapterInformation.mode.Format;
    HRESULT hr;

    hr = IDirect3D9_CheckDeviceFormat(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                      adapterFormat, D3DUSAGE_DEPTHSTENCIL,
                                      D3DRTYPE_SURFACE, format);
    if (SUCCEEDED(hr))
    {
        hr = IDirect3D9_CheckDepthStencilMatch(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                               adapterFormat,
                                               adapterFormat, format);
    }

    return SUCCEEDED(hr);
}

RwBool
_rwD3D9CheckValidTextureFormat(D3DFORMAT format)
{
    const D3DFORMAT adapterFormat = _RwD3D9AdapterInformation.mode.Format;
    HRESULT hr;

    hr = IDirect3D9_CheckDeviceFormat(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                      adapterFormat, 0, D3DRTYPE_TEXTURE, format);

    return SUCCEEDED(hr);
}

RwBool
_rwD3D9CheckValidCameraTextureFormat(D3DFORMAT format)
{
    const D3DFORMAT adapterFormat = _RwD3D9AdapterInformation.mode.Format;
    HRESULT hr;

    hr = IDirect3D9_CheckDeviceFormat(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                      adapterFormat, D3DUSAGE_RENDERTARGET,
                                      D3DRTYPE_TEXTURE, format);
    if (SUCCEEDED(hr))
    {
        hr = IDirect3D9_CheckDepthStencilMatch(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                               adapterFormat, format,
                                               Present.AutoDepthStencilFormat);
    }

    return SUCCEEDED(hr);
}

RwBool
_rwD3D9CheckValidZBufferTextureFormat(D3DFORMAT format)
{
    const D3DFORMAT adapterFormat = _RwD3D9AdapterInformation.mode.Format;
    HRESULT hr;

    hr = IDirect3D9_CheckDeviceFormat(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                      adapterFormat, D3DUSAGE_DEPTHSTENCIL,
                                      D3DRTYPE_TEXTURE, format);
    if (SUCCEEDED(hr))
    {
        hr = IDirect3D9_CheckDepthStencilMatch(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                               adapterFormat,
                                               adapterFormat, format);
    }

    return SUCCEEDED(hr);
}

RwBool
_rwD3D9CheckValidCubeTextureFormat(D3DFORMAT format)
{
    const D3DFORMAT adapterFormat = _RwD3D9AdapterInformation.mode.Format;
    HRESULT hr;

    hr = IDirect3D9_CheckDeviceFormat(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                      adapterFormat, 0, D3DRTYPE_CUBETEXTURE, format);

    return SUCCEEDED(hr);
}

RwBool
_rwD3D9CheckValidCameraCubeTextureFormat(D3DFORMAT format)
{
    const D3DFORMAT adapterFormat = _RwD3D9AdapterInformation.mode.Format;
    HRESULT hr;

    hr = IDirect3D9_CheckDeviceFormat(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                      adapterFormat, D3DUSAGE_RENDERTARGET,
                                      D3DRTYPE_CUBETEXTURE, format);
    if (SUCCEEDED(hr))
    {
        hr = IDirect3D9_CheckDepthStencilMatch(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                               adapterFormat, format,
                                               Present.AutoDepthStencilFormat);
    }

    return SUCCEEDED(hr);
}

RwBool
_rwD3D9CheckAutoMipmapGenTextureFormat(D3DFORMAT format)
{
    if (_RwD3D9DeviceCaps.Caps2 & D3DCAPS2_CANAUTOGENMIPMAP)
    {
        const D3DFORMAT adapterFormat = _RwD3D9AdapterInformation.mode.Format;
        HRESULT hr;

        hr = IDirect3D9_CheckDeviceFormat(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                          adapterFormat, D3DUSAGE_AUTOGENMIPMAP,
                                          D3DRTYPE_TEXTURE, format);

        return (hr == D3D_OK);
    }

    return FALSE;
}

RwBool
_rwD3D9CheckAutoMipmapGenCameraTextureFormat(D3DFORMAT format)
{
    if (_RwD3D9DeviceCaps.Caps2 & D3DCAPS2_CANAUTOGENMIPMAP)
    {
        const D3DFORMAT adapterFormat = _RwD3D9AdapterInformation.mode.Format;
        HRESULT hr;

        hr = IDirect3D9_CheckDeviceFormat(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                          adapterFormat,
                                          D3DUSAGE_AUTOGENMIPMAP | D3DUSAGE_RENDERTARGET, D3DRTYPE_TEXTURE, format);

        return (hr == D3D_OK);
    }

    return FALSE;
}

RwBool
_rwD3D9CheckAutoMipmapGenCubeTextureFormat(D3DFORMAT format)
{
    if (_RwD3D9DeviceCaps.Caps2 & D3DCAPS2_CANAUTOGENMIPMAP)
    {
        const D3DFORMAT adapterFormat = _RwD3D9AdapterInformation.mode.Format;
        HRESULT hr;

        hr = IDirect3D9_CheckDeviceFormat(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                          adapterFormat, D3DUSAGE_AUTOGENMIPMAP,
                                          D3DRTYPE_CUBETEXTURE, format);

        return (hr == D3D_OK);
    }

    return FALSE;
}

RwBool
_rwD3D9CheckAutoMipmapGenCameraCubeTextureFormat(D3DFORMAT format)
{
    if (_RwD3D9DeviceCaps.Caps2 & D3DCAPS2_CANAUTOGENMIPMAP)
    {
        const D3DFORMAT adapterFormat = _RwD3D9AdapterInformation.mode.Format;
        HRESULT hr;

        hr = IDirect3D9_CheckDeviceFormat(_RwDirect3DObject, _RwD3DAdapterIndex, _RwD3DAdapterType,
                                          adapterFormat,
                                          D3DUSAGE_AUTOGENMIPMAP | D3DUSAGE_RENDERTARGET, D3DRTYPE_CUBETEXTURE,
                                          format);

        return (hr == D3D_OK);
    }

    return FALSE;
}

static RwBool
sub_4cc0c0(RwBool cube, RwInt32 rasterType, D3DFORMAT format)
{
    RwBool result = FALSE;

    switch (rasterType & rwRASTERTYPEMASK)
    {
    case rwRASTERTYPENORMAL:
    case rwRASTERTYPETEXTURE:
        if (cube)
        {
            result = _rwD3D9CheckValidCubeTextureFormat(format);
        }
        else
        {
            result = _rwD3D9CheckValidTextureFormat(format);
        }
        break;

    case rwRASTERTYPECAMERATEXTURE:
        if (cube)
        {
            result = _rwD3D9CheckValidCameraCubeTextureFormat(format);
        }
        else
        {
            result = _rwD3D9CheckValidCameraTextureFormat(format);
        }
        break;
    }

    return result;
}

void
_rwD3D9RasterOpen(void)
{
    sub_4cb5b0();
}

void
_rwD3D9RasterClose(void)
{
    _rwD3D9VideoMemoryRastersClose();

    MaxPaletteIndexFree = 0;
    NumPaletteIndexFree = 0;
    MaxPaletteIndex = 0;

    if (PaletteIndexFree != NULL)
    {
        RwFree(PaletteIndexFree);
        PaletteIndexFree = NULL;
    }

    if (PaletteFreeList != NULL)
    {
        RwFreeListDestroy(PaletteFreeList);
        PaletteFreeList = NULL;
    }
}

RwInt32
_rwD3D9FindCorrectRasterFormat(RwRasterType type, RwInt32 flags)
{
    RwUInt32 format = flags & rwRASTERFORMATMASK;
    RwUInt32 pixelFormat;

    switch (type)
    {
    case rwRASTERTYPENORMAL:
    case rwRASTERTYPETEXTURE:
        if ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMATDEFAULT)
        {
            if (format & rwRASTERFORMATPAL8)
            {
                if (_rwD3D9CheckValidTextureFormat(D3DFMT_P8))
                {
                    if (_RwD3D9DeviceCaps.TextureCaps & D3DPTEXTURECAPS_ALPHAPALETTE)
                    {
                        format |= rwRASTERFORMAT8888;
                    }
                    else
                    {
                        format |= rwRASTERFORMAT888;
                    }
                }
                else
                {
                    format &= ~rwRASTERFORMATPAL8;
                }
            }

            if (!(format & rwRASTERFORMATPAL8))
            {
                if (_rwD3D9CheckValidTextureFormat(D3DFMT_A8R8G8B8))
                {
                    format |= rwRASTERFORMAT8888;
                }
                else if (_rwD3D9CheckValidTextureFormat(D3DFMT_A4R4G4B4))
                {
                    format |= rwRASTERFORMAT4444;
                }
                else
                {
                    format |= rwRASTERFORMAT1555;
                }
            }
        }
        else
        {
            if (format & rwRASTERFORMATPAL4)
            {
                format &= ~rwRASTERFORMATPAL4;
                format |= rwRASTERFORMATPAL8;
            }

            if (format & rwRASTERFORMATPAL8)
            {
                if (!_rwD3D9CheckValidTextureFormat(D3DFMT_P8) ||
                    ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMAT8888 &&
                     !(_RwD3D9DeviceCaps.TextureCaps & D3DPTEXTURECAPS_ALPHAPALETTE)))
                {
                    format &= ~rwRASTERFORMATPAL8;

                    if ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMAT888)
                    {
                        if (_RwD3D9AdapterInformation.colorDepth > 16 &&
                            _rwD3D9CheckValidTextureFormat(D3DFMT_X8R8G8B8))
                        {
                            format |= rwRASTERFORMAT888;
                        }
                        else
                        {
                            format &= ~rwRASTERFORMAT888;
                            format |= rwRASTERFORMAT565;
                        }
                    }
                    else
                    {
                        if (_RwD3D9AdapterInformation.colorDepth > 16 &&
                            _rwD3D9CheckValidTextureFormat(D3DFMT_A8R8G8B8))
                        {
                            format |= rwRASTERFORMAT8888;
                        }
                        else
                        {
                            format &= ~rwRASTERFORMAT8888;

                            if (_rwD3D9CheckValidTextureFormat(D3DFMT_A4R4G4B4))
                            {
                                format |= rwRASTERFORMAT4444;
                            }
                            else
                            {
                                format |= rwRASTERFORMAT1555;
                            }
                        }
                    }
                }
            }
            else
            {
                pixelFormat = format & rwRASTERFORMATPIXELFORMATMASK;

                if (pixelFormat == rwRASTERFORMAT8888)
                {
                    if (!_rwD3D9CheckValidTextureFormat(D3DFMT_A8R8G8B8))
                    {
                        format &= ~rwRASTERFORMAT8888;

                        if (_rwD3D9CheckValidTextureFormat(D3DFMT_A4R4G4B4))
                        {
                            format |= rwRASTERFORMAT4444;
                        }
                        else
                        {
                            format |= rwRASTERFORMAT1555;
                        }
                    }
                }
                else if (pixelFormat == rwRASTERFORMAT888)
                {
                    if (!_rwD3D9CheckValidTextureFormat(D3DFMT_X8R8G8B8))
                    {
                        format &= ~rwRASTERFORMAT888;
                        format |= rwRASTERFORMAT565;
                    }
                }
                else if (pixelFormat == rwRASTERFORMAT4444)
                {
                    if (!_rwD3D9CheckValidTextureFormat(D3DFMT_A4R4G4B4))
                    {
                        format &= ~rwRASTERFORMAT4444;
                        format |= rwRASTERFORMAT1555;
                    }
                }
                else if (pixelFormat == rwRASTERFORMATLUM8)
                {
                    if (!_rwD3D9CheckValidTextureFormat(D3DFMT_L8))
                    {
                        format &= ~rwRASTERFORMATLUM8;

                        if (_rwD3D9CheckValidTextureFormat(D3DFMT_X8R8G8B8))
                        {
                            /* sic: the D3D format, where rwRASTERFORMAT888 was meant */
                            format |= D3DFMT_X8R8G8B8;
                        }
                        else
                        {
                            format |= rwRASTERFORMAT565;
                        }
                    }
                }
            }
        }
        break;

    case rwRASTERTYPECAMERATEXTURE:
        pixelFormat = format & rwRASTERFORMATPIXELFORMATMASK;

        if (pixelFormat == rwRASTERFORMATDEFAULT)
        {
            if (_RwD3D9ZBufferDepth != 16 && _rwD3D9CheckValidCameraTextureFormat(D3DFMT_X8R8G8B8))
            {
                format |= rwRASTERFORMAT888;
            }
            else
            {
                format |= rwRASTERFORMAT565;
            }
        }
        else
        {
            RwUInt32 depth = _rwRasterConvTable[FMT2TBL(format)].depth;

            if (_RwD3D9ZBufferDepth == 16)
            {
                if (depth == 32)
                {
                    if (pixelFormat == rwRASTERFORMAT8888)
                    {
                        format &= ~rwRASTERFORMAT8888;
                        format |= rwRASTERFORMAT4444;
                    }
                    else if (pixelFormat == rwRASTERFORMAT888)
                    {
                        format &= ~rwRASTERFORMAT888;
                        format |= rwRASTERFORMAT565;
                    }
                    else
                    {
                        format = rwRASTERFORMAT565;
                    }
                }

                if ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMAT4444)
                {
                    if (!_rwD3D9CheckValidCameraTextureFormat(D3DFMT_A4R4G4B4))
                    {
                        format &= ~rwRASTERFORMAT4444;
                        format |= rwRASTERFORMAT1555;
                    }
                }

                if ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMAT1555)
                {
                    if (!_rwD3D9CheckValidCameraTextureFormat(D3DFMT_A1R5G5B5))
                    {
                        format &= ~rwRASTERFORMAT1555;
                        format |= rwRASTERFORMAT565;
                    }
                }
            }
            else
            {
                if (depth == 16)
                {
                    if (pixelFormat == rwRASTERFORMAT4444)
                    {
                        format &= ~rwRASTERFORMAT565;
                        format |= rwRASTERFORMAT8888;
                    }
                    else if (pixelFormat == rwRASTERFORMAT1555)
                    {
                        format |= rwRASTERFORMAT8888;
                    }
                    else if (pixelFormat == rwRASTERFORMAT565)
                    {
                        format |= rwRASTERFORMAT888;
                    }
                    else
                    {
                        format = rwRASTERFORMAT888;
                    }
                }

                if ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMAT8888)
                {
                    if (!_rwD3D9CheckValidCameraTextureFormat(D3DFMT_A8R8G8B8))
                    {
                        format &= ~rwRASTERFORMAT1555;
                        format |= rwRASTERFORMAT888;
                    }
                }
            }
        }
        break;

    case rwRASTERTYPECAMERA:
        if ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMATDEFAULT)
        {
            format = sub_4c9e80(Present.BackBufferFormat);
        }
        break;

    case rwRASTERTYPEZBUFFER:
        if ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMATDEFAULT)
        {
            if (_RwD3D9ZBufferDepth == 16)
            {
                format = rwRASTERFORMAT16;
            }
            else if (_RwD3D9ZBufferDepth == 32)
            {
                format = rwRASTERFORMAT32;
            }
        }
        break;
    }

    return format;
}

RwBool
_rwD3D9CheckRasterFormat(void *rasterIn, RwInt32 flags)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    RwUInt32 format;

    raster->cType = (RwUInt8)(flags & rwRASTERTYPEMASK);
    raster->cFlags = (RwUInt8)(flags & ~rwRASTERTYPEMASK);

    format = _rwD3D9FindCorrectRasterFormat((RwRasterType)raster->cType, flags);

    raster->cFormat = (RwUInt8)(format >> 8);
    raster->depth = _rwRasterConvTable[FMT2TBL(format)].depth;

    return TRUE;
}

/* A draft, not linked, but compiled for _rwD3D9RasterCreate (matching), which takes it in registers (the raster in
   edi, the flags in eax). The original stores the depth separately in each branch where cl merges the two stores of 8
   and of 16, and lays out the A1R5G5B5 fallbacks before their A4R4G4B4 and X8R8G8B8 checks */
/* (swp, 2026-11-12) Closer, 29 -> 20 normalised instructions in place: cFlags stored after the format is read, the depth
   of 8 stored once after the palette test, and the A4R4G4B4 test written the positive way round (found by gp3b's gen.py
   with its swap, move, tailout and flip generators). */
/* (gp3a, 2026-11-12) Also tried: statement-level batch variants (adjacent swaps, sinks/hoists, tail-merge shapes,
   if/else arm swaps, call brackets per callee, accessor subsets, 1-7 valued-local probes): the closest (a shared
   trailing statement moved out of both arms, then the format assignment ahead of the cType store) is 60 normalised
   instructions off against 67, not kept. */
/* Sets the raster's type, flags, format and depth from the flags it's created with, if the device has the format */
static RwBool
sub_4cc5c0(RwRaster *raster, RwInt32 flags)
{
    RwUInt32 format;
    RwUInt32 pixelFormat;

    raster->cType = (RwUInt8)(flags & rwRASTERTYPEMASK);
    format = flags & rwRASTERFORMATMASK;
    raster->cFlags = (RwUInt8)(flags & ~rwRASTERTYPEMASK);

    switch (raster->cType)
    {
    case rwRASTERTYPENORMAL:
    case rwRASTERTYPETEXTURE:
        pixelFormat = format & rwRASTERFORMATPIXELFORMATMASK;

        if (pixelFormat == rwRASTERFORMATDEFAULT)
        {
            if (format & rwRASTERFORMATPAL8)
            {
                if (!_rwD3D9CheckValidTextureFormat(D3DFMT_P8))
                {
                    return FALSE;
                }

                if (_RwD3D9DeviceCaps.TextureCaps & D3DPTEXTURECAPS_ALPHAPALETTE)
                {
                    format |= rwRASTERFORMAT8888;
                }
                else
                {
                    format |= rwRASTERFORMAT888;
                }
                raster->depth = 8;
            }
            else if (_RwD3D9AdapterInformation.colorDepth > 16 && _rwD3D9CheckValidTextureFormat(D3DFMT_A8R8G8B8))
            {
                format |= rwRASTERFORMAT8888;
                raster->depth = 32;
            }
            else if (_rwD3D9CheckValidTextureFormat(D3DFMT_A4R4G4B4))
            {
                format |= rwRASTERFORMAT4444;
                raster->depth = 16;
            }
            else
            {
                format |= rwRASTERFORMAT1555;
                raster->depth = 16;
            }
        }
        else
        {
            if (format & rwRASTERFORMATPAL4)
            {
                return FALSE;
            }

            if (format & rwRASTERFORMATPAL8)
            {
                if (!_rwD3D9CheckValidTextureFormat(D3DFMT_P8))
                {
                    return FALSE;
                }

                if (pixelFormat != rwRASTERFORMAT888 &&
                    (pixelFormat != rwRASTERFORMAT8888 ||
                     !(_RwD3D9DeviceCaps.TextureCaps & D3DPTEXTURECAPS_ALPHAPALETTE)))
                {
                    return FALSE;
                }

                raster->depth = 8;
            }
            else
            {
                D3DFORMAT d3dFormat = _rwRasterConvTable[FMT2TBL(format)].format;

                if (d3dFormat >= D3DFMT_D16_LOCKABLE && d3dFormat <= D3DFMT_D16)
                {
                    if (!_rwD3D9CheckValidZBufferTextureFormat(d3dFormat))
                    {
                        return FALSE;
                    }

                    raster->depth = _rwRasterConvTable[FMT2TBL(format)].depth;
                }
                else
                {
                    if (!_rwD3D9CheckValidTextureFormat(d3dFormat))
                    {
                        return FALSE;
                    }

                    raster->depth = _rwRasterConvTable[FMT2TBL(format)].depth;
                }
            }
        }

        if (!(format & rwRASTERFORMATPAL8) &&
            (flags & (rwRASTERFORMATAUTOMIPMAP | rwRASTERFORMATMIPMAP)) ==
                (rwRASTERFORMATAUTOMIPMAP | rwRASTERFORMATMIPMAP) &&
            _rwD3D9CheckAutoMipmapGenTextureFormat(_rwRasterConvTable[FMT2TBL(format)].format))
        {
            RASTEREXTFROMRASTER(raster)->autoMipmap = 1;
        }
        break;

    case rwRASTERTYPECAMERATEXTURE:
        if ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMATDEFAULT)
        {
            if (_RwD3D9AdapterInformation.colorDepth == 16 ||
                !_rwD3D9CheckValidCameraTextureFormat(D3DFMT_X8R8G8B8))
            {
                format |= rwRASTERFORMAT565;
                raster->depth = 16;
            }
            else
            {
                format |= rwRASTERFORMAT888;
                raster->depth = 32;
            }
        }
        else
        {
            RwInt32 depth = _rwRasterConvTable[FMT2TBL(format)].depth;

            if (!_rwD3D9CheckValidCameraTextureFormat(_rwRasterConvTable[FMT2TBL(format)].format))
            {
                return FALSE;
            }

            raster->depth = depth;
        }

        if ((flags & (rwRASTERFORMATAUTOMIPMAP | rwRASTERFORMATMIPMAP)) ==
                (rwRASTERFORMATAUTOMIPMAP | rwRASTERFORMATMIPMAP) &&
            _rwD3D9CheckAutoMipmapGenCameraTextureFormat(_rwRasterConvTable[FMT2TBL(format)].format))
        {
            RASTEREXTFROMRASTER(raster)->autoMipmap = 1;
        }
        break;

    case rwRASTERTYPECAMERA:
        if ((format & rwRASTERFORMATPIXELFORMATMASK) == rwRASTERFORMATDEFAULT)
        {
            format = sub_4c9e80(Present.BackBufferFormat);
        }
        else if (sub_4c9e80(Present.BackBufferFormat) != format)
        {
            return FALSE;
        }

        raster->depth = _RwD3D9AdapterInformation.colorDepth;
        break;

    case rwRASTERTYPEZBUFFER:
        pixelFormat = format & rwRASTERFORMATPIXELFORMATMASK;

        if (pixelFormat == rwRASTERFORMATDEFAULT)
        {
            if (_RwD3D9ZBufferDepth == 16)
            {
                format = rwRASTERFORMAT16;
                raster->depth = 16;
            }
            else if (_RwD3D9ZBufferDepth == 32)
            {
                format = rwRASTERFORMAT32;
                raster->depth = 32;
            }
        }
        else if (pixelFormat == rwRASTERFORMAT16 && _RwD3D9ZBufferDepth == 16)
        {
            raster->depth = 16;
        }
        else if (pixelFormat == rwRASTERFORMAT32 && _RwD3D9ZBufferDepth == 32)
        {
            raster->depth = 32;
        }
        else
        {
            return FALSE;
        }
        break;

    default:
        return FALSE;
    }

    raster->cFormat = (RwUInt8)(format >> 8);

    return TRUE;
}

#ifdef NONMATCHING
/* A draft. Every instruction is the original's but for two spots: the original loads the next entry into edx and
   _RwD3D9RasterExtOffset into ecx, where cl swaps the two (reading next ahead of the raster puts the rest of the loop's
   head in the original's order), and it widens cFormat into a register for both format tests (`xor eax, eax; mov ah,
   cFormat; test ah, 060h`, and `mov dh, cFormat ... shr edi, 0Fh` for the mip levels), where cl tests the byte in memory
   and shifts it by 7. Casts, a local for the format in each case, `!= 0`/`== 0` and `* 256` gave the same; one local
   ahead of the switch is widened with `mov dh`, but once, before the parent test.
   It's in config/rewritten.csv (SecuROM patched 4cc973-4cc978), and config/steam.csv doesn't map it */
/* (swp, 2026-11-12) The first spot below is fixed: reading next after the raster and its extension (as the original's
   loop head has them) gives the original's edx/ecx, 14 -> 10 normalised instructions (gp3b's gen.py, move generator).
   The cFormat widening is what's left. */
/* (gp3a, 2026-11-12) Also tried: statement-level batch variants (adjacent swaps, sinks/hoists, tail-merge shapes,
   if/else arm swaps, call brackets per callee, accessor subsets, 1-7 valued-local probes): none closer. */
/* Gives every raster in video memory back what _rxD3D9VideoMemoryRasterListRelease took, after a device reset */
RwBool
_rxD3D9VideoMemoryRasterListRestore(void)
{
    RwBool result = TRUE;
    HRESULT hr = D3D_OK;
    _rxD3D9VideoMemoryRaster *videoRaster = VideoMemoryRasters;

    while (videoRaster != NULL)
    {
        RwRaster *raster = videoRaster->raster;
        _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);

        _rxD3D9VideoMemoryRaster *next = videoRaster->next;

        if (raster->parent == raster)
        {
            switch (raster->cType)
            {
            case rwRASTERTYPENORMAL:
            case rwRASTERTYPETEXTURE:
                if (!(RwRasterGetFormat(raster) & (rwRASTERFORMATPAL4 | rwRASTERFORMATPAL8)))
                {
                    /* Only depth textures were released */
                    if (rasExt->d3dFormat >= D3DFMT_D16_LOCKABLE && rasExt->d3dFormat <= D3DFMT_D16)
                    {
                        hr = IDirect3DDevice9_CreateTexture(_RwD3DDevice, raster->width, raster->height, 1,
                                                            D3DUSAGE_DEPTHSTENCIL, rasExt->d3dFormat,
                                                            D3DPOOL_DEFAULT, (LPDIRECT3DTEXTURE9 *)&rasExt->texture,
                                                            NULL);
                    }
                }
                else if (rasExt->palette != NULL)
                {
                    hr = IDirect3DDevice9_SetPaletteEntries(_RwD3DDevice, rasExt->palette->globalindex,
                                                            (PALETTEENTRY *)rasExt->palette->entries);
                }
                break;

            case rwRASTERTYPECAMERATEXTURE:
                if (rasExt->texture == NULL)
                {
                    const RwUInt32 levels = (RwRasterGetFormat(raster) & rwRASTERFORMATMIPMAP) ? 0 : 1;

                    if (rasExt->cube)
                    {
                        hr = IDirect3DDevice9_CreateCubeTexture(_RwD3DDevice, raster->width, levels,
                                                                (rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0) |
                                                                    D3DUSAGE_RENDERTARGET,
                                                                rasExt->d3dFormat, D3DPOOL_DEFAULT,
                                                                (LPDIRECT3DCUBETEXTURE9 *)&rasExt->texture, NULL);
                    }
                    else
                    {
                        hr = IDirect3DDevice9_CreateTexture(_RwD3DDevice, raster->width, raster->height, levels,
                                                            (rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0) |
                                                                D3DUSAGE_RENDERTARGET,
                                                            rasExt->d3dFormat, D3DPOOL_DEFAULT,
                                                            (LPDIRECT3DTEXTURE9 *)&rasExt->texture, NULL);
                    }

                    if (FAILED(hr) && hr != D3DERR_OUTOFVIDEOMEMORY)
                    {
                        /* Try again in the display's format */
                        if (rasExt->cube)
                        {
                            hr = IDirect3DDevice9_CreateCubeTexture(_RwD3DDevice, raster->width, levels,
                                                                    rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0,
                                                                    Present.BackBufferFormat, D3DPOOL_DEFAULT,
                                                                    (LPDIRECT3DCUBETEXTURE9 *)&rasExt->texture, NULL);
                        }
                        else
                        {
                            hr = IDirect3DDevice9_CreateTexture(_RwD3DDevice, raster->width, raster->height, levels,
                                                                rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0,
                                                                Present.BackBufferFormat, D3DPOOL_DEFAULT,
                                                                (LPDIRECT3DTEXTURE9 *)&rasExt->texture, NULL);
                        }

                        raster->cFormat = _rwD3D9PixelFormatInfo[Present.BackBufferFormat].rwFormat;
                        raster->depth = _rwD3D9PixelFormatInfo[Present.BackBufferFormat].depth;
                        rasExt->d3dFormat = Present.BackBufferFormat;
                        rasExt->alpha = _rwD3D9PixelFormatInfo[Present.BackBufferFormat].alpha;
                    }
                }
                break;

            case rwRASTERTYPEZBUFFER:
                if (rasExt->texture == NULL)
                {
                    if (_RwD3D9ZBufferDepth == 16)
                    {
                        rasExt->d3dFormat = _rwD3D9CheckValidZBufferFormat(D3DFMT_D15S1) ? D3DFMT_D15S1 : D3DFMT_D16;
                    }
                    else if (_RwD3D9ZBufferDepth == 32)
                    {
                        if (_rwD3D9CheckValidZBufferFormat(D3DFMT_D24S8))
                        {
                            rasExt->d3dFormat = D3DFMT_D24S8;
                        }
                        else if (_rwD3D9CheckValidZBufferFormat(D3DFMT_D24X4S4))
                        {
                            rasExt->d3dFormat = D3DFMT_D24X4S4;
                        }
                        else
                        {
                            rasExt->d3dFormat = _rwD3D9CheckValidZBufferFormat(D3DFMT_D32) ? D3DFMT_D32 : D3DFMT_D24X8;
                        }
                    }

                    hr = IDirect3DDevice9_CreateDepthStencilSurface(_RwD3DDevice,
                                                                    raster->width < 1 ? 1 : raster->width,
                                                                    raster->height < 1 ? 1 : raster->height,
                                                                    rasExt->d3dFormat, Present.MultiSampleType,
                                                                    Present.MultiSampleQuality, FALSE,
                                                                    (LPDIRECT3DSURFACE9 *)&rasExt->texture, NULL);
                }
                else
                {
                    /* The device's own depth buffer, the size of the window */
                    RECT rect;

                    GetClientRect(WindowHandle, &rect);

                    raster->width = rect.right;
                    raster->height = rect.bottom;

                    rasExt->texture = _RwD3D9DepthStencilSurface;
                    rasExt->d3dFormat = Present.AutoDepthStencilFormat;
                }
                break;

            case rwRASTERTYPECAMERA:
                if (rasExt->swapChain != NULL)
                {
                    /* Attached to a window (RwD3D9CameraAttachWindow) */
                    D3DPRESENT_PARAMETERS present;
                    RECT rect;

                    present = Present;
                    present.hDeviceWindow = rasExt->window;

                    GetClientRect(rasExt->window, &rect);

                    /* 0 takes the window's size, so an empty window gets 1 */
                    present.BackBufferWidth = rect.right == 0;
                    present.BackBufferHeight = rect.bottom == 0;
                    present.EnableAutoDepthStencil = FALSE;

                    rasExt->swapChain = NULL;

                    if (IDirect3DDevice9_CreateAdditionalSwapChain(_RwD3DDevice, &present, &rasExt->swapChain) ==
                        D3D_OK)
                    {
                        hr = IDirect3DSwapChain9_GetBackBuffer(rasExt->swapChain, 0, D3DBACKBUFFER_TYPE_MONO,
                                                               (LPDIRECT3DSURFACE9 *)&rasExt->texture);

                        IDirect3DSurface9_Release((LPDIRECT3DSURFACE9)rasExt->texture);

                        rasExt->d3dFormat = present.BackBufferFormat;
                    }
                }
                else
                {
                    /* The back buffer: scaled with the display mode */
                    if (_RwD3D9AdapterInformation.mode.Width != 0 && raster->width != Present.BackBufferWidth)
                    {
                        raster->width = (raster->width * Present.BackBufferWidth) / _RwD3D9AdapterInformation.mode.Width;
                    }

                    if (_RwD3D9AdapterInformation.mode.Height != 0 && raster->height != Present.BackBufferHeight)
                    {
                        raster->height =
                            (raster->height * Present.BackBufferHeight) / _RwD3D9AdapterInformation.mode.Height;
                    }

                    raster->depth = _rwD3D9PixelFormatInfo[Present.BackBufferFormat].depth;
                    raster->cFormat = _rwD3D9PixelFormatInfo[Present.BackBufferFormat].rwFormat;
                    rasExt->d3dFormat = Present.BackBufferFormat;
                    rasExt->alpha = _rwD3D9PixelFormatInfo[Present.BackBufferFormat].alpha;
                }
                break;
            }
        }

        if (FAILED(hr))
        {
            result = FALSE;
        }

        videoRaster = next;
    }

    return result;
}
#endif

static RwBool
rwD3D9CreateZBufferRaster(RwRaster *raster, _rwD3D9RasterExt *rasExt)
{
    RECT rect;
    HRESULT hr;

    if (_RwD3D9ZBufferDepth == 16)
    {
        rasExt->d3dFormat = _rwD3D9CheckValidZBufferFormat(D3DFMT_D15S1) ? D3DFMT_D15S1 : D3DFMT_D16;
    }
    else if (_RwD3D9ZBufferDepth == 32)
    {
        if (_rwD3D9CheckValidZBufferFormat(D3DFMT_D24S8))
        {
            rasExt->d3dFormat = D3DFMT_D24S8;
        }
        else if (_rwD3D9CheckValidZBufferFormat(D3DFMT_D24X4S4))
        {
            rasExt->d3dFormat = D3DFMT_D24X4S4;
        }
        else
        {
            rasExt->d3dFormat = _rwD3D9CheckValidZBufferFormat(D3DFMT_D32) ? D3DFMT_D32 : D3DFMT_D24X8;
        }
    }

    rasExt->alpha = 0;

    /* The size of the window shares the device's own */
    GetClientRect(WindowHandle, &rect);

    if (rect.right == raster->width && rect.bottom == raster->height)
    {
        rasExt->texture = _RwD3D9DepthStencilSurface;

        return TRUE;
    }

    IDirect3DDevice9_EvictManagedResources(_RwD3DDevice);

    hr = IDirect3DDevice9_CreateDepthStencilSurface(_RwD3DDevice, raster->width, raster->height, rasExt->d3dFormat,
                                                    Present.MultiSampleType, Present.MultiSampleQuality, FALSE,
                                                    (LPDIRECT3DSURFACE9 *)&rasExt->texture, NULL);
    if (hr != D3DERR_OUTOFVIDEOMEMORY && SUCCEEDED(hr))
    {
        return TRUE;
    }

    return FALSE;
}

RwBool
_rwD3D9RasterCreate(void *unused1 __RWUNUSED__, void *rasterIn, RwInt32 flags)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);
    RECT rect;

    raster->cpPixels = NULL;
    raster->palette = NULL;
    raster->cType = (RwUInt8)(flags & rwRASTERTYPEMASK);
    raster->cFlags = (RwUInt8)(flags & ~rwRASTERTYPEMASK);

    rasExt->texture = NULL;
    rasExt->palette = NULL;
    rasExt->alpha = 0;
    rasExt->autoMipmap = 0;
    rasExt->compressed = 0;
    rasExt->cube = 0;
    rasExt->face = 0;
    rasExt->lockedMipLevel = 0xFF;
    rasExt->lockedSurface = NULL;
    rasExt->d3dFormat = (D3DFORMAT)0;

    if (!sub_4cc5c0(raster, flags))
    {
        return FALSE;
    }

    if (raster->width == 0 || raster->height == 0)
    {
        raster->cFlags = rwRASTERDONTALLOCATE;
        raster->stride = 0;

        if (raster->depth == 0)
        {
            raster->depth = 16;
        }

        if (raster->cType == rwRASTERTYPECAMERA)
        {
            rxD3D9VideoMemoryRasterListAdd(raster);
        }

        return TRUE;
    }

    switch (raster->cType)
    {
    case rwRASTERTYPENORMAL:
    case rwRASTERTYPETEXTURE:
        if (!(raster->cFlags & rwRASTERDONTALLOCATE))
        {
            if (!rwD3D9CreateTextureRaster(raster, rasExt))
            {
                return FALSE;
            }
        }
        break;

    case rwRASTERTYPECAMERATEXTURE:
        if (!(raster->cFlags & rwRASTERDONTALLOCATE))
        {
            if (!rwD3D9CreateCameraTextureRaster(raster, rasExt))
            {
                return FALSE;
            }

            rxD3D9VideoMemoryRasterListAdd(raster);
        }
        break;

    case rwRASTERTYPEZBUFFER:
        if (!(raster->cFlags & rwRASTERDONTALLOCATE))
        {
            if (!rwD3D9CreateZBufferRaster(raster, rasExt))
            {
                return FALSE;
            }

            rxD3D9VideoMemoryRasterListAdd(raster);
        }
        break;

    case rwRASTERTYPECAMERA:
        GetClientRect(WindowHandle, &rect);

        if (!(raster->cFlags & rwRASTERDONTALLOCATE) && (rect.right < raster->width || rect.bottom < raster->height))
        {
            return FALSE;
        }

        if (Present.BackBufferFormat == D3DFMT_A8R8G8B8 || Present.BackBufferFormat == D3DFMT_X8R8G8B8 ||
            Present.BackBufferFormat == D3DFMT_A2R10G10B10)
        {
            raster->depth = 32;
        }
        else if (Present.BackBufferFormat == D3DFMT_R5G6B5 || Present.BackBufferFormat == D3DFMT_X1R5G5B5 ||
                 Present.BackBufferFormat == D3DFMT_A1R5G5B5)
        {
            raster->depth = 16;
        }
        else
        {
            raster->depth = 0;
        }

        raster->cFlags = rwRASTERDONTALLOCATE;
        raster->stride = 0;
        raster->cpPixels = NULL;
        raster->originalWidth = raster->width;
        raster->originalHeight = raster->height;

        rasExt->d3dFormat = Present.BackBufferFormat;

        rxD3D9VideoMemoryRasterListAdd(raster);

        return TRUE;
    }

    return TRUE;
}

RwRaster *
RwD3D9RasterCreate(RwUInt32 width, RwUInt32 height, RwUInt32 d3dFormat, RwUInt32 flags)
{
    RwRaster *raster;
    _rwD3D9RasterExt *rasExt;
    const D3DFORMAT format = (D3DFORMAT)d3dFormat;
    RwUInt32 usage;
    D3DPOOL pool;

    if ((flags & rwRASTERTYPEMASK) == rwRASTERTYPENORMAL || (flags & rwRASTERTYPEMASK) == rwRASTERTYPEZBUFFER)
    {
        flags &= ~(rwRASTERFORMATAUTOMIPMAP | rwRASTERFORMATMIPMAP);
    }

    raster = RwRasterCreate(width, height, 0, flags | rwRASTERDONTALLOCATE);
    if (raster == NULL)
    {
        return NULL;
    }

    rasExt = RASTEREXTFROMRASTER(raster);

    if ((flags & (rwRASTERFORMATAUTOMIPMAP | rwRASTERFORMATMIPMAP)) ==
            (rwRASTERFORMATAUTOMIPMAP | rwRASTERFORMATMIPMAP) &&
        _rwD3D9CheckAutoMipmapGenTextureFormat(format))
    {
        rasExt->autoMipmap = 1;
    }

    usage = rasExt->autoMipmap ? D3DUSAGE_AUTOGENMIPMAP : 0;

    if ((flags & rwRASTERTYPECAMERATEXTURE) == rwRASTERTYPECAMERATEXTURE)
    {
        pool = D3DPOOL_DEFAULT;

        if (!_rwD3D9CheckValidCameraTextureFormat(format))
        {
            RwRasterDestroy(raster);

            return NULL;
        }

        usage |= D3DUSAGE_RENDERTARGET;
    }
    else if (format >= D3DFMT_D16_LOCKABLE && format <= D3DFMT_D16)
    {
        pool = D3DPOOL_DEFAULT;

        if (!_rwD3D9CheckValidZBufferTextureFormat(format))
        {
            RwRasterDestroy(raster);

            return NULL;
        }

        usage |= D3DUSAGE_DEPTHSTENCIL;
    }
    else
    {
        pool = D3DPOOL_MANAGED;

        if (!_rwD3D9CheckValidTextureFormat(format))
        {
            RwRasterDestroy(raster);

            return NULL;
        }
    }

    if (FAILED(IDirect3DDevice9_CreateTexture(_RwD3DDevice, raster->width, raster->height,
                                              (flags & rwRASTERFORMATMIPMAP) ? 0 : 1, usage, format,
                                              pool, (LPDIRECT3DTEXTURE9 *)&rasExt->texture, NULL)))
    {
        RwRasterDestroy(raster);

        return NULL;
    }

    if (pool == D3DPOOL_DEFAULT)
    {
        rxD3D9VideoMemoryRasterListAdd(raster);
    }

    raster->cFlags &= ~rwRASTERDONTALLOCATE;
    raster->cFormat &= ~(rwRASTERFORMATPIXELFORMATMASK >> 8);

    rasExt->d3dFormat = format;

    if (format >= D3DFMT_DXT1 && format <= D3DFMT_DXT5)
    {
        rasExt->compressed = 1;

        if (format == D3DFMT_DXT1)
        {
            rasExt->alpha = 0;
            raster->cFormat |= rwRASTERFORMAT565 >> 8;
        }
        else
        {
            rasExt->alpha = 1;
            raster->cFormat |= rwRASTERFORMAT4444 >> 8;
        }

        raster->depth = 16;
    }
    else
    {
        rasExt->compressed = 0;

        if (format < MAX_PIXEL_FORMATS)
        {
            rasExt->alpha = _rwD3D9PixelFormatInfo[format].alpha;
            raster->depth = _rwD3D9PixelFormatInfo[format].depth;
            raster->cFormat |= _rwD3D9PixelFormatInfo[format].rwFormat;
        }
    }

    return raster;
}

/* The depth test is an if of its own, with the A4R4G4B4 check written in both arms: cl merges the two, and loads the
   raster's type ahead of the depth test's jump as the original does (one `&&` loads it after) */
void
_rwD3D9RasterConvertToNonPalettized(RwRaster *raster)
{
    RwImage *image;
    _rwD3D9RasterExt *rasExt;
    RwInt32 format;

    image = RwImageCreate(raster->width, raster->height, 32);
    if (image == NULL)
    {
        return;
    }

    rasExt = RASTEREXTFROMRASTER(raster);

    RwImageAllocatePixels(image);

    _rwD3D9ImageGetFromRaster(image, raster->parent, 0);

    if (rasExt->alpha)
    {
        if (_RwD3D9AdapterInformation.colorDepth > 16)
        {
            if (sub_4cc0c0(rasExt->cube, raster->cType, D3DFMT_A8R8G8B8))
                format = rwRASTERFORMAT8888;
            else
                format = sub_4cc0c0(rasExt->cube, raster->cType, D3DFMT_A4R4G4B4) ? rwRASTERFORMAT4444
                                                                                   : rwRASTERFORMAT1555;
        }
        else
        {
            format = sub_4cc0c0(rasExt->cube, raster->cType, D3DFMT_A4R4G4B4) ? rwRASTERFORMAT4444
                                                                               : rwRASTERFORMAT1555;
        }
    }
    else
    {
        if (_RwD3D9AdapterInformation.colorDepth > 16)
        {
            format = sub_4cc0c0(rasExt->cube, raster->cType, D3DFMT_X8R8G8B8) ? rwRASTERFORMAT888
                                                                               : rwRASTERFORMAT565;
        }
        else
        {
            format = rwRASTERFORMAT565;
        }
    }

    _rwD3D9RasterDestroy(NULL, raster, 0);
    _rwD3D9RasterCreate(NULL, raster,
                        (raster->cType & rwRASTERTYPEMASK) | format | rwRASTERFORMATAUTOMIPMAP | rwRASTERFORMATMIPMAP);
    _rwD3D9RasterSetFromImage(raster, image, 0);

    RwImageDestroy(image);
}
