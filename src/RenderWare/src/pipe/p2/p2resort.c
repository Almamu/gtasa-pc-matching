#include "p2resort.h"

#include <stddef.h>

#define KEY(_p) (*(RwUInt32 *)((_p) + elementKeyOffset))

#define SWAPELEMENTS(_a, _b, _size) \
    { \
        RwUInt8 *_l = (_a); \
        RwUInt8 *_r = (_b); \
        RwUInt32 _elementSize = (_size); \
\
        while (_elementSize >= sizeof(RwUInt32)) \
        { \
            RwUInt32 t0, t1; \
\
            t0 = *(RwUInt32 *)_l; \
            t1 = *(RwUInt32 *)_r; \
            *(RwUInt32 *)_r = t0; \
            *(RwUInt32 *)_l = t1; \
            _l += sizeof(RwUInt32); \
            _r += sizeof(RwUInt32); \
            _elementSize -= sizeof(RwUInt32); \
        } \
    }

static RwUInt32 _msbitpos(RwUInt32 un)
{
    if (un)
    {
        RwUInt32 pos = 0;

        while (un >>= 1)
        {
            pos++;
        }

        return pos;
    }

    return (RwUInt32)-1;
}

typedef struct tagStackEntry StackEntry;
struct tagStackEntry
{
    RwUInt8 *l;
    RwUInt8 *r;
    RwUInt32 bit;
};

#define PUSH(_l, _r, _bit) \
    { \
        stackptr->l = (_l); \
        stackptr->r = (_r); \
        stackptr->bit = (_bit); \
        stackptr++; \
    }

#define POP(_l, _r, _bit) \
    { \
        stackptr--; \
        (_bit) = stackptr->bit; \
        (_l) = stackptr->l; \
        (_r) = stackptr->r; \
    }

/* A radix exchange sort: each partition is split on one key bit, from the highest down, with an explicit stack of */
/* deferred partitions; partitions of 5 elements or fewer are left for the insertion sort that follows. */
static void _repartition(RwUInt8 *l, RwUInt8 *r, RwUInt32 elementSize, RwUInt32 elementKeyOffset,
                         RwUInt32 partitioningBit)
{
    StackEntry stack[32], *stackptr;

    stackptr = stack;
    PUSH(l, r, partitioningBit);

    do
    {
        POP(l, r, partitioningBit);

        {
            RwUInt8 *savel, *saver;

            savel = l;

            do
            {
                saver = r;

                do
                {
                    while (!(KEY(l) & partitioningBit))
                    {
                        l += elementSize;

                        if (l > r)
                        {
                            goto partitioned;
                        }
                    }

                    while (KEY(r) & partitioningBit)
                    {
                        r -= elementSize;

                        if (l > r)
                        {
                            goto partitioned;
                        }
                    }

                    SWAPELEMENTS(l, r, elementSize);

                    l += elementSize;
                    r -= elementSize;
                } while (l <= r);

            partitioned:
                if ((partitioningBit >>= 1) == 0)
                {
                    break;
                }

                {
                    RwUInt8 *defer_l = r + elementSize;
                    RwUInt8 *defer_r = saver;

                    if (defer_r >= defer_l + 5 * elementSize)
                    {
                        PUSH(defer_l, defer_r, partitioningBit);
                    }

                    r = l - elementSize;
                    l = savel;
                }
            } while (r >= savel + 5 * elementSize);
        }
    } while (stackptr != stack);
}

static void _insertionsort(RwUInt8 *elements, RwUInt32 numElements, RwUInt32 elementSize, RwUInt32 elementKeyOffset)
{
    while (elements += elementSize, --numElements)
    {
        RwUInt32 keyToPlace;
        RwUInt8 *p;

        keyToPlace = KEY(elements);

        p = elements;

        while (KEY(p - elementSize) > keyToPlace)
        {
            SWAPELEMENTS(p - elementSize, p, elementSize);
            p -= elementSize;
        }
    }
}

#ifdef NONMATCHING
/* (rw8) _msbitpos with one result local (-1 at its declaration, or set in each arm), or the zero case returned
   first: unchanged or worse (30 -> 32..37 instructions); adjacent statement swaps: none better */
