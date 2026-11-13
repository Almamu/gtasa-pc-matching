#include "bamemory.h"

#include <stdlib.h>
#include <string.h>

/* The name of _freeListModuleOpen, which Android doesn't have, comes from the SDK's bamemory.obj */
static RwBool FreeListsEnabled = TRUE;

static RwLinkList _freeListList;
static RwFreeList _masterFreeList;
static RwBool _freeListModuleOpen;
static RwFreeList *_masterFreeListPtr;

void _rwFreeListEnable(RwBool enabled)
{
    FreeListsEnabled = enabled;
}

static RwFreeList *FreeListCreate(RwUInt32 entrySize, RwUInt32 entriesPerBlock, RwUInt32 alignment, RwUInt32 blocks,
                                  RwFreeList *freeList, RwUInt32 hint);

RwFreeList *RwFreeListCreate(RwInt32 entrySize, RwInt32 entriesPerBlock, RwInt32 alignment, RwUInt32 hint)
{
    return FreeListCreate(entrySize, entriesPerBlock, alignment, 1, NULL, hint);
}

static void _RwFreeListFree(RwFreeList *freeList)
{
    RwLLLink *link;
    RwLLLink *lastLink;

    lastLink = rwLinkListGetTerminator(&freeList->blockList);
    link = rwLinkListGetFirstLLLink(&freeList->blockList);

    while (link != lastLink)
    {
        rwLinkListRemoveLLLink(link);
        RwFree(link);
        link = rwLinkListGetFirstLLLink(&freeList->blockList);
    }

    if (!(freeList->flags & rwFREELISTFLAG_STATIC))
    {
        if (_masterFreeListPtr == freeList || !_masterFreeListPtr)
        {
            RwFree(freeList);
        }
        else
        {
            RwFreeListFree(_masterFreeListPtr, freeList);
        }
    }
}

static RwFreeList *FreeListCreate(RwUInt32 entrySize, RwUInt32 entriesPerBlock, RwUInt32 alignment, RwUInt32 blocks,
                                  RwFreeList *freeList, RwUInt32 hint)
{
    RwUInt32 alignedBlockSize;
    RwUInt32 heapSize;

    if (!FreeListsEnabled)
    {
        blocks = 0;
    }

    if (!alignment)
    {
        alignment = sizeof(RwUInt32);
    }

    if (!freeList)
    {
        freeList = _masterFreeListPtr ? (RwFreeList *)RwFreeListAlloc(_masterFreeListPtr, RwMemoryHintGetDuration(hint))
                                      : (RwFreeList *)RwMalloc(sizeof(RwFreeList), RwMemoryHintGetDuration(hint));

        if (!freeList)
        {
            return NULL;
        }

        freeList->flags = rwFREELISTFLAG_FREEBLOCKS;
    }
    else
    {
        freeList->flags = rwFREELISTFLAG_STATIC | rwFREELISTFLAG_FREEBLOCKS;
    }

    alignedBlockSize = (entrySize + alignment - 1) & ~(alignment - 1);
    heapSize = (entriesPerBlock + 7) >> 3;

    freeList->entrySize = alignedBlockSize;
    freeList->entriesPerBlock = entriesPerBlock;
    freeList->alignment = alignment;
    freeList->heapSize = heapSize;
    rwLinkListInitialize(&freeList->blockList);

    while (blocks > 0)
    {
        RwLLLink *link =
            (RwLLLink *)RwMalloc(sizeof(RwLLLink) + heapSize + alignment + (alignedBlockSize * entriesPerBlock) - 1, hint);

        if (!link)
        {
            _RwFreeListFree(freeList);
            return NULL;
        }

        rwLLLinkInitialize(link);
        rwLinkListAddLLLink(&freeList->blockList, link);
        memset(((RwUInt8 *)link) + sizeof(RwLLLink), 0, heapSize);

        blocks--;
    }

    rwLinkListAddLLLink(&_freeListList, &freeList->link);

    return freeList;
}

