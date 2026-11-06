#include <string.h>

#include "skin.h"
#include "bsplit.h"

static RwBool MatfxPluginIsAttached(void)
{
    return RwEngineGetPluginOffset(rwID_MATERIALEFFECTSPLUGIN) != -1;
}

static RwBool ToonPluginIsAttached(void)
{
    return RwEngineGetPluginOffset(rwID_TOONPLUGIN) != -1;
}

/* FAKEMATCH (#527): SkinAtomicAttachBestPipeForAttachedPlugins and SkinAtomicSetup are plain statics in Android. The SDK's
   rpskin.obj has no copy of either, as its compiler inlined them into SkinAtomicAlways, SkinAtomicRights and
   RpSkinAtomicSetType; cl 13 only does that when they're __forceinline */
static __forceinline RpAtomic *SkinAtomicAttachBestPipeForAttachedPlugins(RpAtomic *atomic, RpSkinType type)
{
    if (!MatfxPluginIsAttached() && type == rpSKINTYPEMATFX)
        type = rpSKINTYPEGENERIC;
    else if (!ToonPluginIsAttached() && type == rpSKINTYPETOON)
        type = rpSKINTYPEGENERIC;

    return _rpSkinPipelinesAttach(atomic, type);
}

static __forceinline RpAtomic *SkinAtomicSetup(RpAtomic *atomic, RpSkinType type)
{
    RpGeometry *geometry;

    geometry = RpAtomicGetGeometry(atomic);

    if (geometry)
    {
        RpSkin *skin;

        skin = RpSkinGeometryGetSkin(geometry);

        if (skin)
        {
            RpAtomic *success;

            success = SkinAtomicAttachBestPipeForAttachedPlugins(atomic, type);
        }
    }

    return atomic;
}

#ifdef NONMATCHING
/* SkinFindMaxWeights and SkinCreate have no copy of their own in the SDK's rpskin.obj (48 build 9044, the game's bytes):
   its compiler inlined them into every caller, all of them drafts here. They're __forceinline so that cl does the same,
   as a compiled static the original doesn't have would have nowhere to go */
static __forceinline void SkinFindMaxWeights(RpSkin *skin, RwMatrixWeights *matrixWeights, RwUInt32 numVertices)
{
    RwUInt32 i;

    skin->vertexMaps.maxWeights = 1;

    for (i = 0; i < numVertices; i++)
    {
        RwUInt32 j;

        /* a vertex's four weights are tested by their bits; the first zero one ends its list */
        for (j = skin->vertexMaps.maxWeights; j < 4; j++)
        {
            if (!((RwUInt32 *)&matrixWeights[i])[j])
                break;

            skin->vertexMaps.maxWeights++;

            if (skin->vertexMaps.maxWeights == 4)
                return;
        }
    }
}

/* Not matching: the SDK's rpskin.obj (48 build 9044) has the game's bytes, which keep the weights row pointer, j and the
   weight pointer in the stack slots of weights, usedBoneList and numUsedBones once those are in registers; cl gives the
   first two a frame of their own. As a static, cl also passes its arguments in registers, which the original doesn't */
static void SkinFindNumUsedBones(RpSkin *skin, RwUInt32 *indices, RwMatrixWeights *weights, RwUInt8 *usedBoneList,
                                 RwUInt32 *numUsedBones, RwUInt32 numVertices)
{
    RwUInt32 i;

    *numUsedBones = 0;

    for (i = 0; i < numVertices; i++)
    {
        RwUInt32 j;

        for (j = 0; j < skin->vertexMaps.maxWeights; j++)
        {
            if (((RwUInt32 *)&weights[i])[j])
            {
                RwUInt32 k;
                RwUInt32 index;
                RwBool newBone;

                /* a vertex's matrix index packs its four bone indices a byte each */
                index = (indices[i] >> (j * 8)) & 0xFF;
                newBone = TRUE;

                for (k = 0; k < *numUsedBones; k++)
                {
                    if (usedBoneList[k] == index)
                    {
                        newBone = FALSE;
                        break;
                    }
                }

                if (newBone)
                {
                    usedBoneList[*numUsedBones] = (RwUInt8)index;
                    (*numUsedBones)++;
                }
            }
        }
    }
}

