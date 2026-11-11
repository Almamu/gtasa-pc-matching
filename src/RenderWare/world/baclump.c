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

/* The clump module's globals, as baworld.c defines them, and Android's baclump.h types */
typedef struct rpClumpGlobals rpClumpGlobals;

struct rpClumpGlobals
{
    RwFreeList *atomicFreeList;
    RwFreeList *clumpFreeList;
};

extern RwModuleInfo clumpModule;

#define RWCLUMPGLOBAL(var) (RWPLUGINOFFSET(rpClumpGlobals, RwEngineInstance, clumpModule.globalsOffset)->var)

void _rpAtomicResyncInterpolatedSphere(RpAtomic *atomic);
static RpClump *ClumpCallBack(RpClump *clump, void *data);
extern RwFreeList _rpAtomicFreeList;
extern RwFreeList _rpClumpFreeList;

static RwObjectHasFrame *AtomicSync(RwObjectHasFrame *object)
{
    RpAtomic *atomic = (RpAtomic *)object;
    RpInterpolator *interpolator = &atomic->interpolator;

    if (interpolator->flags & rpINTERPOLATORDIRTYSPHERE)
    {
        _rpAtomicResyncInterpolatedSphere(atomic);
    }

    rwObjectSetPrivateFlags(atomic, rwObjectGetPrivateFlags(atomic) | rpATOMICPRIVATEWORLDBOUNDDIRTY);

    return object;
}

static RpLight *DestroyClumpLight(RpLight *light, void *data)
{
    RpClumpRemoveLight(CLUMPLIGHTEXT(light)->clump, light);
    RpLightDestroy(light);

    return light;
}

static RwCamera *DestroyClumpCamera(RwCamera *camera, void *data)
{
    RpClumpRemoveCamera(CLUMPCAMERAEXT(camera)->clump, camera);
    RwCameraDestroy(camera);

    return camera;
}

/* Draft, needed by RpClumpDestroy: the original (0x80 bytes) has RpAtomicDestroy inlined */
static RpAtomic *DestroyClumpAtomic(RpAtomic *atomic, void *pData)
{
    RpAtomicDestroy(atomic);

    return atomic;
}

/* Draft, left out of #ifdef NONMATCHING as AtomicSync is only referenced from here: 0x14 bytes short. The original cleans the
   stack straight after each call and interleaves the stores, the RenderWare compiler's scheduling */
RpAtomic *RpAtomicCreate(void)
{
    RpAtomic *atomic;

    atomic = (RpAtomic *)RwFreeListAlloc(RWCLUMPGLOBAL(atomicFreeList), rwMEMHINTDUR_EVENT | rwID_ATOMIC);
    if (!atomic)
    {
        return NULL;
    }

    rwObjectHasFrameInitialize(atomic, rpATOMIC, 0, AtomicSync);
    atomic->repEntry = NULL;

    rwObjectSetFlags(atomic, rpATOMICCOLLISIONTEST | rpATOMICRENDER);
    rwObjectSetPrivateFlags(atomic, rpATOMICPRIVATEWORLDBOUNDDIRTY);

    RpAtomicSetFrame(atomic, NULL);

    atomic->geometry = NULL;

    atomic->boundingSphere.center.x = 0.0f;
    atomic->boundingSphere.center.y = 0.0f;
    atomic->boundingSphere.center.z = 0.0f;
    atomic->boundingSphere.radius = 0.0f;
    atomic->worldBoundingSphere.center.x = 0.0f;
    atomic->worldBoundingSphere.center.y = 0.0f;
    atomic->worldBoundingSphere.center.z = 0.0f;
    atomic->worldBoundingSphere.radius = 0.0f;

    atomic->renderCallBack = AtomicDefaultRenderCallBack;

    atomic->interpolator.time = 1.0f;
    atomic->interpolator.recipTime = 1.0f;
    atomic->interpolator.position = 0.0f;
    atomic->interpolator.flags = rpINTERPOLATORDIRTYINSTANCE | rpINTERPOLATORDIRTYSPHERE;
    atomic->interpolator.startMorphTarget = 0;
    atomic->interpolator.endMorphTarget = 0;

    rwLLLinkInitialize(&atomic->inClumpLink);
    atomic->clump = NULL;

    atomic->pipeline = NULL;

    rwLinkListInitialize(&atomic->llWorldSectorsInAtomic);

    _rwPluginRegistryInitObject(&atomicTKList, atomic);

    return atomic;
}

