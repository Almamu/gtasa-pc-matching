#include "effectPipes.h"

/* The rest of rpmatfx.c is still in asm (#382) */

static RwInt32 _rpMatFXMaterialDataFreeListBlockSize = 128;
static RwInt32 _rpMatFXMaterialDataFreeListPreallocBlocks = 1;

void RpMatFXMaterialDataSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpMatFXMaterialDataFreeListBlockSize = blockSize;
    _rpMatFXMaterialDataFreeListPreallocBlocks = numBlocksToPrealloc;
}

RwStream *_rpMatFXStreamWriteTexture(RwStream *stream, const RwTexture *texture)
{
    RwBool present;

    present = (texture != NULL);

    if (!RwStreamWriteInt32(stream, &present, sizeof(RwBool)))
        return NULL;

    if (present)
    {
        if (!RwTextureStreamWrite(texture, stream))
            return NULL;
    }

    return stream;
}

RwStream *_rpMatFXStreamReadTexture(RwStream *stream, RwTexture **texture)
{
    RwBool present;

    if (!RwStreamReadInt32(stream, &present, sizeof(RwBool)))
        return NULL;

    if (present)
    {
        RwError err;

        if (!RwStreamFindChunk(stream, rwID_TEXTURE, NULL, NULL))
            return NULL;

        RwErrorGet(&err);

        *texture = RwTextureStreamRead(stream);

        /* a texture that isn't found (or whose mask couldn't be read) isn't an error: the effect goes on without it */
        if (*texture == NULL)
        {
            RwErrorGet(&err);

            if (err.errorCode != E_RW_NOERROR && err.errorCode != E_RW_READTEXMASK)
            {
                RwErrorSet(&err);
                return NULL;
            }
        }
    }
    else
    {
        *texture = NULL;
    }

    return stream;
}

RwUInt32 _rpMatFXStreamSizeTexture(const RwTexture *texture)
{
    RwUInt32 size;

    size = sizeof(RwBool);

    if (texture)
        size += rwCHUNKHEADERSIZE + RwTextureStreamGetSize(texture);

    return size;
}

static void GenBumpedTextureName(RwChar *bumpedTexName, const RwTexture *baseTexture, const RwTexture *maskTexture)
{
    RwInt32 i, j;
    const RwChar *oldName[2];
    RwChar *newPtr;

    /* PC sets these up before the names, and leaves the clearing to its caller's newName (Android memsets
     * bumpedTexName here): the SDK's rpmatfx.obj clears newName with one zeroed byte and 31 more */
    i = 0;
    newPtr = bumpedTexName;

    if (baseTexture)
    {
        oldName[0] = baseTexture->name;
        oldName[1] = maskTexture->name;
    }
    else
    {
        oldName[1] = maskTexture->name;
        oldName[0] = oldName[1];
    }

    /* the bumped texture's name interleaves the two names' characters */
    while (i < rwTEXTUREBASENAMELENGTH - 2)
    {
        if (!*oldName[0] && !*oldName[1])
            break;

        for (j = 0; j < 2; j++)
        {
            if (*oldName[j])
            {
                *newPtr++ = *oldName[j]++;
                i++;
            }
        }
    }

    *newPtr = '\0';
}

RwTexture *_rpMatFXTextureMaskCreate(const RwTexture *baseTexture, const RwTexture *maskTexture)
{
    RwRaster *baseRaster;
    RwRaster *maskRaster;
    RwRaster *newRaster;
    RwInt32 maskX, maskY;
    RwInt32 baseX, baseY;
    RwImage *maskImage;
    RwImage *baseImage;
    RwTexture *result;
    RwTextureFilterMode filterMode;
    RwTextureAddressMode addrsMode;

    baseRaster = NULL;

    maskRaster = RwTextureGetRaster(maskTexture);
    maskX = RwRasterGetWidth(maskRaster);
    maskY = RwRasterGetHeight(maskRaster);

    maskImage = RwImageCreate(maskX, maskY, 32);
    RwImageAllocatePixels(maskImage);
    RwImageSetFromRaster(maskImage, maskRaster);

    if (baseTexture)
    {
        baseRaster = RwTextureGetRaster(baseTexture);
        baseX = RwRasterGetWidth(baseRaster);
        baseY = RwRasterGetHeight(baseRaster);

        baseImage = RwImageCreate(baseX, baseY, 32);
        RwImageAllocatePixels(baseImage);
        RwImageSetFromRaster(baseImage, baseRaster);
    }
    else
    {
        /* no base texture: the mask is applied to opaque white */
        RwInt32 y, x;

        baseX = RwRasterGetWidth(maskRaster);
        baseY = RwRasterGetHeight(maskRaster);

        baseImage = RwImageCreate(baseX, baseY, 32);
        RwImageAllocatePixels(baseImage);

        for (y = 0; y < baseY; y++)
        {
            for (x = 0; x < baseX; x++)
                ((RwUInt32 *)(baseImage->cpPixels + y * baseImage->stride))[x] = 0xFFFFFFFF;
        }
    }

    if (baseX != maskX || baseY != maskY)
    {
        RwImage *resampleImage;

        resampleImage = RwImageCreate(baseX, baseY, 32);
        RwImageAllocatePixels(resampleImage);
        RwImageResample(resampleImage, maskImage);
        RwImageDestroy(maskImage);
        maskImage = resampleImage;
    }

    RwImageMakeMask(maskImage);
    RwImageApplyMask(baseImage, maskImage);

    {
        RwInt32 rasterWidth, rasterHeight;
        RwInt32 rasterDepth, rasterFlags, rasterBaseFlags;

        RwImageFindRasterFormat(baseImage, rwRASTERTYPETEXTURE, &rasterWidth, &rasterHeight, &rasterDepth,
                                &rasterFlags);

        if (baseTexture)
            rasterBaseFlags = RwRasterGetFormat(baseRaster);
        else
            rasterBaseFlags = RwRasterGetFormat(maskRaster);

        if (rasterBaseFlags & rwRASTERFORMATMIPMAP)
        {
            rasterFlags |= rwRASTERFORMATMIPMAP | rwRASTERFORMATAUTOMIPMAP;
        }

        newRaster = RwRasterCreate(rasterWidth, rasterHeight, rasterDepth, rasterFlags);
        RwRasterSetFromImage(newRaster, baseImage);
    }

    result = RwTextureCreate(newRaster);

    if (baseTexture)
    {
        filterMode = RwTextureGetFilterMode(baseTexture);
        addrsMode = RwTextureGetAddressing(baseTexture);
    }
    else
    {
        filterMode = RwTextureGetFilterMode(maskTexture);
        addrsMode = RwTextureGetAddressing(maskTexture);
    }

    RwTextureSetAddressing(result, addrsMode);
    RwTextureSetFilterMode(result, filterMode);

    RwImageDestroy(baseImage);
    RwImageDestroy(maskImage);

    {
        RwChar newName[rwTEXTUREBASENAMELENGTH] = { 0 };

        GenBumpedTextureName(newName, baseTexture, maskTexture);
        RwTextureSetName(result, newName);
    }

    return result;
}

