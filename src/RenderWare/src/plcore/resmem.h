#pragma once

#include <rwcore.h>

/* functions (defined in resmem.c) */
RwBool _rwResHeapInit(void *resHeap, RwUInt32 size);

RwBool _rwResHeapClose(void *resHeap);

void _rwResHeapFree(void *memory);

void *_rwResHeapAlloc(void *resHeap, RwUInt32 size);
