#include <string.h>

#include <rwcore.h>
#include <rpworld.h>
#include "RenderWare/tool/anim/rtanim.h"
#include <rpmatfx.h>
#include <rpuvanim.h>

/* the material's UV animation extension, at the offset the plugin was registered with */
#define MATERIALUVANIMEXTFROMMATERIAL(material) \
    ((RpUVAnimMaterialExtension *)(((RwUInt8 *)(material)) + RpUVAnimMaterialGlobals.engineOffset))
#define MATERIALUVANIMEXTFROMCONSTMATERIAL(material) \
    ((const RpUVAnimMaterialExtension *)(((const RwUInt8 *)(material)) + RpUVAnimMaterialGlobals.engineOffset))

RwModuleInfo rpUVAnimModule;
RpUVAnimMaterialGlobalVars RpUVAnimMaterialGlobals;

static RwInt32 _rpUVAnimCustomDataFreeListBlockSize = 128;
static RwInt32 _rpUVAnimCustomDataFreeListPreallocBlocks = 1;
static RwFreeList *_rpUVAnimCustomDataFreeList;

const RwV3d rpUVAnimPivot = {-0.5f, -0.5f, 0.0f};
const RwV3d rpUVAnimInvPivot = {0.5f, 0.5f, 0.0f};

RtDictSchema _rpUVAnimDictSchema = {
    "UVAnim",
    rwID_UVANIMDICT,
    rwID_ANIMANIMATION,
    0x36000,
    NULL,
    NULL,
    (RtDictEntryAddRefCallBack *)RpUVAnimAddRef,
    (RtDictEntryDestroyCallBack *)RpUVAnimDestroy,
    (RtDictEntryGetNameCallBack *)RpUVAnimGetName,
    (RtDictEntryStreamGetSizeCallBack *)RtAnimAnimationStreamGetSize,
    (RtDictEntryStreamReadCallBack *)RtAnimAnimationStreamRead,
    NULL,
    (RtDictEntryStreamWriteCallBack *)RtAnimAnimationStreamWrite,
};

RtAnimInterpolatorInfo _rpUVAnimLinearInterpolatorInfo = {
    rwID_UVANIMLINEAR,
    sizeof(RpUVAnimInterpFrame),
    sizeof(RpUVAnimKeyFrame),
    RpUVAnimLinearKeyFrameApply,
    RpUVAnimLinearKeyFrameBlend,
    RpUVAnimLinearKeyFrameInterpolate,
    RpUVAnimLinearKeyFrameAdd,
    RpUVAnimLinearKeyFrameMulRecip,
    RpUVAnimKeyFrameStreamRead,
    RpUVAnimKeyFrameStreamWrite,
    RpUVAnimKeyFrameStreamGetSize,
    sizeof(_rpUVAnimCustomData),
};

RtAnimInterpolatorInfo _rpUVAnimParamInterpolatorInfo = {
    rwID_UVANIMPARAM,
    sizeof(RpUVAnimInterpFrame),
    sizeof(RpUVAnimKeyFrame),
    RpUVAnimParamKeyFrameApply,
    RpUVAnimParamKeyFrameBlend,
    RpUVAnimParamKeyFrameInterpolate,
    RpUVAnimParamKeyFrameAdd,
    RpUVAnimParamKeyFrameMulRecip,
    RpUVAnimKeyFrameStreamRead,
    RpUVAnimKeyFrameStreamWrite,
    RpUVAnimKeyFrameStreamGetSize,
    sizeof(_rpUVAnimCustomData),
};

extern RwBool RpMaterialUVAnimExists(const RpMaterial *material);

static void *UVAnimOpen(void *instance, RwInt32 offset, RwInt32 size);
static void *UVAnimClose(void *instance, RwInt32 offset, RwInt32 size);
static void *UVAnimConstructor(void *object, RwInt32 offset, RwInt32 size);
static void *UVAnimDestructor(void *object, RwInt32 offset, RwInt32 size);
static void *UVAnimCopy(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size);
static RwStream *UVAnimRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                            RwInt32 sizeInObject);
static RwStream *UVAnimWrite(RwStream *stream, RwInt32 binaryLength, const void *object, RwInt32 offsetInObject,
                             RwInt32 sizeInObject);