/* From here on: #382 */

#include <string.h>

#include <rpcriter.h>

typedef struct MatFXWorldSectorData MatFXWorldSectorData;

struct MatFXWorldSectorData
{
    RwBool enabled;
};

typedef struct MatFXAtomicData MatFXAtomicData;

struct MatFXAtomicData
{
    RwBool enabled;
};

#define MATFXMATERIALGETCONSTDATA(_material) \
    ((const rpMatFXMaterialData *const *)(((const RwUInt8 *)(_material)) + MatFXMaterialDataOffset))
#define MATFXATOMICGETDATA(_atomic) ((MatFXAtomicData *)(((RwUInt8 *)(_atomic)) + MatFXAtomicDataOffset))
#define MATFXATOMICGETCONSTDATA(_atomic) \
    ((const MatFXAtomicData *)(((const RwUInt8 *)(_atomic)) + MatFXAtomicDataOffset))
#define MATFXWORLDSECTORGETDATA(_sector) ((MatFXWorldSectorData *)(((RwUInt8 *)(_sector)) + MatFXWorldSectorDataOffset))
#define MATFXWORLDSECTORGETCONSTDATA(_sector) \
    ((const MatFXWorldSectorData *)(((const RwUInt8 *)(_sector)) + MatFXWorldSectorDataOffset))

static RwFreeList _rpMatFXMaterialDataFreeList;

RwInt32 MatFXMaterialDataOffset = 0;
RwMatFXInfo MatFXInfo;

static RwInt32 MatFXAtomicDataOffset = 0;
static RwInt32 MatFXWorldSectorDataOffset = 0;

static void *MatFXOpen(void *instance, RwInt32 offset, RwInt32 size);
static void *MatFXClose(void *instance, RwInt32 offset, RwInt32 size);
static void *MatFXMaterialConstructor(void *object, RwInt32 offset, RwInt32 size);
static void *MatFXMaterialDestructor(void *object, RwInt32 offset, RwInt32 size);
static void *MatFXMaterialCopy(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size);
static RwStream *MatFXMaterialStreamRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                         RwInt32 sizeInObject);
static RwStream *MatFXMaterialStreamWrite(RwStream *stream, RwInt32 binaryLength, const void *object,
                                          RwInt32 offsetInObject, RwInt32 sizeInObject);
static RwInt32 MatFXMaterialStreamGetSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject);
static void *MatFXAtomicConstructor(void *object, RwInt32 offset, RwInt32 size);
static void *MatFXAtomicDestructor(void *object, RwInt32 offset, RwInt32 size);
static void *MatFXAtomicCopy(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size);
static RwStream *MatFXAtomicStreamRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                       RwInt32 sizeInObject);
static RwStream *MatFXAtomicStreamWrite(RwStream *stream, RwInt32 binaryLength, const void *object,
                                        RwInt32 offsetInObject, RwInt32 sizeInObject);
static RwInt32 MatFXAtomicStreamGetSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject);
static void *MatFXWorldSectorConstructor(void *object, RwInt32 offset, RwInt32 size);
static void *MatFXWorldSectorDestructor(void *object, RwInt32 offset, RwInt32 size);
static void *MatFXWorldSectorCopy(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size);
static RwStream *MatFXWorldSectorStreamRead(RwStream *stream, RwInt32 binaryLength, void *object,
                                            RwInt32 offsetInObject, RwInt32 sizeInObject);
static RwStream *MatFXWorldSectorStreamWrite(RwStream *stream, RwInt32 binaryLength, const void *object,
                                             RwInt32 offsetInObject, RwInt32 sizeInObject);
static RwInt32 MatFXWorldSectorStreamGetSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject);

RwBool RpMatFXPluginAttach(void)
{
    RwInt32 offset;

    offset = RwEngineRegisterPlugin(0, rwID_MATERIALEFFECTSPLUGIN, MatFXOpen, MatFXClose);
    if (offset < 0)
        return FALSE;

    MatFXMaterialDataOffset =
        RpMaterialRegisterPlugin(sizeof(rpMatFXMaterialData *), rwID_MATERIALEFFECTSPLUGIN, MatFXMaterialConstructor,
                                 MatFXMaterialDestructor, MatFXMaterialCopy);
    if (MatFXMaterialDataOffset < 0)
        return FALSE;

    offset = RpMaterialRegisterPluginStream(rwID_MATERIALEFFECTSPLUGIN, MatFXMaterialStreamRead,
                                            MatFXMaterialStreamWrite, MatFXMaterialStreamGetSize);
    if (offset < 0)
        return FALSE;

    MatFXAtomicDataOffset = RpAtomicRegisterPlugin(sizeof(MatFXAtomicData), rwID_MATERIALEFFECTSPLUGIN,
                                                   MatFXAtomicConstructor, MatFXAtomicDestructor, MatFXAtomicCopy);
    if (MatFXAtomicDataOffset < 0)
        return FALSE;

    offset = RpAtomicRegisterPluginStream(rwID_MATERIALEFFECTSPLUGIN, MatFXAtomicStreamRead, MatFXAtomicStreamWrite,
                                          MatFXAtomicStreamGetSize);
    if (offset < 0)
        return FALSE;

    MatFXWorldSectorDataOffset =
        RpWorldSectorRegisterPlugin(sizeof(MatFXWorldSectorData), rwID_MATERIALEFFECTSPLUGIN,
                                    MatFXWorldSectorConstructor, MatFXWorldSectorDestructor, MatFXWorldSectorCopy);
    if (MatFXWorldSectorDataOffset < 0)
        return FALSE;

    offset = RpWorldSectorRegisterPluginStream(rwID_MATERIALEFFECTSPLUGIN, MatFXWorldSectorStreamRead,
                                               MatFXWorldSectorStreamWrite, MatFXWorldSectorStreamGetSize);
    if (offset < 0)
        return FALSE;

    return TRUE;
}

static void *MatFXClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (--MatFXInfo.Module.numInstances == 0)
        _rpMatFXPipelinesDestroy();

    if (MatFXInfo.MaterialData)
    {
        RwFreeListDestroy(MatFXInfo.MaterialData);
        MatFXInfo.MaterialData = NULL;
    }

    return instance;
}

static void *MatFXOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    if (MatFXInfo.Module.numInstances == 0)
    {
        MatFXInfo.MaterialData = RwFreeListCreateAndPreallocateSpace(
            sizeof(rpMatFXMaterialData), _rpMatFXMaterialDataFreeListBlockSize, sizeof(RwUInt32),
            _rpMatFXMaterialDataFreeListPreallocBlocks, &_rpMatFXMaterialDataFreeList,
            rwMEMHINTDUR_GLOBAL | rwID_MATERIALEFFECTSPLUGIN);
        if (MatFXInfo.MaterialData == NULL)
            return NULL;

        if (!_rpMatFXPipelinesCreate())
            return NULL;
    }

    MatFXInfo.Module.numInstances++;

    return instance;
}