/* Not matching: as an external function it differs from the SDK's rpskin.obj (48 build 9044, the game's bytes) only in
   the scheduling after the memset: that compiler loads numVertices into ecx and makes its * 4 with lea ebp, and stores
   usedBoneList after matrixIndices, where cl loads it into ebp, shifts it there and stores in source order. As a static,
   cl also passes skin in a register */
static RwBool SkinCreateSkinData(RpSkin *skin, RwUInt32 numBones, RwUInt32 numUsedBones, RwUInt32 numVertices,
                                 RwUInt8 *usedBoneList, RwMatrixWeights *vertexWeights, RwUInt32 *vertexIndices,
                                 RwMatrix *inverseMatrices)
{
    RwUInt32 size;

    /* the 15 bytes leave room to align the matrices to 16 */
    size =
        (sizeof(RwMatrix) * numBones + (sizeof(RwUInt32) + sizeof(RwMatrixWeights)) * numVertices + numUsedBones) + 15;

    skin->unaligned = (SkinUnaligned *)RwMalloc(size, rwID_SKINPLUGIN | rwMEMHINTDUR_EVENT);
    if (skin->unaligned == NULL)
        return FALSE;

    memset(skin->unaligned, 0, size);

    skin->boneData.numBones = numBones;
    skin->boneData.numUsedBones = numUsedBones;
    skin->boneData.usedBoneList = (RwUInt8 *)skin->unaligned;
    skin->boneData.invBoneToSkinMat = (RwMatrix *)(((RwUInt32)(skin->boneData.usedBoneList + numUsedBones) + 15) & ~15);
    skin->vertexMaps.matrixIndices = (RwUInt32 *)(skin->boneData.invBoneToSkinMat + numBones);
    skin->vertexMaps.matrixWeights = (RwMatrixWeights *)(skin->vertexMaps.matrixIndices + numVertices);

    if (usedBoneList && numUsedBones)
        memcpy(skin->boneData.usedBoneList, usedBoneList, numUsedBones);

    if (inverseMatrices && skin->boneData.numBones)
    {
        RwUInt32 iBone;

        iBone = skin->boneData.numBones;
        while (iBone--)
            skin->boneData.invBoneToSkinMat[iBone] = inverseMatrices[iBone];
    }

    if (vertexIndices)
    {
        RwUInt32 size;

        size = sizeof(RwUInt32) * numVertices;
        memcpy(skin->vertexMaps.matrixIndices, vertexIndices, size);
    }

    if (vertexWeights)
    {
        RwUInt32 size;

        size = sizeof(RwMatrixWeights) * numVertices;
        memcpy(skin->vertexMaps.matrixWeights, vertexWeights, size);
    }

    return TRUE;
}

static __forceinline RpSkin *SkinCreate(RwUInt32 numVertices, RwUInt32 numBones, RwUInt32 numBonesUsed, RwUInt32 maxWeights,
                          RwMatrixWeights *vertexWeights, RwUInt32 *vertexIndices, RwMatrix *inverseMatrices)
{
    RwUInt8 usedBoneList[256];
    RpSkin *skin;

    skin = (RpSkin *)RwFreeListAlloc(_rpSkinGlobals.freeList, rwID_SKINPLUGIN | rwMEMHINTDUR_EVENT);
    memset(skin, 0, sizeof(RpSkin));

    if (!maxWeights)
        SkinFindMaxWeights(skin, vertexWeights, numVertices);

    if (!numBonesUsed)
        SkinFindNumUsedBones(skin, vertexIndices, vertexWeights, usedBoneList, &numBonesUsed, numVertices);

    if (!SkinCreateSkinData(skin, numBones, numBonesUsed, numVertices, usedBoneList, vertexWeights, vertexIndices,
                            inverseMatrices))
    {
        RwFreeListFree(_rpSkinGlobals.freeList, skin);
        return NULL;
    }

    return skin;
}
#endif