RwFreeList *RwFreeListCreateAndPreallocateSpace(RwInt32 entrySize, RwInt32 entriesPerBlock, RwInt32 alignment,
                                                RwInt32 numBlocksToPreallocate,
                                                RwFreeList *inPlaceSpaceForFreeListStruct, RwUInt32 hint)
{
    return FreeListCreate(entrySize, entriesPerBlock, alignment, numBlocksToPreallocate, inPlaceSpaceForFreeListStruct,
                          hint);
}

RwBool RwFreeListDestroy(RwFreeList *freeList)
{
    rwLinkListRemoveLLLink(&freeList->link);
    _RwFreeListFree(freeList);

    return TRUE;
}

void RwFreeListSetFlags(RwFreeList *freeList, RwUInt32 flags)
{
    freeList->flags |= flags & ~rwFREELISTFLAG_STATIC;
}

RwUInt32 RwFreeListGetFlags(RwFreeList *freeList)
{
    return freeList->flags;
}

#ifdef NONMATCHING
/* (rw29) Nor heapEntries and link initialised at their declarations. */
/* The SDK's bamemory.obj (48 build 9044) has the game's bytes. That compiler keeps checkEntries in freeList's argument
   slot and heapEntries in a slot of its own (push ecx), where cl 13 gives it a frame of two locals (sub esp, 8), so the
   registers are allocated differently throughout; it also moves the checkEntries -= 8 of a full byte to the end. VC6
   gives the same two-local frame from this source (0x12a bytes against 0x120, freeList spilled to its slot): heap at
   function scope, the full byte's test first or with a continue, other declaration orders and Android's form (its
   return from the loop, 0x10f bytes) didn't get the original's registers */
void *_rwFreeListAllocReal(RwFreeList *freeList, RwUInt32 hint)
{
    RwUInt8 heapElement, mask;
    void *freeEntry = NULL;
    RwUInt32 i, j;
    RwUInt32 heapEntries;
    RwLLLink *link;
    RwUInt32 checkEntries;

    heapEntries = freeList->heapSize;
    link = rwLinkListGetFirstLLLink(&freeList->blockList);

    while (link != rwLinkListGetTerminator(&freeList->blockList) && !freeEntry)
    {
        RwUInt8 *heap = ((RwUInt8 *)link) + sizeof(RwLLLink);

        checkEntries = freeList->entriesPerBlock;

        for (i = 0; i < heapEntries; i++)
        {
            heapElement = heap[i];

            if (heapElement != 0xff)
            {
                for (j = 0; (j < 8) && (checkEntries > 0); j++, checkEntries--)
                {
                    mask = (RwUInt8)(0x80 >> j);

                    if (!(heapElement & mask))
                    {
                        heap[i] = heapElement | mask;
                        freeEntry = (RwUInt8 *)(((RwUInt32)link + sizeof(RwLLLink) + heapEntries + freeList->alignment - 1) &
                                                ~(freeList->alignment - 1)) +
                                    ((i << 3) + j) * freeList->entrySize;
                        break;
                    }
                }

                if (freeEntry)
                {
                    break;
                }
            }
            else
            {
                checkEntries -= 8;
            }
        }

        link = rwLLLinkGetNext(link);
    }

    if (!freeEntry)
    {
        link = (RwLLLink *)RwMalloc(sizeof(RwLLLink) + heapEntries + (freeList->entriesPerBlock * freeList->entrySize) +
                                        freeList->alignment - 1,
                                    hint);
        if (!link)
        {
            return NULL;
        }

        memset(((RwUInt8 *)link) + sizeof(RwLLLink), 0, heapEntries);
        rwLinkListAddLLLink(&freeList->blockList, link);
        ((RwUInt8 *)link)[sizeof(RwLLLink)] = 0x80;

        freeEntry = (void *)(((RwUInt32)link + sizeof(RwLLLink) + heapEntries + freeList->alignment - 1) &
                             ~(freeList->alignment - 1));
    }

    return freeEntry;
}
#endif

static RwBool FreeListBlockIsEmpty(RwUInt8 *heap, RwUInt32 heapEntries)
{
    RwUInt32 i;
    RwUInt32 sum;

    sum = 0;
    for (i = 0; i < heapEntries; i++)
    {
        sum += heap[i];
    }

    return sum == 0;
}