static RwInt32 UVAnimSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject);

RwBool RpUVAnimPluginAttach(void)
{
    RwInt32 success;

    success = RwEngineRegisterPlugin(0, rwID_UVANIMPLUGIN, UVAnimOpen, UVAnimClose);
    if (success < 0)
        return FALSE;

    RpUVAnimMaterialGlobals.engineOffset = RpMaterialRegisterPlugin(
        sizeof(RpUVAnimMaterialExtension), rwID_UVANIMPLUGIN, UVAnimConstructor, UVAnimDestructor, UVAnimCopy);

    success = RpMaterialRegisterPluginStream(rwID_UVANIMPLUGIN, UVAnimRead, UVAnimWrite, UVAnimSize);

    if (success < 0 || RpUVAnimMaterialGlobals.engineOffset < 0)
        return FALSE;

    return TRUE;
}

static void *UVAnimOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    _rpUVAnimCustomDataFreeList = RwFreeListCreateAndPreallocateSpace(
        sizeof(_rpUVAnimCustomData), _rpUVAnimCustomDataFreeListBlockSize, sizeof(RwUInt32),
        _rpUVAnimCustomDataFreeListPreallocBlocks, _rpUVAnimCustomDataFreeList,
        rwMEMHINTDUR_GLOBAL | rwID_UVANIMPLUGIN);
    if (!_rpUVAnimCustomDataFreeList)
        instance = NULL;

    RtDictSchemaInit(&_rpUVAnimDictSchema);

    RtAnimRegisterInterpolationScheme(&_rpUVAnimLinearInterpolatorInfo);
    RtAnimRegisterInterpolationScheme(&_rpUVAnimParamInterpolatorInfo);

    rpUVAnimModule.numInstances++;

    return instance;
}

static void *UVAnimClose(void *instance, RwInt32 offset, RwInt32 size)
{
    rpUVAnimModule.numInstances--;

    RtDictSchemaDestruct(&_rpUVAnimDictSchema);

    if (_rpUVAnimCustomDataFreeList)
    {
        RwFreeListDestroy(_rpUVAnimCustomDataFreeList);
        _rpUVAnimCustomDataFreeList = NULL;
    }

    return instance;
}

void RpUVAnimSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpUVAnimCustomDataFreeListBlockSize = blockSize;
    _rpUVAnimCustomDataFreeListPreallocBlocks = numBlocksToPrealloc;
}

static void *UVAnimConstructor(void *object, RwInt32 offset, RwInt32 size)
{
    memset(MATERIALUVANIMEXTFROMMATERIAL(object), 0, sizeof(RpUVAnimMaterialExtension));

    return object;
}

static void *UVAnimDestructor(void *object, RwInt32 offset, RwInt32 size)
{
    RpUVAnimMaterialExtension *materialExt = MATERIALUVANIMEXTFROMMATERIAL(object);
    RwUInt32 i;

    for (i = 0; i < RP_UVANIM_APPLIEDCHANNELS; i++)
    {
        RwMatrix **matrix = &materialExt->uv[i];
        if (*matrix)
            RwMatrixDestroy(*matrix);
        *matrix = NULL;
    }

    for (i = 0; i < RP_UVANIM_MAXSLOTS; i++)
    {
        RtAnimInterpolator *interp = materialExt->interp[i];
        if (interp)
        {
            RtAnimAnimation *anim = interp->pCurrentAnim;
            RpUVAnimDestroy(anim);
            RtAnimInterpolatorDestroy(interp);
        }
    }

    return object;
}

/* Draft (#353): cl unrolls the loop over the slots, which the game keeps (dec esi / jne). Written as a do-while it
 * keeps the loop too, and then differs only in scheduling: the game steps the extension pointer to interp
 * (add edx, 8) before the rep movsd, cl after it (lea ecx, [edx + 8]). The SDK's rpuvanim.obj (48 build 9044) has the
 * game's bytes. Not in #ifdef NONMATCHING, as RpUVAnimPluginAttach registers it. */
