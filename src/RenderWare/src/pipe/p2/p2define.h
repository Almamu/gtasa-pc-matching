#pragma once

#include <rwcore.h>

/* Android's p2define.h, as far as this file's functions need it. The functions themselves are declared in rwcore.h,
 * but for the three below. */

typedef struct P2MemoryLimits P2MemoryLimits;

struct P2MemoryLimits
{
    RwUInt8 *StalacTiteBase;
    RwUInt8 *StalacMiteBase;
};

/* Android's names, not RenderWare's (the macros aren't in the DWARF): the unlock's scratch allocations, and
 * _NodeClone's block parts, are rounded up to a pointer's size */
#define rxSTALACUNIT sizeof(void *)
#define rxSTALACMASK (rxSTALACUNIT - 1)
#define rxP2ALIGN(_size) (((_size) + rxSTALACMASK) & ~rxSTALACMASK)

/* functions (defined in p2define.c) */
void *StalacTiteAlloc(RwUInt32 size);
void *StalacMiteAlloc(RwUInt32 size);
RwUInt32 PipelineCalcNumUniqueClusters(RxPipeline *pipeline);