static RwInt32 _rpSkinFreeListBlockSize = 20;
static RwInt32 _rpSkinFreeListPreallocBlocks = 1;
static RwFreeList _rpSkinFreeList;

void RpSkinSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpSkinFreeListBlockSize = blockSize;
    _rpSkinFreeListPreallocBlocks = numBlocksToPrealloc;
}

static void *SkinOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    if (_rpSkinGlobals.module.numInstances == 0)
    {
        RwUInt32 pipes;
        RwBool success;
        RwUInt32 size;

        pipes = rpSKINPIPELINESKINGENERIC;

        if (MatfxPluginIsAttached())
            pipes |= rpSKINPIPELINESKINMATFX;

        if (ToonPluginIsAttached())
            pipes |= rpSKINPIPELINESKINTOON;

        success = _rpSkinPipelinesCreate(pipes);

        _rpSkinGlobals.freeList =
            RwFreeListCreateAndPreallocateSpace(sizeof(RpSkin), _rpSkinFreeListBlockSize, sizeof(RwUInt32),
                                                _rpSkinFreeListPreallocBlocks, &_rpSkinFreeList,
                                                rwID_SKINPLUGIN | rwMEMHINTDUR_GLOBAL);

        size = sizeof(RwMatrix) * 256 + 15;
        _rpSkinGlobals.matrixCache.unaligned = (SkinUnaligned)RwMalloc(size, rwID_SKINPLUGIN | rwMEMHINTDUR_GLOBAL);
        memset(_rpSkinGlobals.matrixCache.unaligned, 0, size);
        _rpSkinGlobals.matrixCache.aligned = (RwMatrix *)(((RwUInt32)_rpSkinGlobals.matrixCache.unaligned + 15) & ~15);
    }

    _rpSkinGlobals.module.numInstances++;

    return instance;
}

static void *SkinClose(void *instance, RwInt32 offset, RwInt32 size)
{
    _rpSkinGlobals.module.numInstances--;

    if (_rpSkinGlobals.module.numInstances == 0)
    {
        RwBool success;

        success = _rpSkinPipelinesDestroy();

        RwFreeListDestroy(_rpSkinGlobals.freeList);
        _rpSkinGlobals.freeList = NULL;

        RwFree(_rpSkinGlobals.matrixCache.unaligned);
        _rpSkinGlobals.matrixCache.unaligned = NULL;
    }

    return instance;
}

static void *SkinGeometryConstructor(void *object, RwInt32 offset, RwInt32 size)
{
    *RPSKINGEOMETRYGETDATA(object) = NULL;

    return object;
}

static void *SkinGeometryDestructor(void *object, RwInt32 offset, RwInt32 size)
{
    RpGeometry *geometry;
    RpSkin *skin;

    geometry = (RpGeometry *)object;
    skin = *RPSKINGEOMETRYGETDATA(geometry);

    if (skin)
    {
        _rpSkinDeinitialize(geometry);
        RpSkinDestroy(skin);
        *RPSKINGEOMETRYGETDATA(geometry) = NULL;
    }

    return object;
}

static void *SkinGeometryCopy(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size)
{
    return dstObject;
}

static void *SkinAtomicConstructor(void *object, RwInt32 offset, RwInt32 size)
{
    RpAtomic *atomic = (RpAtomic *)object;
    SkinAtomicData *atomicData = RPSKINATOMICGETDATA(atomic);

    /* FAKEMATCH (#529): Android sets hierarchy to NULL, which cl stores at [ecx + eax]; the original adds the offset once
       (add ecx, eax, then [ecx]), which only clearing the whole struct gets */
    memset(atomicData, 0, sizeof(SkinAtomicData));

    return object;
}

static void *SkinAtomicDestructor(void *object, RwInt32 offset, RwInt32 size)
{
    RpAtomic *atomic = (RpAtomic *)object;
    SkinAtomicData *atomicData = RPSKINATOMICGETDATA(atomic);

    if (atomicData->hierarchy)
        atomicData->hierarchy = NULL;

    return object;
}