RwFreeList *_rwFreeListFreeReal(RwFreeList *freeList, void *entry)
{
    RwUInt32 heapEntries;
    RwUInt8 *dataBlock;
    RwLLLink *link, *lastLink;

    link = rwLinkListGetFirstLLLink(&freeList->blockList);
    heapEntries = freeList->heapSize;
    lastLink = rwLinkListGetTerminator(&freeList->blockList);

    while (link != lastLink)
    {
        dataBlock = ((RwUInt8 *)link) + sizeof(RwLLLink) + heapEntries;

        if ((RwUInt8 *)entry >= dataBlock &&
            (RwUInt8 *)entry <= dataBlock + (freeList->entriesPerBlock * freeList->entrySize))
        {
            RwUInt32 entryIndex = ((RwUInt8 *)entry - dataBlock) / freeList->entrySize;
            RwUInt32 heapElement = entryIndex >> 3;
            /* after heapElement, which is what makes it [link + index + 8] and not [index + link + 8] */
            RwUInt8 *heap = ((RwUInt8 *)link) + sizeof(RwLLLink);
            RwUInt8 mask = (RwUInt8)(0x80 >> (entryIndex - (heapElement << 3)));

            heap[heapElement] &= ~mask;

            if (freeList->flags & rwFREELISTFLAG_FREEBLOCKS)
            {
                if (FreeListBlockIsEmpty(heap, heapEntries))
                {
                    rwLinkListRemoveLLLink(link);
                    RwFree(link);
                }
            }

            return freeList;
        }

        link = rwLLLinkGetNext(link);
    }

    return NULL;
}

RwInt32 RwFreeListPurge(RwFreeList *freeList)
{
    RwUInt32 heapEntries;
    RwLLLink *link, *lastLink, *nextLink;
    RwInt32 blocksFreed = 0;

    heapEntries = freeList->heapSize;
    link = rwLinkListGetFirstLLLink(&freeList->blockList);
    lastLink = rwLinkListGetTerminator(&freeList->blockList);

    while (link != lastLink)
    {
        RwUInt8 *heap = ((RwUInt8 *)link) + sizeof(RwLLLink);

        rwLinkListRemoveLLLink(link);
        nextLink = rwLLLinkGetNext(link);

        if (FreeListBlockIsEmpty(heap, heapEntries))
        {
            RwFree(link);
            blocksFreed++;
        }
        else
        {
            rwLinkListAddLLLink(&freeList->blockList, link);
        }

        link = nextLink;
    }

    return freeList->entrySize * blocksFreed;
}


#ifdef NONMATCHING
/* (rwl, VC6 log) Not a logged stage: the registers, constants and allocation are the original's; the sum's grouping
   is VC6's reassociation, which none of the logging compiler's VC6 lines show. */
/* (rw5a) A batch of ~250 forms of the aligned entry (link + 1, (RwUInt8 *)link + sizeof(RwLLLink), sizeof first,
   every order and grouping of the terms, the mask inside or outside the cast, heap/aligned locals, signed counters)
   all give the same 4 instructions: VC6 reassociates the sum its own way. */
/* The SDK's bamemory.obj (48 build 9044) has the game's bytes. The only difference is the order of the sum for the
   aligned entry: the original adds alignment to link first (lea ecx, [eax + edx]) and heapEntries + 7 after it, where
   VC6 (#1832), like cl 13, adds alignment to heapEntries first and link after, however the sum is written or bracketed */
