#include <rwcore.h>
#include <rpworld.h>

#include <stddef.h>
#include <string.h>

#include "baclump.h"
#include "../src/pipe/p2/bapipe.h"

/* The atomic's rights to render, as the SDK's world/baclump.c (rpworld.lib's baclump.obj has the game's bytes) and
   Android's baclump.cpp write them */

static RwUInt32 lastSeenRightsPluginId;

static RwUInt32 lastSeenExtraData;

#ifdef NONMATCHING
/* The SDK's baclump.obj has the game's bytes. Its compiler (48 build 9044) gives each `return NULL` its own `pop esi / ret`
   in line after a `jne`, where cl 13 merges the two into one block at the end, reached with `je`
   (docs/symptoms/2026-11-06-1805-renderwares-compiler-doesnt-merge-identical-tails.md). Joining the second test into one
   condition merges the same way. */
RwStream *_rpReadAtomicRights(RwStream *s, RwInt32 len, void *obj, RwInt32 off, RwInt32 size)
{
    if (!RwStreamReadInt32(s, (RwInt32 *)&lastSeenRightsPluginId, sizeof(RwInt32)))
    {
        return NULL;
    }

    if (len == sizeof(RwInt32) * 2)
    {
        if (!RwStreamReadInt32(s, (RwInt32 *)&lastSeenExtraData, sizeof(RwInt32)))
        {
            return NULL;
        }
    }

    return s;
}
#endif

RwStream *_rpWriteAtomicRights(RwStream *s, RwInt32 len, const void *obj, RwInt32 off, RwInt32 size)
{
    const RpAtomic *at = (const RpAtomic *)obj;

    if (!RwStreamWriteInt32(s, (RwInt32 *)&at->pipeline->pluginId, sizeof(RwInt32)))
    {
        return NULL;
    }

    if (!RwStreamWriteInt32(s, (RwInt32 *)&at->pipeline->pluginData, sizeof(RwInt32)))
    {
        return NULL;
    }

    return s;
}

RwInt32 _rpSizeAtomicRights(const void *obj, RwInt32 off, RwInt32 size)
{
    const RpAtomic *at = (const RpAtomic *)obj;

    if (at->pipeline && at->pipeline->pluginId)
    {
        return sizeof(RwInt32) * 2;
    }

    return 0;
}

/* Reversed from this binary, with names of statics from the SDK's baclump.obj. Those of its statics that only functions still
   in asm use, as AtomicSync or DestroyClumpLight, stay in asm with them. */

typedef struct rpClumpFrameExt rpClumpFrameExt;

struct rpClumpFrameExt
{
    RpClump *clump;
    RwLLLink inClumpLink;
};

#define CLUMPCAMERAEXT(_camera) ((rpClumpFrameExt *)((RwUInt8 *)(_camera) + _rpClumpCameraExtOffset))
#define CLUMPLIGHTEXT(_light) ((rpClumpFrameExt *)((RwUInt8 *)(_light) + _rpClumpLightExtOffset))

/* These stay declared only, as a C global defined here would have the same symbol as its asm label */
extern RwPluginRegistry atomicTKList;
extern RwPluginRegistry clumpTKList;
extern RwInt32 _rpAtomicFreeListBlockSize;
extern RwInt32 _rpAtomicFreeListPreallocBlocks;
extern RwInt32 _rpClumpFreeListBlockSize;
extern RwInt32 _rpClumpFreeListPreallocBlocks;

/* FAKEMATCH (#774): static in the SDK's object, but cl loads a static later than the original does */
extern RwInt32 _rpClumpCameraExtOffset;
extern RwInt32 _rpClumpLightExtOffset;


RpAtomic *AtomicDefaultRenderCallBack(RpAtomic *atomic)
{
    RxPipeline *pipeline = atomic->pipeline;

    if (!pipeline)
    {
        pipeline = RXPIPELINEGLOBAL(currentAtomicPipeline);
    }

    if (RxPipelineExecute(pipeline, atomic, TRUE))
    {
        return atomic;
    }

    return NULL;
}

void RpAtomicSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpAtomicFreeListBlockSize = blockSize;
    _rpAtomicFreeListPreallocBlocks = numBlocksToPrealloc;
}

void RpClumpSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpClumpFreeListBlockSize = blockSize;
    _rpClumpFreeListPreallocBlocks = numBlocksToPrealloc;
}

/* Named as this binary's label has it */
static void *ClumpInitCameraEx(void *object, RwInt32 offset, RwInt32 size)
{
    rpClumpFrameExt *ext = CLUMPCAMERAEXT(object);

    rwLLLinkInitialize(&ext->inClumpLink);
    ext->clump = NULL;

    return object;
}

static void *ClumpDeInitCameraExt(void *object, RwInt32 offset, RwInt32 size)
{
    return object;
}

static void *ClumpInitLightExt(void *object, RwInt32 offset, RwInt32 size)
{
    rpClumpFrameExt *ext = CLUMPLIGHTEXT(object);

    rwLLLinkInitialize(&ext->inClumpLink);
    ext->clump = NULL;

    return object;
}

static void *ClumpDeInitLightExt(void *object, RwInt32 offset, RwInt32 size)
{
    return object;
}

RwBool _rpClumpRegisterExtensions(void)
{
    _rpClumpCameraExtOffset = RwCameraRegisterPlugin(sizeof(rpClumpFrameExt), rwID_CLUMP, ClumpInitCameraEx,
                                                     ClumpDeInitCameraExt, NULL);
    if (_rpClumpCameraExtOffset < 0)
    {
        return FALSE;
    }

    _rpClumpLightExtOffset = RpLightRegisterPlugin(sizeof(rpClumpFrameExt), rwID_CLUMP, ClumpInitLightExt,
                                                   ClumpDeInitLightExt, NULL);

    return _rpClumpLightExtOffset >= 0;
}

#ifdef NONMATCHING
/* The three RpClumpGetNum* and three RpClumpForAll* below are one difference: the original keeps clump in ecx here and eax in
   ForAll, computing the list's end first and returning clump from its slot on both paths, where cl swaps the two registers
   and keeps clump in one for the empty list. A local for the list, a local for the result, other loop forms and the order
   of the two link reads changed nothing. */
RwInt32 RpClumpGetNumAtomics(RpClump *clump)
{
    RwInt32 numAtomics = 0;
    RwLLLink *cur;
    RwLLLink *end;

    cur = rwLinkListGetFirstLLLink(&clump->atomicList);
    end = rwLinkListGetTerminator(&clump->atomicList);

    while (cur != end)
    {
        RpAtomic *atomic = rwLLLinkGetData(cur, RpAtomic, inClumpLink);

        numAtomics++;

        if (!atomic)
        {
            break;
        }

        cur = rwLLLinkGetNext(cur);
    }

    return numAtomics;
}

RwInt32 RpClumpGetNumLights(RpClump *clump)
{
    RwInt32 numLights = 0;
    RwLLLink *cur;
    RwLLLink *end;

    cur = rwLinkListGetFirstLLLink(&clump->lightList);
    end = rwLinkListGetTerminator(&clump->lightList);

    while (cur != end)
    {
        RpLight *light = (RpLight *)((RwUInt8 *)cur - _rpClumpLightExtOffset - offsetof(rpClumpFrameExt, inClumpLink));

        numLights++;

        if (!light)
        {
            break;
        }

        cur = rwLLLinkGetNext(cur);
    }

    return numLights;
}

RwInt32 RpClumpGetNumCameras(RpClump *clump)
{
    RwInt32 numCameras = 0;
    RwLLLink *cur;
    RwLLLink *end;

    cur = rwLinkListGetFirstLLLink(&clump->cameraList);
    end = rwLinkListGetTerminator(&clump->cameraList);

    while (cur != end)
    {
        RwCamera *camera = (RwCamera *)((RwUInt8 *)cur - _rpClumpCameraExtOffset - offsetof(rpClumpFrameExt, inClumpLink));

        numCameras++;

        if (!camera)
        {
            break;
        }

        cur = rwLLLinkGetNext(cur);
    }

    return numCameras;
}

#endif