static void *SkinAtomicCopy(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size)
{
    const RpAtomic *srcAtomic = (const RpAtomic *)srcObject;
    const SkinAtomicData *srcAtomicData = RPSKINATOMICGETCONSTDATA(srcAtomic);

    RpAtomic *dstAtomic = (RpAtomic *)dstObject;
    SkinAtomicData *dstAtomicData = RPSKINATOMICGETDATA(dstAtomic);

    dstAtomicData->hierarchy = srcAtomicData->hierarchy;

    return dstObject;
}

static RwBool SkinAtomicAlways(void *object, RwInt32 offset, RwInt32 size)
{
    RpSkinType type;
    RpAtomic *atomic;

    atomic = (RpAtomic *)object;
    type = rpSKINTYPEGENERIC;

    /* matfx's atomic data starts with its enabled flag (RpMatFXAtomicQueryEffects, read through the plugin offset) */
    if (MatfxPluginIsAttached())
    {
        if (*((RwUInt8 *)atomic + RpAtomicGetPluginOffset(rwID_MATERIALEFFECTSPLUGIN)))
            type = rpSKINTYPEMATFX;
    }

    SkinAtomicSetup(atomic, type);

    return TRUE;
}

static RwBool SkinAtomicRights(void *object, RwInt32 offset, RwInt32 size, RwUInt32 extraData)
{
    RpAtomic *atomic;
    RpSkinType type;

    atomic = (RpAtomic *)object;
    type = (RpSkinType)extraData;

    SkinAtomicSetup(atomic, type);

    return TRUE;
}

#ifdef NONMATCHING
/* SkinGeometrySize, SkinGeometryWrite, SkinGeometryRead and SkinAtomicRead are the SDK's rpskin.obj's bytes (48 build
   9044), which cl 13 doesn't reproduce:
   - SkinGeometrySize: that compiler loads the plugin offset into ecx and zeroes eax before the skin's load, and makes
     numVertices * 5 before numBones << 6; cl uses eax for the offset and zeroes it after;
   - SkinGeometryWrite: only in that each failed write returns through an epilogue of its own (#425), where cl shares
     one. Android tests for the native geometry first and casts the bone count to RwUInt8; this order and the mask are
     the original's code layout and its and eax, 0xff;
   - SkinGeometryRead and SkinAtomicRead: SkinCreate is inlined with a usedBoneList of its own each time (0x214 bytes of
     frame against cl's 0x110, which shares one), and each failure returns through an epilogue of its own */
static RwInt32 SkinGeometrySize(const void *object, RwInt32 offset, RwInt32 bytes)
{
    const RpGeometry *geometry;
    const RpSkin *skin;
    RwInt32 size;

    geometry = (const RpGeometry *)object;
    skin = *RPSKINGEOMETRYGETCONSTDATA(geometry);

    size = 0;

    if (skin != NULL)
    {
        if (!(RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE))
        {
            RwUInt32 numVertices;

            numVertices = RpGeometryGetNumVertices(geometry);

            size = sizeof(RwUInt32) + skin->boneData.numUsedBones + sizeof(RwUInt32) * numVertices +
                   sizeof(RwMatrixWeights) * numVertices + sizeof(RwMatrix) * skin->boneData.numBones;

            size += _rpSkinSplitDataStreamGetSize(skin);
        }
        else
        {
            size = _rpSkinGeometryNativeSize(geometry);
        }
    }

    return size;
}

