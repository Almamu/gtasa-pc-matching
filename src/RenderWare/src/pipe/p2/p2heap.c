#include <rwcore.h>

#include <string.h>

#include "../../plcore/baerr.h"

/* FAKEMATCH (#458): HeapFreeBlocksNewEntry is static in Android and the SDK's p2heap.obj, but it's a draft, and the
 * matching build can't declare a static it doesn't define */
rxHeapFreeBlock *HeapFreeBlocksNewEntry(RxHeap *heap);
static RwBool HeapSuperBlockReset(rxHeapSuperBlockDescriptor *superBlock, rxHeapSuperBlockDescriptor *attach2SuperBlock,
                           RxHeap *heap);
static void *HeapAllocFrom(RxHeap *heap, rxHeapFreeBlock *freeEntry, RwUInt32 size);

#ifdef NONMATCHING
/* (rw6a) Indexing heap->freeBlocks at the end (`&heap->freeBlocks[heap->entriesUsed++]`) gives the original's
   registers (heap in esi, freeBlocks in edi) but reloads the pointer (4 instructions; `heap->entriesUsed++;` then
   `[heap->entriesUsed - 1]` also swaps them, 8). A batch of 4752 forms (declaration and load orders, initialised
   declarations, the realloc's argument, the size test's form, the error arm first or returning, three loop forms,
   three comparison orders, five end forms, the entries' add apart) leaves the rest at 20. */
/* (rw3b) Also no change: a while or indexed loop for the fix-up, a ternary or `return &freeBlocks[...]` at the end */
/* Draft: the code is the original's, but heap and freeBlocks swap registers (esi and edi here, edi and esi in the
 * original). The SDK's p2heap.obj (48 build 9044) has the game's bytes; changing the declarations, the loop, the tests'
 * order or the returns didn't move cl 13's choice. Still 23 bytes under VC6 (#1832): the declarations' and the first
 * loads' order, Android's test order and return, the loop's forms, a separate add of entriesAlloced and a local for
 * the realloc's result change nothing; nor do locals initialised at their declaration or a static definition. */
rxHeapFreeBlock *HeapFreeBlocksNewEntry(RxHeap *heap)
{
    RwUInt32 entriesUsed;
    rxHeapFreeBlock *freeBlocks;

    freeBlocks = heap->freeBlocks;
    entriesUsed = heap->entriesUsed;

    if (heap->entriesAlloced <= entriesUsed)
    {
        freeBlocks = (rxHeapFreeBlock *)RwRealloc(freeBlocks, sizeof(rxHeapFreeBlock) * (heap->entriesAlloced += 32),
                                                  rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_PIPEMODULE);

        if (freeBlocks == NULL)
        {
            RWERRORCORE((E_RW_NOMEM, sizeof(rxHeapFreeBlock) * heap->entriesAlloced));
            heap->entriesAlloced -= 32;
        }
        else
        {
            if (freeBlocks != heap->freeBlocks && entriesUsed > 0)
            {
                rxHeapFreeBlock *iter;

                for (iter = freeBlocks; entriesUsed > 0; entriesUsed--, iter++)
                {
                    iter->ptr->freeEntry = iter;
                }
            }

            heap->freeBlocks = freeBlocks;
        }
    }

    if (freeBlocks != NULL)
    {
        freeBlocks = &freeBlocks[heap->entriesUsed++];
    }

    return freeBlocks;
}
#endif

static void HeapFreeBlocksDeleteEntry(RxHeap *heap, rxHeapFreeBlock *freeEntry)
{
    if (&heap->freeBlocks[heap->entriesUsed - 1] != freeEntry)
    {
        *freeEntry = heap->freeBlocks[heap->entriesUsed - 1];

        freeEntry->ptr->freeEntry = freeEntry;
    }

    heap->entriesUsed--;
}