RpAtomic *RpAtomicSetGeometry(RpAtomic *atomic, RpGeometry *geometry, RwUInt32 flags)
{
    if (geometry != atomic->geometry)
    {
        if (geometry)
        {
            _rpGeometryAddRef(geometry);
        }

        if (atomic->geometry)
        {
            RpGeometryDestroy(atomic->geometry);
        }

        atomic->geometry = geometry;

        if (!(flags & rpATOMICSAMEBOUNDINGSPHERE))
        {
            if (geometry)
            {
                atomic->boundingSphere = geometry->morphTarget[0].boundingSphere;
            }

            {
                RwFrame *frame = RpAtomicGetFrame(atomic);

                if (frame && RpAtomicGetWorld(atomic))
                {
                    RwFrameUpdateObjects(frame);
                }
            }
        }
    }

    return atomic;
}

/* Draft: the original inlines RpAtomicSetGeometry(atomic, NULL, 0) and saves edi up front. cl keeps the call, and
   with __forceinline it inlines but still saves edi later */
RwBool RpAtomicDestroy(RpAtomic *atomic)
{
    _rwPluginRegistryDeInitObject(&atomicTKList, atomic);

    if (atomic->repEntry)
    {
        RwResourcesFreeResEntry(atomic->repEntry);
    }

    RpAtomicSetGeometry(atomic, NULL, 0);

    _rwObjectHasFrameReleaseFrame(atomic);

    RwFreeListFree(RWCLUMPGLOBAL(atomicFreeList), atomic);

    return TRUE;
}

RpClump *RpClumpCreate(void)
{
    RpClump *clump;

    clump = (RpClump *)RwFreeListAlloc(RWCLUMPGLOBAL(clumpFreeList), rwMEMHINTDUR_EVENT | rwID_CLUMP);
    if (!clump)
    {
        return NULL;
    }

    rwObjectInitialize(clump, rpCLUMP, 0);

    rwLinkListInitialize(&clump->atomicList);
    rwLinkListInitialize(&clump->lightList);
    rwLinkListInitialize(&clump->cameraList);

    rwLLLinkInitialize(&clump->inWorldLink);

    clump->callback = ClumpCallBack;

    _rwPluginRegistryInitObject(&clumpTKList, clump);

    return clump;
}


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

/* Draft, needed by _rpClumpClose: the original (0x180 bytes) has RpClumpDestroy inlined, with its three ForAll loops */
static void ClumpTidyDestroyClump(void *object, void *data)
{
    RpClumpDestroy((RpClump *)object);
}

/* Draft, needed by _rpClumpClose: the original (0x80 bytes) has RpAtomicDestroy inlined */
static void ClumpTidyDestroyAtomic(void *object, void *data)
{
    RpAtomicDestroy((RpAtomic *)object);
}