static RwStream *SkinGeometryWrite(RwStream *stream, RwInt32 binaryLength, const void *object, RwInt32 offsetInObject,
                                   RwInt32 sizeInObject)
{
    const RpGeometry *geometry;
    const RpSkin *skin;

    geometry = (const RpGeometry *)object;
    skin = *RPSKINGEOMETRYGETCONSTDATA(geometry);

    if (skin != NULL)
    {
        RwUInt32 skinInfo;
        RwUInt32 numVertices;
        RwStream *success;

        if (!(RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE))
        {
            numVertices = RpGeometryGetNumVertices(geometry);

            skinInfo = ((RwUInt8)skin->vertexMaps.maxWeights << 16) | ((RwUInt8)skin->boneData.numUsedBones << 8) |
                       (skin->boneData.numBones & 0xFF);

            if (!RwStreamWriteInt32(stream, (RwInt32 *)&skinInfo, sizeof(RwUInt32)))
                return NULL;

            if (!RwStreamWrite(stream, skin->boneData.usedBoneList, skin->boneData.numUsedBones))
                return NULL;

            if (!RwStreamWriteInt32(stream, (const RwInt32 *)skin->vertexMaps.matrixIndices,
                                    sizeof(RwUInt32) * numVertices))
                return NULL;

            if (!RwStreamWriteReal(stream, (const RwReal *)skin->vertexMaps.matrixWeights,
                                   sizeof(RwMatrixWeights) * numVertices))
                return NULL;

            if (!RwStreamWriteReal(stream, (const RwReal *)skin->boneData.invBoneToSkinMat,
                                   sizeof(RwMatrix) * skin->boneData.numBones))
                return NULL;

            success = _rpSkinSplitDataStreamWrite(stream, skin);
        }
        else
        {
            success = _rpSkinGeometryNativeWrite(stream, geometry);
        }

        if (!success)
            return NULL;
    }

    return stream;
}

static RwStream *SkinGeometryRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                  RwInt32 sizeInObject)
{
    RpGeometry *geometry;

    geometry = (RpGeometry *)object;

    if (!(RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE))
    {
        RwUInt32 skinInfo;
        RwUInt32 maxWeights;
        RwUInt32 numBones;
        RwUInt32 numUsedBones;
        RwUInt32 numVertices;
        RpSkin *skin;
        RwStream *success;

        if (!RwStreamReadInt32(stream, (RwInt32 *)&skinInfo, sizeof(RwUInt32)))
            return NULL;

        /* skinInfo packs the bone, used bone and weight counts a byte each */
        numBones = skinInfo & 0xFF;
        numUsedBones = (skinInfo >> 8) & 0xFF;
        maxWeights = (skinInfo >> 16) & 0xFF;
        numVertices = RpGeometryGetNumVertices(geometry);

        /* a zero maxWeights marks the older layout: no used-bone list, each bone's matrix after a word to skip, and the
           weight and used-bone counts worked out after reading */
        if (maxWeights)
        {
            skin = SkinCreate(numVertices, numBones, numUsedBones, maxWeights, NULL, NULL, NULL);
            if (!skin)
                return NULL;

            if (RwStreamRead(stream, skin->boneData.usedBoneList, numUsedBones) != numUsedBones)
                return NULL;
        }
        else
        {
            skin = SkinCreate(numVertices, numBones, numBones, 4, NULL, NULL, NULL);
            if (!skin)
                return NULL;
        }

        {
            RwUInt32 size;

            size = sizeof(RwUInt32) * numVertices;
            success = RwStreamReadInt32(stream, (RwInt32 *)skin->vertexMaps.matrixIndices, size);
            if (!success)
                return NULL;
        }

        if (!RwStreamReadReal(stream, (RwReal *)skin->vertexMaps.matrixWeights, sizeof(RwMatrixWeights) * numVertices))
            return NULL;

        if (!maxWeights)
        {
            RwUInt32 i;

            for (i = 0; i < skin->boneData.numBones; i++)
            {
                if (!RwStreamSkip(stream, sizeof(RwInt32)))
                    return NULL;

                success = RwStreamReadReal(stream, (RwReal *)&skin->boneData.invBoneToSkinMat[i], sizeof(RwMatrix));
                if (!success)
                    return NULL;
            }

            SkinFindMaxWeights(skin, skin->vertexMaps.matrixWeights, numVertices);
            SkinFindNumUsedBones(skin, skin->vertexMaps.matrixIndices, skin->vertexMaps.matrixWeights,
                                 skin->boneData.usedBoneList, &skin->boneData.numUsedBones, numVertices);
        }
        else
        {
            skin->vertexMaps.maxWeights = maxWeights;

            if (!RwStreamReadReal(stream, (RwReal *)skin->boneData.invBoneToSkinMat,
                                  sizeof(RwMatrix) * skin->boneData.numBones))
                return NULL;

            if (!_rpSkinSplitDataStreamRead(stream, skin))
                return NULL;
        }

        RpSkinGeometrySetSkin(geometry, skin);
    }
    else
    {
        if (!_rpSkinGeometryNativeRead(stream, geometry))
            return NULL;
    }

    return stream;
}

