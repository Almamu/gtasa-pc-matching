#include "d3d9rendst.h"

/* The D3D9 driver's vertex buffer manager (the SDK's driver/d3d9/d3d9vertexbuffer.obj in rwcore.lib, stamped 48 build
   9044, which has the game's bytes). Android's driver is OpenGL, so only RenderWare's names carry over: the names of
   functions and globals here are the SDK object's symbols, and the bodies come from the asm. The SDK's headers don't
   have the manager's structures, so their names are ours */

#define MAX_DYNAMIC_VERTEX_BUFFER_MANAGER 4
#define DYNAMIC_VERTEX_BUFFER_MANAGER_SIZE (256 * 1024)

/* A free part of a vertex buffer */
typedef struct _rwD3D9FreeVBEntry _rwD3D9FreeVBEntry;

struct _rwD3D9FreeVBEntry
{
    RwUInt32 offset;
    RwUInt32 size;
    LPDIRECT3DVERTEXBUFFER9 vertexBuffer;
    _rwD3D9FreeVBEntry *next;
    _rwD3D9FreeVBEntry *prev;
};

/* A vertex buffer the manager created */
typedef struct _rwD3D9CreatedVBEntry _rwD3D9CreatedVBEntry;

struct _rwD3D9CreatedVBEntry
{
    LPDIRECT3DVERTEXBUFFER9 vertexBuffer;
    _rwD3D9CreatedVBEntry *next;
};

/* The vertex buffers of one stride */
typedef struct _rwD3D9StrideEntry _rwD3D9StrideEntry;

struct _rwD3D9StrideEntry
{
    RwUInt32 stride;
    _rwD3D9FreeVBEntry *freelist;
    _rwD3D9CreatedVBEntry *vblist;
    _rwD3D9StrideEntry *next;
};

/* A dynamic vertex buffer */
typedef struct _rwD3D9DynamicVertexBuffer _rwD3D9DynamicVertexBuffer;

struct _rwD3D9DynamicVertexBuffer
{
    RwUInt32 size;
    RwBool used;
    LPDIRECT3DVERTEXBUFFER9 vertexBuffer;
    void **variableAddress;
    _rwD3D9DynamicVertexBuffer *next;
};

static RwUInt32 DefaultVBSize = 128 * 1024;

static _rwD3D9StrideEntry *StrideList;
static RwFreeList *StrideFreeList;
static RwFreeList *FreeVBFreeList;
static RwFreeList *CreatedVBFreeList;
static _rwD3D9DynamicVertexBuffer *DynamicVertexBufferList;
static RwFreeList *DynamicVertexBufferFreeList;
static RwUInt32 CurrentDynamicVertexBufferManager;
static RwUInt32 OffSetDynamicVertexBufferManager[MAX_DYNAMIC_VERTEX_BUFFER_MANAGER];
static RwUInt32 SizeDynamicVertexBufferManager[MAX_DYNAMIC_VERTEX_BUFFER_MANAGER];
static LPDIRECT3DVERTEXBUFFER9 DynamicVertexBufferManager[MAX_DYNAMIC_VERTEX_BUFFER_MANAGER];

#ifdef NONMATCHING
/* Order: cl moves the loads and stores of the file statics (StrideList's new head, DefaultVBSize) where the 9044
   compiler keeps them in source order. As externs they come in order, but the free part's update still differs: the
   original re-reads freelist->offset after the store through `offset` and takes size as size + old offset - new
   offset, where cl subtracts size, and its test of the new size is `ja` where cl has `jne` */
