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
   in line after a `jne`, returning the failed read's 0, where cl 13 merges the two into one block at the end, reached
   with `je` (docs/symptoms/2026-11-06-1805-renderwares-compiler-doesnt-merge-identical-tails.md). With the second as
   `s = NULL` (docs/symptoms/2026-11-11-2007-*), the first gets its own epilogue and only 2 bytes are left: cl clears esi
   (`xor esi, esi`) and falls into the `return s`, where the original has a second `pop esi / ret`. Joining the second
   test into one condition, an `else if`, a return of `s` in the arm, or `?:` are further off. */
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
            s = NULL;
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

/* Draft, needed by RpClumpDestroy: the original (0x80 bytes) has RpAtomicDestroy inlined, with its RpAtomicSetGeometry.
   With both __forceinline the bytes are RpAtomicDestroy's own draft's: cl saves edi only round the geometry's block,
   where the original saves it on entry (the 9044 sunk-push family), so the keyword buys nothing yet */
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

/* CountAtomic and CountCamera have CountLight's code, which is the one copy in the game (74ae40): the linker folds them */
static RpAtomic *CountAtomic(RpAtomic *atomic, void *pData)
{
    (*(RwInt32 *)pData)++;

    return atomic;
}

static RpLight *CountLight(RpLight *light, void *pData)
{
    (*(RwInt32 *)pData)++;

    return light;
}

static RwCamera *CountCamera(RwCamera *camera, void *pData)
{
    (*(RwInt32 *)pData)++;

    return camera;
}

/* Drafts, left out of #ifdef NONMATCHING as CountLight is only referenced from here. They inline the RpClumpForAll* below
   and the Count* callbacks as the original does, but cl keeps clump in edx and adds 8 to it for the list's end, where the
   original keeps clump in ecx (lea edx, [ecx + 8]; mov ecx, [ecx + 8]). Loops written out by hand did the same. */
RwInt32 RpClumpGetNumAtomics(RpClump *clump)
{
    RwInt32 nNumAtomics = 0;

    RpClumpForAllAtomics(clump, CountAtomic, &nNumAtomics);

    return nNumAtomics;
}

RwInt32 RpClumpGetNumLights(RpClump *clump)
{
    RwInt32 nNumLights = 0;

    RpClumpForAllLights(clump, CountLight, &nNumLights);

    return nNumLights;
}

RwInt32 RpClumpGetNumCameras(RpClump *clump)
{
    RwInt32 nNumCameras = 0;

    RpClumpForAllCameras(clump, CountCamera, &nNumCameras);

    return nNumCameras;
}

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

/* Drafts, left out of #ifdef NONMATCHING for the RpClumpGetNum* above to inline: the original loads clump into eax, which
   becomes the first link, and returns clump from its argument slot on both paths. cl keeps clump in ecx and gives the
   empty list its own epilogue (mov eax, ecx), which is what the SDK's batextur.obj does for RwTexDictionaryForAllTextures
   from the same loop. A pointer to the list, a result local, a for loop, const links, every /G and the /O flags changed
   nothing. */
