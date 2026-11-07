#include "resmem.h"

#include <string.h>

enum rwResHeapBlockFlags
{
    rwRESHEAP_BLOCKUSED = 1,
    rwRESHEAPFLAGFORCEENUMSIZEINT = 2147483647,
};

typedef enum rwResHeapBlockFlags rwResHeapBlockFlags;

typedef struct rwResHeapBlockHeader rwResHeapBlockHeader;

typedef struct rwResHeapHeader rwResHeapHeader;

struct rwResHeapHeader
{
    rwResHeapBlockHeader *firstBlock;
    rwResHeapBlockHeader *firstFreeBlock;
};

struct rwResHeapBlockHeader
{
    rwResHeapHeader *heap;
    rwResHeapBlockHeader *next;
    rwResHeapBlockHeader *prev;
    RwUInt32 size;
    rwResHeapBlockFlags flags;
    RwUInt32 pad[3];
};

/* FAKEMATCH (#821): the tests for a free block are `~flags & rwRESHEAP_BLOCKUSED` where Android has
 * `!(flags & rwRESHEAP_BLOCKUSED)`: the original's `mov; not; test dl, 1` comes only from that, as cl makes
 * `!(x & 1)` a `test byte ptr [x], 1` */

/* FAKEMATCH (#821): splitBlock is static in Android and in the SDK's resmem.obj, which calls it with its arguments
 * pushed and never inlines it. cl inlines it into _rwResHeapAlloc and _rwResHeapRealloc at /d2inlS100, and as a static
 * it gets a register convention of its own, so it's external and kept out of line with auto_inline(off). */
#pragma auto_inline(off)
void splitBlock(rwResHeapBlockHeader *block, RwUInt32 size)
{
    rwResHeapBlockHeader *newBlock = (rwResHeapBlockHeader *)((RwUInt8 *)block + size + sizeof(rwResHeapBlockHeader));

    if (block->next && (~block->next->flags & rwRESHEAP_BLOCKUSED))
    {
        newBlock->next = block->next->next;
        newBlock->size = block->size - size + block->next->size;
    }
    else
    {
        newBlock->next = block->next;
        newBlock->size = block->size - size - sizeof(rwResHeapBlockHeader);
    }

    block->next = newBlock;
    newBlock->flags = (rwResHeapBlockFlags)0;
    newBlock->prev = block;

    if (newBlock->next)
    {
        newBlock->next->prev = newBlock;
    }

    block->size = size;
    newBlock->heap = block->heap;
}
#pragma auto_inline(on)

RwBool _rwResHeapInit(void *resHeap, RwUInt32 size)
{
    rwResHeapHeader *heapInfo = (rwResHeapHeader *)resHeap;
    rwResHeapBlockHeader *firstBlock;
    RwInt32 blockSize;
    RwUInt32 start = ((RwUInt32)resHeap + sizeof(rwResHeapHeader) + 31) & ~31;
    RwUInt32 end = ((RwUInt32)resHeap + size) & ~31;

    blockSize = end - start - sizeof(rwResHeapBlockHeader);

    if (blockSize < 32)
    {
        return FALSE;
    }

    firstBlock = (rwResHeapBlockHeader *)start;
    firstBlock->heap = heapInfo;
    firstBlock->next = NULL;
    firstBlock->prev = NULL;
    firstBlock->flags = (rwResHeapBlockFlags)0;
    firstBlock->size = blockSize;

    heapInfo->firstBlock = firstBlock;
    heapInfo->firstFreeBlock = firstBlock;

    return TRUE;
}

RwBool _rwResHeapClose(void *resHeap)
{
    return TRUE;
}

void _rwResHeapFree(void *memory)
{
    rwResHeapBlockHeader *block = (rwResHeapBlockHeader *)memory - 1;
    rwResHeapBlockHeader *prevBlock = block->prev;
    rwResHeapBlockHeader *nextBlock = block->next;

    block->flags = (rwResHeapBlockFlags)0;

    if (!block->heap->firstFreeBlock || block < block->heap->firstFreeBlock)
    {
        block->heap->firstFreeBlock = block;
    }

    if (prevBlock && (~prevBlock->flags & rwRESHEAP_BLOCKUSED))
    {
        prevBlock->next = nextBlock;

        if (nextBlock)
        {
            nextBlock->prev = prevBlock;
        }

        prevBlock->size += block->size + sizeof(rwResHeapBlockHeader);
        block = prevBlock;
    }

    if (nextBlock && (~nextBlock->flags & rwRESHEAP_BLOCKUSED))
    {
        block->next = nextBlock->next;

        if (nextBlock->next)
        {
            nextBlock->next->prev = block;
        }

        block->size += nextBlock->size + sizeof(rwResHeapBlockHeader);
    }
}

#ifdef NONMATCHING
/* Draft: everything but the first two instructions matches. The original (and the SDK's resmem.obj, stamped 48 build
 * 9044) loads size into eax and takes `lea ecx, [eax + 0x1f]`; cl loads it straight into ecx and adds. A local for the
 * rounded size, rounding after the loop's set-up, `size += 31; size &= ~31;` and `& 0xFFFFFFE0` didn't change it.
 * p2define.c's StalacTiteAlloc and StalacMiteAlloc are drafts for the same load. */