static void *MatFXMaterialConstructor(void *object, RwInt32 offset, RwInt32 size)
{
    *MATFXMATERIALGETDATA(object) = NULL;

    return object;
}

static rpMatFXMaterialData *MatFXMaterialDataClean(rpMatFXMaterialData *materialData);

static void *MatFXMaterialDestructor(void *object, RwInt32 offset, RwInt32 size)
{
    rpMatFXMaterialData *materialData;

    materialData = *MATFXMATERIALGETDATA(object);

    if (materialData)
    {
        MatFXMaterialDataClean(materialData);
        RwFreeListFree(MatFXInfo.MaterialData, materialData);
        *MATFXMATERIALGETDATA(object) = NULL;
    }

    return object;
}

static rpMatFXMaterialData *MatFXMaterialDataClean(rpMatFXMaterialData *materialData)
{
    RwUInt8 pass;

    for (pass = rpSECONDPASS; pass < rpMAXPASS; pass++)
    {
        switch (materialData->data[pass].flag)
        {
        case rpMATFXEFFECTNULL:
            break;
        case rpMATFXEFFECTBUMPMAP:
        {
            MatFXBumpMapData *bumpMapData = &materialData->data[pass].data.bumpMap;

            if (bumpMapData->texture)
                RwTextureDestroy(bumpMapData->texture);

            if (bumpMapData->bumpTexture)
                RwTextureDestroy(bumpMapData->bumpTexture);
        }
        break;
        case rpMATFXEFFECTENVMAP:
        {
            MatFXEnvMapData *envMapData = &materialData->data[pass].data.envMap;

            if (envMapData->texture)
                RwTextureDestroy(envMapData->texture);
        }
        break;
        case rpMATFXEFFECTDUAL:
        {
            MatFXDualData *dualData = &materialData->data[pass].data.dual;

            if (dualData->texture)
                RwTextureDestroy(dualData->texture);
        }
        break;
        case rpMATFXEFFECTUVTRANSFORM:
        {
            MatFXUVAnimData *uvAnimData = &materialData->data[pass].data.uvAnim;

            uvAnimData->baseTransform = NULL;
            uvAnimData->dualTransform = NULL;
        }
        break;
        default:
            break;
        }
    }

    memset(materialData, 0, sizeof(rpMatFXMaterialData));

    /* Android's returns NULL */
    return materialData;
}

static rpMatFXMaterialData *MatFXMaterialGetData(RpMaterial *material)
{
    rpMatFXMaterialData *materialData;

    materialData = *MATFXMATERIALGETDATA(material);

    if (materialData == NULL)
    {
        materialData = (rpMatFXMaterialData *)RwFreeListAlloc(MatFXInfo.MaterialData,
                                                              rwMEMHINTDUR_EVENT | rwID_MATERIALEFFECTSPLUGIN);
        if (materialData == NULL)
            return NULL;

        memset(materialData, 0, sizeof(rpMatFXMaterialData));
        *MATFXMATERIALGETDATA(material) = materialData;
    }

    return materialData;
}

/* (sdk) With the helper forms MatFXMaterialStreamRead's comment gives, this function's calls are the SDK object's
   (rpmatfx.lib's rpmatfx.obj, the same VC6): 123 -> 107 instructions off it, 122 with registers masked. Left: the
   frame (0x30 against 0x34), srcMaterial's register, and the order and layout of the env map arm's inlined
   MatFXGetData loops */
/* (rw2) With VC6's inliner logged (docs/decompiling.md#vc6s-inliner): this function is 450, so its budget is the
 * least, 1000. It expands MatFXMaterialGetData and eighteen getters and setters, and each one's MatFXGetData or
 * MatFXGetConstData (82 as written) is looked at with the budget left divided by the calls still to come. The
 * original expands that inner call in five in a row (RpMatFXMaterialSetEnvMapFrame to
 * RpMatFXMaterialGetDualBlendModes) and in the last (RpMatFXMaterialSetUVTransformMatrices), and calls it from the
 * other twelve. As written VC6 calls it from the last too: 121 is left there, less the setter's 47 is 74. Tried, not
 * kept: braces round the `return` in both helpers' `if` (84 each) with RpMatFXMaterialSetBumpMapFrame returning
 * `material` and no result local (38, so not charged) give all of them as the original's and the same twenty calls
 * (0x414 bytes against 0x430), but then 174
 * instructions are off where this form has 105: the frame is 0x30 against 0x34, srcMaterial is in ebp where the
 * original has edi, and the env map coefficient is copied with a mov where the original has fld/fstp. So the calls
 * are right in that form and the registers aren't yet; it's the one to start from.
 * MatFXMaterialStreamRead in that form: the original calls RpMatFXMaterialSetDualBlendModes (65), so under 65 is left
 * there, and ours has 93; it calls MatFXGetData twice among five setters, ours three times. One more MatFXGetData
 * expanded (RpMatFXMaterialSetEnvMapTexture's needs 578 before it, ours has 548) would leave 9. */
/* (rw8) Under VC6, 106 instructions off (from 223) with a result local in RpMatFXMaterialSetBumpMapFrame: VC6 then
 * calls MatFXGetConstData out of line seven times and MatFXGetData six, against the original's seven and five (VC6 also
 * calls the UV transform setter's MatFXGetData, which the original inlines). Result locals in the other setters (the
 * env map ones and the bump map coefficient's put more calls out of line: 192), in the getters (one-off register
 * changes) and one-statement getters and setters change nothing else. The frame is still 0x2c against 0x34.
 * Draft: the SDK's compiler inlines the getters and setters here, each calling MatFXGetData or MatFXGetConstData out of
 * line (12 calls), and RpMatFXMaterialSetEffects stays a call; cl inlines the helpers too (0x63c bytes against
 * 0x430). Not in #ifdef NONMATCHING: RpMatFXPluginAttach registers it. */