RpClump *RpClumpForAllAtomics(RpClump *clump, RpAtomicCallBack callback, void *pData)
{
    RwLLLink *end, *cur, *next;

    cur = rwLinkListGetFirstLLLink(&clump->atomicList);
    end = rwLinkListGetTerminator(&clump->atomicList);
    while (cur != end)
    {
        RpAtomic *atomic = rwLLLinkGetData(cur, RpAtomic, inClumpLink);

        next = rwLLLinkGetNext(cur);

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

/* Draft, needed by _rpClumpClose: the original (0x80 bytes) has RpAtomicDestroy inlined, and differs as
   DestroyClumpAtomic does */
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

/* RenderWare's release RWERROR, with the world plugin's ID, as in bageomet.c */
#define rwPLUGIN_ID rwID_WORLDPLUGIN

#define RWERROR(ecode)                                  \
do                                                      \
{                                                       \
    RwError _rwErrorCode;                               \
                                                        \
    _rwErrorCode.pluginID = rwPLUGIN_ID;                \
    _rwErrorCode.errorCode = _rwerror ecode;            \
                                                        \
    RwErrorSet(&_rwErrorCode);                          \
}                                                       \
while (0)

/* FAKEMATCH (#457): static in the SDK's object, whose compiler passes its arguments on the stack, where cl gives a static's
   arguments registers */
rpGeometryList *GeometryListDeinitialize(rpGeometryList *geomList)
{
    RwInt32 i;

    for (i = 0; i < geomList->numGeoms; i++)
    {
        RpGeometryDestroy(geomList->geometries[i]);
    }

    if (geomList->geometries)
    {
        RwFree(geomList->geometries);
        geomList->geometries = NULL;
    }

    return geomList;
}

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

static RwUInt32 GeometryListStreamGetSize(const rpGeometryList *geomList)
{
    RwUInt32 size = rwCHUNKHEADERSIZE + sizeof(RwInt32);
    RwInt32 i;

    for (i = 0; i < geomList->numGeoms; i++)
    {
        RpGeometry *geom = geomList->geometries[i];

        size += RpGeometryStreamGetSize(geom) + rwCHUNKHEADERSIZE;
    }

    return size;
}

/* Draft, kept compiled for RpClumpStreamGetSize below. FAKEMATCH (#457): static in the SDK's object, whose compiler
   passes its arguments on the stack. The inlined RpClumpGetNumAtomics keeps clump in edx and adds 8 to it, where the
   original loads clump into eax and takes lea ebp, [eax + 8], as in the RpClumpGetNum* drafts; the original also keeps
   fppCur in geomList's argument slot where cl uses clump's, and keeps numGeoms in ecx through the inlined search, where
   cl loads it again on each pass. Declaration orders changed nothing. */
rpGeometryList *GeometryListInitialize(rpGeometryList *geomList, RpClump *clump)
{
    RwInt32 numGeoms;
    RpGeometry **fppCur;
    RwLLLink *cur;
    RwLLLink *end;

    numGeoms = RpClumpGetNumAtomics(clump);
    if (numGeoms > 0)
    {
        geomList->geometries = (RpGeometry **)RwMalloc(sizeof(RpGeometry *) * numGeoms, rwMEMHINTDUR_EVENT | rwID_GEOMETRY);
        if (!geomList->geometries)
        {
            RWERROR((E_RW_NOMEM, sizeof(RpGeometry *) * numGeoms));
            return NULL;
        }
    }
    else
    {
        geomList->geometries = NULL;
    }

    geomList->numGeoms = 0;
    fppCur = geomList->geometries;

    cur = rwLinkListGetFirstLLLink(&clump->atomicList);
    end = rwLinkListGetTerminator(&clump->atomicList);
    while (cur != end)
    {
        RpAtomic *apAtom = rwLLLinkGetData(cur, RpAtomic, inClumpLink);
        RpGeometry *geom = RpAtomicGetGeometry(apAtom);

        if (!GeometryListFindGeometry(geomList, geom, NULL))
        {
            _rpGeometryAddRef(geom);
            *fppCur = geom;
            fppCur++;
            geomList->numGeoms++;
        }

        cur = rwLLLinkGetNext(cur);
    }

    return geomList;
}

static RpLight *ClumpLightAddSize(RpLight *light, void *pData)
{
    RwUInt32 *size = (RwUInt32 *)pData;

    *size += rwCHUNKHEADERSIZE + sizeof(RwInt32);
    *size += RpLightStreamGetSize(light) + rwCHUNKHEADERSIZE;

    return light;
}

static RwCamera *ClumpCameraAddSize(RwCamera *camera, void *pData)
{
    RwUInt32 *size = (RwUInt32 *)pData;

    *size += rwCHUNKHEADERSIZE + sizeof(RwInt32);
    *size += RwCameraStreamGetSize(camera) + rwCHUNKHEADERSIZE;

    return camera;
}

static RpAtomic *ClumpAtomicAddSize(RpAtomic *atomic, void *pData)
{
    RwUInt32 *size = (RwUInt32 *)pData;

    *size += rwCHUNKHEADERSIZE + sizeof(_rpAtomicBinary) + rwCHUNKHEADERSIZE;
    *size += _rwPluginRegistryGetSize(&atomicTKList, atomic) + rwCHUNKHEADERSIZE;

    return atomic;
}

/* Draft, left out of #ifdef NONMATCHING as the three *AddSize callbacks are only referenced from here. Everything but the
   prologue is the original's: it pushes ebx, ebp and esi on entry, and edi after the second return, where cl pushes ebp
   and esi only after the first return. Nesting the rest in if (_rwFrameListInitialize(...)), with or without the second
   test nested too, an else around the rest or a size of 0 returned once at the end, pushes them on entry, but the two
   returns then share one epilogue at the end, where the original gives each its own in place. */
RwUInt32 RpClumpStreamGetSize(RpClump *clump)
{
    RwUInt32 size;
    rwFrameList fl;
    rpGeometryList gl;

    size = sizeof(_rpClump) + rwCHUNKHEADERSIZE;

    if (!_rwFrameListInitialize(&fl, RpClumpGetFrame(clump)))
    {
        return 0;
    }

    size += _rwFrameListStreamGetSize(&fl) + rwCHUNKHEADERSIZE;
    _rwFrameListDeinitialize(&fl);

    gl.numGeoms = 0;
    if (!GeometryListInitialize(&gl, clump))
    {
        return 0;
    }

    size += GeometryListStreamGetSize(&gl) + rwCHUNKHEADERSIZE;
    GeometryListDeinitialize(&gl);

    RpClumpForAllAtomics(clump, ClumpAtomicAddSize, &size);
    RpClumpForAllLights(clump, ClumpLightAddSize, &size);
    RpClumpForAllCameras(clump, ClumpCameraAddSize, &size);

    size += _rwPluginRegistryGetSize(&clumpTKList, clump) + rwCHUNKHEADERSIZE;

    return size;
}

/* Static in the SDK's object; still in asm (ClumpAtomicStreamWrite is a draft), so declared here as externs until
   they're written. The draft stays external too: cl passes a static's arguments in registers, which the SDK's compiler
   never does (docs/symptoms/2026-11-09-0710-renderware-built-with-the-games-compiler.md). */
RpAtomic *ClumpAtomicStreamWrite(RpAtomic *atomic, void *pData);
RpAtomic *ClumpAtomicStreamRead(RwStream *stream, rwFrameList *fl, rpGeometryList *gl);

#ifdef NONMATCHING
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

static RpLight *ClumpLightStreamWrite(RpLight *light, void *pData)
{
    RpClumpStreamWriteStatus *status = (RpClumpStreamWriteStatus *)pData;
    RwInt32 frameIndex;

    if (_rwFrameListFindFrame(&status->fl, RpLightGetFrame(light), &frameIndex) &&
        RwStreamWriteChunkHeader(status->stream, rwID_STRUCT, sizeof(RwInt32)) &&
        RwStreamWriteInt32(status->stream, &frameIndex, sizeof(RwInt32)) && RpLightStreamWrite(light, status->stream))
    {
        return light;
    }

    status->success = FALSE;
    return NULL;
}

static RwCamera *ClumpCameraStreamWrite(RwCamera *camera, void *pData)
{
    RpClumpStreamWriteStatus *status = (RpClumpStreamWriteStatus *)pData;
    RwInt32 frameIndex;

    if (_rwFrameListFindFrame(&status->fl, RwCameraGetFrame(camera), &frameIndex) &&
        RwStreamWriteChunkHeader(status->stream, rwID_STRUCT, sizeof(RwInt32)) &&
        RwStreamWriteInt32(status->stream, &frameIndex, sizeof(RwInt32)) && RwCameraStreamWrite(camera, status->stream))
    {
        return camera;
    }

    status->success = FALSE;
    return NULL;
}

static const rpGeometryList *GeometryListStreamWrite(const rpGeometryList *geomList, RwStream *stream)
{
    RwInt32 gl;
    RwInt32 i;

    if (!RwStreamWriteChunkHeader(stream, rwID_GEOMETRYLIST, GeometryListStreamGetSize(geomList)))
    {
        return NULL;
    }

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, sizeof(RwInt32)))
    {
        return NULL;
    }

    gl = geomList->numGeoms;
    RwMemLittleEndian32(&gl, sizeof(gl));
    if (!RwStreamWrite(stream, &gl, sizeof(gl)))
    {
        return NULL;
    }

    for (i = 0; i < geomList->numGeoms; i++)
    {
        RpGeometry *geom = geomList->geometries[i];

        if (!RpGeometryStreamWrite(geom, stream))
        {
            return NULL;
        }
    }

    return geomList;
}