void *_rwResHeapAlloc(void *resHeap, RwUInt32 size)
{
    rwResHeapHeader *heapInfo = (rwResHeapHeader *)resHeap;
    rwResHeapBlockHeader *curBlock, *targetBlock;

    size = (size + 31) & ~31;

    targetBlock = NULL;
    curBlock = heapInfo->firstFreeBlock;

    while (curBlock && !targetBlock)
    {
        if ((~curBlock->flags & rwRESHEAP_BLOCKUSED) && curBlock->size >= size)
        {
            targetBlock = curBlock;
        }

        curBlock = curBlock->next;
    }

    if (!targetBlock)
    {
        return NULL;
    }

    if (targetBlock->size > size + 64)
    {
        splitBlock(targetBlock, size);
    }

    if (targetBlock == heapInfo->firstFreeBlock)
    {
        do
        {
            heapInfo->firstFreeBlock = heapInfo->firstFreeBlock->next;
        } while (heapInfo->firstFreeBlock && (heapInfo->firstFreeBlock->flags & rwRESHEAP_BLOCKUSED));
    }

    targetBlock->flags = rwRESHEAP_BLOCKUSED;

    return targetBlock + 1;
}
#endif

void *_rwResHeapCalloc(void *resHeap, RwUInt32 num, RwUInt32 size)
{
    void *mem = _rwResHeapAlloc(resHeap, num * size);

    if (mem)
    {
        memset(mem, 0, num * size);
    }

    return mem;
}

#ifdef NONMATCHING
/* Draft: the code is the original's, but the original (and the SDK's resmem.obj, stamped 48 build 9044) pushes ebp on
 * entry, where cl pushes it only on the paths that use it, and it takes the rounded size with `lea edx, [eax + 0x1f]`
 * as _rwResHeapAlloc does. That compiler's prologues (docs/symptoms/*saves-registers-and-returns-differently*). */
void *_rwResHeapRealloc(void *memory, RwUInt32 size)
{
    rwResHeapBlockHeader *block = (rwResHeapBlockHeader *)memory - 1;

    size = (size + 31) & ~31;

    if (size <= block->size)
    {
        if (block->size > size + 64)
        {
            rwResHeapHeader *heap = block->heap;

            splitBlock(block, size);

            if (!heap->firstFreeBlock || block->next < heap->firstFreeBlock)
            {
                heap->firstFreeBlock = block->next;
            }
        }
    }
    else
    {
        RwUInt32 sizeAfter;
        RwUInt32 sizeNeeded;

        sizeNeeded = size - block->size;
        sizeAfter = 0;

        if (block->next && (~block->next->flags & rwRESHEAP_BLOCKUSED))
        {
            sizeAfter = block->next->size + sizeof(rwResHeapBlockHeader);
        }

        if (sizeAfter >= sizeNeeded)
        {
            rwResHeapHeader *heap = block->heap;

            if (sizeNeeded + 64 >= sizeAfter)
            {
                if (block->next == heap->firstFreeBlock)
                {
                    do
                    {
                        heap->firstFreeBlock = heap->firstFreeBlock->next;
                    } while (heap->firstFreeBlock && (heap->firstFreeBlock->flags & rwRESHEAP_BLOCKUSED));
                }

                block->next = block->next->next;

                if (block->next)
                {
                    block->next->prev = block;
                }

                block->size += sizeAfter;
            }
            else
            {
                rwResHeapBlockHeader *newBlock;

                newBlock = (rwResHeapBlockHeader *)((RwUInt8 *)memory + size);

                newBlock->next = block->next->next;
                newBlock->prev = block;
                newBlock->size = sizeAfter - sizeNeeded - sizeof(rwResHeapBlockHeader);
                newBlock->heap = block->heap;
                newBlock->flags = (rwResHeapBlockFlags)0;

                if (block->next == heap->firstFreeBlock)
                {
                    heap->firstFreeBlock = newBlock;
                }

                block->next = newBlock;

                if (newBlock->next)
                {
                    newBlock->next->prev = newBlock;
                }

                block->size = size;
            }

            return memory;
        }
        else
        {
            void *newMem = _rwResHeapAlloc(block->heap, size);

            if (newMem)
            {
                RwUInt32 numWords = block->size >> 2;
                RwUInt32 *src = (RwUInt32 *)memory;
                RwUInt32 *dst = (RwUInt32 *)newMem;

                while (numWords--)
                {
                    *dst++ = *src++;
                }

                _rwResHeapFree(memory);
            }

            return newMem;
        }
    }

    return memory;
}
#endif

RwBool _rwResHeapGetStats(void *resHeap, RwUInt32 *totalAllocated, RwUInt32 *totalFree, RwUInt32 *largestAllocated,
                          RwUInt32 *largestFree, RwUInt32 *smallestAllocated, RwUInt32 *smallestFree)
{
    rwResHeapHeader *heapInfo = (rwResHeapHeader *)resHeap;
    rwResHeapBlockHeader *curBlock;

    *totalAllocated = 0;
    *totalFree = 0;
    *largestAllocated = 0;
    *largestFree = 0;
    *smallestAllocated = 0xFFFFFFFF;
    *smallestFree = 0xFFFFFFFF;

    curBlock = heapInfo->firstBlock;

    while (curBlock)
    {
        if (curBlock->flags & rwRESHEAP_BLOCKUSED)
        {
            *totalAllocated += curBlock->size;

            if (curBlock->size < *smallestAllocated)
            {
                *smallestAllocated = curBlock->size;
            }

            if (curBlock->size > *largestAllocated)
            {
                *largestAllocated = curBlock->size;
            }
        }
        else
        {
            *totalFree += curBlock->size;

            if (curBlock->size < *smallestFree)
            {
                *smallestFree = curBlock->size;
            }

            if (curBlock->size > *largestFree)
            {
                *largestFree = curBlock->size;
            }
        }

        curBlock = curBlock->next;
    }

    return TRUE;
}
