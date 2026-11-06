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

/* defined in bacamera.c (only declared there, as the asm's copy is the one linked) */
extern RwPluginRegistry cameraTKList;