/* Draft, left out of #ifdef NONMATCHING as ClumpLightStreamWrite and ClumpCameraStreamWrite are only referenced from
   here: 0x35e bytes against 0x430, from what's inlined. The original inlines RpClumpStreamGetSize, with its three ForAll
   loops left as calls, RpClumpGetNumAtomics and RpClumpGetNumCameras, but RpClumpGetNumLights only as far as a call of
   RpClumpForAllLights with CountLight. cl keeps the call of RpClumpStreamGetSize (early=385 at /d2inlS100) and inlines
   all three counts, as their own drafts. */
RpClump *RpClumpStreamWrite(RpClump *clump, RwStream *stream)
{
    _rpClump cl;
    RpClumpStreamWriteStatus streamStatus;

    if (!RwStreamWriteChunkHeader(stream, rwID_CLUMP, RpClumpStreamGetSize(clump)))
    {
        return NULL;
    }

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, sizeof(cl)))
    {
        return NULL;
    }

    cl.numAtomics = RpClumpGetNumAtomics(clump);
    cl.numLights = RpClumpGetNumLights(clump);
    cl.numCameras = RpClumpGetNumCameras(clump);
    RwMemLittleEndian32(&cl, sizeof(cl));
    if (!RwStreamWrite(stream, &cl, sizeof(cl)))
    {
        return NULL;
    }

    if (!_rwFrameListInitialize(&streamStatus.fl, RpClumpGetFrame(clump)))
    {
        return NULL;
    }

    if (!_rwFrameListStreamWrite(&streamStatus.fl, stream))
    {
        _rwFrameListDeinitialize(&streamStatus.fl);
        return NULL;
    }

    streamStatus.gl.numGeoms = 0;
    if (!GeometryListInitialize(&streamStatus.gl, clump))
    {
        return NULL;
    }

    if (!GeometryListStreamWrite(&streamStatus.gl, stream))
    {
        GeometryListDeinitialize(&streamStatus.gl);
        return NULL;
    }

    streamStatus.success = TRUE;
    streamStatus.stream = stream;

    RpClumpForAllAtomics(clump, ClumpAtomicStreamWrite, &streamStatus);

    if (cl.numLights > 0 && streamStatus.success)
    {
        RpClumpForAllLights(clump, ClumpLightStreamWrite, &streamStatus);
    }

    if (cl.numCameras > 0 && streamStatus.success)
    {
        RpClumpForAllCameras(clump, ClumpCameraStreamWrite, &streamStatus);
    }

    GeometryListDeinitialize(&streamStatus.gl);
    _rwFrameListDeinitialize(&streamStatus.fl);

    if (!streamStatus.success)
    {
        return NULL;
    }

    if (!_rwPluginRegistryWriteDataChunks(&clumpTKList, stream, clump))
    {
        return NULL;
    }

    return clump;
}

