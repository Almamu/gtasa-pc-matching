#pragma once

#include <rwcore.h>

typedef struct rwCameraGlobals rwCameraGlobals;

struct rwCameraGlobals
{
    RwFreeList *cameraFreeList;
};

/* functions (defined in bacamera.c) */
void *_rwCameraClose(void *instance, RwInt32 offset, RwInt32 size);

void *_rwCameraOpen(void *instance, RwInt32 offset, RwInt32 size);
