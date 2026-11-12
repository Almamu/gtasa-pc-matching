#include "../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include <rwcore.h>

#include "../skeleton/skeleton.h"

void CameraSize(RwCamera *camera, RwRect *rect, RwReal viewWindow, RwReal aspectRatio)
{
    if (camera)
    {
        RwRect origSize;
        RwV2d vw;
        RwVideoMode videoMode;
        RwRect r;

        RwEngineGetVideoModeInfo(&videoMode, RwEngineGetCurrentVideoMode());

        origSize.w = RwRasterGetWidth(RwCameraGetRaster(camera));
        origSize.h = RwRasterGetHeight(RwCameraGetRaster(camera));

        if (!rect)
        {
            if (videoMode.flags & rwVIDEOMODEEXCLUSIVE)
            {
                r.w = videoMode.width;
                r.h = videoMode.height;
            }
            else
            {
                r.w = origSize.w;
                r.h = origSize.h;
            }

            r.x = r.y = 0;
            rect = &r;
        }

        if (origSize.w != rect->w || origSize.h != rect->h)
        {
            RwRaster *raster;
            RwRaster *zRaster;

            raster = RwCameraGetRaster(camera);
            zRaster = RwCameraGetZRaster(camera);

            raster->width = zRaster->width = rect->w;
            raster->height = zRaster->height = rect->h;
        }

        if (videoMode.flags & rwVIDEOMODEEXCLUSIVE)
        {
            vw.x = viewWindow;
            vw.y = viewWindow / aspectRatio;
        }
        else if (rect->w > rect->h)
        {
            vw.x = viewWindow;
            vw.y = viewWindow * rect->h / rect->w;
        }
        else
        {
            vw.x = viewWindow * rect->w / rect->h;
            vw.y = viewWindow;
        }

        RwCameraSetViewWindow(camera, &vw);

        RsGlobal.screenWidth = rect->w;
        RsGlobal.screenHeight = rect->h;
    }
}

void CameraDestroy(RwCamera *camera)
{
    RwRaster *raster, *tmpRaster;
    RwFrame *frame;

    if (camera)
    {
        frame = RwCameraGetFrame(camera);
        if (frame)
        {
            RwCameraSetFrame(camera, NULL);
            RwFrameDestroy(frame);
        }

        raster = RwCameraGetRaster(camera);
        if (raster)
        {
            tmpRaster = raster->parent;

            RwRasterDestroy(raster);

            if (tmpRaster && tmpRaster != raster)
            {
                RwRasterDestroy(tmpRaster);
            }
        }

        raster = RwCameraGetZRaster(camera);
        if (raster)
        {
            tmpRaster = raster->parent;

            RwRasterDestroy(raster);

            if (tmpRaster && tmpRaster != raster)
            {
                RwRasterDestroy(tmpRaster);
            }
        }

        RwCameraDestroy(camera);
    }
}

/* PC only: pools of the Direct3D textures and index buffers the game lets go of, which gtaD3D9CreateTexture and
   gtaD3D9IndexBufferCreate hand out again before they create new ones. Android's source has none of this, so it's written
   from the asm, and the names are made up. A texture pool holds square textures of one format, size and kind of mip
   chain; pool 0 (format 0) takes the rest. An index buffer pool holds buffers of one size, in steps of 100 indices; the
   large pool (size 0) takes the bigger ones */

class D3DTexturePool
{
public:
    D3DFORMAT m_format;
    RwInt32 m_nSize;
    RwInt32 m_nLevels; /* 1 for a single level, 0 for a mip chain */
    RwInt32 m_nCapacity;
    RwInt32 m_nNumAdded;
    RwInt32 m_nCount;
    IDirect3DTexture9 **m_apTextures;

    D3DTexturePool() {}
    D3DFORMAT GetFormat() { return m_format; }
    float GetSize() { return m_nSize; }
    RwInt32 GetLevels() { return m_nLevels; }
    RwInt32 GetCapacity() { return m_nCapacity; }