RwBool
RwD3D9CreateVertexBuffer(RwUInt32 stride, RwUInt32 size, void **vertexBuffer, RwUInt32 *offset)
{
    _rwD3D9StrideEntry *strideList;
    _rwD3D9FreeVBEntry *freelist;

    /* Find the list of this stride */
    strideList = StrideList;
    while (strideList != NULL)
    {
        if (stride == strideList->stride)
        {
            break;
        }

        strideList = strideList->next;
    }

    if (strideList == NULL)
    {
        strideList = (_rwD3D9StrideEntry *)RwFreeListAlloc(StrideFreeList, rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);

        strideList->stride = stride;
        strideList->freelist = NULL;
        strideList->vblist = NULL;

        strideList->next = StrideList;
        StrideList = strideList;
    }

    /* Find a free part that's big enough */
    freelist = strideList->freelist;
    while (freelist != NULL)
    {
        if (freelist->size >= size)
        {
            break;
        }

        freelist = freelist->next;
    }

    if (freelist == NULL)
    {
        _rwD3D9CreatedVBEntry *newvb;

        freelist = (_rwD3D9FreeVBEntry *)RwFreeListAlloc(FreeVBFreeList, rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);

        freelist->offset = 0;
        freelist->size = ((DefaultVBSize + (stride - 1)) / stride) * stride;

        if (size >= freelist->size)
        {
            freelist->size = size;
        }

        if (D3D_OK != IDirect3DDevice9_CreateVertexBuffer(_RwD3DDevice, freelist->size, D3DUSAGE_WRITEONLY, 0,
                                                          D3DPOOL_MANAGED, &freelist->vertexBuffer, NULL))
        {
            RwFreeListFree(FreeVBFreeList, freelist);

            return FALSE;
        }

        /* At the start of the free list */
        freelist->prev = NULL;
        freelist->next = strideList->freelist;

        if (strideList->freelist)
        {
            strideList->freelist->prev = freelist;
        }

        strideList->freelist = freelist;

        /* and of the created ones */
        newvb = (_rwD3D9CreatedVBEntry *)RwFreeListAlloc(CreatedVBFreeList, rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);

        newvb->vertexBuffer = freelist->vertexBuffer;

        newvb->next = strideList->vblist;
        strideList->vblist = newvb;
    }

    *vertexBuffer = freelist->vertexBuffer;
    *offset = freelist->offset;

    freelist->offset += size;
    freelist->size -= size;

    if (freelist->size <= 0)
    {
        if (freelist->prev)
        {
            freelist->prev->next = freelist->next;
        }

        if (freelist->next)
        {
            freelist->next->prev = freelist->prev;
        }

        if (strideList->freelist == freelist)
        {
            strideList->freelist = freelist->next;
        }

        RwFreeListFree(FreeVBFreeList, freelist);
    }

    return TRUE;
}
#endif

#ifdef NONMATCHING
/* The 9044 compiler's prologue: the original pushes ebx, esi and edi on entry, before the search for the stride's list
   and its early return, where cl only pushes them past it, so the frame offsets differ */
void
RwD3D9DestroyVertexBuffer(RwUInt32 stride, RwUInt32 size, void *vertexBuffer, RwUInt32 offset)
{
    _rwD3D9StrideEntry *strideList;
    _rwD3D9FreeVBEntry *freelist, *nextFreelist;

    /* Find the list of this stride */
    strideList = StrideList;
    while (strideList != NULL)
    {
        if (stride == strideList->stride)
        {
            break;
        }

        strideList = strideList->next;
    }

    if (strideList == NULL)
    {
        return;
    }

    /* Join the part to a free one next to it */
    freelist = strideList->freelist;
    while (freelist != NULL)
    {
        nextFreelist = freelist->next;

        if (freelist->vertexBuffer == (LPDIRECT3DVERTEXBUFFER9)vertexBuffer &&
            (freelist->offset + freelist->size == offset || offset + size == freelist->offset))
        {
            break;
        }

        freelist = nextFreelist;
    }

    if (freelist == NULL)
    {
        /* A new free part */
        freelist = (_rwD3D9FreeVBEntry *)RwFreeListAlloc(FreeVBFreeList, rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);

        freelist->offset = offset;
        freelist->size = size;
        freelist->vertexBuffer = (LPDIRECT3DVERTEXBUFFER9)vertexBuffer;

        freelist->prev = NULL;
        freelist->next = strideList->freelist;

        if (strideList->freelist)
        {
            strideList->freelist->prev = freelist;
        }

        strideList->freelist = freelist;

        return;
    }

    /* Join it, then join the result to the others it now touches, as long as there are some */
    for (;;)
    {
        _rwD3D9FreeVBEntry *oldFreelist;

        if (freelist->offset + freelist->size == offset)
        {
            freelist->size += size;
        }
        else if (offset + size == freelist->offset)
        {
            freelist->offset = offset;
            freelist->size += size;
        }

        offset = freelist->offset;
        size = freelist->size;

        oldFreelist = freelist;

        freelist = strideList->freelist;
        while (freelist != NULL)
        {
            nextFreelist = freelist->next;

            if (freelist->vertexBuffer == (LPDIRECT3DVERTEXBUFFER9)vertexBuffer &&
                (freelist->offset + freelist->size == offset || offset + size == freelist->offset))
            {
                break;
            }

            freelist = nextFreelist;
        }

        if (freelist == NULL)
        {
            break;
        }

        /* Take the one it joined out of the list */
        if (oldFreelist->prev)
        {
            oldFreelist->prev->next = oldFreelist->next;
        }

        if (oldFreelist->next)
        {
            oldFreelist->next->prev = oldFreelist->prev;
        }

        if (strideList->freelist == oldFreelist)
        {
            strideList->freelist = oldFreelist->next;
        }

        RwFreeListFree(FreeVBFreeList, oldFreelist);
    }
}
#endif