RpClump *RpClumpRender(RpClump *clump)
{
    RpClump *result = clump;
    RwLLLink *cur;
    RwLLLink *end;

    cur = rwLinkListGetFirstLLLink(&clump->atomicList);
    end = rwLinkListGetTerminator(&clump->atomicList);

    while (cur != end)
    {
        RpAtomic *atomic = rwLLLinkGetData(cur, RpAtomic, inClumpLink);

        if (RpAtomicGetFlags(atomic) & rpATOMICRENDER)
        {
            RwFrameGetLTM(RpAtomicGetFrame(atomic));

            if (!RpAtomicRender(atomic))
            {
                result = NULL;
            }
        }

        cur = rwLLLinkGetNext(cur);
    }

    return result;
}

#ifdef NONMATCHING
RpClump *RpClumpForAllAtomics(RpClump *clump, RpAtomicCallBack callback, void *pData)
{
    RwLLLink *cur;
    RwLLLink *end;

    cur = rwLinkListGetFirstLLLink(&clump->atomicList);
    end = rwLinkListGetTerminator(&clump->atomicList);

    while (cur != end)
    {
        RwLLLink *next = rwLLLinkGetNext(cur);
        RpAtomic *atomic = rwLLLinkGetData(cur, RpAtomic, inClumpLink);

        if (!callback(atomic, pData))
        {
            break;
        }

        cur = next;
    }

    return clump;
}

RpClump *RpClumpForAllCameras(RpClump *clump, RwCameraCallBack callback, void *pData)
{
    RwLLLink *cur;
    RwLLLink *end;

    cur = rwLinkListGetFirstLLLink(&clump->cameraList);
    end = rwLinkListGetTerminator(&clump->cameraList);

    while (cur != end)
    {
        RwLLLink *next = rwLLLinkGetNext(cur);
        RwCamera *camera = (RwCamera *)((RwUInt8 *)cur - _rpClumpCameraExtOffset - offsetof(rpClumpFrameExt, inClumpLink));

        if (!callback(camera, pData))
        {
            break;
        }

        cur = next;
    }

    return clump;
}

RpClump *RpClumpForAllLights(RpClump *clump, RpLightCallBack callback, void *pData)
{
    RwLLLink *cur;
    RwLLLink *end;

    cur = rwLinkListGetFirstLLLink(&clump->lightList);
    end = rwLinkListGetTerminator(&clump->lightList);

    while (cur != end)
    {
        RwLLLink *next = rwLLLinkGetNext(cur);
        RpLight *light = (RpLight *)((RwUInt8 *)cur - _rpClumpLightExtOffset - offsetof(rpClumpFrameExt, inClumpLink));

        if (!callback(light, pData))
        {
            break;
        }

        cur = next;
    }

    return clump;
}

#endif

RpClump *RpLightGetClump(const RpLight *light)
{
    return CLUMPLIGHTEXT(light)->clump;
}

RpClump *RwCameraGetClump(const RwCamera *camera)
{
    return CLUMPCAMERAEXT(camera)->clump;
}

static RpClump *ClumpCallBack(RpClump *clump, void *data)
{
    return clump;
}

RpClump *RpClumpSetCallBack(RpClump *clump, RpClumpCallBack callback)
{
    if (callback)
    {
        clump->callback = callback;
    }
    else
    {
        clump->callback = ClumpCallBack;
    }

    return clump;
}

RpClumpCallBack RpClumpGetCallBack(const RpClump *clump)
{
    if (clump->callback != ClumpCallBack)
    {
        return clump->callback;
    }

    return NULL;
}

RpClump *RpClumpAddAtomic(RpClump *clump, RpAtomic *atomic)
{
    rwLinkListAddLLLink(&clump->atomicList, &atomic->inClumpLink);
    atomic->clump = clump;

    return clump;
}

RpClump *RpClumpRemoveAtomic(RpClump *clump, RpAtomic *atomic)
{
    rwLinkListRemoveLLLink(&atomic->inClumpLink);
    atomic->clump = NULL;

    return clump;
}

RpClump *RpClumpAddLight(RpClump *clump, RpLight *light)
{
    rpClumpFrameExt *ext = CLUMPLIGHTEXT(light);

    rwLinkListAddLLLink(&clump->lightList, &ext->inClumpLink);
    ext->clump = clump;

    return clump;
}

RpClump *RpClumpRemoveLight(RpClump *clump, RpLight *light)
{
    rpClumpFrameExt *ext = CLUMPLIGHTEXT(light);

    rwLinkListRemoveLLLink(&ext->inClumpLink);
    rwLLLinkInitialize(&ext->inClumpLink);
    ext->clump = NULL;

    return clump;
}