static RwStream *SkinAtomicRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                RwInt32 sizeInObject)
{
    RpAtomic *atomic;
    RpGeometry *geometry;
    RpSkin *skin;
    RwStream *success;

    atomic = (RpAtomic *)object;
    geometry = RpAtomicGetGeometry(atomic);
    skin = RpSkinGeometryGetSkin(geometry);

    /* older files keep the skin in the atomic's extension: read it into the geometry when that has none */
    if (skin == NULL)
    {
        RwUInt32 numBones;
        RwUInt32 numVertices;
        RwUInt32 iBone;

        if (!RwStreamReadInt32(stream, (RwInt32 *)&numBones, sizeof(RwInt32)))
            return NULL;

        numVertices = RpGeometryGetNumVertices(geometry);

        skin = SkinCreate(numVertices, numBones, numBones, 4, NULL, NULL, NULL);

        if (!RwStreamSkip(stream, sizeof(RwInt32)))
            return NULL;

        if (!RwStreamReadInt32(stream, (RwInt32 *)skin->vertexMaps.matrixIndices, sizeof(RwUInt32) * numVertices))
            return NULL;

        if (!RwStreamReadReal(stream, (RwReal *)skin->vertexMaps.matrixWeights, sizeof(RwMatrixWeights) * numVertices))
            return NULL;

        for (iBone = 0; iBone < skin->boneData.numBones; iBone++)
        {
            if (!RwStreamSkip(stream, sizeof(RwInt32) * 3))
                return NULL;

            success = RwStreamReadReal(stream, (RwReal *)&skin->boneData.invBoneToSkinMat[iBone], sizeof(RwMatrix));
            if (!success)
                return NULL;
        }

        SkinFindMaxWeights(skin, skin->vertexMaps.matrixWeights, numVertices);
        SkinFindNumUsedBones(skin, skin->vertexMaps.matrixIndices, skin->vertexMaps.matrixWeights,
                             skin->boneData.usedBoneList, &skin->boneData.numUsedBones, numVertices);

        RpSkinGeometrySetSkin(geometry, skin);
    }
    else
    {
        success = RwStreamSkip(stream, sizeInObject);
        if (!success)
            return NULL;
    }

    return stream;
}

#else
extern RwInt32 SkinGeometrySize(const void *object, RwInt32 offset, RwInt32 bytes);
extern RwStream *SkinGeometryWrite(RwStream *stream, RwInt32 binaryLength, const void *object, RwInt32 offsetInObject,
                                   RwInt32 sizeInObject);
extern RwStream *SkinGeometryRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                  RwInt32 sizeInObject);
extern RwStream *SkinAtomicRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                RwInt32 sizeInObject);
#endif

static RwStream *SkinAtomicWrite(RwStream *stream, RwInt32 binaryLength, const void *object, RwInt32 offsetInObject,
                                 RwInt32 sizeInObject)
{
    return stream;
}

static RwInt32 SkinAtomicGetSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    return 0;
}

RwMatrix *_rpSkinGetAlignedMatrixCache(void)
{
    return _rpSkinGlobals.matrixCache.aligned;
}

RwBool RpSkinPluginAttach(void)
{
    RwInt32 success;

    _rpSkinGlobals.engineOffset = RwEngineRegisterPlugin(0, rwID_SKINPLUGIN, SkinOpen, SkinClose);

    _rpSkinGlobals.atomicOffset = RpAtomicRegisterPlugin(sizeof(SkinAtomicData), rwID_SKINPLUGIN, SkinAtomicConstructor,
                                                         SkinAtomicDestructor, SkinAtomicCopy);

    success = RpAtomicRegisterPluginStream(rwID_SKINPLUGIN, SkinAtomicRead, SkinAtomicWrite, SkinAtomicGetSize);

    success = RpAtomicSetStreamAlwaysCallBack(rwID_SKINPLUGIN, SkinAtomicAlways);

    success = RpAtomicSetStreamRightsCallBack(rwID_SKINPLUGIN, SkinAtomicRights);

    _rpSkinGlobals.geometryOffset = RpGeometryRegisterPlugin(sizeof(RpSkin *), rwID_SKINPLUGIN, SkinGeometryConstructor,
                                                             SkinGeometryDestructor, SkinGeometryCopy);

    success = RpGeometryRegisterPluginStream(rwID_SKINPLUGIN, SkinGeometryRead, SkinGeometryWrite, SkinGeometrySize);

    return TRUE;
}