static rxHeapSuperBlockDescriptor *HeapSuperBlockCreate(RwUInt32 size)
{
    rxHeapSuperBlockDescriptor *superBlock;

    superBlock = (rxHeapSuperBlockDescriptor *)RwMalloc(sizeof(rxHeapSuperBlockDescriptor) + size + 127,
                                                        rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_GLOBAL | rwID_PIPEMODULE);

    if (superBlock != NULL)
    {
        superBlock->start = (void *)(((RwUInt32)(superBlock + 1) + 127) & ~127);
        superBlock->size = size;
        superBlock->next = NULL;
    }

    return superBlock;
}

static void HeapSuperBlockDestroy(rxHeapSuperBlockDescriptor *superBlock)
{
    RwFree(superBlock);
}

static RwBool HeapSuperBlockReset(rxHeapSuperBlockDescriptor *superBlock, rxHeapSuperBlockDescriptor *attach2SuperBlock,
                           RxHeap *heap)
{
    rxHeapFreeBlock *freeEntry;

    freeEntry = HeapFreeBlocksNewEntry(heap);

    if (freeEntry != NULL)
    {
        rxHeapBlockHeader *blockHdrBeg = (rxHeapBlockHeader *)superBlock->start;
        rxHeapBlockHeader *blockHdrPrincipal = blockHdrBeg + 1;
        rxHeapBlockHeader *blockHdrEnd = (rxHeapBlockHeader *)((RwUInt8 *)superBlock->start + superBlock->size) - 1;

        blockHdrBeg->prev = NULL;
        blockHdrBeg->next = NULL;
        blockHdrBeg->size = 0;
        blockHdrBeg->freeEntry = NULL;

        *blockHdrEnd = *blockHdrBeg;

        blockHdrBeg->next = blockHdrPrincipal;
        blockHdrPrincipal->prev = blockHdrBeg;
        blockHdrPrincipal->next = blockHdrEnd;
        blockHdrEnd->prev = blockHdrPrincipal;

        blockHdrPrincipal->size = (RwUInt8 *)blockHdrEnd - (RwUInt8 *)(blockHdrPrincipal + 1);
        blockHdrPrincipal->freeEntry = freeEntry;

        freeEntry->ptr = blockHdrPrincipal;
        freeEntry->size = blockHdrPrincipal->size;

        if (attach2SuperBlock != NULL)
        {
            rxHeapBlockHeader *blockHdrAttach2 =
                (rxHeapBlockHeader *)((RwUInt8 *)attach2SuperBlock->start + attach2SuperBlock->size) - 1;

            blockHdrAttach2->next = blockHdrBeg;
            blockHdrBeg->prev = blockHdrAttach2;
        }

        return TRUE;
    }

    return FALSE;
}

/* __forceinline in the non-matching build only: RxHeapRealloc's draft would otherwise keep a call to
 * HeapSuperBlockCreate, which the original always inlines and has no label for (docs/decompiling.md, #373's helpers) */
static
#ifdef NONMATCHING
__forceinline
#endif
rxHeapBlockHeader *HeapGrow(RxHeap *heap, RwUInt32 toServiceAllocation)
{
    RwChar string[256];
    RwUInt32 superBlockSize;
    rxHeapSuperBlockDescriptor *superBlock;

    superBlockSize = toServiceAllocation + 3 * sizeof(rxHeapBlockHeader);

    if (superBlockSize < heap->superBlockSize)
    {
        superBlockSize = heap->superBlockSize;
    }

    superBlock = HeapSuperBlockCreate(superBlockSize);

    if (superBlock != NULL)
    {
        if (HeapSuperBlockReset(superBlock, heap->head, heap))
        {
            superBlock->next = heap->head;
            heap->head = superBlock;

            {
                RwUInt32 newSize = 0;
                rxHeapSuperBlockDescriptor *tempSuperBlock;

                for (tempSuperBlock = heap->head; tempSuperBlock != NULL; tempSuperBlock = tempSuperBlock->next)
                {
                    newSize += tempSuperBlock->size;
                }

                /* a debug message: nothing reads it in this build */
                rwsprintf(string, "Heap resized from %d to %d bytes", newSize - superBlockSize, newSize);
            }

            return (rxHeapBlockHeader *)superBlock->start + 1;
        }

        HeapSuperBlockDestroy(superBlock);
    }

    return NULL;
}