    void Init(D3DFORMAT format, RwInt32 size, RwInt32 levels, RwInt32 capacity)
    {
        m_format = format;
        m_nSize = size;
        m_nLevels = levels;
        m_apTextures = new IDirect3DTexture9 *[capacity];
        m_nCapacity = capacity;
        m_nCount = 0;
        m_nNumAdded = 0;
    }

    void Clear()
    {
        for (RwInt32 i = 0; i < m_nCount; i++)
            m_apTextures[i]->Release();
        m_nCount = 0;
        m_nNumAdded = 0;
    }

    void Destroy()
    {
        for (RwInt32 i = 0; i < m_nCount; i++)
            m_apTextures[i]->Release();
        m_nCount = 0;
        m_nNumAdded = 0;
        if (m_apTextures)
        {
            delete m_apTextures;
            m_apTextures = NULL;
        }
    }

    IDirect3DTexture9 *Pop()
    {
        if (m_nCount != 0)
        {
            m_nNumAdded--;
            return m_apTextures[--m_nCount];
        }
        return NULL;
    }

    IDirect3DTexture9 *Find(D3DFORMAT format, RwUInt32 width, RwUInt32 height, RwInt32 levels);

    bool Add(IDirect3DTexture9 *pTexture)
    {
        m_nNumAdded++;
        if (m_nCount < m_nCapacity)
        {
            m_apTextures[m_nCount++] = pTexture;
            return true;
        }
        return false;
    }

    void Resize(RwInt32 capacity);
    RwInt32 GetMemoryUsed();
    bool AddAgain(IDirect3DTexture9 *pTexture);
};

class D3DIndexBufferPool
{
public:
    D3DFORMAT m_format;
    RwInt32 m_nSize;
    RwInt32 m_nCapacity;
    RwInt32 m_nNumAdded;
    RwInt32 m_nCount;
    IDirect3DIndexBuffer9 **m_apBuffers;

    D3DIndexBufferPool() {}
    RwInt32 GetCapacity() { return m_nCapacity; }

    void Init(D3DFORMAT format, RwInt32 size, RwInt32 capacity)
    {
        m_format = format;
        m_nSize = size;
        m_apBuffers = new IDirect3DIndexBuffer9 *[capacity];
        m_nCapacity = capacity;
        m_nCount = 0;
        m_nNumAdded = 0;
    }

    void Clear()
    {
        for (RwInt32 i = 0; i < m_nCount; i++)
            m_apBuffers[i]->Release();
        m_nCount = 0;
        m_nNumAdded = 0;
    }

    void Destroy()
    {
        for (RwInt32 i = 0; i < m_nCount; i++)
            m_apBuffers[i]->Release();
        m_nCount = 0;
        m_nNumAdded = 0;
        if (m_apBuffers)
        {
            delete m_apBuffers;
            m_apBuffers = NULL;
        }
    }

    IDirect3DIndexBuffer9 *Pop()
    {
        if (m_nCount != 0)
        {
            m_nNumAdded--;
            return m_apBuffers[--m_nCount];
        }
        return NULL;
    }

    IDirect3DIndexBuffer9 *Find(RwInt32 numIndices);

    bool Add(IDirect3DIndexBuffer9 *pBuffer)
    {
        m_nNumAdded++;
        if (m_nCount < m_nCapacity)
        {
            m_apBuffers[m_nCount++] = pBuffer;
            return true;
        }
        return false;
    }

    void Resize(RwInt32 capacity);
    RwInt32 GetMemoryUsed();
    bool AddAgain(IDirect3DIndexBuffer9 *pBuffer);
};

/* Nothing uses this one */
class IntStack
{
public:
    RwInt32 m_nCapacity;
    RwInt32 m_nCount;
    RwInt32 *m_pData;

    void Init(RwInt32 capacity);
    void Destroy();
    void Nothing(RwInt32 value);
    RwInt32 Pop();
    void Resize(RwInt32 capacity);
    void Push(RwInt32 value);
};

