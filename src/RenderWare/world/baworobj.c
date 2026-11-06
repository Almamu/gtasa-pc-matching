#include <rwcore.h>
#include <rpworld.h>

#include "baworobj.h"

/* RenderWare's release RWERROR (rpdbgerr.h, which needs an rpplugin.h the SDK doesn't ship), with the world plugin's ID,
 * as in bamatlst.c */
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

/* Android's (baclump.h, babinwor.h, bapipew.h, native.h): not in the SDK's headers */
RwStream *_rpReadAtomicRights(RwStream *s, RwInt32 len, void *obj, RwInt32 off, RwInt32 size);
RwStream *_rpWriteAtomicRights(RwStream *s, RwInt32 len, const void *obj, RwInt32 off, RwInt32 size);
RwInt32 _rpSizeAtomicRights(const void *obj, RwInt32 off, RwInt32 size);
RwStream *_rpReadWorldRights(RwStream *s, RwInt32 len, void *obj, RwInt32 off, RwInt32 size);
RwStream *_rpWriteWorldRights(RwStream *s, RwInt32 len, const void *obj, RwInt32 off, RwInt32 size);
RwInt32 _rpSizeWorldRights(const void *obj, RwInt32 off, RwInt32 size);
RwStream *_rpReadSectRights(RwStream *s, RwInt32 len, void *obj, RwInt32 off, RwInt32 size);
RwStream *_rpWriteSectRights(RwStream *s, RwInt32 len, const void *obj, RwInt32 off, RwInt32 size);
RwInt32 _rpSizeSectRights(const void *obj, RwInt32 off, RwInt32 size);
RwBool _rpWorldPipeAttach(void);
RwStream *_rpGeometryNativeWrite(RwStream *stream, const RpGeometry *geometry);
RpGeometry *_rpGeometryNativeRead(RwStream *stream, RpGeometry *geometry);
RwInt32 _rpGeometryNativeSize(const RpGeometry *geometry);
RwStream *_rpWorldSectorNativeWrite(RwStream *stream, const RpWorldSector *sector);
RpWorldSector *_rpWorldSectorNativeRead(RwStream *stream, RpWorldSector *sector);
RwInt32 _rpWorldSectorNativeSize(const RpWorldSector *sector);

/* The material's rights callbacks (names from the asm's labels; Android has no material rights), shaped as the
 * atomic's are */
RwStream *_rpReadMaterialRights(RwStream *s, RwInt32 len, void *obj, RwInt32 off, RwInt32 size);
RwStream *_rpWriteMaterialRights(RwStream *s, RwInt32 len, const void *obj, RwInt32 off, RwInt32 size);
RwInt32 _rpSizeMaterialRights(const void *obj, RwInt32 off, RwInt32 size);

/* RenderWare's (not in the DWARF) */
#define RWWORLDOBJGLOBAL(var) (RWPLUGINOFFSET(rpWorldObjGlobals, RwEngineInstance, worldObjModule.globalsOffset)->var)
#define WORLDCAMERAEXTFROMCAMERA(camera) ((RpWorldCameraExt *)(((RwUInt8 *)(camera)) + cameraExtOffset))
#define WORLDATOMICEXTFROMATOMIC(atomic) ((RpWorldAtomicExt *)(((RwUInt8 *)(atomic)) + atomicExtOffset))
#define WORLDCLUMPEXTFROMCLUMP(clump) ((RpWorldClumpExt *)(((RwUInt8 *)(clump)) + clumpExtOffset))
#define WORLDLIGHTEXTFROMLIGHT(light) ((RpWorldLightExt *)(((RwUInt8 *)(light)) + lightExtOffset))
#define WORLDCAMERAEXTFROMCONSTCAMERA(camera) \
    ((const RpWorldCameraExt *)(((const RwUInt8 *)(camera)) + cameraExtOffset))
#define WORLDATOMICEXTFROMCONSTATOMIC(atomic) \
    ((const RpWorldAtomicExt *)(((const RwUInt8 *)(atomic)) + atomicExtOffset))
#define WORLDCLUMPEXTFROMCONSTCLUMP(clump) ((const RpWorldClumpExt *)(((const RwUInt8 *)(clump)) + clumpExtOffset))
#define WORLDLIGHTEXTFROMCONSTLIGHT(light) ((const RpWorldLightExt *)(((const RwUInt8 *)(light)) + lightExtOffset))

/* Android's (baworobj.cpp) */
typedef struct RpWorldCameraExt RpWorldCameraExt;

struct RpWorldCameraExt
{
    RpWorldSector **frustumSectors;
    RwInt32 space;
    RwInt32 position;
    RpWorld *world;
    RwCameraBeginUpdateFunc oldBeginUpdate;
    RwCameraEndUpdateFunc oldEndUpdate;
    RwObjectHasFrameSyncFunction oldSync;
};

typedef struct RpWorldAtomicExt RpWorldAtomicExt;

struct RpWorldAtomicExt
{
    RpWorld *world;
    RwObjectHasFrameSyncFunction oldSync;
};

/* PC's has a second member Android's hasn't (RpClumpRegisterPlugin's size is 8): the frame count of the last
 * RwCameraForAllClumpsInFrustum that called the clump back (name unknown) */
typedef struct RpWorldClumpExt RpWorldClumpExt;

struct RpWorldClumpExt
{
    RpWorld *world;
    RwInt32 unk4;
};

typedef struct RpWorldLightExt RpWorldLightExt;

struct RpWorldLightExt
{
    RpWorld *world;
    RwObjectHasFrameSyncFunction oldSync;
};

/* PC's has a third member Android's hasn't (RwEngineRegisterPlugin's size is 12): the frame count that
 * RwCameraForAllClumpsInFrustum and RwCameraForAllAtomicsInFrustum step (name unknown) */
typedef struct rpWorldObjGlobals rpWorldObjGlobals;

struct rpWorldObjGlobals
{
    RwFreeList *tieFreeList;
    RwFreeList *lightTieFreeList;
    RwInt32 unk8;
};

static RwModuleInfo worldObjModule;

/* The drafts below outside #ifdef NONMATCHING stay compiled in the matching build, as a function that matches
 * refers to them or inlines them; they aren't accepted, so the asm's copies are the ones linked. */

static RwInt32 cameraExtOffset;
static RwInt32 atomicExtOffset;
static RwInt32 clumpExtOffset;
static RwInt32 lightExtOffset;

static RwInt32 _rpTieFreeListBlockSize = 256;
static RwInt32 _rpTieFreeListPreallocBlocks = 1;
static RwFreeList _rpTieFreeList;

void RpTieSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpTieFreeListBlockSize = blockSize;
    _rpTieFreeListPreallocBlocks = numBlocksToPrealloc;
}

static RwInt32 _rpLightTieFreeListBlockSize = 32;
static RwInt32 _rpLightTieFreeListPreallocBlocks = 1;
static RwFreeList _rpLightTieFreeList;

void RpLightTieSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpLightTieFreeListBlockSize = blockSize;
    _rpLightTieFreeListPreallocBlocks = numBlocksToPrealloc;
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it gives the first failure a
 * `xor eax, eax`/`ret` of its own, where cl 13 merges the two failures' returns into one. */
static void *WorldObjectOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    worldObjModule.globalsOffset = offset;

    RWWORLDOBJGLOBAL(tieFreeList) =
        RwFreeListCreateAndPreallocateSpace(sizeof(RpTie), _rpTieFreeListBlockSize, sizeof(RwUInt32),
                                            _rpTieFreeListPreallocBlocks, &_rpTieFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_WORLDMODULE);
    if (!RWWORLDOBJGLOBAL(tieFreeList))
    {
        return NULL;
    }

    RWWORLDOBJGLOBAL(lightTieFreeList) =
        RwFreeListCreateAndPreallocateSpace(sizeof(RpLightTie), _rpLightTieFreeListBlockSize, sizeof(RwUInt32),
                                            _rpLightTieFreeListPreallocBlocks, &_rpLightTieFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_WORLDMODULE);
    if (!RWWORLDOBJGLOBAL(lightTieFreeList))
    {
        RwFreeListDestroy(RWWORLDOBJGLOBAL(tieFreeList));
        RWWORLDOBJGLOBAL(tieFreeList) = NULL;
        return NULL;
    }

    RWSRCGLOBAL(renderFrame) = 1;
    RWWORLDOBJGLOBAL(unk8) = 0;

    worldObjModule.numInstances++;

    return instance;
}

static void *WorldObjectClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (RWWORLDOBJGLOBAL(lightTieFreeList))
    {
        RwFreeListDestroy(RWWORLDOBJGLOBAL(lightTieFreeList));
        RWWORLDOBJGLOBAL(lightTieFreeList) = NULL;
    }

    if (RWWORLDOBJGLOBAL(tieFreeList))
    {
        RwFreeListDestroy(RWWORLDOBJGLOBAL(tieFreeList));
        RWWORLDOBJGLOBAL(tieFreeList) = NULL;
    }

    worldObjModule.numInstances--;

    return instance;
}

static RwBool SectorsInFrustumDeinitialise(RpWorldCameraExt *cameraExt)
{
    if (cameraExt->frustumSectors)
    {
        RwFree(cameraExt->frustumSectors);
    }

    cameraExt->frustumSectors = NULL;
    cameraExt->space = 0;
    cameraExt->position = 0;

    return TRUE;
}

/* FAKEMATCH (#473): the SDK's compiler inlines this into WorldCameraSync, and cl 13 only does when it's __forceinline
 * */