/* Draft, 182 bytes under VC6 (#1832; 0x254 bytes against 0x260): with the cap on minKeyIndex written as 4 lowered to
 * numElements - 1 (232 bytes as numElements - 1 raised to 4), VC6 still keeps minKeyIndex in ecx and i in esi where
 * the original has eax and esi, and the inlined _repartition and _insertionsort differ in a few registers and in the
 * order of a base and an index. Android's >= 6 / >= 2 tests, the order of the declarations or of i's and minKey's
 * assignments didn't help. PC's _msbitpos returns -1 for 0, it sorts more than 5 elements (Android: 6 or more) and more
 * than 1, and the pop reads the bit first: those match. Also no better (nbix): a block-scoped counter for the min loop,
 * a for/while form of it, no key local, the min declarations reordered, the cap as ?: or if/else (232), the insertion
 * sort's swap through a local, the other way round or after the step; walking a pointer down in the min loop gives
 * 64 bytes (the original's size) but 32 instructions off against 29. */
void _rx_rxRadixExchangeSort(void *elements, RwUInt32 numElements, RwUInt32 elementSize, RwUInt32 elementKeyOffset,
                             RwUInt32 keyLo, RwUInt32 keyHi)
{
    if (elements == NULL || elementKeyOffset + sizeof(RwUInt32) > elementSize || keyLo >= keyHi)
    {
        /* Nothing here: the function has one return, at its end (the epilogue carries its line, column 5). */
    }
    else
    {
        if (numElements > 5)
        {
            _repartition((RwUInt8 *)elements, (RwUInt8 *)elements + (numElements - 1) * elementSize, elementSize,
                         elementKeyOffset, 1 << _msbitpos(keyHi));
        }

        if (numElements > 1)
        {
            RwUInt32 i;
            RwUInt32 minKeyIndex, minKey;

            minKeyIndex = 4;
            if (numElements - 1 < minKeyIndex)
            {
                minKeyIndex = numElements - 1;
            }

            minKey = KEY((RwUInt8 *)elements + minKeyIndex * elementSize);

            i = minKeyIndex - 1;

            do
            {
                RwUInt32 key;

                key = KEY((RwUInt8 *)elements + i * elementSize);

                if (key < minKey)
                {
                    minKey = key;
                    minKeyIndex = i;
                }
            } while (i--);

            if (minKeyIndex != 0)
            {
                SWAPELEMENTS((RwUInt8 *)elements, (RwUInt8 *)elements + minKeyIndex * elementSize, elementSize);
            }

            _insertionsort((RwUInt8 *)elements, numElements, elementSize, elementKeyOffset);
        }
    }

    return;
}
#endif

/* numElements <= 1, scan starting one element ahead and moved at the end of the inner loop, and the inner loop's
 * n != 0, where Android has < 2, the move first and n > 0 (#1920). Each is in the original's code, which VC6 keeps as
 * written: its cmp ebp, 1 / jbe is <= 1 (< 2 gives cmp 2 / jb), its je on the count is != 0 (> 0 gives jbe; Android's
 * DWARF column, 41, is the operator's either way), and it keeps elem + elementSize, the scan's start, in ebx across the
 * outer loop and reads minKey through it (Android's scan = elem, stepped first, is 135 bytes off) */
void _rxSelectionSort(void *elements, RwUInt32 numElements, RwUInt32 elementSize, RwUInt32 elementKeyOffset,
                      RwUInt32 keyLo, RwUInt32 keyHi)
{
    if (elements == NULL || elementKeyOffset + sizeof(RwUInt32) > elementSize || keyLo >= keyHi || numElements <= 1)
    {
        /* As in _rx_rxRadixExchangeSort: one return, at the end. */
    }
    else
    {
        RwUInt8 *elem = (RwUInt8 *)elements;

        do
        {
            RwUInt32 minKey = *(RwUInt32 *)(elem + elementKeyOffset);
            RwUInt8 *minKeyPtr = NULL;
            RwUInt8 *scan = elem + elementSize;
            RwUInt32 n;

            for (n = numElements - 1; n != 0; n--)
            {
                RwUInt32 key = *(RwUInt32 *)(scan + elementKeyOffset);

                if (key < minKey)
                {
                    minKey = key;
                    minKeyPtr = scan;
                }

                scan += elementSize;
            }

            if (minKeyPtr)
            {
                SWAPELEMENTS(minKeyPtr, elem, elementSize);
            }
        } while (elem += elementSize, --numElements);
    }

    return;
}