RpAtomic *RpAtomicStreamWrite(RpAtomic *atomic, RwStream *stream)
{
    RpClumpStreamWriteStatus streamStatus;

    streamStatus.success = TRUE;
    streamStatus.stream = stream;
    streamStatus.fl.numFrames = 0;
    streamStatus.gl.numGeoms = 0;

    return ClumpAtomicStreamWrite(atomic, &streamStatus);
}

#ifdef NONMATCHING
/* Draft, Android's code: the original pushes ebp on entry too, inlines RpAtomicDestroy and its RpAtomicSetGeometry, and
   lays the failures out after the work, sharing the RWERROR calls through jumps, where cl keeps the first one in line. */
RpAtomic *ClumpAtomicStreamRead(RwStream *stream, rwFrameList *fl, rpGeometryList *gl)
{
    RwBool status;
    RwUInt32 size;
    RwUInt32 version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        RWERROR((E_RW_READ));
        return NULL;
    }

    if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
    {
        RpAtomic *atom;
        _rpAtomicBinary a;
        RpGeometry *geom;

        memset(&a, 0, sizeof(a));
        if (size != RwStreamRead(stream, &a, size))
        {
            RWERROR((E_RW_READ));
            return NULL;
        }

        RwMemNative32(&a, sizeof(a));

        atom = RpAtomicCreate();
        if (!atom)
        {
            return NULL;
        }

        RpAtomicSetFlags(atom, a.flags);

        if (fl->numFrames)
        {
            RpAtomicSetFrame(atom, fl->frames[a.frameIndex]);
        }

        if (gl->numGeoms)
        {
            RpAtomicSetGeometry(atom, gl->geometries[a.geomIndex], 0);
        }
        else
        {
            status = RwStreamFindChunk(stream, rwID_GEOMETRY, NULL, &version);
            if (!status)
            {
                RpAtomicDestroy(atom);
                RWERROR((E_RW_READ));
                return NULL;
            }

            if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
            {
                geom = RpGeometryStreamRead(stream);
                if (!geom)
                {
                    RpAtomicDestroy(atom);
                    RWERROR((E_RW_READ));
                    return NULL;
                }

                RpAtomicSetGeometry(atom, geom, 0);
                RpGeometryDestroy(geom);
            }
            else
            {
                RpAtomicDestroy(atom);
                RWERROR((E_RW_BADVERSION));
                return NULL;
            }
        }

        lastSeenRightsPluginId = 0;
        lastSeenExtraData = 0;

        if (!_rwPluginRegistryReadDataChunks(&atomicTKList, stream, atom))
        {
            RWERROR((E_RW_READ));
            return NULL;
        }

        if (lastSeenRightsPluginId)
        {
            _rwPluginRegistryInvokeRights(&atomicTKList, lastSeenRightsPluginId, atom, lastSeenExtraData);
        }

        return atom;
    }
    else
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }
}