static void *UVAnimCopy(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size)
{
    RpUVAnimMaterialExtension *dstMaterialExt = MATERIALUVANIMEXTFROMMATERIAL(dstObject);
    const RpUVAnimMaterialExtension *srcMaterialExt = MATERIALUVANIMEXTFROMCONSTMATERIAL(srcObject);
    RwUInt32 i;

    *dstMaterialExt = *srcMaterialExt;

    for (i = 0; i < RP_UVANIM_MAXSLOTS; i++)
    {
        RtAnimInterpolator *interp = dstMaterialExt->interp[i];
        if (interp)
        {
            RtAnimAnimation *anim = interp->pCurrentAnim;
            RpUVAnimAddRef(anim);
        }
    }

    return dstObject;
}

/* Draft (#353): cl unrolls the first loop, which the game keeps, and keeps flags in binaryLength's stack slot where
 * the game gives it one of its own (push ecx). Written as a do-while, the loop and frame match, and what's left is
 * RenderWare's compiler's epilogues: the game returns each failed call's NULL through an epilogue of its own, with the
 * 0 the call left in eax, where cl shares one with an xor eax, eax. The SDK's rpuvanim.obj (48 build 9044) has the
 * game's bytes. Not in #ifdef NONMATCHING, as RpUVAnimPluginAttach registers it. */
static RwStream *UVAnimWrite(RwStream *stream, RwInt32 binaryLength, const void *object, RwInt32 offsetInObject,
                             RwInt32 sizeInObject)
{
    const RpUVAnimMaterialExtension *materialExt = MATERIALUVANIMEXTFROMCONSTMATERIAL(object);
    RwUInt32 size;
    RwInt32 flags;
    RwUInt32 i;

    size = sizeof(RwUInt32);
    flags = 0;
    for (i = 0; i < RP_UVANIM_MAXSLOTS; i++)
    {
        RtAnimInterpolator *interp = materialExt->interp[i];
        if (interp)
        {
            flags |= 1 << i;
            size += RP_UVANIM_MAXNAME;
        }
    }

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, size))
        return NULL;

    if (!RwStreamWriteInt32(stream, &flags, sizeof(flags)))
        return NULL;

    for (i = 0; i < RP_UVANIM_MAXSLOTS; i++)
    {
        RtAnimInterpolator *interp = materialExt->interp[i];
        if (interp)
        {
            RtAnimAnimation *anim = interp->pCurrentAnim;
            const RwChar *name = RpUVAnimGetName(anim);
            RwStreamWrite(stream, name, RP_UVANIM_MAXNAME);
        }
    }

    return stream;
}

static RpUVAnimMaterialExtension *_rpUVAnimCreateConsistantMatrices(RpUVAnimMaterialExtension *matExt);
static RpUVAnim *CreateDummyAnim(const RwChar *name);

/* __forceinline for the draft UVAnimRead, its only caller: the game has it inlined there, and a draft can't call a
 * function the game doesn't have */
static __forceinline RwStream *_rwStreamReadSingleUVAnim(RwStream *stream, RpUVAnim **anim)
{
    RwChar name[RP_UVANIM_MAXNAME];

    if (!RwStreamRead(stream, name, sizeof(name)))
        return NULL;

    {
        RtDictSchema *schema = &_rpUVAnimDictSchema;
        RtDict *dict = RtDictSchemaGetCurrentDict(schema);

        if (dict)
        {
            *anim = (RpUVAnim *)RtDictFindNamedEntry(dict, name);
            if (!*anim)
                *anim = CreateDummyAnim(name);
            else
                RpUVAnimAddRef(*anim);
        }
        else
            *anim = CreateDummyAnim(name);

        if (!*anim)
            return NULL;
    }

    return stream;
}