static void *HeapAllocFrom(RxHeap *heap, rxHeapFreeBlock *freeEntry, RwUInt32 size)
{
    RwUInt32 delta = freeEntry->size - size;

    if (delta < 256)
    {
        rxHeapBlockHeader *blockHdr = freeEntry->ptr;

        HeapFreeBlocksDeleteEntry(heap, freeEntry);
        blockHdr->freeEntry = NULL;

        return blockHdr + 1;
    }
    else
    {
        rxHeapBlockHeader *blockHdr = freeEntry->ptr;
        rxHeapBlockHeader *newBlock = (rxHeapBlockHeader *)((RwUInt8 *)(blockHdr + 1) + size);

        newBlock->size = delta - sizeof(rxHeapBlockHeader);
        newBlock->prev = blockHdr;
        newBlock->next = blockHdr->next;
        newBlock->freeEntry = freeEntry;

        blockHdr->size = size;
        blockHdr->next = newBlock;

        if (newBlock->next != NULL)
        {
            newBlock->next->prev = newBlock;
        }

        freeEntry->ptr = newBlock;
        freeEntry->size = newBlock->size;

        blockHdr->freeEntry = NULL;

        return blockHdr + 1;
    }
}

#ifdef NONMATCHING
/* only RxHeapRealloc's draft uses these; __forceinline as the SDK's object inlines them and cl 13 doesn't by itself */
static __forceinline void *HeapReallocLarger(RxHeap *heap, void *block, RwUInt32 newSize, rxHeapBlockHeader *blockHdr, RwInt32 delta)
{
    if (blockHdr->next != NULL && blockHdr->next->freeEntry != NULL &&
        blockHdr->next->size + sizeof(rxHeapBlockHeader) >= (RwUInt32)delta)
    {
        RwUInt32 newBlockSize = blockHdr->size + blockHdr->next->size + sizeof(rxHeapBlockHeader);
        RwUInt32 xs = newBlockSize - newSize;

        if (xs < 256)
        {
            HeapFreeBlocksDeleteEntry(heap, blockHdr->next->freeEntry);

            blockHdr->size = newBlockSize;
            blockHdr->next = blockHdr->next->next;

            if (blockHdr->next != NULL)
            {
                blockHdr->next->prev = blockHdr;
            }
        }
        else
        {
            rxHeapBlockHeader *shiftedPartition = (rxHeapBlockHeader *)((RwUInt8 *)block + newSize);

            shiftedPartition->freeEntry = blockHdr->next->freeEntry;
            shiftedPartition->size = blockHdr->next->size - delta;
            shiftedPartition->prev = blockHdr;
            shiftedPartition->next = blockHdr->next->next;

            if (shiftedPartition->next != NULL)
            {
                shiftedPartition->next->prev = shiftedPartition;
            }

            blockHdr->size = newSize;
            blockHdr->next = shiftedPartition;

            shiftedPartition->freeEntry->ptr = shiftedPartition;
            shiftedPartition->freeEntry->size = shiftedPartition->size;
        }

        return block;
    }
    else
    {
        void *newBlock = RxHeapAlloc(heap, newSize);

        if (newBlock != NULL)
        {
            memcpy(newBlock, block, blockHdr->size);

            RxHeapFree(heap, block);

            return newBlock;
        }

        RWERRORCORE((E_RW_NOMEM, newSize));
        return NULL;
    }
}

static __forceinline void *HeapReallocSmaller(RxHeap *heap, void *block, RwUInt32 newSize, rxHeapBlockHeader *blockHdr, RwInt32 delta)
{
    if (-delta >= 256)
    {
        rxHeapFreeBlock *freeEntry = HeapFreeBlocksNewEntry(heap);

        if (freeEntry != NULL)
        {
            rxHeapBlockHeader *newBlock = (rxHeapBlockHeader *)((RwUInt8 *)block + newSize);

            newBlock->size = -delta - sizeof(rxHeapBlockHeader);
            newBlock->prev = blockHdr;
            newBlock->next = blockHdr->next;
            newBlock->freeEntry = freeEntry;

            blockHdr->size = newSize;
            blockHdr->next = newBlock;

            if (newBlock->next != NULL)
            {
                newBlock->next->prev = newBlock;
            }

            freeEntry->ptr = newBlock;
            freeEntry->size = newBlock->size;
        }
    }

    return block;
}