#endif

#ifdef NONMATCHING
static rpGeometryList *GeometryListStreamRead(RwStream *stream, rpGeometryList *geomList)
{
    RwInt32 gl;
    RwInt32 i;
    RwUInt32 size;
    RwUInt32 version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
    {
        if (RwStreamRead(stream, &gl, sizeof(gl)) != sizeof(gl))
        {
            return NULL;
        }

        RwMemNative32(&gl, sizeof(gl));

        geomList->numGeoms = gl;

        if (gl > 0)
        {
            geomList->geometries = (RpGeometry **)RwMalloc(sizeof(RpGeometry *) * gl, rwMEMHINTDUR_EVENT | rwID_GEOMETRY);
            if (!geomList->geometries)
            {
                RWERROR((E_RW_NOMEM, sizeof(RpGeometry *) * gl));
                return NULL;
            }
        }
        else
        {
            geomList->geometries = NULL;
        }

        for (i = 0; i < gl; i++)
        {
            if (!RwStreamFindChunk(stream, rwID_GEOMETRY, NULL, &version))
            {
                return NULL;
            }

            if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
            {
                if (!(geomList->geometries[i] = RpGeometryStreamRead(stream)))
                {
                    return NULL;
                }
            }
            else
            {
                return NULL;
            }
        }

        return geomList;
    }
    else
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }
}


/* Draft, Android's code, not compared closely: the original inlines GeometryListStreamRead and RpClumpDestroy (three
   times) and gives each failure its own RWERROR and epilogue in place. */