/* Draft (#353): the game has _rwStreamReadSingleUVAnim and RpUVAnimDestroy (with _rpUVAnimDestruct) inlined, which cl
 * keeps as calls. With _rwStreamReadSingleUVAnim __forceinline (and _rpUVAnimDestruct, tried), the rest matches but
 * for the still-called RpUVAnimDestroy and RenderWare's compiler's frame: it pushes esi and edi on entry where cl pushes them
 * after the two early returns, it gives those returns no epilogue of their own, and it lays out the dictionary lookup
 * with the AddRef arm first. The SDK's rpuvanim.obj (48 build 9044) has the game's bytes. Not in #ifdef NONMATCHING,
 * as RpUVAnimPluginAttach registers it and only it calls CreateDummyAnim. */
static RwStream *UVAnimRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                            RwInt32 sizeInObject)
{
    RwInt32 flags;
    RpUVAnimMaterialExtension *matExt = MATERIALUVANIMEXTFROMMATERIAL(object);
    RwUInt32 i;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, NULL, NULL))
        return NULL;

    if (!RwStreamReadInt32(stream, &flags, sizeof(RwInt32)))
        return NULL;

    for (i = 0; i < RP_UVANIM_MAXSLOTS; i++)
    {
        if (flags & (1 << i))
        {
            RpUVAnim *anim;

            if (!_rwStreamReadSingleUVAnim(stream, &anim))
                return NULL;

            if (anim)
            {
                RtAnimInterpolator **interp = &matExt->interp[i];

                *interp =
                    RtAnimInterpolatorCreate(RtAnimAnimationGetNumNodes(anim), anim->interpInfo->interpKeyFrameSize);
                if (!*interp || !RtAnimInterpolatorSetCurrentAnim(*interp, anim))
                {
                    RpUVAnimDestroy(anim);
                    return NULL;
                }
            }
        }
    }

    matExt = _rpUVAnimCreateConsistantMatrices(matExt);

    return matExt ? stream : NULL;
}

/* Draft (#353): one instruction differs: the game reloads matExt for the slot pointer as mov eax, [esp + 14h] /
 * lea edx, [eax + 8], cl as mov edx, [esp + 14h] / add edx, 8. The SDK's rpuvanim.obj (48 build 9044) has the game's
 * bytes. Not in #ifdef NONMATCHING, as UVAnimRead calls it. */
static RpUVAnimMaterialExtension *_rpUVAnimCreateConsistantMatrices(RpUVAnimMaterialExtension *matExt)
{
    RwUInt32 channel;

    for (channel = 0; channel < RP_UVANIM_APPLIEDCHANNELS; channel++)
    {
        RwUInt32 slot = 0;
        RwUInt32 node = 0;
        RwMatrix **matrix = &matExt->uv[channel];
        RwBool needAMatrix = FALSE;

        while (slot < RP_UVANIM_MAXSLOTS)
        {
            RpUVAnimInterpolator *interp = matExt->interp[slot];
            if (interp)
            {
                RpUVAnim *anim = interp->pCurrentAnim;
                if (channel == ((_rpUVAnimCustomData *)anim->customData)->nodeToUVChannelMap[node])
                {
                    needAMatrix = TRUE;
                    break;
                }
                node++;
                if (node >= (RwUInt32)interp->numNodes)
                {
                    node = 0;
                    slot++;
                }
            }
            else
                slot++;
        }

        if (needAMatrix)
        {
            if (!*matrix)
            {
                *matrix = RwMatrixCreate();
                if (!*matrix)
                    return NULL;
            }
        }
        else if (*matrix)
        {
            RwMatrixDestroy(*matrix);
            *matrix = NULL;
        }
    }

    return matExt;
}

static RpUVAnim *CreateDummyAnim(const RwChar *name)
{
    RpUVAnim *anim;
    RwUInt32 dummyChannelMap[1] = {0};
    RpUVAnimKeyFrame *first, *last;
    RwMatrix identity;

    anim = RpUVAnimCreate(name, 1, 2, 1.0f, dummyChannelMap, rpUVANIMLINEARKEYFRAMES);
    if (!anim)
        return NULL;

    first = (RpUVAnimKeyFrame *)anim->pFrames;
    last = (RpUVAnimKeyFrame *)((RwUInt8 *)first + anim->interpInfo->animKeyFrameSize);

    RwMatrixSetIdentityMacro(&identity);

    RpUVAnimKeyFrameInit(anim, first, NULL, 0.0f, &identity);
    RpUVAnimKeyFrameInit(anim, last, first, 1.0f, &identity);

    return anim;
}