static void *MatFXMaterialCopy(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size)
{
    const RpMaterial *srcMaterial;
    const rpMatFXMaterialData *srcMaterialData;
    RpMaterial *dstMaterial;
    rpMatFXMaterialData *dstMaterialData;
    RpMaterial *ret;
    RwUInt8 pass;

    srcMaterial = (const RpMaterial *)srcObject;
    srcMaterialData = *MATFXMATERIALGETCONSTDATA(srcMaterial);

    if (srcMaterialData == NULL)
        return NULL;

    dstMaterial = (RpMaterial *)dstObject;
    dstMaterialData = MatFXMaterialGetData(dstMaterial);

    if (dstMaterialData == NULL)
        return NULL;

    ret = RpMatFXMaterialSetEffects(dstMaterial, srcMaterialData->flags);

    for (pass = rpSECONDPASS; pass < rpMAXPASS; pass++)
    {
        RpMatFXMaterialFlags effect;

        effect = srcMaterialData->data[pass].flag;

        switch (effect)
        {
        case rpMATFXEFFECTNULL:
            break;
        case rpMATFXEFFECTBUMPMAP:
        {
            const MatFXBumpMapData *srcBumpMapData;
            MatFXBumpMapData *dstBumpMapData;
            RwFrame *frame;
            RwReal coef;

            frame = RpMatFXMaterialGetBumpMapFrame(srcMaterial);
            coef = RpMatFXMaterialGetBumpMapCoefficient(srcMaterial);

            RpMatFXMaterialSetBumpMapFrame(dstMaterial, frame);
            RpMatFXMaterialSetBumpMapCoefficient(dstMaterial, coef);

            srcBumpMapData = &srcMaterialData->data[pass].data.bumpMap;
            dstBumpMapData = &dstMaterialData->data[pass].data.bumpMap;

            dstBumpMapData->texture = srcBumpMapData->texture;
            dstBumpMapData->bumpTexture = srcBumpMapData->bumpTexture;

            if (dstBumpMapData->texture)
                RwTextureAddRef(dstBumpMapData->texture);

            if (dstBumpMapData->bumpTexture)
                RwTextureAddRef(dstBumpMapData->bumpTexture);
        }
        break;
        case rpMATFXEFFECTENVMAP:
        {
            RwTexture *texture;
            RwFrame *frame;
            RwReal coef;
            RwBool useFrameBufferAlpha;

            texture = RpMatFXMaterialGetEnvMapTexture(srcMaterial);
            frame = RpMatFXMaterialGetEnvMapFrame(srcMaterial);
            coef = RpMatFXMaterialGetEnvMapCoefficient(srcMaterial);
            useFrameBufferAlpha = RpMatFXMaterialGetEnvMapFrameBufferAlpha(srcMaterial);

            if (texture)
                RpMatFXMaterialSetEnvMapTexture(dstMaterial, texture);

            RpMatFXMaterialSetEnvMapFrame(dstMaterial, frame);
            RpMatFXMaterialSetEnvMapFrameBufferAlpha(dstMaterial, useFrameBufferAlpha);
            RpMatFXMaterialSetEnvMapCoefficient(dstMaterial, coef);
        }
        break;
        case rpMATFXEFFECTDUAL:
        {
            RwTexture *texture;
            RwBlendFunction srcBlendMode;
            RwBlendFunction dstBlendMode;

            texture = RpMatFXMaterialGetDualTexture(srcMaterial);
            RpMatFXMaterialGetDualBlendModes(srcMaterial, &srcBlendMode, &dstBlendMode);

            if (texture)
                RpMatFXMaterialSetDualTexture(dstMaterial, texture);

            RpMatFXMaterialSetDualBlendModes(dstMaterial, srcBlendMode, dstBlendMode);
        }
        break;
        case rpMATFXEFFECTUVTRANSFORM:
        {
            RwMatrix *baseTransform;
            RwMatrix *dualTransform;

            RpMatFXMaterialGetUVTransformMatrices(srcMaterial, &baseTransform, &dualTransform);
            RpMatFXMaterialSetUVTransformMatrices(dstMaterial, baseTransform, dualTransform);
        }
        break;
        default:
            break;
        }
    }

    return dstObject;
}

static MatFXEffectUnion *MatFXGetData(RpMaterial *material, RpMatFXMaterialFlags flags)
{
    rpMatFXMaterialData *materialData;
    RwUInt8 pass;

    materialData = *MATFXMATERIALGETDATA(material);

    for (pass = rpSECONDPASS; pass < rpMAXPASS; pass++)
    {
        if (materialData->data[pass].flag == flags)
        {
            return &(materialData->data[pass].data);
        }
    }

    return NULL;
}

static const MatFXEffectUnion *MatFXGetConstData(const RpMaterial *material, RpMatFXMaterialFlags flags)
{
    const rpMatFXMaterialData *materialData;
    RwUInt8 pass;

    materialData = *MATFXMATERIALGETCONSTDATA(material);

    for (pass = rpSECONDPASS; pass < rpMAXPASS; pass++)
    {
        if (materialData->data[pass].flag == flags)
        {
            return &(materialData->data[pass].data);
        }
    }

    return NULL;
}

static RwStream *MatFXMaterialStreamWrite(RwStream *stream, RwInt32 binaryLength, const void *object,
                                          RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const RpMaterial *material;
    const rpMatFXMaterialData *materialData;
    RwUInt8 pass;
    RwInt32 temp;

    material = (const RpMaterial *)object;
    materialData = *MATFXMATERIALGETCONSTDATA(material);

    temp = materialData->flags;
    if (!RwStreamWriteInt32(stream, &temp, sizeof(RwInt32)))
        return NULL;

    for (pass = rpSECONDPASS; pass < rpMAXPASS; pass++)
    {
        RpMatFXMaterialFlags effect;

        effect = materialData->data[pass].flag;

        if (!RwStreamWriteInt32(stream, (RwInt32 *)&effect, sizeof(RwInt32)))
            return NULL;

        switch (effect)
        {
        case rpMATFXEFFECTBUMPMAP:
        {
            const MatFXBumpMapData *bumpData;
            RwReal coef;

            bumpData = &materialData->data[pass].data.bumpMap;

            coef = -bumpData->coef;
            if (!RwStreamWriteReal(stream, &coef, sizeof(RwReal)))
                return NULL;

            if (!_rpMatFXStreamWriteTexture(stream, bumpData->texture))
                return NULL;

            if (!_rpMatFXStreamWriteTexture(stream, bumpData->bumpTexture))
                return NULL;
        }
        break;
        case rpMATFXEFFECTENVMAP:
        {
            const MatFXEnvMapData *envData;

            envData = &materialData->data[pass].data.envMap;

            if (!RwStreamWriteReal(stream, &envData->coef, sizeof(RwReal)))
                return NULL;

            temp = envData->useFrameBufferAlpha;
            if (!RwStreamWriteInt32(stream, &temp, sizeof(RwInt32)))
                return NULL;

            if (!_rpMatFXStreamWriteTexture(stream, envData->texture))
                return NULL;
        }
        break;
        case rpMATFXEFFECTDUAL:
        {
            const MatFXDualData *dualData;

            dualData = &materialData->data[pass].data.dual;

            temp = dualData->srcBlendMode;
            if (!RwStreamWriteInt32(stream, &temp, sizeof(RwInt32)))
                return NULL;

            temp = dualData->dstBlendMode;
            if (!RwStreamWriteInt32(stream, &temp, sizeof(RwInt32)))
                return NULL;

            if (!_rpMatFXStreamWriteTexture(stream, dualData->texture))
                return NULL;
        }
        break;
        default:
            break;
        }
    }

    return stream;
}