/* Draft: 8 bytes short, with the same tests and arithmetic in another register allocation */
void _rpAtomicResyncInterpolatedSphere(RpAtomic *atomic)
{
    RpGeometry *geom;

    geom = RpAtomicGetGeometry(atomic);
    if (geom)
    {
        RpInterpolator *interpolator = &atomic->interpolator;

        if ((interpolator->startMorphTarget == interpolator->endMorphTarget) ||
            (interpolator->startMorphTarget >= geom->numMorphTargets) ||
            (interpolator->endMorphTarget >= geom->numMorphTargets))
        {
            if ((interpolator->startMorphTarget >= geom->numMorphTargets) ||
                (interpolator->endMorphTarget >= geom->numMorphTargets))
            {
                atomic->boundingSphere = geom->morphTarget[0].boundingSphere;
            }
            else
            {
                atomic->boundingSphere = geom->morphTarget[interpolator->startMorphTarget].boundingSphere;
            }
        }
        else
        {
            RpMorphTarget *startMorphTarget;
            RpMorphTarget *endMorphTarget;
            RwReal scale;

            startMorphTarget = &geom->morphTarget[interpolator->startMorphTarget];
            endMorphTarget = &geom->morphTarget[interpolator->endMorphTarget];

            scale = interpolator->recipTime * interpolator->position;

            atomic->boundingSphere.radius =
                (endMorphTarget->boundingSphere.radius - startMorphTarget->boundingSphere.radius) * scale +
                startMorphTarget->boundingSphere.radius;

            RwV3dSub(&atomic->boundingSphere.center, &endMorphTarget->boundingSphere.center,
                     &startMorphTarget->boundingSphere.center);
            RwV3dScale(&atomic->boundingSphere.center, &atomic->boundingSphere.center, scale);
            RwV3dAdd(&atomic->boundingSphere.center, &atomic->boundingSphere.center,
                     &startMorphTarget->boundingSphere.center);
        }

        interpolator->flags &= ~rpINTERPOLATORDIRTYSPHERE;

        rwObjectSetPrivateFlags(atomic, rwObjectGetPrivateFlags(atomic) | rpATOMICPRIVATEWORLDBOUNDDIRTY);
    }
}

/* Draft: 0x2f bytes short. The original computes the scale differently around the orthonormal test */
const RwSphere *RpAtomicGetWorldBoundingSphere(RpAtomic *atomic)
{
    RwMatrix *matrix;
    RwFrame *frame;

    frame = RpAtomicGetFrame(atomic);

    if (atomic->interpolator.flags & rpINTERPOLATORDIRTYSPHERE)
    {
        _rpAtomicResyncInterpolatedSphere(atomic);
    }

    if (RwFrameDirty(frame) || (rwObjectGetPrivateFlags(atomic) & rpATOMICPRIVATEWORLDBOUNDDIRTY))
    {
        RwReal atomicXScale2;
        RwReal atomicYScale2;
        RwReal atomicZScale2;
        RwReal atomicScale;
        RwReal atomicScale2;
        RwV3d *right, *up, *at;

        matrix = RwFrameGetLTM(frame);
        RwV3dTransformPoints(&atomic->worldBoundingSphere.center, &atomic->boundingSphere.center, 1, matrix);

        if (rwMatrixTestFlags(matrix, rwMATRIXTYPEORTHONORMAL) != rwMATRIXTYPEORTHONORMAL)
        {
            right = &matrix->right;
            up = &matrix->up;
            at = &matrix->at;

            atomicXScale2 = RwV3dDotProduct(right, right);
            atomicYScale2 = RwV3dDotProduct(up, up);
            atomicZScale2 = RwV3dDotProduct(at, at);

            atomicScale2 = (atomicYScale2 >= atomicZScale2) ? atomicYScale2 : atomicZScale2;
            atomicScale2 = (atomicXScale2 >= atomicScale2) ? atomicXScale2 : atomicScale2;
            rwSqrt(&atomicScale, atomicScale2);

            atomicScale = atomicScale * atomic->boundingSphere.radius;
        }
        else
        {
            atomicScale = atomic->boundingSphere.radius;
        }

        atomic->worldBoundingSphere.radius = atomicScale;

        rwObjectSetPrivateFlags(atomic, rwObjectGetPrivateFlags(atomic) & ~rpATOMICPRIVATEWORLDBOUNDDIRTY);
    }

    return &atomic->worldBoundingSphere;
}

void *_rpClumpClose(void *instance, RwInt32 offset, RwInt32 size)
{
    RwFreeListForAllUsed(RWCLUMPGLOBAL(clumpFreeList), ClumpTidyDestroyClump, NULL);
    RwFreeListForAllUsed(RWCLUMPGLOBAL(atomicFreeList), ClumpTidyDestroyAtomic, NULL);

    RwFreeListDestroy(RWCLUMPGLOBAL(atomicFreeList));
    RwFreeListDestroy(RWCLUMPGLOBAL(clumpFreeList));

    RWCLUMPGLOBAL(atomicFreeList) = NULL;
    RWCLUMPGLOBAL(clumpFreeList) = NULL;

    clumpModule.numInstances--;

    return instance;
}