static RwInt32 UVAnimSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const RpUVAnimMaterialExtension *matExt = MATERIALUVANIMEXTFROMCONSTMATERIAL(object);
    RwInt32 size;
    RwUInt32 i;

    if (!RpMaterialUVAnimExists((const RpMaterial *)object))
        return 0;

    size = rwCHUNKHEADERSIZE + sizeof(RwUInt32);
    /* FAKEMATCH (#521): a for loop, which cl unrolls where the game keeps the loop */
    i = 0;
    do
    {
        if (matExt->interp[i])
            size += RP_UVANIM_MAXNAME;
    } while (++i < RP_UVANIM_MAXSLOTS);

    return size;
}

#ifdef NONMATCHING
/* RenderWare's compiler's frame: the game pushes edi on entry, before the first return, and returns each failed
 * call's NULL through an epilogue of its own with the 0 the call left in eax; cl pushes edi after the first return and
 * shares one epilogue with an xor eax, eax. The SDK's rpuvanim.obj (48 build 9044) has the game's bytes. */
_rpUVAnimCustomData *_rpUVAnimCustomDataStreamRead(RwStream *stream)
{
    _rpUVAnimCustomData *customData =
        (_rpUVAnimCustomData *)RwFreeListAlloc(_rpUVAnimCustomDataFreeList, rwMEMHINTDUR_EVENT | rwID_UVANIMPLUGIN);
    if (!customData)
        return NULL;

    if (!RwStreamRead(stream, customData->name, sizeof(customData->name)))
        return NULL;

    if (!RwStreamReadInt32(stream, (RwInt32 *)customData->nodeToUVChannelMap, sizeof(customData->nodeToUVChannelMap)))
        return NULL;

    customData->refCount = 1;

    return customData;
}
#endif

const _rpUVAnimCustomData *_rpUVAnimCustomDataStreamWrite(const _rpUVAnimCustomData *customData, RwStream *stream)
{
    if (!RwStreamWrite(stream, customData->name, sizeof(customData->name)))
        return NULL;

    if (!RwStreamWriteInt32(stream, (const RwInt32 *)customData->nodeToUVChannelMap,
                            sizeof(customData->nodeToUVChannelMap)))
        return NULL;

    return customData;
}

RwUInt32 _rpUVAnimCustomDataStreamGetSize(const _rpUVAnimCustomData *customData)
{
    RwUInt32 size = sizeof(customData->name) + sizeof(customData->nodeToUVChannelMap);
    return size;
}

/* FAKEMATCH (#522): __forceinline, as the game has it inlined in RpUVAnimCreate, and so in CreateDummyAnim, where cl
 * keeps the call */
static __forceinline RpUVAnim *_rpUVAnimInit(RpUVAnim *anim, const RwChar *name, RwUInt32 numNodes,
                                             RwUInt32 *nodeToUVChannelMap)
{
    _rpUVAnimCustomData *customData =
        (_rpUVAnimCustomData *)RwFreeListAlloc(_rpUVAnimCustomDataFreeList, rwMEMHINTDUR_EVENT | rwID_UVANIMPLUGIN);
    if (!customData)
        return NULL;

    strncpy(customData->name, name, sizeof(customData->name));
    customData->name[sizeof(customData->name) - 1] = '\0';
    memcpy(customData->nodeToUVChannelMap, nodeToUVChannelMap, numNodes * sizeof(RwUInt32));
    customData->refCount = 1;

    anim->customData = customData;

    return anim;
}

static RwBool _rpUVAnimDestruct(RpUVAnim *anim)
{
    {
        _rpUVAnimCustomData *data = (_rpUVAnimCustomData *)anim->customData;

        data->refCount--;

        if (data->refCount == 0)
        {
            RwFreeListFree(_rpUVAnimCustomDataFreeList, anim->customData);

            return TRUE;
        }
    }

    return FALSE;
}