/* (sdk) Worked against rpmatfx.lib's rpmatfx.obj, which has the original's code (the same VC6; build/sw/py/oc.py in
   the PR's journal compares the two objects function by function with relocations named). Every other function of
   the file already compiles to the SDK object's code, so only the inline verdicts of these two drafts were off. In the
   SDK object this function inlines both MatFXGetData calls of the env map arm (its frame's extra 8 bytes are those
   copies' own `pass` bytes) and calls RpMatFXMaterialSetDualBlendModes: VC6 needs 484 to 515 of budget left before
   RpMatFXMaterialSetEnvMapTexture, where the old source had 466. With braces round every single-statement `if` body
   (here and in MatFXGetData/MatFXGetConstData, 82 -> 84) and `!= NULL` on the five texture tests, this function is
   520 (budget 1040) and all of its and MatFXMaterialCopy's verdicts are the SDK object's (266 -> 173 instructions off
   it, 43 with registers masked). All 43 are one choice: ours keeps 0 in ebx (a constant with 43 references, prio -83)
   and material in esi, the SDK object loads material into ebx before the first push and stores immediates. Material
   initialised at its declaration, or materialData at its, changes nothing */
/* (free5, 2026-11-13) The SDK's own rpmatfx.lib rpmatfx.obj (48 build 9044, the compiler the build uses) has the original's
   instructions exactly (476 of 476, relocations aside), so the game has the SDK's code as built and the gap is in this
   source (238 normalised instructions off). #2308's count of differences came from its script writing `[eax + 2*eax]`
   and `[eax + eax*2]` differently and stopping at the first jump table. Not worked further in that pass */
/* Draft: the SDK's object inlines _rpMatFXStreamReadTexture (a draft, #381) four times and the setters, calling
 * MatFXGetData out of line; cl gets 0x3fa bytes against 0x560 even with the helper in the draft build. Not in
 * #ifdef NONMATCHING: RpMatFXPluginAttach registers it. */
static RwStream *MatFXMaterialStreamRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                         RwInt32 sizeInObject)
{
    RpMaterial *material;
    rpMatFXMaterialData *materialData;
    RpMatFXMaterialFlags flags;
    RwUInt8 pass;

    material = (RpMaterial *)object;

    materialData = MatFXMaterialGetData(material);
    if (materialData == NULL)
    {
        return NULL;
    }

    if (!RwStreamReadInt32(stream, (RwInt32 *)&flags, sizeof(RwInt32)))
    {
        return NULL;
    }

    RpMatFXMaterialSetEffects(material, flags);

    for (pass = rpSECONDPASS; pass < rpMAXPASS; pass++)
    {
        RpMatFXMaterialFlags effect;

        if (!RwStreamReadInt32(stream, (RwInt32 *)&effect, sizeof(RwInt32)))
        {
            return NULL;
        }

        switch (effect)
        {
        case rpMATFXEFFECTNULL:
            break;
        case rpMATFXEFFECTBUMPMAP:
        {
            RwReal coef;
            RwTexture *texture;
            RwTexture *bumpTexture;
            MatFXBumpMapData *bumpMapData;

            texture = NULL;
            bumpTexture = NULL;

            if (!RwStreamReadReal(stream, &coef, sizeof(RwReal)))
            {
                return NULL;
            }

            if (!_rpMatFXStreamReadTexture(stream, &texture))
            {
                return NULL;
            }

            if (!_rpMatFXStreamReadTexture(stream, &bumpTexture))
            {
                if (texture != NULL)
                {
                    RwTextureDestroy(texture);
                }

                return NULL;
            }

            bumpMapData = &materialData->data[pass].data.bumpMap;

            if (texture != NULL)
            {
                bumpMapData->texture = texture;
                bumpMapData->bumpTexture = bumpTexture;

                {
                    RwRaster *raster;
                    RwInt32 nWidth;
                    RwReal width;

                    raster = RwTextureGetRaster(texture);
                    nWidth = RwRasterGetWidth(raster);
                    width = (RwReal)nWidth;
                    bumpMapData->invBumpWidth = 1.0f / width;
                }
            }
            else if (bumpTexture != NULL)
            {
                RpMatFXMaterialSetBumpMapTexture(material, bumpTexture);
                RwTextureDestroy(bumpTexture);
            }
            else
            {
                bumpMapData->texture = NULL;
                bumpMapData->bumpTexture = NULL;
            }

            RpMatFXMaterialSetBumpMapCoefficient(material, coef);
        }
        break;
        case rpMATFXEFFECTENVMAP:
        {
            RwReal coef;
            RwBool useFrameBufferAlpha;
            RwTexture *texture;

            texture = NULL;

            if (!RwStreamReadReal(stream, &coef, sizeof(RwReal)))
            {
                return NULL;
            }

            if (!RwStreamReadInt32(stream, &useFrameBufferAlpha, sizeof(RwInt32)))
            {
                return NULL;
            }

            if (!_rpMatFXStreamReadTexture(stream, &texture))
            {
                return NULL;
            }

            if (texture != NULL)
            {
                RpMatFXMaterialSetEnvMapTexture(material, texture);
                RwTextureDestroy(texture);
            }

            RpMatFXMaterialSetEnvMapCoefficient(material, coef);
            RpMatFXMaterialSetEnvMapFrameBufferAlpha(material, useFrameBufferAlpha);
        }
        break;
        case rpMATFXEFFECTDUAL:
        {
            RwBlendFunction blendFuncs[2];
            RwTexture *texture;

            texture = NULL;

            if (!RwStreamReadInt32(stream, (RwInt32 *)blendFuncs, sizeof(blendFuncs)))
            {
                return NULL;
            }

            if (!_rpMatFXStreamReadTexture(stream, &texture))
            {
                return NULL;
            }

            if (texture != NULL)
            {
                RpMatFXMaterialSetDualTexture(material, texture);
                RwTextureDestroy(texture);
            }

            RpMatFXMaterialSetDualBlendModes(material, blendFuncs[0], blendFuncs[1]);
        }
        break;
        default:
            break;
        }
    }

    return stream;
}

static RwInt32 MatFXMaterialStreamGetSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const RpMaterial *material;
    const rpMatFXMaterialData *materialData;
    RwInt32 size;
    RwUInt8 pass;

    material = (const RpMaterial *)object;
    materialData = *MATFXMATERIALGETCONSTDATA(material);

    if (materialData == NULL || materialData->flags == rpMATFXEFFECTNULL)
        return 0;

    size = sizeof(RwInt32);

    for (pass = rpSECONDPASS; pass < rpMAXPASS; pass++)
    {
        RpMatFXMaterialFlags effect;

        effect = materialData->data[pass].flag;

        size += sizeof(RwInt32);

        switch (effect)
        {
        case rpMATFXEFFECTNULL:
            break;
        case rpMATFXEFFECTBUMPMAP:
            size += sizeof(RwReal);
            size += _rpMatFXStreamSizeTexture(materialData->data[pass].data.bumpMap.texture);
            size += _rpMatFXStreamSizeTexture(materialData->data[pass].data.bumpMap.bumpTexture);
            break;
        case rpMATFXEFFECTENVMAP:
            size += sizeof(RwReal);
            size += sizeof(RwInt32);
            size += _rpMatFXStreamSizeTexture(materialData->data[pass].data.envMap.texture);
            break;
        case rpMATFXEFFECTDUAL:
            size += sizeof(RwInt32);
            size += sizeof(RwInt32);
            size += _rpMatFXStreamSizeTexture(materialData->data[pass].data.dual.texture);
            break;
        default:
            break;
        }
    }

    return size;
}

