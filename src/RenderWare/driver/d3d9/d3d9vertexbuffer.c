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

RwBool
RwD3D9CreateVertexBuffer(RwUInt32 stride, RwUInt32 size, void **vertexBuffer, RwUInt32 *offset)
{
    _rwD3D9StrideEntry *strideList;
    _rwD3D9FreeVBEntry *freelist;
    RwUInt32 newOffset;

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
        freelist->next = strideList->freelist;
        freelist->prev = NULL;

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

    newOffset = *offset + size;
    freelist->size -= newOffset - freelist->offset;
    freelist->offset = newOffset;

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

/* The search for the stride's list jumps, when StrideList is NULL, to the new free part's epilogue: the joins are
   written under a positive test with the new free part in the else, so the new part and the end of the joins share
   one epilogue and the not-found return keeps its own. next is written before prev as RwD3D9CreateVertexBuffer does */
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

    if (freelist != NULL)
    {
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
    else
    {
        /* A new free part */
        freelist = (_rwD3D9FreeVBEntry *)RwFreeListAlloc(FreeVBFreeList, rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);

        freelist->offset = offset;
        freelist->size = size;
        freelist->vertexBuffer = (LPDIRECT3DVERTEXBUFFER9)vertexBuffer;

        freelist->next = strideList->freelist;
        freelist->prev = NULL;

        if (strideList->freelist)
        {
            strideList->freelist->prev = freelist;
        }

        strideList->freelist = freelist;
    }
}

void
RwD3D9VertexBufferManagerChangeDefaultSize(RwUInt32 defaultSize)
{
    DefaultVBSize = defaultSize;
}

/* A loop over the offsets: written out as four stores, VC6 loads and increments CurrentDynamicVertexBufferManager ahead
   of them and resets it with the 0 it keeps in eax */
void
_rwD3D9DynamicVertexBufferManagerForceDiscard(void)
{
    RwUInt32 n;

    for (n = 0; n < MAX_DYNAMIC_VERTEX_BUFFER_MANAGER; n++)
    {
        OffSetDynamicVertexBufferManager[n] = 0;
    }

    if (++CurrentDynamicVertexBufferManager >= MAX_DYNAMIC_VERTEX_BUFFER_MANAGER)
    {
        CurrentDynamicVertexBufferManager = 0;
    }
}

void
RwD3D9DynamicVertexBufferDestroy(void *vertexBuffer);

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

            if (!RwD3D9DynamicVertexBufferCreate(SizeDynamicVertexBufferManager[n],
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

        if (!RwD3D9DynamicVertexBufferCreate(SizeDynamicVertexBufferManager[0],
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

/* The pool is worked out in a local of its own, just before the call */
RwBool
RwD3D9DynamicVertexBufferCreate(RwUInt32 size, void **vertexBuffer)
{
    _rwD3D9DynamicVertexBuffer *currentVertexBuffer;
    _rwD3D9DynamicVertexBuffer *freeVertexBuffer = NULL;
    D3DPOOL pool;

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

    if (_RwD3D9DeviceCaps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
    {
        pool = D3DPOOL_DEFAULT;
    }
    else
    {
        pool = D3DPOOL_SYSTEMMEM;
    }

    if (D3D_OK != IDirect3DDevice9_CreateVertexBuffer(_RwD3DDevice, size, D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, 0, pool,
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
/* (rwz2, 2026-11-15) #2542's helper-parameter rule doesn't reach vertexSize: with the alignment
   `((x + vertexSize - 1) / vertexSize) * vertexSize` in a static __inline helper (taking the offset or the manager's
   index, used at both sites, only in the loop, or only at the first), VC6 substitutes a plain variable argument for
   the parameter (no $T range), and the code is byte-identical (90, 31 masked). In the SDK object vertexSize gets no
   register because all five callee-saved choices are taken (offset esi, n ecx, lockSize edi, newOffset ebx,
   CurrentDynamicVertexBufferManager ebp); the entry `mov ecx, [esp+4]` is a load reused in the first block and the
   loop reloads it into ebx. So the gap is still the global's web (prio 45/13/8 pieces against vertexSize's 57). A local
   copy of the index used up to the size test, written back to the global at each change, goes to memory (89, 32
   masked); using it through the Destroy too is worse (114). */
/* (zcmp, 2026-11-14) The zero-compare hunk (the inlined Destroy's two tests are `cmp eax, edx` in the SDK object and
   `test eax, eax` here) isn't the rule's admission: its loop variable is assigned twice either way, and the standalone
   Destroy gives `cmp eax, edx` in both. It's the zero's piece in that region going to memory here (tv0 prio <= 6),
   one more effect of vertexSize holding ebp. The SDK's not-found path shares one `xor esi, esi; mov ebx, edi` with
   the no-caps arm (the caps test jumps straight to it): a `goto` into the else arm gives that flow (masked 31 -> 29)
   but not the registers (90 -> 96 unmasked), so it isn't kept */
/* VC6 log (rwl2): allocator. The original holds CurrentDynamicVertexBufferManager in ebp from the entry (loaded before
   the caps test) through the loop to the Create call, and vertexSize stays in memory. In VC6's log vertexSize takes ebp
   (prio 57, weight 20) and the global never forms one web: it's split into pieces of prio 45, 13 and 8, so the loop reads
   it from memory. Storing the index inside the loop's break arm, as here, gives the original's block for it (store, then
   the n < 4 test that jump-threading leaves); 71 -> 66 differing lines by nd.py. Not found: what keeps the global's web
   whole (inlined Destroy's stores and the Create call are where the original reloads it).
   Registers: the original loads CurrentDynamicVertexBufferManager into ebp on entry and vertexSize into ecx, and keeps
   them, where cl keeps vertexSize in ebp and reloads the manager's index where it's used, so the registers and the
   order differ throughout. Under VC6 it's the same (62 instructions of 118 off by nd.py); the discard case first gives
   the original's branch order (88 off the other way round). A non-static index, n declared at the top, a while loop
   and lockSize assigned apart change nothing */
/* (rwsweep, 2026-11-15) COLOURING (90 off, 31 masked): the first difference is the entry, where the SDK object loads
   vertexSize into ecx before `push ebx` and keeps CurrentDynamicVertexBufferManager in ebp (ours: the manager in
   ecx, vertexSize in ebp). It is the global's web (pieces prio 45/13/8) against vertexSize's 57, as rwz2's note
   says. Requirement: CurrentDynamicVertexBufferManager's web coloured ebp ahead of vertexSize */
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
                        CurrentDynamicVertexBufferManager = n;
                        break;
                    }
                }
            }

            if (n >= MAX_DYNAMIC_VERTEX_BUFFER_MANAGER)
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

    if (offset == 0)
    {
        hr = IDirect3DVertexBuffer9_Lock(vertexBuffer, 0, lockSize, vertexDataOut,
                                         D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);

        OffSetDynamicVertexBufferManager[CurrentDynamicVertexBufferManager] = lockSize;

        *baseIndexOut = 0;
    }
    else
    {
        hr = IDirect3DVertexBuffer9_Lock(vertexBuffer, offset, lockSize, vertexDataOut,
                                         D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);

        OffSetDynamicVertexBufferManager[CurrentDynamicVertexBufferManager] = newOffset;

        *baseIndexOut = offset / vertexSize;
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