RwInt32 gNumTexturePools;
D3DTexturePool gTexturePools[17];
D3DIndexBufferPool gIndexBufferPools[16];
D3DIndexBufferPool gLargeIndexBufferPool;
RwInt32 gTexturePoolToEmpty;
RwInt32 gIndexBufferPoolToEmpty;
RwUInt8 gbD3DPoolsEnabled = TRUE;

IDirect3DTexture9 *D3DTexturePool::Find(D3DFORMAT format, RwUInt32 width, RwUInt32 height, RwInt32 levels)
{
    D3DSURFACE_DESC desc;

    for (RwInt32 i = m_nCount; i != 0;)
    {
        IDirect3DTexture9 *pTexture = m_apTextures[--i];

        if ((pTexture->GetLevelCount() == 1) == levels)
        {
            pTexture->GetLevelDesc(0, &desc);
            if (desc.Format == format && desc.Width == width && desc.Height == height)
            {
                m_nCount--;
                if (m_nCount > 0 && m_nCount != i)
                    m_apTextures[i] = m_apTextures[m_nCount];
                return pTexture;
            }
        }
    }
    return NULL;
}

void D3DTexturePool::Resize(RwInt32 capacity)
{
    if (capacity != m_nCapacity)
    {
        IDirect3DTexture9 **apTextures = new IDirect3DTexture9 *[capacity];

        for (RwInt32 i = 0; i < m_nCount && i < capacity; i++)
            apTextures[i] = m_apTextures[i];
        if (capacity < m_nCount)
        {
            for (RwInt32 j = capacity; j < m_nCount; j++)
                m_apTextures[j]->Release();
        }
        delete m_apTextures;
        m_apTextures = apTextures;
        m_nCapacity = capacity;
    }
}

RwInt32 D3DTexturePool::GetMemoryUsed()
{
    RwInt32 total = 0;
    D3DSURFACE_DESC desc;

    if (m_format == 0)
    {
        for (RwInt32 i = 0; i < m_nCount; i++)
        {
            m_apTextures[i]->GetLevelDesc(0, &desc);
            if (m_apTextures[i]->GetLevelCount() == 0)
                total += desc.Width * desc.Height * (4.0f / 3.0f);
            else
                total += desc.Width * desc.Height;
        }
    }

    else if (m_nCount != 0)
    {
        m_apTextures[0]->GetLevelDesc(0, &desc);
        total = m_nCount * desc.Height * desc.Width;
        if (m_apTextures[0]->GetLevelCount() == 0)
            return total * (4.0f / 3.0f);
        return total;
    }
    return total;
}

IDirect3DIndexBuffer9 *D3DIndexBufferPool::Find(RwInt32 numIndices)
{
    D3DINDEXBUFFER_DESC desc;
    RwInt32 best = -1;
    RwUInt32 bestSize = 0x7FFFFFFF;

    numIndices *= 2;

    for (RwInt32 i = m_nCount; i != 0;)
    {
        i--;
        m_apBuffers[i]->GetDesc(&desc);
        if (desc.Size < bestSize && desc.Size >= numIndices)
        {
            bestSize = desc.Size;
            best = i;
        }
    }

    if (best != -1)
    {
        IDirect3DIndexBuffer9 *pBuffer = m_apBuffers[best];
        m_nCount--;
        if (m_nCount > 0 && m_nCount != best)
            m_apBuffers[best] = m_apBuffers[m_nCount];
        return pBuffer;
    }
    return NULL;
}

void D3DIndexBufferPool::Resize(RwInt32 capacity)
{
    if (capacity != m_nCapacity)
    {
        IDirect3DIndexBuffer9 **apBuffers = new IDirect3DIndexBuffer9 *[capacity];

        for (RwInt32 i = 0; i < m_nCount && i < capacity; i++)
            apBuffers[i] = m_apBuffers[i];
        if (capacity < m_nCount)
        {
            for (RwInt32 j = capacity; j < m_nCount; j++)
                m_apBuffers[j]->Release();
        }
        delete m_apBuffers;
        m_apBuffers = apBuffers;
        m_nCapacity = capacity;
    }
}