void
RwD3D9VertexBufferManagerChangeDefaultSize(RwUInt32 defaultSize)
{
    DefaultVBSize = defaultSize;
}

#ifdef NONMATCHING
/* The original reads CurrentDynamicVertexBufferManager after the four stores of 0 and resets it with an immediate 0,
   where cl loads and increments it ahead of the stores (static or extern) and stores the 0 it keeps in eax */
void
_rwD3D9DynamicVertexBufferManagerForceDiscard(void)
{
    OffSetDynamicVertexBufferManager[0] = 0;
    OffSetDynamicVertexBufferManager[1] = 0;
    OffSetDynamicVertexBufferManager[2] = 0;
    OffSetDynamicVertexBufferManager[3] = 0;

    if (++CurrentDynamicVertexBufferManager >= MAX_DYNAMIC_VERTEX_BUFFER_MANAGER)
    {
        CurrentDynamicVertexBufferManager = 0;
    }
}
#endif

void
RwD3D9DynamicVertexBufferDestroy(void *vertexBuffer);

#ifdef NONMATCHING
/* The original loads DynamicVertexBufferList into esi on entry and loads it again after each inlined
   RwD3D9DynamicVertexBufferDestroy stores through an entry, where cl, knowing nothing reaches the file static, reads it
   once per search and never again. As an extern cl reads it in the loop instead */