/* Draft (#353): RenderWare's compiler's epilogues: the game sends a failed RtAnimAnimationCreate to the default case's
 * return at the end and returns a failed free list alloc through an epilogue of its own, with the 0 left in eax; cl
 * does it the other way round. The SDK's rpuvanim.obj (48 build 9044) has the game's bytes. Not in #ifdef NONMATCHING,
 * as CreateDummyAnim has it inlined. */
RpUVAnim *RpUVAnimCreate(const RwChar *name, RwUInt32 numNodes, RwUInt32 numFrames, RwReal duration,
                         RwUInt32 *nodeIndexToUVChannelMap, RpUVAnimKeyFrameType keyframeType)
{
    RpUVAnim *anim;

    switch (keyframeType)
    {
    case rpUVANIMLINEARKEYFRAMES:
        anim = RtAnimAnimationCreate(_rpUVAnimLinearInterpolatorInfo.typeID, numFrames, 0, duration);
        break;
    case rpUVANIMPARAMKEYFRAMES:
        anim = RtAnimAnimationCreate(_rpUVAnimParamInterpolatorInfo.typeID, numFrames, 0, duration);
        break;
    default:
        return NULL;
    }

    if (!anim)
        return NULL;

    if (!_rpUVAnimInit(anim, name, numNodes, nodeIndexToUVChannelMap))
        return NULL;

    return anim;
}

RwBool RpUVAnimDestroy(RpUVAnim *anim)
{
    if (_rpUVAnimDestruct(anim))
    {
        RtAnimAnimationDestroy(anim);
    }

    return TRUE;
}

RpUVAnim *RpUVAnimAddRef(RpUVAnim *anim)
{
    _rpUVAnimCustomData *data = (_rpUVAnimCustomData *)anim->customData;

    data->refCount++;

    return anim;
}

RpMaterial *RpMaterialUVAnimApplyUpdate(RpMaterial *material)
{
    RpUVAnimMaterialExtension *matExt = MATERIALUVANIMEXTFROMMATERIAL(material);
    RwUInt32 channel;

    /* FAKEMATCH (#521): a for loop, which cl unrolls where the game keeps the loop */
    channel = 0;
    do
    {
        RwMatrix *matrix = matExt->uv[channel];
        if (matrix)
            RwMatrixSetIdentityMacro(matrix);
    } while (++channel < RP_UVANIM_APPLIEDCHANNELS);

    {
        RwInt32 iSlot;

        for (iSlot = 0; iSlot < RP_UVANIM_MAXSLOTS; iSlot++)
        {
            RtAnimInterpolator *interp = matExt->interp[iSlot];
            if (interp)
            {
                RpUVAnim *anim = interp->pCurrentAnim;
                RwInt32 keyFrameSize = interp->currentInterpKeyFrameSize;
                RtAnimKeyFrameApplyCallBack keyFrameApplyCB = interp->keyFrameApplyCB;
                RwUInt32 *nodeToUVChannelMap = ((_rpUVAnimCustomData *)anim->customData)->nodeToUVChannelMap;

                {
                    RwInt32 iNode;
                    void *nodeInterpFrame = rtANIMGETINTERPFRAME(interp, 0);

                    for (iNode = 0; iNode < interp->numNodes; iNode++)
                    {
                        channel = nodeToUVChannelMap[iNode];
                        if (channel < RP_UVANIM_APPLIEDCHANNELS)
                        {
                            RwMatrix *matrix = matExt->uv[channel];
                            RwMatrix interpMatrix;

                            if (matrix)
                            {
                                if (keyFrameApplyCB == RpUVAnimLinearKeyFrameApply)
                                {
                                    RpUVAnimLinearKeyFrameToMatrixMacro(&interpMatrix, nodeInterpFrame);
                                }
                                else if (keyFrameApplyCB == RpUVAnimParamKeyFrameApply)
                                {
                                    RpUVAnimParamKeyFrameToMatrixMacro(&interpMatrix, nodeInterpFrame, &rpUVAnimPivot,
                                                                       &rpUVAnimInvPivot);
                                }
                                else
                                    keyFrameApplyCB(&interpMatrix, nodeInterpFrame);

                                RwMatrixTransform(matrix, &interpMatrix, rwCOMBINEPRECONCAT);

                                nodeInterpFrame = (RwUInt8 *)nodeInterpFrame + keyFrameSize;
                            }
                        }
                    }
                }
            }
        }
    }

    RpMatFXMaterialSetUVTransformMatrices(material, matExt->uv[0], matExt->uv[1]);

    return material;
}