RpClump *RpClumpStreamRead(RwStream *stream)
{
    RwBool status;
    RwUInt32 size;
    RwUInt32 version;

    status = RwStreamFindChunk(stream, rwID_STRUCT, &size, &version);
    if (!status)
    {
        RWERROR((E_RW_READ));
        return NULL;
    }

    if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
    {
        RpClump *clump;
        RpAtomic *atom;
        _rpClump cl;
        rwFrameList fl;
        rpGeometryList gl;
        RwInt32 i;
        RwUInt32 chunkversion;

        if (RwStreamRead(stream, &cl, sizeof(cl)) != sizeof(cl))
        {
            RWERROR((E_RW_READ));
            return NULL;
        }

        RwMemNative32(&cl, sizeof(cl));

        clump = RpClumpCreate();
        if (!clump)
        {
            return NULL;
        }

        status = RwStreamFindChunk(stream, rwID_FRAMELIST, NULL, &chunkversion);
        if (!status)
        {
            RpClumpDestroy(clump);
            RWERROR((E_RW_READ));
            return NULL;
        }

        if (!_rwFrameListStreamRead(stream, &fl))
        {
            RpClumpDestroy(clump);
            RWERROR((E_RW_READ));
            return NULL;
        }

        status = RwStreamFindChunk(stream, rwID_GEOMETRYLIST, NULL, &chunkversion);
        if (!status)
        {
            RWERROR((E_RW_READ));
            return NULL;
        }

        if (!GeometryListStreamRead(stream, &gl))
        {
            _rwFrameListDeinitialize(&fl);
            RpClumpDestroy(clump);
            RWERROR((E_RW_READ));
            return NULL;
        }

        RpClumpSetFrame(clump, fl.frames[0]);

        for (i = 0; i < cl.numAtomics; i++)
        {
            status = RwStreamFindChunk(stream, rwID_ATOMIC, NULL, &version);
            if (status)
            {
                atom = ClumpAtomicStreamRead(stream, &fl, &gl);
                status = (atom != NULL);
            }

            if (!status)
            {
                GeometryListDeinitialize(&gl);
                _rwFrameListDeinitialize(&fl);
                RpClumpDestroy(clump);
                RWERROR((E_RW_READ));
                return NULL;
            }

            RpClumpAddAtomic(clump, atom);
        }

        for (i = 0; i < cl.numLights; i++)
        {
            RpLight *light;
            RwInt32 frameIndex;

            status = (RwStreamFindChunk(stream, rwID_STRUCT, NULL, NULL) &&
                      RwStreamReadInt32(stream, &frameIndex, sizeof(RwInt32)));

            if (status)
            {
                status = RwStreamFindChunk(stream, rwID_LIGHT, NULL, NULL);
            }

            if (status)
            {
                light = RpLightStreamRead(stream);
                status = (light != NULL);
            }

            if (!status)
            {
                GeometryListDeinitialize(&gl);
                _rwFrameListDeinitialize(&fl);
                RpClumpDestroy(clump);
                RWERROR((E_RW_READ));
                return NULL;
            }

            RpLightSetFrame(light, fl.frames[frameIndex]);
            RpClumpAddLight(clump, light);
        }

        for (i = 0; i < cl.numCameras; i++)
        {
            RwCamera *camera;
            RwInt32 frameIndex;

            status = (RwStreamFindChunk(stream, rwID_STRUCT, NULL, NULL) &&
                      RwStreamReadInt32(stream, &frameIndex, sizeof(RwInt32)));

            if (status)
            {
                status = RwStreamFindChunk(stream, rwID_CAMERA, NULL, NULL);
            }

            if (status)
            {
                camera = RwCameraStreamRead(stream);
                status = (camera != NULL);
            }

            if (!status)
            {
                GeometryListDeinitialize(&gl);
                _rwFrameListDeinitialize(&fl);
                RpClumpDestroy(clump);
                RWERROR((E_RW_READ));
                return NULL;
            }

            RwCameraSetFrame(camera, fl.frames[frameIndex]);
            RpClumpAddCamera(clump, camera);
        }

        GeometryListDeinitialize(&gl);
        _rwFrameListDeinitialize(&fl);

        if (!_rwPluginRegistryReadDataChunks(&clumpTKList, stream, clump))
        {
            RpClumpDestroy(clump);
            RWERROR((E_RW_READ));
            return NULL;
        }

        return clump;
    }
    else
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }
}

#endif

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

#ifdef NONMATCHING
/* Draft: the original inlines RpAtomicDestroy here (cl doesn't, early=124 against 105 at /d2inlS100, where RpClumpCreate's
   112 mustn't inline), pushes all four registers on entry and keeps the inlined RpAtomicSetGeometry's frame in radius's
   argument slot. With RpAtomicDestroy __forceinline the body is the original's, but cl gives frame a slot of its own (push
   ecx) and pushes ebp, esi and edi only after the first return; nesting the rest in if (geometry) moves the pushes to the
   entry but shares the first two returns' epilogue. */
