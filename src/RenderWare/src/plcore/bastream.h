#pragma once

#include <rwcore.h>

/* RwStream, RwMemory and the public functions come from rwcore.h. These are Android's (bastream.h) */

typedef struct rwStreamGlobals rwStreamGlobals;

struct rwStreamGlobals
{
    RwFreeList *streamFreeList;
};

typedef union _rwvoidptr _rwvoidptr;

union _rwvoidptr
{
    const void *constvoidptr;
    void *voidptr;
};

/* functions (defined in bastream.c) */
void *_rwStreamModuleOpen(void *instance, RwInt32 offset, RwInt32 size);

void *_rwStreamModuleClose(void *instance, RwInt32 offset, RwInt32 size);