void *_rpClumpOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    clumpModule.globalsOffset = offset;

    RWCLUMPGLOBAL(atomicFreeList) =
        RwFreeListCreateAndPreallocateSpace(atomicTKList.sizeOfStruct, _rpAtomicFreeListBlockSize, sizeof(RwUInt32),
                                            _rpAtomicFreeListPreallocBlocks, &_rpAtomicFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_CLUMP);
    if (!RWCLUMPGLOBAL(atomicFreeList))
    {
        return NULL;
    }

    RWCLUMPGLOBAL(clumpFreeList) =
        RwFreeListCreateAndPreallocateSpace(clumpTKList.sizeOfStruct, _rpClumpFreeListBlockSize, sizeof(RwUInt32),
                                            _rpClumpFreeListPreallocBlocks, &_rpClumpFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_ATOMIC);
    if (RWCLUMPGLOBAL(clumpFreeList))
    {
        clumpModule.numInstances++;

        return instance;
    }

    RwFreeListDestroy(RWCLUMPGLOBAL(atomicFreeList));
    RWCLUMPGLOBAL(atomicFreeList) = NULL;

    return NULL;
}

RpAtomic *RpAtomicClone(RpAtomic *atomic)
{
    RpAtomic *newAtomic;

    newAtomic = RpAtomicCreate();
    if (!newAtomic)
    {
        return NULL;
    }

    rwObjectCopy(newAtomic, atomic);
    RpAtomicSetFlags(newAtomic, RpAtomicGetFlags(atomic));

    RpAtomicSetFrame(newAtomic, NULL);

    RpAtomicSetGeometry(newAtomic, atomic->geometry, 0);

    newAtomic->boundingSphere = atomic->boundingSphere;
    newAtomic->renderCallBack = atomic->renderCallBack;
    newAtomic->pipeline = atomic->pipeline;
    newAtomic->interpolator = atomic->interpolator;

    _rwPluginRegistryCopyObject(&atomicTKList, newAtomic, atomic);

    return newAtomic;
}

/* Draft, needed for DestroyClumpLight and DestroyClumpCamera: the original (0x180 bytes) has the three ForAll loops
   and their callbacks inlined */
RwBool RpClumpDestroy(RpClump *clump)
{
    RwFrame *frame;

    _rwPluginRegistryDeInitObject(&clumpTKList, clump);

    RpClumpForAllAtomics(clump, DestroyClumpAtomic, NULL);
    RpClumpForAllLights(clump, DestroyClumpLight, NULL);
    RpClumpForAllCameras(clump, DestroyClumpCamera, NULL);

    frame = RpClumpGetFrame(clump);
    if (frame)
    {
        RwFrameDestroyHierarchy(frame);
    }

    RwFreeListFree(RWCLUMPGLOBAL(clumpFreeList), clump);

    return TRUE;
}

/* Android's baclump.h types */
typedef struct rpGeometryList rpGeometryList;

struct rpGeometryList
{
    RpGeometry **geometries;
    RwInt32 numGeoms;
};

typedef struct RpClumpStreamWriteStatus RpClumpStreamWriteStatus;

struct RpClumpStreamWriteStatus
{
    RwStream *stream;
    rwFrameList fl;
    rpGeometryList gl;
    RwBool success;
};

typedef struct rpAtomicBinary _rpAtomicBinary;

struct rpAtomicBinary
{
    RwInt32 frameIndex;
    RwInt32 geomIndex;
    RwInt32 flags;
    RwInt32 unused;
};

/* Static in the SDK's object; still in asm (ClumpAtomicStreamWrite is a draft), so declared here as externs until
   they're written. The draft stays external too: cl passes a static's arguments in registers, which the SDK's compiler
   never does (docs/symptoms/2026-11-09-0710-renderware-built-with-the-games-compiler.md). */
RpAtomic *ClumpAtomicStreamWrite(RpAtomic *atomic, void *pData);
RpAtomic *ClumpAtomicStreamRead(RwStream *stream, rwFrameList *fl, rpGeometryList *gl);

