#include "bacamera.h"

#define RWCAMERAGLOBAL(var) (RWPLUGINOFFSET(rwCameraGlobals, RwEngineInstance, cameraModule.globalsOffset)->var)

/* Only declared, as a C definition has the asm label's own name and the build would have two of it. Android has
 * cameraTKList = {sizeof(RwCamera), sizeof(RwCamera), 0, 0, NULL, NULL}, _rwCameraFreeListBlockSize = 4 and
 * _rwCameraFreeListPreallocBlocks = 1; the asm has {0x184, 0x184, 0, 0, NULL, NULL}, 4 and 1. */
extern RwPluginRegistry cameraTKList;

/* FAKEMATCH (#404): _rwCameraFreeListBlockSize, _rwCameraFreeListPreallocBlocks, _rwCameraFreeList and cameraModule are
 * static in Android; the tools can't handle static here yet */
extern RwInt32 _rwCameraFreeListBlockSize;
extern RwInt32 _rwCameraFreeListPreallocBlocks;
RwFreeList _rwCameraFreeList;

RwModuleInfo cameraModule;

void *_rwCameraClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (RWCAMERAGLOBAL(cameraFreeList))
    {
        RwFreeListDestroy(RWCAMERAGLOBAL(cameraFreeList));
        RWCAMERAGLOBAL(cameraFreeList) = NULL;
    }

    cameraModule.numInstances--;

    return instance;
}

void RwCameraSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rwCameraFreeListBlockSize = blockSize;
    _rwCameraFreeListPreallocBlocks = numBlocksToPrealloc;
}

void *_rwCameraOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    cameraModule.globalsOffset = offset;

    RWCAMERAGLOBAL(cameraFreeList) =
        RwFreeListCreateAndPreallocateSpace(cameraTKList.sizeOfStruct, _rwCameraFreeListBlockSize, sizeof(RwUInt32),
                                            _rwCameraFreeListPreallocBlocks, &_rwCameraFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_CAMERA);
    if (!RWCAMERAGLOBAL(cameraFreeList))
    {
        return NULL;
    }

    cameraModule.numInstances++;

    return instance;
}