RwFreeList *RwFreeListForAllUsed(RwFreeList *freeList, RwFreeListCallBack fpCallBack, void *pData)
{
    RwUInt32 heapEntries;
    RwLLLink *link, *nextLink;

    link = rwLinkListGetFirstLLLink(&freeList->blockList);
    heapEntries = freeList->heapSize;

    while (link != rwLinkListGetTerminator(&freeList->blockList))
    {
        RwUInt8 *heapCopy;
        RwUInt32 heapElement;
        RwUInt8 mask;
        RwUInt32 i, j;

        heapCopy = (RwUInt8 *)RwMalloc(heapEntries, rwMEMHINTDUR_FUNCTION);
        if (!heapCopy)
        {
            return NULL;
        }

        memcpy(heapCopy, ((RwUInt8 *)link) + sizeof(RwLLLink), heapEntries);
        nextLink = rwLLLinkGetNext(link);

        for (i = 0; i < heapEntries; i++)
        {
            heapElement = heapCopy[i];

            if (heapElement)
            {
                for (j = 0; j < 8; j++)
                {
                    mask = (RwUInt8)(0x80 >> j);

                    if (heapElement & mask)
                    {
                        fpCallBack((RwUInt8 *)(((RwUInt32)link + sizeof(RwLLLink) + heapEntries + freeList->alignment - 1) &
                                               ~(freeList->alignment - 1)) +
                                       ((i << 3) + j) * freeList->entrySize,
                                   pData);
                    }
                }
            }
        }

        RwFree(heapCopy);
        link = nextLink;
    }

    return freeList;
}
#endif


RwInt32 RwFreeListPurgeAllFreeLists(void)
{
    RwInt32 memoryFreed = 0;
    RwLLLink *cur;

    cur = rwLinkListGetFirstLLLink(&_freeListList);

    while (cur != rwLinkListGetTerminator(&_freeListList))
    {
        RwFreeList *freeList = rwLLLinkGetData(cur, RwFreeList, link);
        RwInt32 thisMemoryFreed = RwFreeListPurge(freeList);

        if (thisMemoryFreed > 0)
        {
            memoryFreed += thisMemoryFreed;
        }

        cur = rwLLLinkGetNext(cur);
    }

    return memoryFreed;
}

static RwBool _rwFreeListModuleOpen(void)
{
    rwLinkListInitialize(&_freeListList);
    _freeListModuleOpen = TRUE;

    _masterFreeListPtr =
        FreeListCreate(sizeof(RwFreeList), 16, sizeof(RwUInt32), 0, &_masterFreeList, rwMEMHINTDUR_GLOBAL);
    if (!_masterFreeListPtr)
    {
        _freeListModuleOpen = FALSE;
        return FALSE;
    }

    rwLinkListRemoveLLLink(&_masterFreeListPtr->link);

    return TRUE;
}

static void _rwFreeListModuleClose(void)
{
    while (rwLinkListGetFirstLLLink(&_freeListList) != rwLinkListGetTerminator(&_freeListList))
    {
        RwFreeListDestroy(rwLLLinkGetData(rwLinkListGetFirstLLLink(&_freeListList), RwFreeList, link));
    }

    RwFreeListDestroy(_masterFreeListPtr);
    _masterFreeListPtr = NULL;
    _freeListModuleOpen = FALSE;
}

static void *HMalloc(size_t size, RwUInt32 hint)
{
    return malloc(size);
}

static void *HRealloc(void *mem, size_t newSize, RwUInt32 hint)
{
    return realloc(mem, newSize);
}

static void *HCalloc(size_t numObj, size_t sizeObj, RwUInt32 hint)
{
    return calloc(numObj, sizeObj);
}

RwBool _rwMemoryOpen(const RwMemoryFunctions *memFuncs)
{
    if (!_rwFreeListModuleOpen())
    {
        return FALSE;
    }

    if (memFuncs)
    {
        RWSRCGLOBAL(memoryFuncs) = *memFuncs;
    }
    else
    {
        RWSRCGLOBAL(memoryFuncs).rwmalloc = HMalloc;
        RWSRCGLOBAL(memoryFuncs).rwfree = free;
        RWSRCGLOBAL(memoryFuncs).rwrealloc = HRealloc;
        RWSRCGLOBAL(memoryFuncs).rwcalloc = HCalloc;
    }

    return TRUE;
}

void _rwMemoryClose(void)
{
    _rwFreeListModuleClose();
}

RwMemoryFunctions *RwOsGetMemoryInterface(void)
{
    return &RWSRCGLOBAL(memoryFuncs);
}