static __forceinline void *HeapRealloc(RxHeap *heap, void *block, RwUInt32 newSize, RwBool allowCopy)
{
    void *result;
    rxHeapBlockHeader *blockHdr = (rxHeapBlockHeader *)block - 1;
    RwInt32 delta;

    newSize = (newSize + 31) & ~31;

    delta = newSize - blockHdr->size;

    if (delta > 0)
    {
        result = HeapReallocLarger(heap, block, newSize, blockHdr, delta);
    }
    else
    {
        result = HeapReallocSmaller(heap, block, newSize, blockHdr, delta);
    }

    return result;
}
#endif

void RxHeapFree(RxHeap *heap, void *block)
{
    rxHeapBlockHeader *blockHdr = (rxHeapBlockHeader *)block - 1;
    RwBool mergeBack;
    RwBool mergeFwd;

    mergeBack = (blockHdr->prev != NULL) && (blockHdr->prev->freeEntry != NULL);

    mergeFwd = (blockHdr->next != NULL) && (blockHdr->next->freeEntry != NULL);

    if (mergeBack)
    {
        if (mergeFwd)
        {
            HeapFreeBlocksDeleteEntry(heap, blockHdr->next->freeEntry);

            blockHdr->prev->size += blockHdr->size + blockHdr->next->size + 2 * sizeof(rxHeapBlockHeader);

            blockHdr->prev->freeEntry->size = blockHdr->prev->size;
            blockHdr->prev->next = blockHdr->next->next;
            if (blockHdr->next->next != NULL)
            {
                blockHdr->next->next->prev = blockHdr->prev;
            }
        }
        else
        {
            blockHdr->prev->size += blockHdr->size + sizeof(rxHeapBlockHeader);

            blockHdr->prev->freeEntry->size = blockHdr->prev->size;
            blockHdr->prev->next = blockHdr->next;
            if (blockHdr->next != NULL)
            {
                blockHdr->next->prev = blockHdr->prev;
            }
        }
    }
    else if (mergeFwd)
    {
        blockHdr->size += blockHdr->next->size + sizeof(rxHeapBlockHeader);
        blockHdr->freeEntry = blockHdr->next->freeEntry;
        blockHdr->next->freeEntry->ptr = blockHdr;
        blockHdr->next->freeEntry->size = blockHdr->size;
        blockHdr->next = blockHdr->next->next;
        if (blockHdr->next != NULL)
        {
            blockHdr->next->prev = blockHdr;
        }
    }
    else
    {
        rxHeapFreeBlock *freeEntry = HeapFreeBlocksNewEntry(heap);

        if (freeEntry != NULL)
        {
            freeEntry->ptr = blockHdr;
            freeEntry->size = blockHdr->size;

            blockHdr->freeEntry = freeEntry;
        }
    }
}

void *RxHeapAlloc(RxHeap *heap, RwUInt32 size)
{
    size = (size + 31) & ~31;

    {
        /* searches the free blocks newest first; original bug: with none left (entriesUsed 0), it starts at
           freeBlocks[-1] and n wraps */
        RwUInt32 n = heap->entriesUsed;
        rxHeapFreeBlock *freeEntry = &heap->freeBlocks[n - 1];

        do
        {
            if (freeEntry->size >= size)
            {
                heap->dirty = TRUE;
                return HeapAllocFrom(heap, freeEntry, size);
            }

            freeEntry--;
        } while (--n);

        {
            rxHeapBlockHeader *blockHdr = HeapGrow(heap, size);

            if (blockHdr != NULL)
            {
                heap->dirty = TRUE;
                return HeapAllocFrom(heap, blockHdr->freeEntry, size);
            }
        }
    }

    RWERRORCORE((E_RW_NOMEM, size));
    return NULL;
}

