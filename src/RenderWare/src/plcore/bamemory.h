#pragma once

#include <rwcore.h>

/* functions (defined in bamemory.c) */
void *_rwFreeListAllocReal(RwFreeList *freeList, RwUInt32 hint);