RwInt32 D3DIndexBufferPool::GetMemoryUsed()
{
    RwInt32 total = 0;
    D3DINDEXBUFFER_DESC desc;

    if (m_format == 0)
    {
        for (RwInt32 i = 0; i < m_nCount; i++)
        {
            m_apBuffers[i]->GetDesc(&desc);
            total += desc.Size;
        }
    }

    else if (m_nCount != 0)
    {
        m_apBuffers[0]->GetDesc(&desc);
        return m_nCount * desc.Size;
    }
    return total;
}

void IntStack::Init(RwInt32 capacity)
{
    m_pData = new RwInt32[capacity];
    m_nCapacity = capacity;
    m_nCount = 0;
}

void IntStack::Destroy()
{
    if (m_pData)
    {
        delete m_pData;
        m_pData = NULL;
    }
    m_nCount = 0;
}

void IntStack::Nothing(RwInt32 value)
{
}

RwInt32 IntStack::Pop()
{
    if (m_nCount != 0)
        return m_pData[--m_nCount];
    return -1;
}

void IntStack::Resize(RwInt32 capacity)
{
    if (capacity != m_nCapacity)
    {
        RwInt32 *pData = new RwInt32[capacity];

        for (RwInt32 i = 0; i < m_nCount && i < capacity; i++)
            pData[i] = m_pData[i];
        delete m_pData;
        m_pData = pData;
        m_nCapacity = capacity;
    }
}

extern "C" HRESULT gtaD3D9CreateTexture(RwInt32 width, RwInt32 height, RwInt32 levels, D3DFORMAT format,
                                        IDirect3DTexture9 **texture)
{
    D3DTexturePool *pPool = NULL;
    IDirect3DTexture9 *pTexture;

    if (levels > 1)
        levels = 0;

    if (width == height)
    {
        for (RwInt32 i = 1; i < gNumTexturePools; i++)
        {
            if (gTexturePools[i].GetSize() == width && levels == gTexturePools[i].GetLevels() &&
                format == gTexturePools[i].GetFormat())
            {
                pPool = &gTexturePools[i];
                break;
            }
        }
    }

    if (pPool)
        pTexture = pPool->Pop();
    else
        pTexture = gTexturePools[0].Find(format, width, height, levels);

    *texture = pTexture;
    if (pTexture)
        return D3D_OK;

    return _RwD3DDevice->CreateTexture(width, height, levels, 0, format, D3DPOOL_MANAGED, texture, NULL);
}

/* Releases up to count textures from the pools, a pool at a time */
void sub_7305e0(RwInt32 count)
{
    RwInt32 numEmpty = 0;

    while (count != 0 && numEmpty < gNumTexturePools)
    {
        IDirect3DTexture9 *pTexture = gTexturePools[gTexturePoolToEmpty].Pop();

        if (pTexture)
        {
            pTexture->Release();
            numEmpty = 0;
            count--;
        }
        else
            numEmpty++;
        gTexturePoolToEmpty = (gTexturePoolToEmpty + 1) % gNumTexturePools;
    }
}

