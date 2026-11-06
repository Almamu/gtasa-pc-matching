#include <rwcore.h>

#include <string.h>

#include "../../plcore/baerr.h"

/* FAKEMATCH (#404): HeapFreeBlocksNewEntry, HeapSuperBlockReset and HeapAllocFrom are static in Android (and in the
 * SDK's p2heap.obj); the tools can't handle static here yet */
rxHeapFreeBlock *HeapFreeBlocksNewEntry(RxHeap *heap);
RwBool HeapSuperBlockReset(rxHeapSuperBlockDescriptor *superBlock, rxHeapSuperBlockDescriptor *attach2SuperBlock,
                           RxHeap *heap);
void *HeapAllocFrom(RxHeap *heap, rxHeapFreeBlock *freeEntry, RwUInt32 size);

#ifdef NONMATCHING
/* Draft: the code is the original's, but heap and freeBlocks swap registers (esi and edi here, edi and esi in the
 * original). The SDK's p2heap.obj (48 build 9044) has the game's bytes; changing the declarations, the loop, the tests'
 * order or the returns didn't move cl 13's choice. */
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

/* FAKEMATCH (#441): cl 13 inlines it into HeapAllocFrom by itself, but not into RxHeapRealloc's draft, where a call to
 * a static function doesn't link (#404); the original inlines it everywhere */
static __forceinline void HeapFreeBlocksDeleteEntry(RxHeap *heap, rxHeapFreeBlock *freeEntry)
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

RwBool HeapSuperBlockReset(rxHeapSuperBlockDescriptor *superBlock, rxHeapSuperBlockDescriptor *attach2SuperBlock,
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

#if 0 /* a draft (NONMATCHING) that can't be recorded yet: see the comment on RxHeapFree */
/* only RxHeapAlloc's draft uses it; __forceinline as the SDK's object inlines it and cl 13 doesn't by itself */
static __forceinline rxHeapBlockHeader *HeapGrow(RxHeap *heap, RwUInt32 toServiceAllocation)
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
#endif

void *HeapAllocFrom(RxHeap *heap, rxHeapFreeBlock *freeEntry, RwUInt32 size)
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

#if 0 /* a draft (NONMATCHING) that can't be recorded yet: see the comment on RxHeapFree */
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

#if 0 /* a draft (NONMATCHING) that can't be recorded yet: see the comment on RxHeapFree */
/* Draft: everything but the first instructions matches. The original loads block into eax and makes blockHdr with
 * lea esi, [eax - 20h], reading prev through eax; cl 13 loads it into esi and adds -20h, a byte shorter. The SDK's
 * p2heap.obj (48 build 9044) has the game's bytes, so it looks like that compiler's choice, not the source's.
 * Not recorded with --draft, nor are RxHeapAlloc and RxHeapRealloc: their bytes are laid out differently, so try-func.py
 * reads the original's call targets at the wrong places, and with --all those wrong targets for HeapFreeBlocksNewEntry,
 * HeapSuperBlockReset or _rwerror are then held against the functions that match ("goes to ..., and to ... from another
 * function"). Unrecorded, they can't be under NONMATCHING either, as RxHeapAlloc and RxHeapRealloc would then be defined
 * twice in the non-matching build, here and in their asm. So the three drafts and the helpers only they use are #if 0. */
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
#endif

#if 0 /* a draft (NONMATCHING) that can't be recorded yet: see the comment on RxHeapFree */
/* Draft: with HeapGrow inlined it's the right code, but laid out differently. The original saves all four registers
 * on entry and puts HeapGrow's success path (the test of blockHdr and the second HeapAllocFrom) after the error, reached
 * by a jmp; cl 13 saves ebx and esi only once the search has failed and keeps that path in line. Some temporaries are
 * in other registers too. The SDK's p2heap.obj (48 build 9044) has the game's bytes.
 * Not recorded, as RxHeapFree's comment says. */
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
#endif

#if 0 /* a draft (NONMATCHING) that can't be recorded yet: see the comment on RxHeapFree */
/* Draft: with HeapRealloc, HeapReallocLarger and HeapReallocSmaller inlined it's the right code in other registers:
 * the original keeps block in ebp only at first and reloads it from the stack to return it, uses ecx for delta and ebx
 * for the merged size, and loads newSize through eax with a lea (as RxHeapFree does). The SDK's p2heap.obj (48 build
 * 9044) has the game's bytes. HeapFreeBlocksDeleteEntry is also called rather than inlined here unless it's
 * __forceinline.
 * Not recorded, as RxHeapFree's comment says. */
void *RxHeapRealloc(RxHeap *heap, void *block, RwUInt32 newSize, RwBool allowCopy)
{
    void *result;

    result = HeapRealloc(heap, block, newSize, allowCopy);

    return result;
}
#endif

/* FAKEMATCH (#441): RxHeapCreate has it inlined in the original, and cl 13 only inlines it with __forceinline */
__forceinline RwBool _rxHeapReset(RxHeap *heap)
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
