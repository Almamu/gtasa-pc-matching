#include <rwcore.h>

#include <string.h>

#include "../../plcore/baerr.h"

/* Static, as in Android and the SDK's p2heap.obj. HeapFreeBlocksNewEntry is a draft, compiled in the matching build
 * too, though not linked, and the matched callers reach the asm's copy through an alias (#458) */
static rxHeapFreeBlock *HeapFreeBlocksNewEntry(RxHeap *heap);
static RwBool HeapSuperBlockReset(rxHeapSuperBlockDescriptor *superBlock, rxHeapSuperBlockDescriptor *attach2SuperBlock,
                           RxHeap *heap);
static void *HeapAllocFrom(RxHeap *heap, rxHeapFreeBlock *freeEntry, RwUInt32 size);

/* A draft, compiled in the matching build too (see the declarations above) */
/* (sdkreg, 2026-11-13) rwcore.lib's p2heap.obj has the same FPO record but for the prologue: 10 bytes against our 6,
   as its heap load (`mov esi, [esp + 14h]`) comes before `push edi`, VC6 pushing a register just before its first
   use; the same swap seen from the other side. The SDK object's rcsid string at the top (before or after the
   includes) changes nothing. */
/* (m1s1, 2026-11-13) VC6 also allocates before it merges copies: `heap->freeBlocks = freeBlocks;` at the end of the
   fix-up's `if` and again in a new `else` adds a block (weight 2) to both ranges (heap 65, freeBlocks 69) and the code
   is the same 23 bytes off. A probe store of heap in the realloc block's head (77/57), the loop (83/63) or the final
   index (69/65) gives heap the lead; a copy of the final NULL test in each arm of the size test isn't merged (0xb9
   against 0xb0), and six spellings of the final index change nothing */
/* (tri4, 2026-11-13, VC6 allocator log, block by block) heap minus freeBlocks: entry block (weight 5) +20, realloc
   block (5) -20, error arm (2) +8, the fix-up's pre-header (4: entriesUsed, its copy, iter, freeBlocks) -12, the final
   NULL test (2, heap only live) -6, the final index (4) +8, the last return (1) -2: -4 in all (61 against 65). One
   range more in the entry block, or one fewer in the realloc block (its five: the realloc result, entriesAlloced + 32,
   freeBlocks, the constant 0, heap), makes it a tie, which heap wins on its lower order (10 against 13). Not found: the
   form that adds or drops that range with the same code */
/* (al1, 2026-11-12) The logging VC6 (#2047): freeBlocks (prio 65, order 13) is coloured before heap (61, order 10) and
   takes esi; the original's pairing needs heap first, 4 more (a tie goes to heap's lower order). heap's lead is in the
   entry block (weight 5, 6 refs against 2) and the error arm (weight 2, 6 against 2); freeBlocks' in the realloc block
   (weight 5, 6 refs against 2). `!freeBlocks` for either NULL test, `entriesUsed != 0` or bare for the counter tests and
   the size test turned round leave every number as it is; Android's `return &freeBlocks[...]` / `return NULL` (or a
   `return NULL` in the error arm) give heap 47-51 and freeBlocks 51-65, so the order stays (138-150 bytes). */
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
static rxHeapFreeBlock *HeapFreeBlocksNewEntry(RxHeap *heap)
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

static rxHeapBlockHeader *HeapGrow(RxHeap *heap, RwUInt32 toServiceAllocation)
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

/* RxHeapRealloc's helpers, which the SDK's object has inlined into it: plain statics, VC6 inlines them itself */
static void *HeapReallocLarger(RxHeap *heap, void *block, RwUInt32 newSize, rxHeapBlockHeader *blockHdr, RwInt32 delta)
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
            rxHeapBlockHeader *shiftedPartition = (rxHeapBlockHeader *)((RwUInt8 *)(blockHdr + 1) + newSize);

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

static void *HeapReallocSmaller(RxHeap *heap, void *block, RwUInt32 newSize, rxHeapBlockHeader *blockHdr, RwInt32 delta)
{
    delta = -delta;

    if (delta >= 256)
    {
        rxHeapFreeBlock *freeEntry = HeapFreeBlocksNewEntry(heap);

        if (freeEntry != NULL)
        {
            rxHeapBlockHeader *newBlock = (rxHeapBlockHeader *)((RwUInt8 *)(blockHdr + 1) + newSize);

            newBlock->size = delta - sizeof(rxHeapBlockHeader);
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

static void *HeapRealloc(RxHeap *heap, void *block, RwUInt32 newSize, RwBool allowCopy)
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

/* The count is tested as --n != 0: VC6's /Ob2 weighs the explicit compare, and with it RxHeapAlloc is big enough that
 * RxHeapRealloc calls it, as the original does (Android's bare --n is inlined there, #1967) */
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
        } while (--n != 0);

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

/* The SDK's p2heap.obj (48 build 9044) has the game's bytes. It calls RxHeapAlloc, which VC6 inlines here unless its
 * body is a little bigger than Android's (RxHeapAlloc's --n != 0); it builds the shrunk or shifted part from
 * blockHdr + 1, as HeapAllocFrom does, and HeapReallocSmaller negates delta once, where Android writes -delta twice
 * (VC6 then folds the size to 0xffffffe0 - delta) */
void *RxHeapRealloc(RxHeap *heap, void *block, RwUInt32 newSize, RwBool allowCopy)
{
    void *result;

    result = HeapRealloc(heap, block, newSize, allowCopy);

    return result;
}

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