#ifdef NONMATCHING
// (gp3e, 2026-11-12) An index do-while (either declaration order), the step before the add, total = x + total, an early
// return 0 with total declared after it, i > 0 with --i in the test, the pointer set before a while: 10 to 17
// normalised against 9; generators found nothing.
// 11 bytes off: the original keeps i in ebx and total in edi, where this has them the other way round. A for or while loop
// (counting down, with i - 1 or a decrement first, signed or unsigned) loads the count into eax and copies it into ebx
// before the loop; this do-while gets the original's code with the registers swapped, whichever of the two is declared
// first. GetIndexBufferPoolsMemoryUsed's loop, with a constant count, matches as a for loop
// Also tried (gc8): 1 to 5 valued locals ahead of both, a for loop over the count with the pointer set first, and
// while (i--) on the array: 11 bytes or worse.
// Also tried (n4b): GetIndexBufferPoolsMemoryUsed's `for (i = n; i != 0;) { i--; ... }`, a while with the step first,
// --i in the do-while's test, the count read in the if, unsigned total or count: 11 bytes or worse
// (il2, 2026-11-12) The allocator log (docs/decompiling.md#the-register-allocator) has i at priority 31 and total at 23,
// so i is coloured first and takes edi: it has two references in the entry block (the load and the test) and the index
// before the loop. The original needs total ahead. Loops whose counter is a C2 temporary put total ahead (22-25 against
// 19-21) but copy the count into it from eax; no form tried leaves the count one range below total.
RwInt32 GetTexturePoolsMemoryUsed()
{
    RwInt32 total = 0;
    RwInt32 i = gNumTexturePools;

    if (i != 0)
    {
        D3DTexturePool *pPool = &gTexturePools[i];

        do
        {
            pPool--;
            total += pPool->GetMemoryUsed();
            i--;
        } while (i != 0);
    }
    return total;
}
#endif

extern "C" HRESULT gtaD3D9IndexBufferCreate(RwUInt32 numIndices, D3DFORMAT format, IDirect3DIndexBuffer9 **indexBuffer)
{
    RwInt32 poolIndex = ((RwInt32)numIndices - 1) / 100;
    RwInt32 size = (poolIndex + 1) * 100;
    IDirect3DIndexBuffer9 *pBuffer;

    if (poolIndex < 16)
    {
        pBuffer = gIndexBufferPools[poolIndex].Pop();
        *indexBuffer = pBuffer;
        if (pBuffer)
        {
            D3DINDEXBUFFER_DESC desc;
            pBuffer->GetDesc(&desc);
            return D3D_OK;
        }
    }
    else
    {
        pBuffer = gLargeIndexBufferPool.Find(size);
        *indexBuffer = pBuffer;
        if (pBuffer)
            return D3D_OK;
    }

    return _RwD3DDevice->CreateIndexBuffer(size * 2, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED, indexBuffer,
                                           NULL);
}

/* Releases up to count index buffers from the pools, the large one first */
void sub_730740(RwInt32 count)
{
    RwInt32 numEmpty = 0;

    while (count != 0)
    {
        IDirect3DIndexBuffer9 *pBuffer = gLargeIndexBufferPool.Pop();

        if (!pBuffer)
            break;
        pBuffer->Release();
        count--;
    }

    while (count != 0 && numEmpty < 16)
    {
        IDirect3DIndexBuffer9 *pBuffer = gIndexBufferPools[gIndexBufferPoolToEmpty].Pop();

        if (pBuffer)
        {
            pBuffer->Release();
            numEmpty = 0;
            count--;
        }
        else
            numEmpty++;
        gIndexBufferPoolToEmpty = (gIndexBufferPoolToEmpty + 1) % 16;
    }
}

RwInt32 GetIndexBufferPoolsMemoryUsed()
{
    RwInt32 total = 0;

    for (RwInt32 i = 16; i != 0;)
    {
        i--;
        total += gIndexBufferPools[i].GetMemoryUsed();
    }
    return gLargeIndexBufferPool.GetMemoryUsed() + total;
}

void sub_730830()
{
    gNumTexturePools = 1;
    gbD3DPoolsEnabled = TRUE;
    gTexturePools[0].Init((D3DFORMAT)0, 0, -1, 16);
    for (RwInt32 i = 0; i < 16; i++)
        gIndexBufferPools[i].Init(D3DFMT_INDEX16, (i + 1) * 100, 16);
    gLargeIndexBufferPool.Init(D3DFMT_INDEX16, 0, 16);
}

void sub_730900()
{
    RwInt32 i;

    for (i = 0; i < gNumTexturePools; i++)
        gTexturePools[i].Destroy();
    gNumTexturePools = 0;
    for (i = 0; i < 16; i++)
        gIndexBufferPools[i].Destroy();
    gLargeIndexBufferPool.Destroy();
    gbD3DPoolsEnabled = FALSE;
}