static void *MatFXAtomicConstructor(void *object, RwInt32 offset, RwInt32 size)
{
    MatFXAtomicData *atomicData = MATFXATOMICGETDATA(object);

    atomicData->enabled = FALSE;

    return object;
}

static void *MatFXAtomicDestructor(void *object, RwInt32 offset, RwInt32 size)
{
    MatFXAtomicData *atomicData = MATFXATOMICGETDATA(object);

    atomicData->enabled = FALSE;

    return object;
}

static void *MatFXAtomicCopy(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size)
{
    const RpAtomic *srcAtomic = (const RpAtomic *)srcObject;
    const MatFXAtomicData *srcAtomicData = MATFXATOMICGETCONSTDATA(srcAtomic);

    RpAtomic *dstAtomic = (RpAtomic *)dstObject;
    MatFXAtomicData *dstAtomicData = MATFXATOMICGETDATA(dstAtomic);

    if (srcAtomicData->enabled)
        dstAtomicData->enabled = TRUE;

    return dstObject;
}

static RwStream *MatFXAtomicStreamWrite(RwStream *stream, RwInt32 binaryLength, const void *object,
                                        RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const MatFXAtomicData *atomicData = MATFXATOMICGETCONSTDATA(object);
    RwStream *streamOut;
    RwInt32 temp;

    temp = atomicData->enabled;
    streamOut = RwStreamWriteInt32(stream, &temp, sizeof(RwInt32));

    return streamOut;
}

static RwStream *MatFXAtomicStreamRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                                       RwInt32 sizeInObject)
{
    RpAtomic *atomic = (RpAtomic *)object;
    RwBool enabled;

    if (!RwStreamReadInt32(stream, &enabled, sizeof(RwBool)))
        return NULL;

    if (enabled)
        RpMatFXAtomicEnableEffects(atomic);

    return stream;
}

static RwInt32 MatFXAtomicStreamGetSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const MatFXAtomicData *atomicData = MATFXATOMICGETCONSTDATA(object);

    if (atomicData->enabled)
        return sizeof(RwBool);

    return 0;
}

static void *MatFXWorldSectorConstructor(void *object, RwInt32 offset, RwInt32 size)
{
    MatFXWorldSectorData *worldSectorData = MATFXWORLDSECTORGETDATA(object);

    worldSectorData->enabled = FALSE;

    return object;
}

static void *MatFXWorldSectorDestructor(void *object, RwInt32 offset, RwInt32 size)
{
    MatFXWorldSectorData *worldSectorData = MATFXWORLDSECTORGETDATA(object);

    worldSectorData->enabled = FALSE;

    return object;
}

static void *MatFXWorldSectorCopy(void *dstObject, const void *srcObject, RwInt32 offset, RwInt32 size)
{
    const RpWorldSector *srcWorldSector = (const RpWorldSector *)srcObject;
    const MatFXWorldSectorData *srcWorldSectorData = MATFXWORLDSECTORGETCONSTDATA(srcWorldSector);

    RpWorldSector *dstWorldSector = (RpWorldSector *)dstObject;
    MatFXWorldSectorData *dstWorldSectorData = MATFXWORLDSECTORGETDATA(dstWorldSector);

    if (srcWorldSectorData->enabled)
        dstWorldSectorData->enabled = TRUE;

    return dstObject;
}

static RwStream *MatFXWorldSectorStreamWrite(RwStream *stream, RwInt32 binaryLength, const void *object,
                                             RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    RwStream *streamOut;
    RwInt32 temp;
    const MatFXWorldSectorData *sectorData = MATFXWORLDSECTORGETCONSTDATA(object);

    temp = sectorData->enabled;
    streamOut = RwStreamWriteInt32(stream, &temp, sizeof(RwInt32));

    return streamOut;
}

static RwStream *MatFXWorldSectorStreamRead(RwStream *stream, RwInt32 binaryLength, void *object,
                                            RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    RpWorldSector *worldSector = (RpWorldSector *)object;
    RwBool enabled;

    if (!RwStreamReadInt32(stream, &enabled, sizeof(RwBool)))
        return NULL;

    if (enabled)
        RpMatFXWorldSectorEnableEffects(worldSector);

    return stream;
}

static RwInt32 MatFXWorldSectorStreamGetSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const MatFXWorldSectorData *sectorData = MATFXWORLDSECTORGETCONSTDATA(object);

    if (sectorData->enabled)
        return sizeof(RwBool);

    return 0;
}

RpAtomic *RpMatFXAtomicEnableEffects(RpAtomic *atomic)
{
    MatFXAtomicData *atomicData;

    atomicData = MATFXATOMICGETDATA(atomic);

    if (!atomicData->enabled)
    {
        if (!_rpMatFXPipelineAtomicSetup(atomic))
            return NULL;

        atomicData->enabled = TRUE;
    }

    return atomic;
}

RwBool RpMatFXAtomicQueryEffects(RpAtomic *atomic)
{
    MatFXAtomicData *atomicData = MATFXATOMICGETDATA(atomic);

    return atomicData->enabled;
}

RpWorldSector *RpMatFXWorldSectorEnableEffects(RpWorldSector *worldSector)
{
    MatFXWorldSectorData *worldSectorData;

    worldSectorData = MATFXWORLDSECTORGETDATA(worldSector);

    if (!worldSectorData->enabled)
    {
        if (!_rpMatFXPipelineWorldSectorSetup(worldSector))
            return NULL;

        worldSectorData->enabled = TRUE;
    }

    return worldSector;
}

RwBool RpMatFXWorldSectorQueryEffects(RpWorldSector *worldSector)
{
    MatFXWorldSectorData *worldSectorData = MATFXWORLDSECTORGETDATA(worldSector);

    return worldSectorData->enabled;
}