RpAtomic *RpSkinAtomicSetHAnimHierarchy(RpAtomic *atomic, RpHAnimHierarchy *hierarchy)
{
    SkinAtomicData *atomicData = RPSKINATOMICGETDATA(atomic);

    atomicData->hierarchy = hierarchy;

    return atomic;
}

RpHAnimHierarchy *RpSkinAtomicGetHAnimHierarchy(const RpAtomic *atomic)
{
    const SkinAtomicData *atomicData = RPSKINATOMICGETCONSTDATA(atomic);

    return atomicData->hierarchy;
}

RpSkin *RpSkinGeometryGetSkin(RpGeometry *geometry)
{
    RpSkin *skin;

    skin = *RPSKINGEOMETRYGETDATA(geometry);

    return skin;
}

RpGeometry *RpSkinGeometrySetSkin(RpGeometry *geometry, RpSkin *skin)
{
    RpSkin *oldSkin;

    oldSkin = *RPSKINGEOMETRYGETDATA(geometry);

    if (skin != oldSkin)
    {
        if (oldSkin)
            _rpSkinDeinitialize(geometry);

        *RPSKINGEOMETRYGETDATA(geometry) = skin;

        if (skin)
        {
            if (!_rpSkinInitialize(geometry))
                return NULL;
        }
    }

    return geometry;
}

#ifdef NONMATCHING
/* The SDK's rpskin.obj (48 build 9044, the game's bytes) inlines SkinCreateSkinData here as well as SkinCreate, and
   gives the failure its own epilogue */
RpSkin *RpSkinCreate(RwUInt32 numVertices, RwUInt32 numBones, RwMatrixWeights *vertexWeights, RwUInt32 *vertexIndices,
                     RwMatrix *inverseMatrices)
{
    RpSkin *skin;

    skin = SkinCreate(numVertices, numBones, 0, 0, vertexWeights, vertexIndices, inverseMatrices);

    return skin;
}
#endif

RpSkin *RpSkinDestroy(RpSkin *skin)
{
    if (skin->unaligned)
        RwFree(skin->unaligned);

    _rpSkinSplitDataDestroy(skin);

    RwFreeListFree(_rpSkinGlobals.freeList, skin);

    return NULL;
}

RwUInt32 RpSkinGetNumBones(RpSkin *skin)
{
    return skin->boneData.numBones;
}

const RwMatrixWeights *RpSkinGetVertexBoneWeights(RpSkin *skin)
{
    return skin->vertexMaps.matrixWeights;
}

const RwUInt32 *RpSkinGetVertexBoneIndices(RpSkin *skin)
{
    return skin->vertexMaps.matrixIndices;
}

const RwMatrix *RpSkinGetSkinToBoneMatrices(RpSkin *skin)
{
    return skin->boneData.invBoneToSkinMat;
}

RwBool RpSkinIsSplit(RpSkin *skin)
{
    RwBool result;

    result = skin->skinSplitData.numMeshes > 0;

    return result;
}

RpAtomic *RpSkinAtomicSetType(RpAtomic *atomic, RpSkinType type)
{
    return SkinAtomicAttachBestPipeForAttachedPlugins(atomic, type);
}

RpSkinType RpSkinAtomicGetType(RpAtomic *atomic)
{
    RxPipeline *pipeline;
    RpSkinType type;

    pipeline = atomic->pipeline;

    /* the skin pipelines keep their RpSkinType in pluginData */
    if (pipeline->pluginId == rwID_SKINPLUGIN)
        return (RpSkinType)pipeline->pluginData;

    return rpNASKINTYPE;
}