RpClump *RpClumpCreateSpace(const RwV3d *position, RwReal radius)
{
    RpClump *clump;
    RpGeometry *geometry;
    RwFrame *frame;
    RpAtomic *atomic;
    RwV3d *pos;

    geometry = RpGeometryCreateSpace(radius);
    if (!geometry)
    {
        return NULL;
    }

    frame = RwFrameCreate();
    if (!frame)
    {
        RpGeometryDestroy(geometry);
        return NULL;
    }

    pos = &RwFrameGetMatrix(frame)->pos;
    *pos = *position;

    atomic = RpAtomicCreate();
    if (!atomic)
    {
        RwFrameDestroy(frame);
        RpGeometryDestroy(geometry);
        return NULL;
    }

    clump = RpClumpCreate();
    if (!clump)
    {
        RpAtomicDestroy(atomic);
        RwFrameDestroy(frame);
        RpGeometryDestroy(geometry);
        return NULL;
    }

    RpAtomicSetFrame(atomic, frame);
    RpAtomicSetGeometry(atomic, geometry, 0);
    RpGeometryDestroy(geometry);

    RpClumpAddAtomic(clump, atomic);
    RpClumpSetFrame(clump, frame);

    return clump;
}
#endif

#ifdef NONMATCHING
#include "../src/baframe.h"

/* Android's baclump.h type */
typedef struct RpClumpCloneStatus RpClumpCloneStatus;

struct RpClumpCloneStatus
{
    RpClump *oldClump;
    RpClump *newClump;
    RwBool success;
};

/* Always inlined in the original, so it has no address: __forceinline keeps the draft linking (as #473) */
static __forceinline RpAtomic *ClumpAtomicCloneAndAttach(RpAtomic *atomic, void *pData)
{
    RpClumpCloneStatus *cloneStatus = (RpClumpCloneStatus *)pData;
    RpAtomic *newAtomic;
    RwFrame *frame;

    newAtomic = RpAtomicClone(atomic);
    if (!newAtomic)
    {
        cloneStatus->success = FALSE;
        return NULL;
    }

    frame = RpAtomicGetFrame(atomic);
    if (!frame)
    {
        RpAtomicDestroy(newAtomic);
        RWERROR((E_RP_WORLD_ATOMICNOFRAME));
        return NULL;
    }

    RpAtomicSetFrame(newAtomic, frame->root);

    RpClumpAddAtomic(cloneStatus->newClump, newAtomic);

    return atomic;
}

/* Draft: the original inlines RpClumpDestroy twice, the first time with RpClumpForAllLights and DestroyClumpLight
   inlined down to RpClumpRemoveLight and RpLightDestroy calls, jumping into the second copy's RpClumpForAllCameras, and
   inlines RpClumpForAllAtomics with ClumpAtomicCloneAndAttach (whose RpAtomicDestroy keeps RpAtomicSetGeometry as a
   call) and RpClumpAddAtomic left a call. cl keeps RpClumpDestroy a call. */
RpClump *RpClumpClone(RpClump *clump)
{
    RpClumpCloneStatus clumpCloneStatus;
    RwFrame *clone;

    clumpCloneStatus.newClump = RpClumpCreate();
    if (!clumpCloneStatus.newClump)
    {
        return NULL;
    }

    clone = _rwFrameCloneAndLinkClones(RpClumpGetFrame(clump));
    RpClumpSetFrame(clumpCloneStatus.newClump, clone);
    if (!clone)
    {
        RpClumpDestroy(clumpCloneStatus.newClump);
        return NULL;
    }

    clumpCloneStatus.oldClump = clump;
    clumpCloneStatus.success = TRUE;
    RpClumpForAllAtomics(clump, ClumpAtomicCloneAndAttach, &clumpCloneStatus);

    _rwFramePurgeClone(RpClumpGetFrame(clump));

    if (!clumpCloneStatus.success)
    {
        RpClumpDestroy(clumpCloneStatus.newClump);
        return NULL;
    }

    clumpCloneStatus.newClump->callback = clump->callback;

    _rwPluginRegistryCopyObject(&clumpTKList, clumpCloneStatus.newClump, clump);

    return clumpCloneStatus.newClump;
}
#endif