const RwChar *RpUVAnimGetName(const RpUVAnim *anim)
{
    const _rpUVAnimCustomData *data = (const _rpUVAnimCustomData *)anim->customData;

    return data->name;
}

#ifdef NONMATCHING
/* RenderWare's compiler's epilogues: the game returns a failed RtAnimInterpolatorCreate's NULL through an epilogue of
 * its own with the 0 left in eax, where cl jumps to the other failure's, and it clears eax before the pops where cl
 * does it after three of them. The SDK's rpuvanim.obj (48 build 9044) has the game's bytes. */
RpMaterial *RpMaterialSetUVAnim(RpMaterial *material, RpUVAnim *anim, RwUInt32 slot)
{
    RpUVAnimMaterialExtension *materialExt = MATERIALUVANIMEXTFROMMATERIAL(material);

    {
        RtAnimInterpolator **interp = &materialExt->interp[slot];

        *interp = RtAnimInterpolatorCreate(RtAnimAnimationGetNumNodes(anim), anim->interpInfo->interpKeyFrameSize);
        if (!*interp)
            return NULL;

        RtAnimInterpolatorSetCurrentAnim(*interp, anim);

        if (!_rpUVAnimCreateConsistantMatrices(materialExt))
        {
            RtAnimInterpolatorDestroy(*interp);
            return NULL;
        }
    }

    RpUVAnimAddRef(anim);

    return material;
}
#endif

RpUVAnimInterpolator *RpMaterialUVAnimGetInterpolator(RpMaterial *material, RwUInt32 slot)
{
    return MATERIALUVANIMEXTFROMMATERIAL(material)->interp[slot];
}

RpMaterial *RpMaterialUVAnimSetInterpolator(RpMaterial *material, RpUVAnimInterpolator *interp, RwUInt32 slot)
{
    MATERIALUVANIMEXTFROMMATERIAL(material)->interp[slot] = interp;

    return material;
}

RpMaterial *RpMaterialUVAnimSetCurrentTime(RpMaterial *material, RwReal time)
{
    RpUVAnimMaterialExtension *matExt = MATERIALUVANIMEXTFROMMATERIAL(material);
    RwUInt32 i;

    for (i = 0; i < RP_UVANIM_MAXSLOTS; i++)
    {
        if (matExt->interp[i])
            RtAnimInterpolatorSetCurrentTime(matExt->interp[i], time);
    }

    return material;
}

RpMaterial *RpMaterialUVAnimAddAnimTime(RpMaterial *material, RwReal deltaTime)
{
    RpUVAnimMaterialExtension *matExt = MATERIALUVANIMEXTFROMMATERIAL(material);
    RwUInt32 i;

    for (i = 0; i < RP_UVANIM_MAXSLOTS; i++)
    {
        if (matExt->interp[i])
            RtAnimInterpolatorAddAnimTime(matExt->interp[i], deltaTime);
    }

    return material;
}

RpMaterial *RpMaterialUVAnimSubAnimTime(RpMaterial *material, RwReal deltaTime)
{
    RpUVAnimMaterialExtension *matExt = MATERIALUVANIMEXTFROMMATERIAL(material);
    RwUInt32 i;

    for (i = 0; i < RP_UVANIM_MAXSLOTS; i++)
    {
        if (matExt->interp[i])
            RtAnimInterpolatorSubAnimTime(matExt->interp[i], deltaTime);
    }

    return material;
}

RwBool RpMaterialUVAnimExists(const RpMaterial *material)
{
    const RpUVAnimMaterialExtension *matExt = MATERIALUVANIMEXTFROMCONSTMATERIAL(material);
    RwUInt32 i;

    for (i = 0; i < RP_UVANIM_MAXSLOTS; i++)
    {
        if (matExt->interp[i])
            return TRUE;
    }

    return FALSE;
}