RpMaterial *RpMatFXMaterialSetEffects(RpMaterial *material, RpMatFXMaterialFlags flags)
{
    rpMatFXMaterialData *materialData;

    materialData = MatFXMaterialGetData(material);
    if (materialData == NULL)
        return NULL;

    if (flags == rpMATFXEFFECTNULL || (materialData->flags != rpMATFXEFFECTNULL && materialData->flags != flags))
        MatFXMaterialDataClean(materialData);

    materialData->flags = flags;

    switch (flags)
    {
    case rpMATFXEFFECTBUMPMAP:
        materialData->data[rpSECONDPASS].flag = rpMATFXEFFECTBUMPMAP;
        break;
    case rpMATFXEFFECTENVMAP:
        materialData->data[rpSECONDPASS].flag = rpMATFXEFFECTENVMAP;
        break;
    case rpMATFXEFFECTBUMPENVMAP:
        materialData->data[rpSECONDPASS].flag = rpMATFXEFFECTBUMPMAP;
        materialData->data[rpTHIRDPASS].flag = rpMATFXEFFECTENVMAP;
        break;
    case rpMATFXEFFECTDUAL:
        materialData->data[rpSECONDPASS].flag = rpMATFXEFFECTDUAL;
        RpMatFXMaterialSetDualBlendModes(material, rwBLENDSRCALPHA, rwBLENDINVSRCALPHA);
        break;
    case rpMATFXEFFECTUVTRANSFORM:
        materialData->data[rpSECONDPASS].flag = rpMATFXEFFECTUVTRANSFORM;
        break;
    /* not in Android's */
    case rpMATFXEFFECTDUALUVTRANSFORM:
        materialData->data[rpSECONDPASS].flag = rpMATFXEFFECTUVTRANSFORM;
        materialData->data[rpTHIRDPASS].flag = rpMATFXEFFECTDUAL;
        RpMatFXMaterialSetDualBlendModes(material, rwBLENDSRCALPHA, rwBLENDINVSRCALPHA);
        break;
    default:
        break;
    }

    return material;
}

RpMaterial *RpMatFXMaterialSetupBumpMap(RpMaterial *material, RwTexture *texture, RwFrame *frame, RwReal coef)
{
    if (!RpMatFXMaterialSetBumpMapTexture(material, texture))
        return NULL;

    if (!RpMatFXMaterialSetBumpMapFrame(material, frame))
        return NULL;

    if (!RpMatFXMaterialSetBumpMapCoefficient(material, coef))
        return NULL;

    return material;
}

RpMaterial *RpMatFXMaterialSetupEnvMap(RpMaterial *material, RwTexture *texture, RwFrame *frame,
                                       RwBool useFrameBufferAlpha, RwReal coef)
{
    /* Android's doesn't test the results */
    if (!RpMatFXMaterialSetEnvMapTexture(material, texture))
        return NULL;

    if (!RpMatFXMaterialSetEnvMapFrame(material, frame))
        return NULL;

    if (!RpMatFXMaterialSetEnvMapFrameBufferAlpha(material, useFrameBufferAlpha))
        return NULL;

    if (!RpMatFXMaterialSetEnvMapCoefficient(material, coef))
        return NULL;

    return material;
}

RpMaterial *RpMatFXMaterialSetupDualTexture(RpMaterial *material, RwTexture *texture, RwBlendFunction srcBlendMode,
                                            RwBlendFunction dstBlendMode)
{
    /* Android's doesn't test the results */
    if (!RpMatFXMaterialSetDualTexture(material, texture))
        return NULL;

    if (!RpMatFXMaterialSetDualBlendModes(material, srcBlendMode, dstBlendMode))
        return NULL;

    return material;
}

RpMatFXMaterialFlags RpMatFXMaterialGetEffects(const RpMaterial *material)
{
    const rpMatFXMaterialData *materialData;

    materialData = *MATFXMATERIALGETCONSTDATA(material);

    if (materialData == NULL)
        return rpMATFXEFFECTNULL;

    return materialData->flags;
}

RpMaterial *RpMatFXMaterialSetBumpMapTexture(RpMaterial *material, RwTexture *bumpTexture)
{
    MatFXBumpMapData *bumpMapData;

    bumpMapData = &MatFXGetData(material, rpMATFXEFFECTBUMPMAP)->bumpMap;

    if (bumpMapData->bumpTexture)
    {
        RwTextureDestroy(bumpMapData->bumpTexture);
        bumpMapData->bumpTexture = NULL;
    }

    if (bumpMapData->texture)
    {
        RwTextureDestroy(bumpMapData->texture);
        bumpMapData->texture = NULL;
        bumpMapData->invBumpWidth = 0.0f;
    }

    if (bumpTexture)
    {
        RwBool dummyTextures;
        RwRaster *bumpRaster;
        RwTexture *baseTexture;

        bumpMapData->bumpTexture = bumpTexture;
        /* Android adds the reference through bumpTexture */
        RwTextureAddRef(bumpMapData->bumpTexture);

        bumpRaster = RwTextureGetRaster(bumpTexture);
        dummyTextures = (RwRasterGetWidth(bumpRaster) == 0);

        baseTexture = RpMaterialGetTexture(material);

        /* Android tests baseTexture first */
        if (!dummyTextures && baseTexture)
        {
            RwRaster *baseRaster;

            baseRaster = RwTextureGetRaster(baseTexture);
            dummyTextures = (RwRasterGetWidth(baseRaster) == 0);
        }

        if (!dummyTextures)
        {
            RwChar bumpedName[rwTEXTUREBASENAMELENGTH] = { 0 };
            RwTexDictionary *dict;
            RwRaster *bumpedRaster;

            GenBumpedTextureName(bumpedName, baseTexture, bumpTexture);

            dict = RwTexDictionaryGetCurrent();
            bumpMapData->texture = NULL;

            if (dict)
            {
                bumpMapData->texture = RwTexDictionaryFindNamedTexture(dict, bumpedName);
            }

            if (bumpMapData->texture == NULL)
            {
                bumpMapData->texture = _rpMatFXSetupBumpMapTexture(baseTexture, bumpTexture);

                if (bumpMapData->texture == NULL)
                {
                    return NULL;
                }

                if (dict)
                {
                    RwTexDictionaryAddTexture(dict, bumpMapData->texture);
                }
            }
            else
            {
                RwTextureAddRef(bumpMapData->texture);
            }

            bumpedRaster = RwTextureGetRaster(bumpMapData->texture);
            bumpMapData->invBumpWidth = 1.0f / (RwReal)RwRasterGetWidth(bumpedRaster);
        }
    }
    else
    {
        RwTexture *baseTexture;
        RwRaster *raster;

        baseTexture = RpMaterialGetTexture(material);
        raster = RwTextureGetRaster(baseTexture);
        bumpMapData->invBumpWidth = 1.0f / (RwReal)RwRasterGetWidth(raster);
    }

    return material;
}

/* (sdk) No result local (Android's form, 38 for VC6's inliner): with braces round the single-statement `if` bodies in
   MatFXGetData/MatFXGetConstData (84 each) and MatFXMaterialStreamRead, every inline verdict in this file is the SDK
   object's (rw8's result local was a stand-in for those braces) */
RpMaterial *RpMatFXMaterialSetBumpMapFrame(RpMaterial *material, RwFrame *frame)
{
    MatFXBumpMapData *bumpMapData;

    bumpMapData = &MatFXGetData(material, rpMATFXEFFECTBUMPMAP)->bumpMap;
    bumpMapData->frame = frame;

    return material;
}

RpMaterial *RpMatFXMaterialSetBumpMapCoefficient(RpMaterial *material, RwReal coef)
{
    MatFXBumpMapData *bumpMapData;

    bumpMapData = &MatFXGetData(material, rpMATFXEFFECTBUMPMAP)->bumpMap;
    /* kept negated: the getter and the stream writer negate it back */
    bumpMapData->coef = -coef;

    return material;
}