RpClump *RpClumpAddCamera(RpClump *clump, RwCamera *camera)
{
    rpClumpFrameExt *ext = CLUMPCAMERAEXT(camera);

    rwLinkListAddLLLink(&clump->cameraList, &ext->inClumpLink);
    ext->clump = clump;

    return clump;
}

RpClump *RpClumpRemoveCamera(RpClump *clump, RwCamera *camera)
{
    rpClumpFrameExt *ext = CLUMPCAMERAEXT(camera);

    rwLinkListRemoveLLLink(&ext->inClumpLink);
    rwLLLinkInitialize(&ext->inClumpLink);
    ext->clump = NULL;

    return clump;
}

RwUInt32 RpAtomicStreamGetSize(RpAtomic *atomic)
{
    RwUInt32 size;

    size = RpGeometryStreamGetSize(atomic->geometry) + 0x28;
    size += _rwPluginRegistryGetSize(&atomicTKList, atomic) + rwCHUNKHEADERSIZE;

    return size;
}

RwInt32 RpAtomicRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                               RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    return _rwPluginRegistryAddPlugin(&atomicTKList, size, pluginID, constructCB, destructCB, copyCB);
}

RwInt32 RpClumpRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                              RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    return _rwPluginRegistryAddPlugin(&clumpTKList, size, pluginID, constructCB, destructCB, copyCB);
}

RwInt32 RpAtomicRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB,
                                     RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB)
{
    return _rwPluginRegistryAddPluginStream(&atomicTKList, pluginID, readCB, writeCB, getSizeCB);
}

RwInt32 RpAtomicSetStreamAlwaysCallBack(RwUInt32 pluginID, RwPluginDataChunkAlwaysCallBack alwaysCB)
{
    return _rwPluginRegistryAddPlgnStrmlwysCB(&atomicTKList, pluginID, alwaysCB);
}

RwInt32 RpAtomicSetStreamRightsCallBack(RwUInt32 pluginID, RwPluginDataChunkRightsCallBack rightsCB)
{
    return _rwPluginRegistryAddPlgnStrmRightsCB(&atomicTKList, pluginID, rightsCB);
}

RwInt32 RpClumpRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB,
                                    RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB)
{
    return _rwPluginRegistryAddPluginStream(&clumpTKList, pluginID, readCB, writeCB, getSizeCB);
}

RwInt32 RpClumpSetStreamAlwaysCallBack(RwUInt32 pluginID, RwPluginDataChunkAlwaysCallBack alwaysCB)
{
    return _rwPluginRegistryAddPlgnStrmlwysCB(&clumpTKList, pluginID, alwaysCB);
}

RwInt32 RpAtomicGetPluginOffset(RwUInt32 pluginID)
{
    return _rwPluginRegistryGetPluginOffset(&atomicTKList, pluginID);
}

RwInt32 RpClumpGetPluginOffset(RwUInt32 pluginID)
{
    return _rwPluginRegistryGetPluginOffset(&clumpTKList, pluginID);
}

RwBool RpAtomicValidatePlugins(const RpAtomic *atomic)
{
    return TRUE;
}

RwBool RpClumpValidatePlugins(const RpClump *clump)
{
    return TRUE;
}

RpAtomic *RpAtomicSetFrame(RpAtomic *atomic, RwFrame *frame)
{
    _rwObjectHasFrameSetFrame(atomic, frame);
    rwObjectSetPrivateFlags(atomic, rwObjectGetPrivateFlags(atomic) | rpATOMICPRIVATEWORLDBOUNDDIRTY);

    return atomic;
}

RwBool RpAtomicInstance(RpAtomic *atomic)
{
    RpGeometry *geometry = atomic->geometry;

    if (geometry->numMorphTargets != 1)
    {
        return FALSE;
    }

    if (!(geometry->flags & rpGEOMETRYNATIVE))
    {
        if (geometry->repEntry)
        {
            RwResourcesFreeResEntry(geometry->repEntry);
        }

        geometry->flags |= rpGEOMETRYNATIVEINSTANCE;
        RpAtomicRender(atomic);
        geometry->flags = (geometry->flags & ~rpGEOMETRYNATIVEINSTANCE) | rpGEOMETRYNATIVE;
    }

    return TRUE;
}