void
_rwD3D9DynamicVertexBufferRelease(void)
{
    RwUInt32 n;
    _rwD3D9DynamicVertexBuffer *currentVertexBuffer;

    CurrentDynamicVertexBufferManager = 0;

    for (n = 0; n < MAX_DYNAMIC_VERTEX_BUFFER_MANAGER; n++)
    {
        OffSetDynamicVertexBufferManager[n] = 0;
        SizeDynamicVertexBufferManager[n] = 0;

        if (DynamicVertexBufferManager[n] != NULL)
        {
            RwD3D9DynamicVertexBufferDestroy(DynamicVertexBufferManager[n]);

            DynamicVertexBufferManager[n] = NULL;
        }
    }

    if (_RwD3D9DeviceCaps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
    {
        currentVertexBuffer = DynamicVertexBufferList;
        while (currentVertexBuffer)
        {
            _rwD3D9DynamicVertexBuffer *next = currentVertexBuffer->next;

            if (currentVertexBuffer->vertexBuffer)
            {
                IDirect3DVertexBuffer9_Release(currentVertexBuffer->vertexBuffer);
                currentVertexBuffer->vertexBuffer = NULL;

                if (currentVertexBuffer->variableAddress)
                {
                    *currentVertexBuffer->variableAddress = NULL;
                }
            }

            currentVertexBuffer = next;
        }
    }
}
#endif

static RwBool D3D9DynamicVertexBufferManagerCreate(void);

RwBool
_rwD3D9DynamicVertexBufferRestore(void)
{
    HRESULT hr = D3D_OK;

    if (_RwD3D9DeviceCaps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
    {
        _rwD3D9DynamicVertexBuffer *currentVertexBuffer;

        currentVertexBuffer = DynamicVertexBufferList;
        while (currentVertexBuffer)
        {
            _rwD3D9DynamicVertexBuffer *next = currentVertexBuffer->next;

            if (currentVertexBuffer->vertexBuffer == NULL)
            {
                hr = IDirect3DDevice9_CreateVertexBuffer(_RwD3DDevice, currentVertexBuffer->size,
                                                         D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, 0, D3DPOOL_DEFAULT,
                                                         &currentVertexBuffer->vertexBuffer, NULL);

                if (currentVertexBuffer->variableAddress)
                {
                    *currentVertexBuffer->variableAddress = currentVertexBuffer->vertexBuffer;
                }
            }

            if (FAILED(hr))
            {
                return FALSE;
            }

            currentVertexBuffer = next;
        }
    }

    return D3D9DynamicVertexBufferManagerCreate();
}

RwBool
RwD3D9DynamicVertexBufferCreate(RwUInt32 size, void **vertexBuffer);

static RwBool
D3D9DynamicVertexBufferManagerCreate(void)
{
    RwUInt32 n;

    CurrentDynamicVertexBufferManager = 0;

    if (_RwD3D9DeviceCaps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
    {
        for (n = 0; n < MAX_DYNAMIC_VERTEX_BUFFER_MANAGER; n++)
        {
            OffSetDynamicVertexBufferManager[n] = 0;
            SizeDynamicVertexBufferManager[n] = DYNAMIC_VERTEX_BUFFER_MANAGER_SIZE;

            if (!RwD3D9DynamicVertexBufferCreate(DYNAMIC_VERTEX_BUFFER_MANAGER_SIZE,
                                                 (void **)&DynamicVertexBufferManager[n]))
            {
                return FALSE;
            }
        }
    }
    else
    {
        OffSetDynamicVertexBufferManager[0] = 0;
        SizeDynamicVertexBufferManager[0] = DYNAMIC_VERTEX_BUFFER_MANAGER_SIZE;

        if (!RwD3D9DynamicVertexBufferCreate(DYNAMIC_VERTEX_BUFFER_MANAGER_SIZE,
                                             (void **)&DynamicVertexBufferManager[0]))
        {
            return FALSE;
        }

        for (n = 1; n < MAX_DYNAMIC_VERTEX_BUFFER_MANAGER; n++)
        {
            OffSetDynamicVertexBufferManager[n] = 0;
            SizeDynamicVertexBufferManager[n] = 0;
            DynamicVertexBufferManager[n] = NULL;
        }
    }

    return TRUE;
}

#ifdef NONMATCHING
/* Two places: the pool argument is `not`, `shr 15`, `and 2` in the original and `shr 15`, `not`, `and 2` here (the
   condition either way round), with eax and ecx swapped around it, and cl stores the new entry as
   DynamicVertexBufferList before setting its next, where the original sets next first */
RwBool
RwD3D9DynamicVertexBufferCreate(RwUInt32 size, void **vertexBuffer)
{
    _rwD3D9DynamicVertexBuffer *currentVertexBuffer;
    _rwD3D9DynamicVertexBuffer *freeVertexBuffer = NULL;

    /* An unused one of this size, or the biggest unused one smaller than it */
    currentVertexBuffer = DynamicVertexBufferList;
    while (currentVertexBuffer)
    {
        _rwD3D9DynamicVertexBuffer *next = currentVertexBuffer->next;

        if (!currentVertexBuffer->used)
        {
            if (currentVertexBuffer->size == size)
            {
                currentVertexBuffer->used = TRUE;
                *vertexBuffer = currentVertexBuffer->vertexBuffer;
                currentVertexBuffer->variableAddress = vertexBuffer;

                return TRUE;
            }

            if (freeVertexBuffer == NULL || freeVertexBuffer->size < currentVertexBuffer->size)
            {
                freeVertexBuffer = currentVertexBuffer;
            }
        }

        currentVertexBuffer = next;
    }

    if (freeVertexBuffer)
    {
        IDirect3DVertexBuffer9_Release(freeVertexBuffer->vertexBuffer);
        freeVertexBuffer->vertexBuffer = NULL;
    }
    else
    {
        freeVertexBuffer = (_rwD3D9DynamicVertexBuffer *)RwFreeListAlloc(DynamicVertexBufferFreeList,
                                                                         rwMEMHINTDUR_GLOBAL | rwID_DRIVERMODULE);

        freeVertexBuffer->next = DynamicVertexBufferList;
        DynamicVertexBufferList = freeVertexBuffer;
    }

    if (D3D_OK != IDirect3DDevice9_CreateVertexBuffer(_RwD3DDevice, size, D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, 0,
                                                      !(_RwD3D9DeviceCaps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) ?
                                                          D3DPOOL_SYSTEMMEM : D3DPOOL_DEFAULT,
                                                      (LPDIRECT3DVERTEXBUFFER9 *)vertexBuffer, NULL))
    {
        return FALSE;
    }

    freeVertexBuffer->size = size;
    freeVertexBuffer->used = TRUE;
    freeVertexBuffer->vertexBuffer = *(LPDIRECT3DVERTEXBUFFER9 *)vertexBuffer;
    freeVertexBuffer->variableAddress = vertexBuffer;

    return TRUE;
}
#endif

void
RwD3D9DynamicVertexBufferDestroy(void *vertexBuffer)
{
    _rwD3D9DynamicVertexBuffer *currentVertexBuffer;

    currentVertexBuffer = DynamicVertexBufferList;
    while (currentVertexBuffer)
    {
        if (currentVertexBuffer->vertexBuffer == (LPDIRECT3DVERTEXBUFFER9)vertexBuffer)
        {
            currentVertexBuffer->used = FALSE;
            currentVertexBuffer->variableAddress = NULL;

            break;
        }

        currentVertexBuffer = currentVertexBuffer->next;
    }
}

#ifdef NONMATCHING
/* Registers: the original loads CurrentDynamicVertexBufferManager into ebp on entry and vertexSize into ecx, and keeps
   them, where cl keeps vertexSize in ebp and reloads the manager's index where it's used, so the registers and the
   order differ throughout */
RwBool
RwD3D9DynamicVertexBufferLock(RwUInt32 vertexSize, RwUInt32 numVertex, void **vertexBufferOut,
                              void **vertexDataOut, RwUInt32 *baseIndexOut)
{
    RwUInt32 lockSize = vertexSize * numVertex;
    RwUInt32 offset, newOffset;
    LPDIRECT3DVERTEXBUFFER9 vertexBuffer;
    HRESULT hr;

    if (_RwD3D9DeviceCaps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
    {
        offset = ((OffSetDynamicVertexBufferManager[CurrentDynamicVertexBufferManager] + vertexSize - 1) /
                  vertexSize) * vertexSize;
        newOffset = offset + lockSize;

        if (newOffset > SizeDynamicVertexBufferManager[CurrentDynamicVertexBufferManager])
        {
            RwUInt32 n;

            /* Another manager with room, or the next one discarded */
            for (n = 0; n < MAX_DYNAMIC_VERTEX_BUFFER_MANAGER; n++)
            {
                if (n != CurrentDynamicVertexBufferManager)
                {
                    offset = ((OffSetDynamicVertexBufferManager[n] + vertexSize - 1) / vertexSize) * vertexSize;
                    newOffset = offset + lockSize;

                    if (newOffset <= SizeDynamicVertexBufferManager[n])
                    {
                        break;
                    }
                }
            }

            if (n < MAX_DYNAMIC_VERTEX_BUFFER_MANAGER)
            {
                CurrentDynamicVertexBufferManager = n;
            }
            else
            {
                CurrentDynamicVertexBufferManager++;

                if (CurrentDynamicVertexBufferManager >= MAX_DYNAMIC_VERTEX_BUFFER_MANAGER)
                {
                    CurrentDynamicVertexBufferManager = 0;
                }

                offset = 0;
                newOffset = lockSize;
            }
        }
    }
    else
    {
        offset = 0;
        newOffset = lockSize;
    }

    if (lockSize > SizeDynamicVertexBufferManager[CurrentDynamicVertexBufferManager])
    {
        RwD3D9DynamicVertexBufferDestroy(DynamicVertexBufferManager[CurrentDynamicVertexBufferManager]);

        SizeDynamicVertexBufferManager[CurrentDynamicVertexBufferManager] = lockSize;

        RwD3D9DynamicVertexBufferCreate(lockSize,
                                        (void **)&DynamicVertexBufferManager[CurrentDynamicVertexBufferManager]);
    }

    vertexBuffer = DynamicVertexBufferManager[CurrentDynamicVertexBufferManager];

    if (offset)
    {
        hr = IDirect3DVertexBuffer9_Lock(vertexBuffer, offset, lockSize, vertexDataOut,
                                         D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);

        OffSetDynamicVertexBufferManager[CurrentDynamicVertexBufferManager] = newOffset;

        *baseIndexOut = offset / vertexSize;
    }
    else
    {
        hr = IDirect3DVertexBuffer9_Lock(vertexBuffer, 0, lockSize, vertexDataOut,
                                         D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);

        OffSetDynamicVertexBufferManager[CurrentDynamicVertexBufferManager] = lockSize;

        *baseIndexOut = 0;
    }

    *vertexBufferOut = DynamicVertexBufferManager[CurrentDynamicVertexBufferManager];

    return SUCCEEDED(hr);
}
#endif

RwBool
RwD3D9DynamicVertexBufferUnlock(void *vertexBuffer)
{
    return SUCCEEDED(IDirect3DVertexBuffer9_Unlock((LPDIRECT3DVERTEXBUFFER9)vertexBuffer));
}

void _rwD3D9VertexBufferManagerClose(void);

RwBool
_rwD3D9VertexBufferManagerOpen(void)
{
    _rwD3D9VertexBufferManagerClose();

    StrideFreeList = RwFreeListCreate(sizeof(_rwD3D9StrideEntry), 16, 4, rwMEMHINTDUR_GLOBAL | rwID_DRIVERMODULE);

    FreeVBFreeList = RwFreeListCreate(sizeof(_rwD3D9FreeVBEntry), 100, 4, rwMEMHINTDUR_GLOBAL | rwID_DRIVERMODULE);

    CreatedVBFreeList = RwFreeListCreate(sizeof(_rwD3D9CreatedVBEntry), 100, 4,
                                         rwMEMHINTDUR_GLOBAL | rwID_DRIVERMODULE);

    DynamicVertexBufferFreeList = RwFreeListCreate(sizeof(_rwD3D9DynamicVertexBuffer), 42, 4,
                                                   rwMEMHINTDUR_GLOBAL | rwID_DRIVERMODULE);

    D3D9DynamicVertexBufferManagerCreate();

    return TRUE;
}

#ifdef NONMATCHING
/* As in _rwD3D9DynamicVertexBufferRelease: the original loads DynamicVertexBufferList again after each inlined
   RwD3D9DynamicVertexBufferDestroy stores through an entry, where cl keeps it in ecx */
void
_rwD3D9VertexBufferManagerClose(void)
{
    RwUInt32 n;

    CurrentDynamicVertexBufferManager = 0;

    for (n = 0; n < MAX_DYNAMIC_VERTEX_BUFFER_MANAGER; n++)
    {
        OffSetDynamicVertexBufferManager[n] = 0;
        SizeDynamicVertexBufferManager[n] = 0;

        if (DynamicVertexBufferManager[n] != NULL)
        {
            RwD3D9DynamicVertexBufferDestroy(DynamicVertexBufferManager[n]);

            DynamicVertexBufferManager[n] = NULL;
        }
    }

    /* Dynamic vertex buffers */
    while (DynamicVertexBufferList)
    {
        _rwD3D9DynamicVertexBuffer *next = DynamicVertexBufferList->next;

        if (DynamicVertexBufferList->vertexBuffer)
        {
            IDirect3DVertexBuffer9_Release(DynamicVertexBufferList->vertexBuffer);
            DynamicVertexBufferList->vertexBuffer = NULL;

            if (DynamicVertexBufferList->variableAddress)
            {
                *DynamicVertexBufferList->variableAddress = NULL;
            }
        }

        RwFreeListFree(DynamicVertexBufferFreeList, DynamicVertexBufferList);

        DynamicVertexBufferList = next;
    }

    if (DynamicVertexBufferFreeList)
    {
        RwFreeListDestroy(DynamicVertexBufferFreeList);
        DynamicVertexBufferFreeList = NULL;
    }

    /* Vertex buffers */
    while (StrideList)
    {
        _rwD3D9StrideEntry *next = StrideList->next;

        while (StrideList->freelist)
        {
            _rwD3D9FreeVBEntry *freelist = StrideList->freelist->next;

            RwFreeListFree(FreeVBFreeList, StrideList->freelist);

            StrideList->freelist = freelist;
        }

        while (StrideList->vblist)
        {
            _rwD3D9CreatedVBEntry *vblist = StrideList->vblist->next;

            if (StrideList->vblist->vertexBuffer)
            {
                IDirect3DVertexBuffer9_Release(StrideList->vblist->vertexBuffer);
            }

            RwFreeListFree(CreatedVBFreeList, StrideList->vblist);

            StrideList->vblist = vblist;
        }

        RwFreeListFree(StrideFreeList, StrideList);

        StrideList = next;
    }

    if (CreatedVBFreeList)
    {
        RwFreeListDestroy(CreatedVBFreeList);
        CreatedVBFreeList = NULL;
    }

    if (FreeVBFreeList)
    {
        RwFreeListDestroy(FreeVBFreeList);
        FreeVBFreeList = NULL;
    }

    if (StrideFreeList)
    {
        RwFreeListDestroy(StrideFreeList);
        StrideFreeList = NULL;
    }
}
#endif