RwTexture *RpMatFXMaterialGetBumpMapBumpedTexture(const RpMaterial *material)
{
    const MatFXBumpMapData *bumpMapData;

    bumpMapData = &MatFXGetConstData(material, rpMATFXEFFECTBUMPMAP)->bumpMap;

    return bumpMapData->texture;
}

RwTexture *RpMatFXMaterialGetBumpMapTexture(const RpMaterial *material)
{
    const MatFXBumpMapData *bumpMapData;

    bumpMapData = &MatFXGetConstData(material, rpMATFXEFFECTBUMPMAP)->bumpMap;

    return bumpMapData->bumpTexture;
}

RwFrame *RpMatFXMaterialGetBumpMapFrame(const RpMaterial *material)
{
    const MatFXBumpMapData *bumpMapData;

    bumpMapData = &MatFXGetConstData(material, rpMATFXEFFECTBUMPMAP)->bumpMap;

    return bumpMapData->frame;
}

RwReal RpMatFXMaterialGetBumpMapCoefficient(const RpMaterial *material)
{
    const MatFXBumpMapData *bumpMapData;

    bumpMapData = &MatFXGetConstData(material, rpMATFXEFFECTBUMPMAP)->bumpMap;

    return -bumpMapData->coef;
}

RpMaterial *RpMatFXMaterialSetEnvMapTexture(RpMaterial *material, RwTexture *texture)
{
    MatFXEnvMapData *envMapData;

    envMapData = &MatFXGetData(material, rpMATFXEFFECTENVMAP)->envMap;

    RwTextureAddRef(texture);

    if (envMapData->texture)
    {
        RwTextureDestroy(envMapData->texture);
        envMapData->texture = NULL;
    }

    envMapData->texture = texture;

    return material;
}

RpMaterial *RpMatFXMaterialSetEnvMapFrame(RpMaterial *material, RwFrame *frame)
{
    MatFXEnvMapData *envMapData;

    envMapData = &MatFXGetData(material, rpMATFXEFFECTENVMAP)->envMap;
    envMapData->frame = frame;

    return material;
}

RpMaterial *RpMatFXMaterialSetEnvMapFrameBufferAlpha(RpMaterial *material, RwBool useFrameBufferAlpha)
{
    MatFXEnvMapData *envMapData;

    envMapData = &MatFXGetData(material, rpMATFXEFFECTENVMAP)->envMap;
    envMapData->useFrameBufferAlpha = useFrameBufferAlpha;

    return material;
}

RpMaterial *RpMatFXMaterialSetEnvMapCoefficient(RpMaterial *material, RwReal coef)
{
    MatFXEnvMapData *envMapData;

    envMapData = &MatFXGetData(material, rpMATFXEFFECTENVMAP)->envMap;
    envMapData->coef = coef;

    return material;
}

RwTexture *RpMatFXMaterialGetEnvMapTexture(const RpMaterial *material)
{
    const MatFXEnvMapData *envMapData;

    envMapData = &MatFXGetConstData(material, rpMATFXEFFECTENVMAP)->envMap;

    return envMapData->texture;
}

RwFrame *RpMatFXMaterialGetEnvMapFrame(const RpMaterial *material)
{
    const MatFXEnvMapData *envMapData;

    envMapData = &MatFXGetConstData(material, rpMATFXEFFECTENVMAP)->envMap;

    return envMapData->frame;
}

RwBool RpMatFXMaterialGetEnvMapFrameBufferAlpha(const RpMaterial *material)
{
    const MatFXEnvMapData *envMapData;

    envMapData = &MatFXGetConstData(material, rpMATFXEFFECTENVMAP)->envMap;

    return envMapData->useFrameBufferAlpha;
}

RwReal RpMatFXMaterialGetEnvMapCoefficient(const RpMaterial *material)
{
    const MatFXEnvMapData *envMapData;

    envMapData = &MatFXGetConstData(material, rpMATFXEFFECTENVMAP)->envMap;

    return envMapData->coef;
}

RpMaterial *RpMatFXMaterialSetDualTexture(RpMaterial *material, RwTexture *texture)
{
    MatFXDualData *dualData;

    dualData = &MatFXGetData(material, rpMATFXEFFECTDUAL)->dual;

    RwTextureAddRef(texture);

    if (dualData->texture)
    {
        RwTextureDestroy(dualData->texture);
        dualData->texture = NULL;
    }

    dualData->texture = texture;

    _rpMatFXSetupDualRenderState(dualData, rwRENDERSTATETEXTUREADDRESS);
    _rpMatFXSetupDualRenderState(dualData, rwRENDERSTATETEXTURERASTER);

    return material;
}

RpMaterial *RpMatFXMaterialSetDualBlendModes(RpMaterial *material, RwBlendFunction srcBlendMode,
                                             RwBlendFunction dstBlendMode)
{
    MatFXDualData *dualData;

    dualData = &MatFXGetData(material, rpMATFXEFFECTDUAL)->dual;

    dualData->srcBlendMode = srcBlendMode;
    dualData->dstBlendMode = dstBlendMode;

    _rpMatFXSetupDualRenderState(dualData, rwRENDERSTATESRCBLEND);
    _rpMatFXSetupDualRenderState(dualData, rwRENDERSTATEDESTBLEND);

    return material;
}

RwTexture *RpMatFXMaterialGetDualTexture(const RpMaterial *material)
{
    const MatFXDualData *dualData;

    dualData = &MatFXGetConstData(material, rpMATFXEFFECTDUAL)->dual;

    return dualData->texture;
}

const RpMaterial *RpMatFXMaterialGetDualBlendModes(const RpMaterial *material, RwBlendFunction *srcBlendMode,
                                                   RwBlendFunction *dstBlendMode)
{
    const MatFXDualData *dualData;

    dualData = &MatFXGetConstData(material, rpMATFXEFFECTDUAL)->dual;

    *srcBlendMode = dualData->srcBlendMode;
    *dstBlendMode = dualData->dstBlendMode;

    return material;
}

RpMaterial *RpMatFXMaterialSetUVTransformMatrices(RpMaterial *material, RwMatrix *baseTransform,
                                                  RwMatrix *dualTransform)
{
    MatFXUVAnimData *uvAnimData;

    uvAnimData = &MatFXGetData(material, rpMATFXEFFECTUVTRANSFORM)->uvAnim;

    uvAnimData->baseTransform = baseTransform;
    uvAnimData->dualTransform = dualTransform;

    return material;
}

const RpMaterial *RpMatFXMaterialGetUVTransformMatrices(const RpMaterial *material, RwMatrix **baseTransform,
                                                        RwMatrix **dualTransform)
{
    const MatFXUVAnimData *uvAnimData;

    uvAnimData = &MatFXGetConstData(material, rpMATFXEFFECTUVTRANSFORM)->uvAnim;

    if (baseTransform)
        *baseTransform = uvAnimData->baseTransform;

    if (dualTransform)
        *dualTransform = uvAnimData->dualTransform;

    return material;
}