#ifdef NONMATCHING
/* Draft: with HeapRealloc, HeapReallocLarger and HeapReallocSmaller inlined it's the right code in other registers:
 * the original keeps block in ebp only at first and reloads it from the stack to return it, uses ecx for delta and ebx
 * for the merged size, and loads newSize through eax with a lea (as RxHeapFree does). The SDK's p2heap.obj (48 build
 * 9044) has the game's bytes. HeapFreeBlocksDeleteEntry is also called rather than inlined here unless it's
 * __forceinline.
 * Under VC6 (322 instructions of 306 off by nd.py): VC6 inlines the three helpers and HeapFreeBlocksDeleteEntry as
 * plain statics, but also inlines RxHeapAlloc, which the original calls (and with it HeapGrow, __forceinline here). One
 * more statement in RxHeapAlloc's body (a dead `heap = heap + 0;` as a probe) stops that and, with the helpers plain,
 * leaves 82 of 176 off: the original's RxHeapAlloc is likely written a little bigger
 * (docs/symptoms/2026-11-12-0018-*). Plain helpers without that leave calls to HeapGrow or HeapSuperBlockCreate, which
 * the original has no labels for, so the non-matching build doesn't link; they stay __forceinline. */
void *RxHeapRealloc(RxHeap *heap, void *block, RwUInt32 newSize, RwBool allowCopy)
{
    void *result;

    result = HeapRealloc(heap, block, newSize, allowCopy);

    return result;
}
#endif

RwBool _rxHeapReset(RxHeap *heap)
{
    rxHeapSuperBlockDescriptor *prev;
    rxHeapSuperBlockDescriptor *iter;

    prev = NULL;

    heap->entriesUsed = 0;

    for (iter = heap->head->next; iter != NULL; iter = iter->next)
    {
        if (!HeapSuperBlockReset(iter, prev, heap))
        {
            return FALSE;
        }

        if (prev == NULL)
        {
            heap->headBlock = (rxHeapBlockHeader *)iter->start;
        }

        prev = iter;
    }

    iter = heap->head;

    if (!HeapSuperBlockReset(iter, prev, heap))
    {
        return FALSE;
    }

    if (prev == NULL)
    {
        heap->headBlock = (rxHeapBlockHeader *)iter->start;
    }

    heap->dirty = FALSE;

    return TRUE;
}

void RxHeapDestroy(RxHeap *heap)
{
    if (heap != NULL)
    {
        rxHeapSuperBlockDescriptor *superBlock;

        if (heap->freeBlocks != NULL)
        {
            RwFree(heap->freeBlocks);
            heap->freeBlocks = NULL;
        }

        superBlock = heap->head;

        while (superBlock != NULL)
        {
            rxHeapSuperBlockDescriptor *const next = superBlock->next;

            HeapSuperBlockDestroy(superBlock);
            superBlock = next;
        }

        RwFree(heap);
    }
}

RxHeap *RxHeapCreate(RwUInt32 size)
{
    RxHeap *heap;

    if (size < 1024)
    {
        size = 1024;
    }

    heap = (RxHeap *)RwMalloc(sizeof(RxHeap), rwMEMHINTDUR_GLOBAL | rwID_PIPEMODULE);

    if (heap != NULL)
    {
        rxHeapSuperBlockDescriptor *superBlock;

        size = (size + 31) & ~31;

        /* three block headers (HeapSuperBlockReset's begin, principal and end) and the smallest allocation */
        if (size < 3 * sizeof(rxHeapBlockHeader) + 32)
        {
            size = 3 * sizeof(rxHeapBlockHeader) + 32;
        }

        superBlock = HeapSuperBlockCreate(size);

        if (superBlock != NULL)
        {
            heap->superBlockSize = size;
            heap->head = superBlock;

            heap->freeBlocks = NULL;
            heap->entriesAlloced = 0;

            heap->dirty = TRUE;

            if (_rxHeapReset(heap))
            {
                return heap;
            }

            HeapSuperBlockDestroy(superBlock);
        }

        RwFree(heap);
    }

    return NULL;
}