static __forceinline RwBool SectorsInFrustumAddSpace(RpWorldCameraExt *cameraExt, RwInt32 nNum)
{
    RwInt32 memSize;
    RpWorldSector **newFrustumSectors;

    memSize = (cameraExt->space + nNum) * sizeof(RpWorldSector *);
    if (cameraExt->frustumSectors)
    {
        newFrustumSectors = (RpWorldSector **)RwRealloc(cameraExt->frustumSectors, memSize,
                                                        rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_WORLDMODULE);
    }
    else
    {
        newFrustumSectors =
            (RpWorldSector **)RwMalloc(memSize, rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_WORLDMODULE);
    }

    if (!newFrustumSectors)
    {
        RWERROR((E_RW_NOMEM, memSize));
        return FALSE;
    }

    cameraExt->frustumSectors = newFrustumSectors;
    cameraExt->space += nNum;

    return TRUE;
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and its compiler adds the
 * extension's offset to the object once and addresses the members from the sum, where cl 13 folds the offset into each
 * address, and it stores the camera back into its argument's slot before the tail call. */
static RwCamera *WorldCameraBeginUpdate(RwCamera *camera)
{
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(camera);

    RWSRCGLOBAL(curWorld) = cameraExt->world;
    RWSRCGLOBAL(renderFrame)++;

    return cameraExt->oldBeginUpdate(camera);
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it loads RwEngineInstance
 * first and adds the extension's offset to the camera, where cl 13 folds the offset into the jump's address. */
static RwCamera *WorldCameraEndUpdate(RwCamera *camera)
{
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(camera);

    RWSRCGLOBAL(curWorld) = NULL;

    return cameraExt->oldEndUpdate(camera);
}

/* FAKEMATCH (#473): the SDK's compiler inlines this into WorldCameraSync, and cl 13 only does when it's __forceinline
 * */
static __forceinline RpWorld *WorldSyncCamera(RpWorld *world, RwCamera *camera)
{
    RpSector *spaStack[rpWORLDMAXBSPDEPTH];
    RpSector *spSect;
    RwV3d vViewPoint;
    RwV3d inf, sup;
    const RwFrustumPlane *plpPlanes;
    RpWorldCameraExt *cameraExt;
    RwBool goBackToFront;
    RwInt32 nStack;
    RwInt32 position;
    RwStandardFunc hintRenderFront2Back;

    position = 0;
    hintRenderFront2Back = RWSRCGLOBAL(stdFunc[rwSTANDARDHINTRENDERF2B]);

    cameraExt = WORLDCAMERAEXTFROMCAMERA(camera);
    vViewPoint = RwFrameGetLTM(RwCameraGetFrame(camera))->pos;
    inf = camera->frustumBoundBox.inf;
    sup = camera->frustumBoundBox.sup;

    goBackToFront = (world->renderOrder == rpWORLDRENDERBACK2FRONT);
    nStack = 0;
    spSect = cameraExt->world->rootSector;
    plpPlanes = camera->frustumPlanes;

    do
    {
        const RwBool isAtomic = (spSect->type < 0);

        if (isAtomic)
        {
            RwBool outside;
            RwInt32 i;
            RpWorldSector *worldSector = (RpWorldSector *)spSect;
            const RwV3d *const base = (const RwV3d *)&worldSector->boundingBox;

            outside = FALSE;
            for (i = 0; i < 6; i++)
            {
                RwV3d vCorner;
                RwSplitBits sbSide;

                vCorner.x = base[plpPlanes[i].closestX].x;
                vCorner.y = base[plpPlanes[i].closestY].y;
                vCorner.z = base[plpPlanes[i].closestZ].z;

                sbSide.nReal = RwV3dDotProduct(&vCorner, &plpPlanes[i].plane.normal) - plpPlanes[i].plane.distance;
                if (sbSide.nInt > 0)
                {
                    outside = TRUE;
                    break;
                }
            }

            if (!outside)
            {
                if (position >= cameraExt->space)
                {
                    const RwInt32 nNum = 50;

                    if (!SectorsInFrustumAddSpace(cameraExt, nNum))
                    {
                        break;
                    }
                }

                cameraExt->frustumSectors[position++] = worldSector;
            }

            spSect = spaStack[nStack--];
        }
        else
        {
            RpPlaneSector *pspPlane = (RpPlaneSector *)spSect;
            RwSplitBits sbLeft;
            RwSplitBits sbRight;

            sbLeft.nReal = GETCOORD(inf, pspPlane->type) - pspPlane->leftValue;
            sbRight.nReal = pspPlane->rightValue - GETCOORD(sup, pspPlane->type);

            if ((sbLeft.nInt < 0) && (sbRight.nInt < 0))
            {
                const RwBool viewPointIsHigher = (GETCOORD(vViewPoint, pspPlane->type) > pspPlane->value);

                if (viewPointIsHigher ^ goBackToFront)
                {
                    spSect = pspPlane->rightSubTree;
                    spaStack[++nStack] = pspPlane->leftSubTree;
                }
                else
                {
                    spSect = pspPlane->leftSubTree;
                    spaStack[++nStack] = pspPlane->rightSubTree;
                }
            }
            else
            {
                spSect = (sbLeft.nInt < 0) ? pspPlane->leftSubTree : pspPlane->rightSubTree;
            }
        }
    } while (nStack >= 0);

    cameraExt->position = position;

    /* not in Android */
    hintRenderFront2Back(NULL, NULL, (world->renderOrder == rpWORLDRENDERFRONT2BACK));

    return world;
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it saves esi and edi on
 * entry and ebx after the first test, where cl 13 saves ebx and esi, and their registers and stack slots differ from
 * there on. */
static RwObjectHasFrame *WorldCameraSync(RwObjectHasFrame *object)
{
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(object);

    if (cameraExt->oldSync(object))
    {
        RwCamera *camera = (RwCamera *)object;
        RpWorld *world = cameraExt->world;

        if (world)
        {
            WorldSyncCamera(world, camera);
        }

        return object;
    }

    return NULL;
}

/* FAKEMATCH (#473): the SDK's compiler inlines this into WorldCopyCameraExt, and cl 13 only does when it's
 * __forceinline */
__forceinline RpWorld *RpWorldAddCamera(RpWorld *world, RwCamera *camera)
{
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(camera);
    RwFrame *frame = RwCameraGetFrame(camera);

    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    cameraExt->world = world;

    return world;
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and its compiler adds the
 * extension's offset to the object once and addresses the members from the sum, where cl 13 folds the offset into each
 * address. */
static void *WorldInitCameraExt(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(object);
    RwCamera *camera = (RwCamera *)object;

    cameraExt->frustumSectors = NULL;
    cameraExt->space = 0;
    cameraExt->position = 0;

    cameraExt->oldBeginUpdate = camera->beginUpdate;
    cameraExt->oldEndUpdate = camera->endUpdate;
    cameraExt->oldSync = camera->object.sync;

    camera->object.sync = WorldCameraSync;
    camera->beginUpdate = WorldCameraBeginUpdate;
    camera->endUpdate = WorldCameraEndUpdate;

    cameraExt->world = NULL;

    return object;
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it computes both extensions'
 * addresses up front and reloads cameraExtOffset in the inlined RpWorldAddCamera, where cl 13 reuses the first. */
static void *WorldCopyCameraExt(void *dstObject, const void *srcObject, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    RpWorldCameraExt *dstCameraExt = WORLDCAMERAEXTFROMCAMERA(dstObject);
    const RpWorldCameraExt *srcCameraExt = WORLDCAMERAEXTFROMCAMERA(srcObject);

    dstCameraExt->frustumSectors = NULL;
    dstCameraExt->space = 0;
    dstCameraExt->position = 0;

    if (srcCameraExt->world)
    {
        RpWorldAddCamera(srcCameraExt->world, (RwCamera *)dstObject);
    }

    return dstObject;
}

static void *WorldDeInitCameraExt(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(object);
    RwCamera *camera = (RwCamera *)object;

    SectorsInFrustumDeinitialise(cameraExt);

    camera->beginUpdate = cameraExt->oldBeginUpdate;
    camera->endUpdate = cameraExt->oldEndUpdate;
    camera->object.sync = cameraExt->oldSync;

    return object;
}

RwBool _rpLightTieDestroy(RpLightTie *tie)
{
    rwLinkListRemoveLLLink(&tie->WorldSectorInLight);
    rwLinkListRemoveLLLink(&tie->lightInWorldSector);

    RwFreeListFree(RWWORLDOBJGLOBAL(lightTieFreeList), tie);

    return TRUE;
}

RwBool _rpTieDestroy(RpTie *tie)
{
    if (tie->apAtom && tie->worldSector)
    {
        rwLinkListRemoveLLLink(&tie->lWorldSectorInAtomic);
        rwLinkListRemoveLLLink(&tie->lAtomicInWorldSector);

        RwFreeListFree(RWWORLDOBJGLOBAL(tieFreeList), tie);
    }

    return TRUE;
}

/* FAKEMATCH (#473): the SDK's compiler inlines this into WorldAtomicSync, WorldDeInitAtomicExt and RpWorldRemoveAtomic,
 * and cl 13 only does when it's __forceinline */
static __forceinline void AtomicDestroyTies(RpAtomic *atomic)
{
    RwLLLink *cur, *end;
    RpTie *tie;

    cur = rwLinkListGetFirstLLLink(&atomic->llWorldSectorsInAtomic);
    end = rwLinkListGetTerminator(&atomic->llWorldSectorsInAtomic);
    while (cur != end)
    {
        tie = rwLLLinkGetData(cur, RpTie, lWorldSectorInAtomic);
        cur = rwLLLinkGetNext(cur);
        _rpTieDestroy(tie);
    }
}

/* Ties the atomic to every world sector its bounding sphere's box reaches (PC's sectors have only the one list of
 * atomics).
 * FAKEMATCH (#473): the SDK's compiler inlines this into WorldAtomicSync, and cl 13 only does when it's __forceinline
 * */
static __forceinline void WorldAttachAtomicSphere(RpWorld *world, RpAtomic *atomic)
{
    RpSector *spaStack[rpWORLDMAXBSPDEPTH];
    RwInt32 nStack;
    const RwSphere *worldSphere;
    RpSector *spSect;
    RwV3d inf, sup;

    worldSphere = RpAtomicGetWorldBoundingSphere(atomic);
    inf = worldSphere->center;
    sup = worldSphere->center;
    inf.x -= worldSphere->radius;
    inf.y -= worldSphere->radius;
    inf.z -= worldSphere->radius;
    sup.x += worldSphere->radius;
    sup.y += worldSphere->radius;
    sup.z += worldSphere->radius;

    spSect = world->rootSector;
    nStack = 0;

    do
    {
        if (spSect->type < 0)
        {
            RpTie *tie = (RpTie *)RwFreeListAlloc(RWWORLDOBJGLOBAL(tieFreeList), rwMEMHINTDUR_EVENT | rwID_WORLDMODULE);

            tie->worldSector = (RpWorldSector *)spSect;
            tie->apAtom = atomic;

            rwLinkListAddLLLink(&((RpWorldSector *)spSect)->collAtomicsInWorldSector, &tie->lAtomicInWorldSector);
            rwLinkListAddLLLink(&atomic->llWorldSectorsInAtomic, &tie->lWorldSectorInAtomic);

            spSect = spaStack[nStack--];
        }
        else
        {
            RpPlaneSector *pspPlane = (RpPlaneSector *)spSect;

            if (GETCOORD(inf, pspPlane->type) < pspPlane->leftValue)
            {
                spSect = pspPlane->leftSubTree;
                if (pspPlane->rightValue < GETCOORD(sup, pspPlane->type))
                {
                    spaStack[++nStack] = pspPlane->rightSubTree;
                }
            }
            else if (pspPlane->rightValue < GETCOORD(sup, pspPlane->type))
            {
                spSect = pspPlane->rightSubTree;
            }
            else
            {
                spSect = spaStack[nStack--];
            }
        }
    } while (nStack >= 0);
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it keeps the world in a
 * stack slot (a 0x11c frame) and puts the failed sync's return at the end, where cl 13 keeps it in ebx (0x118) and
 * returns early. */
static RwObjectHasFrame *WorldAtomicSync(RwObjectHasFrame *type)
{
    RpAtomic *atomic = (RpAtomic *)type;
    RpWorldAtomicExt *atomicExt = WORLDATOMICEXTFROMATOMIC(atomic);

    if (!atomicExt->oldSync(type))
    {
        return NULL;
    }

    {
        RpWorld *world = atomicExt->world;

        if (world)
        {
            AtomicDestroyTies(atomic);
            WorldAttachAtomicSphere(world, atomic);
        }
    }

    return type;
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and its compiler adds the
 * extension's offset to the object once and addresses the members from the sum, where cl 13 folds the offset into each
 * address. */
static void *WorldInitAtomicExt(void *object, RwInt32 offset, RwInt32 size)
{
    RpWorldAtomicExt *atomicExt = WORLDATOMICEXTFROMATOMIC(object);
    RpAtomic *atomic = (RpAtomic *)object;

    atomicExt->world = NULL;
    atomic->renderFrame = RWSRCGLOBAL(renderFrame) - 1;

    atomicExt->oldSync = atomic->object.sync;
    atomic->object.sync = WorldAtomicSync;

    return object;
}

static void *WorldCopyAtomicExt(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size)
{
    return dstObject;
}

static void *WorldDeInitAtomicExt(void *object, RwInt32 offset, RwInt32 size)
{
    RpWorldAtomicExt *atomicExt = WORLDATOMICEXTFROMATOMIC(object);
    RpAtomic *atomic = (RpAtomic *)object;

    AtomicDestroyTies(atomic);

    atomic->object.sync = atomicExt->oldSync;

    return object;
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and its compiler adds the
 * extension's offset to the object once and addresses the members from the sum, where cl 13 folds the offset into each
 * address. */
static void *WorldInitClumpExt(void *object, RwInt32 offset, RwInt32 size)
{
    RpWorldClumpExt *clumpExt = WORLDCLUMPEXTFROMCLUMP(object);

    clumpExt->world = NULL;
    clumpExt->unk4 = RWWORLDOBJGLOBAL(unk8);

    return object;
}

static void *WorldCopyClumpExt(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size)
{
    const RpWorldClumpExt *srcClumpExt = WORLDCLUMPEXTFROMCLUMP(srcObject);

    if (srcClumpExt->world)
    {
        RpWorldAddClump(srcClumpExt->world, (RpClump *)dstObject);
    }

    return dstObject;
}

static void *WorldDeInitClumpExt(void *object, RwInt32 offset, RwInt32 size)
{
    return object;
}

/* FAKEMATCH (#473): the SDK's compiler inlines this into WorldLightSync, WorldDeInitLightExt and RpWorldRemoveLight,
 * and cl 13 only does when it's __forceinline */
static __forceinline void LightDestroyTies(RpLight *light)
{
    RwLLLink *cur, *end;
    RpLightTie *tie;

    cur = rwLinkListGetFirstLLLink(&light->WorldSectorsInLight);
    end = rwLinkListGetTerminator(&light->WorldSectorsInLight);
    while (cur != end)
    {
        tie = rwLLLinkGetData(cur, RpLightTie, WorldSectorInLight);
        cur = rwLLLinkGetNext(cur);
        _rpLightTieDestroy(tie);
    }
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it keeps the world and the
 * frame in stack slots (a 0x128 frame) and saves ebx and edi later, where cl 13 keeps the world in ebx (0x11c). */
static RwObjectHasFrame *WorldLightSync(RwObjectHasFrame *object)
{
    RpLight *light = (RpLight *)object;
    RpWorldLightExt *lightExt = WORLDLIGHTEXTFROMLIGHT(light);

    if (lightExt->oldSync(object))
    {
        RpWorld *world;
        RwFrame *lightFrame;
        RpLightType type = RpLightGetType(light);

        /* local lights (point and spot types) are tied to the sectors their range's box reaches, as atomics are */
        if (type >= rpLIGHTPOINT)
        {
            world = lightExt->world;
            lightFrame = RpLightGetFrame(light);

            if (world && lightFrame)
            {
                RpSector *sect;
                RpSector *spaStack[rpWORLDMAXBSPDEPTH];
                RwInt32 nStack;
                RwV3d inf, sup;
                RwReal radius;

                radius = light->radius;

                LightDestroyTies(light);

                sup = inf = RwFrameGetLTM(lightFrame)->pos;
                sup.x += radius;
                sup.y += radius;
                sup.z += radius;
                inf.x -= radius;
                inf.y -= radius;
                inf.z -= radius;

                sect = world->rootSector;
                nStack = 0;

                do
                {
                    if (sect->type < 0)
                    {
                        RpLightTie *tie = (RpLightTie *)RwFreeListAlloc(RWWORLDOBJGLOBAL(lightTieFreeList),
                                                                        rwMEMHINTDUR_EVENT | rwID_WORLDMODULE);

                        tie->sect = (RpWorldSector *)sect;
                        tie->light = light;

                        rwLinkListAddLLLink(&((RpWorldSector *)sect)->lightsInWorldSector, &tie->lightInWorldSector);
                        rwLinkListAddLLLink(&light->WorldSectorsInLight, &tie->WorldSectorInLight);

                        sect = spaStack[nStack--];
                    }
                    else
                    {
                        RpPlaneSector *pspPlane = (RpPlaneSector *)sect;

                        if (GETCOORD(inf, pspPlane->type) < pspPlane->leftValue)
                        {
                            sect = pspPlane->leftSubTree;
                            if (pspPlane->rightValue < GETCOORD(sup, pspPlane->type))
                            {
                                spaStack[++nStack] = pspPlane->rightSubTree;
                            }
                        }
                        else if (pspPlane->rightValue < GETCOORD(sup, pspPlane->type))
                        {
                            sect = pspPlane->rightSubTree;
                        }
                        else
                        {
                            sect = spaStack[nStack--];
                        }
                    }
                } while (nStack >= 0);
            }
        }

        return object;
    }

    RWERROR((E_RW_NULLP));
    return object;
}

/* FAKEMATCH (#473): the SDK's compiler inlines this into WorldCopyLightExt, and cl 13 only does when it's __forceinline
 * */
__forceinline RpWorld *RpWorldAddLight(RpWorld *world, RpLight *light)
{
    RpWorldLightExt *lightExt = WORLDLIGHTEXTFROMLIGHT(light);

    lightExt->world = world;

    if (RpLightGetType(light) < rpLIGHTPOINT)
    {
        rwLinkListAddLLLink(&world->directionalLightList, &light->inWorld);
    }
    else
    {
        RwFrame *frame = RpLightGetFrame(light);

        if (frame)
        {
            RwFrameUpdateObjects(frame);
        }

        rwLinkListAddLLLink(&world->lightList, &light->inWorld);
    }

    return world;
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and its compiler adds the
 * extension's offset to the object once and addresses the members from the sum, where cl 13 folds the offset into each
 * address. */
static void *WorldInitLightExt(void *object, RwInt32 offset, RwInt32 size)
{
    RpLight *light = (RpLight *)object;
    RpWorldLightExt *lightExt = WORLDLIGHTEXTFROMLIGHT(light);

    lightExt->world = NULL;

    lightExt->oldSync = light->object.sync;
    light->object.sync = WorldLightSync;

    return object;
}

static void *WorldCopyLightExt(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size)
{
    const RpWorldLightExt *srcLightExt = WORLDLIGHTEXTFROMLIGHT(srcObject);

    if (srcLightExt->world)
    {
        RpWorldAddLight(srcLightExt->world, (RpLight *)dstObject);
    }

    return dstObject;
}

static void *WorldDeInitLightExt(void *object, RwInt32 offset, RwInt32 size)
{
    RpLight *light = (RpLight *)object;

    LightDestroyTies(light);

    return object;
}

static RwStream *writeGeometryMesh(RwStream *stream, RwInt32 binaryLength, const void *object, RwInt32 offsetInObject,
                                   RwInt32 sizeInObject)
{
    const RpGeometry *geometry = (const RpGeometry *)object;

    return _rpMeshWrite(geometry->mesh, geometry, stream, &geometry->matList);
}

static RwStream *readGeometryMesh(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                  RwInt32 sizeInObject)
{
    RpGeometry *geometry = (RpGeometry *)object;

    geometry->mesh = _rpMeshRead(stream, geometry, &geometry->matList);
    if (!geometry->mesh)
    {
        return NULL;
    }

    return stream;
}

static RwInt32 sizeGeometryMesh(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const RpGeometry *geometry = (const RpGeometry *)object;

    return _rpMeshSize(geometry->mesh, geometry);
}

static RwStream *writeGeometryNative(RwStream *stream, RwInt32 binaryLength, const void *object, RwInt32 offsetInObject,
                                     RwInt32 sizeInObject)
{
    const RpGeometry *geometry = (const RpGeometry *)object;

    return _rpGeometryNativeWrite(stream, geometry);
}

static RwStream *readGeometryNative(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                    RwInt32 sizeInObject)
{
    RpGeometry *geometry = (RpGeometry *)object;

    if (!_rpGeometryNativeRead(stream, geometry))
    {
        return NULL;
    }

    return stream;
}

static RwInt32 sizeGeometryNative(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const RpGeometry *geometry = (const RpGeometry *)object;

    return _rpGeometryNativeSize(geometry);
}

static RwStream *writeWorldSectorNative(RwStream *stream, RwInt32 binaryLength, const void *object,
                                        RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const RpWorldSector *sector = (const RpWorldSector *)object;

    return _rpWorldSectorNativeWrite(stream, sector);
}

static RwStream *readWorldSectorNative(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                       RwInt32 sizeInObject)
{
    RpWorldSector *sector = (RpWorldSector *)object;

    if (!_rpWorldSectorNativeRead(stream, sector))
    {
        return NULL;
    }

    return stream;
}

static RwInt32 sizeWorldSectorNative(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const RpWorldSector *sector = (const RpWorldSector *)object;

    return _rpWorldSectorNativeSize(sector);
}

static RwStream *writeSectorMesh(RwStream *stream, RwInt32 binaryLength, const void *object, RwInt32 offsetInObject,
                                 RwInt32 sizeInObject)
{
    const RpWorldSector *sector = (const RpWorldSector *)object;
    const RpWorld *world = RpWorldSectorGetWorld(sector);

    return _rpMeshWrite(sector->mesh, world, stream, &world->matList);
}

static RwStream *readSectorMesh(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                RwInt32 sizeInObject)
{
    RpWorldSector *sector = (RpWorldSector *)object;
    const RpWorld *world = RpWorldSectorGetWorld(sector);

    sector->mesh = _rpMeshRead(stream, world, &world->matList);
    if (!sector->mesh)
    {
        return NULL;
    }

    return stream;
}

static RwInt32 sizeSectorMesh(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const RpWorldSector *sector = (const RpWorldSector *)object;

    return _rpMeshSize(sector->mesh, RpWorldSectorGetWorld(sector));
}

RwBool _rpWorldObjRegisterExtensions(void)
{
    RwInt32 status;

    status = RwEngineRegisterPlugin(sizeof(rpWorldObjGlobals), rwID_WORLDOBJMODULE, WorldObjectOpen, WorldObjectClose);

    cameraExtOffset = RwCameraRegisterPlugin(sizeof(RpWorldCameraExt), rwID_WORLDOBJMODULE, WorldInitCameraExt,
                                             WorldDeInitCameraExt, WorldCopyCameraExt);
    status |= cameraExtOffset;

    atomicExtOffset = RpAtomicRegisterPlugin(sizeof(RpWorldAtomicExt), rwID_WORLDOBJMODULE, WorldInitAtomicExt,
                                             WorldDeInitAtomicExt, WorldCopyAtomicExt);
    status |= atomicExtOffset;

    clumpExtOffset = RpClumpRegisterPlugin(sizeof(RpWorldClumpExt), rwID_WORLDOBJMODULE, WorldInitClumpExt,
                                           WorldDeInitClumpExt, WorldCopyClumpExt);
    status |= clumpExtOffset;

    lightExtOffset = RpLightRegisterPlugin(sizeof(RpWorldLightExt), rwID_WORLDOBJMODULE, WorldInitLightExt,
                                           WorldDeInitLightExt, WorldCopyLightExt);
    status |= lightExtOffset;

    status |= RpGeometryRegisterPlugin(0, rwID_BINMESHPLUGIN, NULL, NULL, NULL);
    status |= RpWorldSectorRegisterPlugin(0, rwID_BINMESHPLUGIN, NULL, NULL, NULL);
    status |= RpGeometryRegisterPluginStream(rwID_BINMESHPLUGIN, readGeometryMesh, writeGeometryMesh, sizeGeometryMesh);
    status |= RpWorldSectorRegisterPluginStream(rwID_BINMESHPLUGIN, readSectorMesh, writeSectorMesh, sizeSectorMesh);

    status |= RpGeometryRegisterPlugin(0, rwID_NATIVEDATAPLUGIN, NULL, NULL, NULL);
    status |= RpWorldSectorRegisterPlugin(0, rwID_NATIVEDATAPLUGIN, NULL, NULL, NULL);
    status |= RpGeometryRegisterPluginStream(rwID_NATIVEDATAPLUGIN, readGeometryNative, writeGeometryNative,
                                             sizeGeometryNative);
    status |= RpWorldSectorRegisterPluginStream(rwID_NATIVEDATAPLUGIN, readWorldSectorNative, writeWorldSectorNative,
                                                sizeWorldSectorNative);

    status |= RpAtomicRegisterPlugin(0, rwID_RIGHTTORENDER, NULL, NULL, NULL);
    status |= RpAtomicRegisterPluginStream(rwID_RIGHTTORENDER, _rpReadAtomicRights, _rpWriteAtomicRights,
                                           _rpSizeAtomicRights);
    status |= RpWorldRegisterPlugin(0, rwID_RIGHTTORENDER, NULL, NULL, NULL);
    status |=
        RpWorldRegisterPluginStream(rwID_RIGHTTORENDER, _rpReadWorldRights, _rpWriteWorldRights, _rpSizeWorldRights);
    status |= RpWorldSectorRegisterPlugin(0, rwID_RIGHTTORENDER, NULL, NULL, NULL);
    status |=
        RpWorldSectorRegisterPluginStream(rwID_RIGHTTORENDER, _rpReadSectRights, _rpWriteSectRights, _rpSizeSectRights);

    /* not in Android */
    status |= RpMaterialRegisterPlugin(0, rwID_RIGHTTORENDER, NULL, NULL, NULL);
    status |= RpMaterialRegisterPluginStream(rwID_RIGHTTORENDER, _rpReadMaterialRights, _rpWriteMaterialRights,
                                             _rpSizeMaterialRights);

    if (status < 0)
    {
        return FALSE;
    }

    if (!_rpWorldPipeAttach())
    {
        return FALSE;
    }

    return TRUE;
}

/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and its compiler adds the
 * extension's offset to the object once and addresses the members from the sum, where cl 13 folds the offset into each
 * address (it stays compiled in the matching build, as WorldRemoveClumpCamera inlines it and matches). */
/* PC's doesn't free the camera's list of sectors, as Android's does */
RpWorld *RpWorldRemoveCamera(RpWorld *world, RwCamera *camera)
{
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(camera);

    if (cameraExt->world)
    {
        cameraExt->world = NULL;
        cameraExt->position = 0;

        return world;
    }

    return NULL;
}

RpWorld *RwCameraGetWorld(const RwCamera *camera)
{
    const RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCONSTCAMERA(camera);

    return cameraExt->world;
}

RpWorld *RpWorldAddAtomic(RpWorld *world, RpAtomic *atomic)
{
    RpWorldAtomicExt *atomicExt = WORLDATOMICEXTFROMATOMIC(atomic);
    RwFrame *frame = RpAtomicGetFrame(atomic);

    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    atomicExt->world = world;

    return world;
}

/* FAKEMATCH (#473): the SDK's compiler inlines this into WorldRemoveClumpAtomic, and cl 13 only does when it's
 * __forceinline */
__forceinline RpWorld *RpWorldRemoveAtomic(RpWorld *world, RpAtomic *atomic)
{
    RpWorldAtomicExt *atomicExt = WORLDATOMICEXTFROMATOMIC(atomic);

    if (atomic->repEntry)
    {
        RwResourcesFreeResEntry(atomic->repEntry);
    }

    AtomicDestroyTies(atomic);

    atomicExt->world = NULL;

    return world;
}

RpWorld *RpAtomicGetWorld(const RpAtomic *atomic)
{
    const RpWorldAtomicExt *atomicExt = WORLDATOMICEXTFROMCONSTATOMIC(atomic);

    return atomicExt->world;
}

#ifdef NONMATCHING
/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it loads the atomic into eax
 * and reloads it for the return, where cl 13 keeps it in ecx and gives the empty list a return of its own. */
RpAtomic *RpAtomicForAllWorldSectors(RpAtomic *atomic, RpWorldSectorCallBack callback, void *data)
{
    RwLLLink *cur, *end;

    cur = rwLinkListGetFirstLLLink(&atomic->llWorldSectorsInAtomic);
    end = rwLinkListGetTerminator(&atomic->llWorldSectorsInAtomic);
    while (cur != end)
    {
        RpTie *tie = rwLLLinkGetData(cur, RpTie, lWorldSectorInAtomic);
        RwLLLink *next = rwLLLinkGetNext(cur);

        if (!callback(tie->worldSector, data))
        {
            break;
        }
        cur = next;
    }

    return atomic;
}
#endif

#ifdef NONMATCHING
/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it loads the sector before
 * saving the registers and takes the list's address with lea, where cl 13 loads it after and adds. */
/* PC's sectors have only the one list of atomics, so this is RpWorldSectorForAllCollisionAtomics */
RpWorldSector *RpWorldSectorForAllAtomics(RpWorldSector *sector, RpAtomicCallBack callback, void *data)
{
    RwLLLink *cur, *end;
    RpTie dummyTie;

    dummyTie.apAtom = NULL;
    dummyTie.worldSector = NULL;

    cur = rwLinkListGetFirstLLLink(&sector->collAtomicsInWorldSector);
    end = rwLinkListGetTerminator(&sector->collAtomicsInWorldSector);
    while (cur != end)
    {
        RpTie *tie = rwLLLinkGetData(cur, RpTie, lAtomicInWorldSector);

        dummyTie.lAtomicInWorldSector.next = cur->next;
        dummyTie.lAtomicInWorldSector.prev = cur;
        cur->next->prev = &dummyTie.lAtomicInWorldSector;
        cur->next = &dummyTie.lAtomicInWorldSector;

        if (tie->apAtom)
        {
            if (!callback(tie->apAtom, data))
            {
                rwLinkListRemoveLLLink(&dummyTie.lAtomicInWorldSector);
                return sector;
            }
        }

        cur = dummyTie.lAtomicInWorldSector.next;
        rwLinkListRemoveLLLink(&dummyTie.lAtomicInWorldSector);
    }

    return sector;
}
#endif

#ifdef NONMATCHING
/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it loads the sector before
 * saving the registers and takes the list's address with lea, where cl 13 loads it after and adds. */
RpWorldSector *RpWorldSectorForAllCollisionAtomics(RpWorldSector *sector, RpAtomicCallBack callback, void *data)
{
    RwLLLink *cur, *end;
    RpTie dummyTie;

    dummyTie.apAtom = NULL;
    dummyTie.worldSector = NULL;

    cur = rwLinkListGetFirstLLLink(&sector->collAtomicsInWorldSector);
    end = rwLinkListGetTerminator(&sector->collAtomicsInWorldSector);
    while (cur != end)
    {
        RpTie *tie = rwLLLinkGetData(cur, RpTie, lAtomicInWorldSector);

        dummyTie.lAtomicInWorldSector.next = cur->next;
        dummyTie.lAtomicInWorldSector.prev = cur;
        cur->next->prev = &dummyTie.lAtomicInWorldSector;
        cur->next = &dummyTie.lAtomicInWorldSector;

        if (tie->apAtom)
        {
            if (!callback(tie->apAtom, data))
            {
                rwLinkListRemoveLLLink(&dummyTie.lAtomicInWorldSector);
                return sector;
            }
        }

        cur = dummyTie.lAtomicInWorldSector.next;
        rwLinkListRemoveLLLink(&dummyTie.lAtomicInWorldSector);
    }

    return sector;
}
#endif

#ifdef NONMATCHING
/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it unlinks the dummy tie
 * before restoring the registers on the sector loop's early return, where cl 13 interleaves them. */
RpWorldSector *RpWorldSectorForAllLights(RpWorldSector *sector, RpLightCallBack callback, void *data)
{
    RwLLLink *cur, *end;
    RpWorld *world;
    RpLightTie dummyTie;

    dummyTie.light = NULL;
    dummyTie.sect = NULL;

    cur = rwLinkListGetFirstLLLink(&sector->lightsInWorldSector);
    end = rwLinkListGetTerminator(&sector->lightsInWorldSector);
    while (cur != end)
    {
        RpLightTie *lightTie = rwLLLinkGetData(cur, RpLightTie, lightInWorldSector);

        dummyTie.lightInWorldSector.next = cur->next;
        dummyTie.lightInWorldSector.prev = cur;
        cur->next->prev = &dummyTie.lightInWorldSector;
        cur->next = &dummyTie.lightInWorldSector;

        if (lightTie->light)
        {
            if (!callback(lightTie->light, data))
            {
                rwLinkListRemoveLLLink(&dummyTie.lightInWorldSector);
                return sector;
            }
        }

        cur = dummyTie.lightInWorldSector.next;
        rwLinkListRemoveLLLink(&dummyTie.lightInWorldSector);
    }

    world = RpWorldSectorGetWorld(sector);
    if (world)
    {
        cur = rwLinkListGetFirstLLLink(&world->directionalLightList);
        end = rwLinkListGetTerminator(&world->directionalLightList);
        while (cur != end)
        {
            RpLight *light = rwLLLinkGetData(cur, RpLight, inWorld);

            dummyTie.lightInWorldSector.next = cur->next;
            dummyTie.lightInWorldSector.prev = cur;
            cur->next->prev = &dummyTie.lightInWorldSector;
            cur->next = &dummyTie.lightInWorldSector;

            if (light)
            {
                if (!callback(light, data))
                {
                    rwLinkListRemoveLLLink(&dummyTie.lightInWorldSector);
                    return sector;
                }
            }

            cur = dummyTie.lightInWorldSector.next;
            rwLinkListRemoveLLLink(&dummyTie.lightInWorldSector);
        }
    }

    return sector;
}
#endif

static RpAtomic *WorldAddClumpAtomic(RpAtomic *atomic, void *data)
{
    RpWorldAddAtomic((RpWorld *)data, atomic);

    return atomic;
}

static RpLight *WorldAddClumpLight(RpLight *light, void *data)
{
    RpWorldAddLight((RpWorld *)data, light);

    return light;
}

static RwCamera *WorldAddClumpCamera(RwCamera *camera, void *data)
{
    RpWorldAddCamera((RpWorld *)data, camera);

    return camera;
}

/* PC's doesn't check the clump isn't in a world already, as Android's does */
RpWorld *RpWorldAddClump(RpWorld *world, RpClump *clump)
{
    RpWorldClumpExt *clumpExt = WORLDCLUMPEXTFROMCLUMP(clump);
    RwFrame *clumpFrame = RpClumpGetFrame(clump);

    rwLinkListAddLLLink(&world->clumpList, &clump->inWorldLink);
    world->numClumpsInWorld++;
    clumpExt->world = world;

    RpClumpForAllAtomics(clump, WorldAddClumpAtomic, world);
    RpClumpForAllLights(clump, WorldAddClumpLight, world);
    RpClumpForAllCameras(clump, WorldAddClumpCamera, world);

    if (clumpFrame)
    {
        RwMatrixOptimize(RwFrameGetMatrix(clumpFrame), NULL);
        RwFrameUpdateObjects(clumpFrame);
    }

    clumpExt->unk4 = RWWORLDOBJGLOBAL(unk8);

    return world;
}

static RpAtomic *WorldRemoveClumpAtomic(RpAtomic *atomic, void *data)
{
    RpWorld *const world = (RpWorld *)data;
    RpWorldAtomicExt *atomicExt = WORLDATOMICEXTFROMATOMIC(atomic);

    if (atomicExt && world == atomicExt->world)
    {
        RpWorldRemoveAtomic(world, atomic);
    }

    return atomic;
}

/* FAKEMATCH (#473): the SDK's compiler inlines this into WorldRemoveClumpLight, and cl 13 only does when it's
 * __forceinline */
__forceinline RpWorld *RpWorldRemoveLight(RpWorld *world, RpLight *light)
{
    RpWorldLightExt *lightExt = WORLDLIGHTEXTFROMLIGHT(light);

    lightExt->world = NULL;

    LightDestroyTies(light);

    rwLinkListRemoveLLLink(&light->inWorld);

    return world;
}

static RpLight *WorldRemoveClumpLight(RpLight *light, void *data)
{
    RpWorld *const world = (RpWorld *)data;
    RpWorldLightExt *lightExt = WORLDLIGHTEXTFROMLIGHT(light);

    if (lightExt && world == lightExt->world)
    {
        RpWorldRemoveLight(world, light);
    }

    return light;
}

static RwCamera *WorldRemoveClumpCamera(RwCamera *camera, void *data)
{
    RpWorld *const world = (RpWorld *)data;
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(camera);

    if (cameraExt && world == cameraExt->world)
    {
        RpWorldRemoveCamera(world, camera);
    }

    return camera;
}

RpWorld *RpWorldRemoveClump(RpWorld *world, RpClump *clump)
{
    RpWorldClumpExt *clumpExt = WORLDCLUMPEXTFROMCLUMP(clump);

    if (clumpExt->world)
    {
        clumpExt->world->numClumpsInWorld--;

        if (&clump->inWorldLink == clumpExt->world->currentClumpLink)
        {
            clumpExt->world->currentClumpLink = rwLLLinkGetNext(&clump->inWorldLink);
        }

        rwLinkListRemoveLLLink(&clump->inWorldLink);

        RpClumpForAllAtomics(clump, WorldRemoveClumpAtomic, world);
        RpClumpForAllLights(clump, WorldRemoveClumpLight, world);
        RpClumpForAllCameras(clump, WorldRemoveClumpCamera, world);

        clumpExt->world = NULL;

        return world;
    }

    RWERROR((E_RP_WORLD_CLUMPNOTINWORLD));
    return NULL;
}

#ifdef NONMATCHING
/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it gives the early return an
 * epilogue of its own and calls the callback from ebp, where cl 13 shares one and calls it from the stack. */
RwCamera *RwCameraForAllSectorsInFrustum(RwCamera *camera, RpWorldSectorCallBack callback, void *data)
{
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(camera);
    RpWorldSector **frustumSectors;
    RwInt32 i;

    i = cameraExt->position;
    frustumSectors = cameraExt->frustumSectors;
    for (; i; i--)
    {
        if (!callback(*frustumSectors, data))
        {
            break;
        }
        frustumSectors++;
    }

    return camera;
}
#endif

RpWorld *RpClumpGetWorld(const RpClump *clump)
{
    const RpWorldClumpExt *clumpExt = WORLDCLUMPEXTFROMCONSTCLUMP(clump);

    return clumpExt->world;
}

#ifdef NONMATCHING
/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it loads worldObjModule
 * before RwEngineInstance and has a single return after the loop, where cl 13 returns early for an empty frustum. */
/* PC's steps a frame count of its own, which the clumps keep in their extension, rather than the engine's and the
 * camera's, and doesn't check the camera's in a world */
RwCamera *RwCameraForAllClumpsInFrustum(RwCamera *camera, void *data)
{
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(camera);
    RpWorldSector **frustumSectors;
    RwInt32 i;
    RwInt32 renderFrame;

    RWWORLDOBJGLOBAL(unk8)++;
    renderFrame = RWWORLDOBJGLOBAL(unk8);

    frustumSectors = cameraExt->frustumSectors;
    for (i = cameraExt->position; i; i--)
    {
        RwLLLink *cur, *end;
        RpTie dummyTie;

        dummyTie.apAtom = NULL;
        dummyTie.worldSector = NULL;

        cur = rwLinkListGetFirstLLLink(&(*frustumSectors)->collAtomicsInWorldSector);
        end = rwLinkListGetTerminator(&(*frustumSectors)->collAtomicsInWorldSector);
        while (cur != end)
        {
            RpTie *tie = rwLLLinkGetData(cur, RpTie, lAtomicInWorldSector);
            RpClump *clump = tie->apAtom->clump;

            dummyTie.lAtomicInWorldSector.next = cur->next;
            dummyTie.lAtomicInWorldSector.prev = cur;
            cur->next->prev = &dummyTie.lAtomicInWorldSector;
            cur->next = &dummyTie.lAtomicInWorldSector;

            if (clump)
            {
                RpWorldClumpExt *clumpExt = WORLDCLUMPEXTFROMCLUMP(clump);

                if (clumpExt->unk4 != renderFrame)
                {
                    const RwSphere *sphere = RpAtomicGetWorldBoundingSphere(tie->apAtom);

                    if (RwCameraFrustumTestSphere(camera, sphere) != rwSPHEREOUTSIDE)
                    {
                        clumpExt->unk4 = renderFrame;
                        if (!clump->callback(clump, data))
                        {
                            rwLinkListRemoveLLLink(&dummyTie.lAtomicInWorldSector);
                            return camera;
                        }
                    }
                }
            }

            cur = dummyTie.lAtomicInWorldSector.next;
            rwLinkListRemoveLLLink(&dummyTie.lAtomicInWorldSector);
        }

        frustumSectors++;
    }

    return camera;
}
#endif

#ifdef NONMATCHING
/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it loads worldObjModule
 * before RwEngineInstance, keeps the count in ebp and the camera on the stack, where cl 13 swaps them. */
/* Not in Android: as RwCameraForAllClumpsInFrustum, for the atomics, which keep the frame count in their renderFrame */
RwCamera *RwCameraForAllAtomicsInFrustum(RwCamera *camera, RpAtomicCallBack callback, void *data)
{
    RpWorldCameraExt *cameraExt = WORLDCAMERAEXTFROMCAMERA(camera);
    RpWorldSector **frustumSectors;
    RwInt32 i;
    RwInt32 renderFrame;

    RWWORLDOBJGLOBAL(unk8)++;
    renderFrame = RWWORLDOBJGLOBAL(unk8);

    frustumSectors = cameraExt->frustumSectors;
    for (i = cameraExt->position; i; i--)
    {
        RwLLLink *cur, *end;
        RpTie dummyTie;

        dummyTie.apAtom = NULL;
        dummyTie.worldSector = NULL;

        cur = rwLinkListGetFirstLLLink(&(*frustumSectors)->collAtomicsInWorldSector);
        end = rwLinkListGetTerminator(&(*frustumSectors)->collAtomicsInWorldSector);
        while (cur != end)
        {
            RpTie *tie = rwLLLinkGetData(cur, RpTie, lAtomicInWorldSector);
            RpAtomic *atomic = tie->apAtom;

            dummyTie.lAtomicInWorldSector.next = cur->next;
            dummyTie.lAtomicInWorldSector.prev = cur;
            cur->next->prev = &dummyTie.lAtomicInWorldSector;
            cur->next = &dummyTie.lAtomicInWorldSector;

            if (atomic && atomic->renderFrame != renderFrame)
            {
                const RwSphere *sphere = RpAtomicGetWorldBoundingSphere(tie->apAtom);

                if (RwCameraFrustumTestSphere(camera, sphere) != rwSPHEREOUTSIDE)
                {
                    atomic->renderFrame = (RwUInt16)renderFrame;
                    if (!callback(atomic, data))
                    {
                        rwLinkListRemoveLLLink(&dummyTie.lAtomicInWorldSector);
                        return camera;
                    }
                }
            }

            cur = dummyTie.lAtomicInWorldSector.next;
            rwLinkListRemoveLLLink(&dummyTie.lAtomicInWorldSector);
        }

        frustumSectors++;
    }

    return camera;
}
#endif

RpWorld *RpLightGetWorld(const RpLight *light)
{
    const RpWorldLightExt *lightExt = WORLDLIGHTEXTFROMCONSTLIGHT(light);

    return lightExt->world;
}

#ifdef NONMATCHING
/* Draft: the SDK's own baworobj.obj (rpworld.lib, 48 build 9044) has the game's bytes, and it saves all four registers
 * on entry, where cl 13 saves ebx, ebp and edi only around the tie loop. */
RpLight *RpLightForAllWorldSectors(RpLight *light, RpWorldSectorCallBack callback, void *data)
{
    if (RpLightGetType(light) < rpLIGHTPOINT)
    {
        RpWorld *world = RpLightGetWorld(light);

        if (world)
        {
            if (!RpWorldForAllWorldSectors(world, callback, data))
            {
                return NULL;
            }
        }
    }
    else
    {
        RwLLLink *cur, *end, *next;

        cur = rwLinkListGetFirstLLLink(&light->WorldSectorsInLight);
        end = rwLinkListGetTerminator(&light->WorldSectorsInLight);
        while (cur != end)
        {
            RpLightTie *tie = rwLLLinkGetData(cur, RpLightTie, WorldSectorInLight);

            next = rwLLLinkGetNext(cur);
            if (!callback(tie->sect, data))
            {
                break;
            }
            cur = next;
        }
    }

    return light;
}
#endif