#ifdef NONMATCHING
static RwBool GeometryListFindGeometry(const rpGeometryList *geomList, const RpGeometry *geom, RwInt32 *npIndex)
{
    RwInt32 i;

    for (i = 0; i < geomList->numGeoms; i++)
    {
        if (geomList->geometries[i] == geom)
        {
            if (npIndex)
            {
                *npIndex = i;
            }

            return TRUE;
        }
    }

    return FALSE;
}

/* Draft: the code is the original's, with GeometryListFindGeometry and RpAtomicStreamGetSize inlined, and the prologue
   and blocks up to the first failure match. The original gives each failure a pops-and-ret of its own (with
   status->success cleared), as the SDK's 48 build 9044 compiler does, where cl merges them. Computing the second chunk
   size in a local gets the original's order of call and pushes. */
RpAtomic *ClumpAtomicStreamWrite(RpAtomic *atomic, void *pData)
{
    RpClumpStreamWriteStatus *status = (RpClumpStreamWriteStatus *)pData;
    _rpAtomicBinary a;

    if (!status->gl.numGeoms)
    {
        if (!RwStreamWriteChunkHeader(status->stream, rwID_ATOMIC, RpAtomicStreamGetSize(atomic)))
        {
            status->success = FALSE;
            return NULL;
        }
    }
    else
    {
        RwUInt32 size = _rwPluginRegistryGetSize(&atomicTKList, atomic) + 0x28;

        if (!RwStreamWriteChunkHeader(status->stream, rwID_ATOMIC, size))
        {
            status->success = FALSE;
            return NULL;
        }
    }

    if (!RwStreamWriteChunkHeader(status->stream, rwID_STRUCT, sizeof(a)))
    {
        return NULL;
    }

    a.flags = RpAtomicGetFlags(atomic);
    a.unused = 0;

    if (status->fl.numFrames)
    {
        if (!_rwFrameListFindFrame(&status->fl, RpAtomicGetFrame(atomic), &a.frameIndex))
        {
            status->success = FALSE;
            return NULL;
        }
    }

    if (status->gl.numGeoms)
    {
        if (!GeometryListFindGeometry(&status->gl, RpAtomicGetGeometry(atomic), &a.geomIndex))
        {
            status->success = FALSE;
            return NULL;
        }
    }

    if (!RwStreamWrite(status->stream, &a, sizeof(a)))
    {
        status->success = FALSE;
        return NULL;
    }

    if (!status->gl.numGeoms)
    {
        if (!RpGeometryStreamWrite(atomic->geometry, status->stream))
        {
            status->success = FALSE;
            return NULL;
        }
    }

    if (!_rwPluginRegistryWriteDataChunks(&atomicTKList, status->stream, atomic))
    {
        status->success = FALSE;
        return NULL;
    }

    return atomic;
}
#endif

RpAtomic *RpAtomicStreamWrite(RpAtomic *atomic, RwStream *stream)
{
    RpClumpStreamWriteStatus streamStatus;

    streamStatus.success = TRUE;
    streamStatus.stream = stream;
    streamStatus.fl.numFrames = 0;
    streamStatus.gl.numGeoms = 0;

    return ClumpAtomicStreamWrite(atomic, &streamStatus);
}

RpAtomic *RpAtomicStreamRead(RwStream *stream)
{
    rwFrameList fl;
    rpGeometryList gl;

    fl.numFrames = 0;
    gl.numGeoms = 0;

    return ClumpAtomicStreamRead(stream, &fl, &gl);
}

#ifdef NONMATCHING
/* Not Android's: PC reads the three counts whatever the version, with no RwMemNative32. The original keeps size in
   stream's argument slot (a one-word frame) and saves esi on entry, as the other chunk-info readers' drafts say; cl
   gives size and version a frame of their own and saves esi after the first return. The declaration order and a local
   copy of stream change nothing of that. */
RpClumpChunkInfo *_rpClumpChunkInfoRead(RwStream *stream, RpClumpChunkInfo *clumpChunkInfo, RwInt32 *bytesRead)
{
    RwUInt32 size, version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if (RwStreamRead(stream, clumpChunkInfo, sizeof(RpClumpChunkInfo)) != sizeof(RpClumpChunkInfo))
    {
        return NULL;
    }

    *bytesRead = size + rwCHUNKHEADERSIZE;

    return clumpChunkInfo;
}
#endif