void sub_730a00()
{
    RwInt32 i;

    for (i = 0; i < gNumTexturePools; i++)
        gTexturePools[i].Clear();
    gNumTexturePools = 0;
    for (i = 0; i < 16; i++)
        gIndexBufferPools[i].Clear();
    gLargeIndexBufferPool.Clear();
}

void dummy_730AC0(RwInt32 enabled)
{
    gbD3DPoolsEnabled = enabled;
}

/* Add again after a resize, counting the texture once */
bool D3DTexturePool::AddAgain(IDirect3DTexture9 *pTexture)
{
    m_nNumAdded--;
    return Add(pTexture);
}

/* Add again after a resize, counting the buffer once */
bool D3DIndexBufferPool::AddAgain(IDirect3DIndexBuffer9 *pBuffer)
{
    m_nNumAdded--;
    return Add(pBuffer);
}

void IntStack::Push(RwInt32 value)
{
    while (m_nCount >= m_nCapacity)
        Resize(m_nCapacity * 2);
    m_pData[m_nCount++] = value;
}

/* Gives a texture back to the pools, or releases it */
extern "C" void sub_730b70(IDirect3DTexture9 *pTexture)
{
    RwInt32 levels = 1;

    if (gbD3DPoolsEnabled)
    {
        D3DSURFACE_DESC desc;

        if (pTexture->GetLevelCount() > 1)
            levels = 0;
        pTexture->GetLevelDesc(0, &desc);

        if (desc.Width == desc.Height)
        {
            for (RwInt32 i = 1; i < gNumTexturePools; i++)
            {
                D3DTexturePool &pool = gTexturePools[i];

                if (pool.GetSize() == desc.Width && desc.Format == pool.GetFormat() && levels == pool.GetLevels())
                {
                    if (!pool.Add(pTexture))
                    {
                        pool.Resize(pool.GetCapacity() * 2);
                        pool.AddAgain(pTexture);
                    }
                    return;
                }
            }
        }

        if (gNumTexturePools < 17 && desc.Width == desc.Height && desc.Width >= 32)
        {
            if (desc.Width <= 256)
            {
                gTexturePools[gNumTexturePools].Init(desc.Format, desc.Width, levels, 16);
                RwInt32 numPools = gNumTexturePools;

                gTexturePools[numPools].Add(pTexture);
                gNumTexturePools = numPools + 1;
                return;
            }
        }
        else if (desc.Width <= 256 && desc.Height <= 256)
        {
            D3DTexturePool &pool = gTexturePools[0];

            if (!pool.Add(pTexture))
            {
                pool.Resize(pool.GetCapacity() * 2);
                pool.AddAgain(pTexture);
            }
            return;
        }
    }

    pTexture->Release();
}

/* Gives an index buffer back to the pools, or releases it */
extern "C" void sub_730d30(IDirect3DIndexBuffer9 *pBuffer)
{
    if (gbD3DPoolsEnabled)
    {
        D3DINDEXBUFFER_DESC desc;
        RwInt32 poolIndex;

        pBuffer->GetDesc(&desc);
        poolIndex = (desc.Size / 2 - 1) / 100;
        if (poolIndex < 16)
        {
            D3DIndexBufferPool &pool = gIndexBufferPools[poolIndex];

            if (!pool.Add(pBuffer))
            {
                pool.Resize(pool.GetCapacity() * 2);
                pool.AddAgain(pBuffer);
            }
        }
        else if (!gLargeIndexBufferPool.Add(pBuffer))
        {
            gLargeIndexBufferPool.Resize(gLargeIndexBufferPool.GetCapacity() * 2);
            gLargeIndexBufferPool.AddAgain(pBuffer);
        }
        return;
    }

    pBuffer->Release();
}

/* Nothing calls it */
RwInt32 sub_730E40()
{
    return 5000;
}
