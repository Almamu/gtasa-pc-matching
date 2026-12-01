#include "effectPipesMBR.h"
#include <string.h>
#include "matfxplatform.h"
#include "../effectPipes.h"
#include "../rpmatfx.h"
#include "../../../driver/mbr/baintogl.h"
#include "../../../driver/mbr/barstate.h"
#include "../../../gl2toes2/emuinternal.h"
#include "../../../gl2toes2/stubbedgl.h"
#include "../../../src/bacamera.h"
#include "../../../src/pipe/p2/p2core.h"
#include "../../../src/pipe/p2/p2define.h"
#include "../../../src/pipe/p2/p2stdcls.h"
#include "../../../src/plcore/balibtyp.h"
#include "../../../world/baclump.h"
#include "../../../world/basector.h"
#include "../../../world/pipe/p2/mbr/nodeOpenGLAtomicAllInOne.h"
#include "../../../world/pipe/p2/mbr/nodeOpenGLWorldSectorAllInOne.h"
#include "../../../world/pipe/p2/mbr/opengllights.h"

// PC: no GetMobileEffectSetting or _rwOpenGLApplyRwMatrix (Android's env map setting and GL_TEXTURE matrix): the
// environment map is PC's D3D9 one (openglMatFXApplyEnvMapPC)

// PC: rwID_MATERIALEFFECTSPLUGIN is the SDK's (rpcriter.h)

static RxPipeline *openglMatFXAtomicPipeline;
static RxPipeline *openglMatFXWorldSectorPipeline;
static RwTexCoords *openglBumpMapUVData;

_rpMatFXOpenGLEnvMapRenderCB _rpMatFXOpenGLEnvMapRender;
_rpMatFXOpenGLBumpMapRenderCB _rpMatFXOpenGLBumpMapRender;
_rpMatFXOpenGLDualRenderCB _rpMatFXOpenGLDualRender;
_rpMatFXOpenGLUVAnimRenderCB _rpMatFXOpenGLUVAnimRender;

static RxPipeline *openglMatFXWorldSectorPipelineCreate();
static void openglMatFXEnvMapRenderMP(RxOpenGLMeshInstanceData *instanceData, RwTexture *baseTexture,
                                      const RwUInt32 flags, const void *envMapDataVoid);
static void openglMatFXBumpMapRenderMP(RxOpenGLMeshInstanceData *instanceData, RwTexture *baseTexture,
                                       const RwUInt32 flags, const void *bumpMapDataVoid, const void *envMapDataVoid);
static void openglMatFXDualRenderMP(RxOpenGLMeshInstanceData *instanceData, RwTexture *baseTexture,
                                    const RwUInt32 flags, const void *dualDataVoid);
static void openglUVAnimRender(RxOpenGLMeshInstanceData *instanceData, RwTexture *baseTexture, const RwUInt32 flags,
                               const void *uvanimDataVoid);

RwBool _rpMatFXPipelinesCreate()
{
    openglMatFXAtomicPipeline = _rpMatFXOpenGLAtomicPipelineCreate();
    openglMatFXWorldSectorPipeline = openglMatFXWorldSectorPipelineCreate();

    _rpMatFXOpenGLEnvMapRender = openglMatFXEnvMapRenderMP;
    _rpMatFXOpenGLBumpMapRender = openglMatFXBumpMapRenderMP;
    _rpMatFXOpenGLDualRender = openglMatFXDualRenderMP;
    _rpMatFXOpenGLUVAnimRender = openglUVAnimRender;

    return TRUE;
}

RwBool _rpMatFXPipelinesDestroy()
{
    if (openglBumpMapUVData)
    {
        RwFree(openglBumpMapUVData);
        openglBumpMapUVData = NULL;
    }

    if (openglMatFXWorldSectorPipeline)
    {
        _rxPipelineDestroy(openglMatFXWorldSectorPipeline);
        openglMatFXWorldSectorPipeline = NULL;
    }

    if (openglMatFXAtomicPipeline)
    {
        _rxPipelineDestroy(openglMatFXAtomicPipeline);
        openglMatFXAtomicPipeline = NULL;
    }

    return TRUE;
}

RpAtomic *_rpMatFXPipelineAtomicSetup(RpAtomic *atomic)
{
    RpAtomicSetPipeline(atomic, openglMatFXAtomicPipeline);

    return atomic;
}

RpWorldSector *_rpMatFXPipelineWorldSectorSetup(RpWorldSector *worldSector)
{
    worldSector->pipeline = openglMatFXWorldSectorPipeline;

    return worldSector;
}

RwTexture *_rpMatFXSetupBumpMapTexture(const RwTexture *baseTexture, const RwTexture *effectTexture)
{
    RwTexture *texture;

    texture = _rpMatFXTextureMaskCreate(baseTexture, effectTexture);

    return texture;
}

RwBool _rpMatFXSetupDualRenderState(MatFXDualData *dualData, RwRenderState nState)
{
    return TRUE;
}

RxPipeline *RpMatFXGetOpenGLPipeline(RpMatFXOpenGLPipeline openglPipeline)
{
    RxPipeline *pipeline;

    switch (openglPipeline)
    {
    case rpMATFXOPENGLATOMICPIPELINE:
        pipeline = openglMatFXAtomicPipeline;
        break;

    case rpMATFXOPENGLWORLDSECTORPIPELINE:
        pipeline = openglMatFXWorldSectorPipeline;
        break;

    default:
        pipeline = NULL;
        break;
    }

    return pipeline;
}

void _rpMatFXOpenGLAllInOneRenderCB(RwResEntry *repEntry, void *object, const RwUInt8 type, const RwUInt32 flags)
{
    RxOpenGLResEntryHeader *resEntryHeader;
    RxOpenGLMeshInstanceData *instanceData;
    RwUInt16 numMeshes;

    // PC D3D9: _rwD3D9AtomicMatFXRenderCallback's (effectPipesD3D9.c): unlit and not prelit, every mesh is drawn black
    // and opaque (D3DTA_TFACTOR 0xff000000) with no texture and no effect (_rpMatFXD3D9AtomicMatFXRenderBlack)
    const RwBool forceBlack = !_rwOpenGLLightingEnabled && !(flags & rxGEOMETRY_PRELIT);

    resEntryHeader = (RxOpenGLResEntryHeader *)(repEntry + 1);
    instanceData = (RxOpenGLMeshInstanceData *)(resEntryHeader + 1);
    numMeshes = resEntryHeader->numMeshes;

    while (numMeshes--)
    {
        const RwRGBA *matColor = RpMaterialGetColor(instanceData->material);
        const rpMatFXMaterialData *matfxData;
        RpMatFXMaterialFlags effectType;

        // PC D3D9: a material alpha of 0 is drawn (D3D9's blending and alpha test take it away; Android's skipped the
        // mesh), and matfx takes no material colour unlit (no TFACTOR in its stages, unlike D3D9pipe.c's)
        emu_PCSetMaterialColor(NULL);
        if (instanceData->vertexAlpha || 0xFF != matColor->alpha)
        {
            _rwOpenGLSetRenderState(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
        }
        else
        {
            _rwOpenGLSetRenderState(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
        }

        if (_rwOpenGLLightingEnabled)
        {
            _rwOpenGLLightsSetMaterialProperties(instanceData->material, flags);
        }
        else
        {
            if (_rwOpenGLColorMaterialEnabled)
            {
                emu_glDisable(GL_COLOR_MATERIAL);
                _rwOpenGLColorMaterialEnabled = FALSE;
            }

            // rx's name, as in RenderWare's other render callbacks: this unit's DWARF has RxGeometryFlag here, not RpGeometryFlag
            if (!(flags & rxGEOMETRY_PRELIT))
            {
                emu_glColor4fv(_rwOpenGLOpaqueBlack);
            }
        }

        if (forceBlack)
        {
            _rwOpenGLSetRenderState(rwRENDERSTATETEXTURERASTER, NULL);
            instanceData->DrawStored();
            instanceData++;
            continue;
        }

        matfxData = *MATFXMATERIALGETDATA(instanceData->material);

        if (!matfxData)
        {
            effectType = rpMATFXEFFECTNULL;
        }
        else
        {
            effectType = matfxData->flags;
        }

        switch (effectType)
        {
        case rpMATFXEFFECTBUMPMAP:
        {
            const MatFXBumpMapData *bumpMapData =
                &(*MATFXMATERIALGETDATA(instanceData->material))->data[rpSECONDPASS].data.bumpMap;

            _rpMatFXOpenGLBumpMapRender(instanceData, instanceData->material->texture, flags, bumpMapData, NULL);
            break;
        }

        case rpMATFXEFFECTENVMAP:
        {
            const MatFXEnvMapData *envMapData =
                &(*MATFXMATERIALGETDATA(instanceData->material))->data[rpSECONDPASS].data.envMap;

            _rpMatFXOpenGLEnvMapRender(instanceData, instanceData->material->texture, flags, envMapData);
            break;
        }

        case rpMATFXEFFECTBUMPENVMAP:
        {
            const MatFXEnvMapData *envMapData =
                &(*MATFXMATERIALGETDATA(instanceData->material))->data[rpTHIRDPASS].data.envMap;
            const MatFXBumpMapData *bumpMapData =
                &(*MATFXMATERIALGETDATA(instanceData->material))->data[rpSECONDPASS].data.bumpMap;

            _rpMatFXOpenGLBumpMapRender(instanceData, instanceData->material->texture, flags, bumpMapData, envMapData);
            break;
        }

        case rpMATFXEFFECTDUAL:
        {
            const MatFXDualData *dualData =
                &(*MATFXMATERIALGETDATA(instanceData->material))->data[rpSECONDPASS].data.dual;

            _rpMatFXOpenGLDualRender(instanceData, instanceData->material->texture, flags, dualData);
            break;
        }

        // PC D3D9: the dual pass with the third pass's texture over the base texture through its UV transform
        // (_rpMatFXD3D9AtomicMatFXDualPassRender); Android's fell to the default render
        case rpMATFXEFFECTDUALUVTRANSFORM:
        {
            const MatFXUVAnimData *uvanimData =
                &(*MATFXMATERIALGETDATA(instanceData->material))->data[rpSECONDPASS].data.uvAnim;
            const MatFXDualData *dualData =
                &(*MATFXMATERIALGETDATA(instanceData->material))->data[rpTHIRDPASS].data.dual;
            const RwBool baseTransform =
                uvanimData->baseTransform && !rwMatrixTestFlags(uvanimData->baseTransform, rwMATRIXINTERNALIDENTITY);

            if (baseTransform)
            {
                emu_SetTextureMatrixEnabled((float *)uvanimData->baseTransform, TRUE);
            }
            _rpMatFXOpenGLDualRender(instanceData, instanceData->material->texture, flags, dualData);
            if (baseTransform)
            {
                emu_SetTextureMatrixEnabled(NULL, FALSE);
            }
            break;
        }

        case rpMATFXEFFECTUVTRANSFORM:
        {
            const MatFXUVAnimData *uvanimData =
                &(*MATFXMATERIALGETDATA(instanceData->material))->data[rpSECONDPASS].data.uvAnim;

            _rpMatFXOpenGLUVAnimRender(instanceData, instanceData->material->texture, flags, uvanimData);
            break;
        }

        default:
            _rpMatFXOpenGLDefaultRender(instanceData, instanceData->material->texture, flags);
            break;
        }

        instanceData++;
    }
}

RxPipeline *_rpMatFXOpenGLAtomicPipelineCreate()
{
    RxPipeline *pipe;

    pipe = RxPipelineCreate();

    if (pipe)
    {
        RxLockedPipe *lockedPipe;

        pipe->pluginId = rwID_MATERIALEFFECTSPLUGIN;

        lockedPipe = RxPipelineLock(pipe);

        if (lockedPipe)
        {
            RxNodeDefinition *allinoneNodeDef = RxNodeDefinitionGetOpenGLAtomicAllInOne();
            RxPipelineNode *allinonePipeNode;

            lockedPipe = RxLockedPipeAddFragment(lockedPipe, NULL, allinoneNodeDef, NULL);
            lockedPipe = RxLockedPipeUnlock(lockedPipe);

            allinonePipeNode = RxPipelineFindNodeByName(pipe, allinoneNodeDef->name, NULL, NULL);

            RxOpenGLAllInOneSetRenderCallBack(allinonePipeNode, _rpMatFXOpenGLAllInOneRenderCB);
            RxOpenGLAllInOneSetInstanceDLandVA(allinonePipeNode, TRUE);

            return pipe;
        }

        _rxPipelineDestroy(pipe);
    }

    return NULL;
}

void _rpMatFXOpenGLDefaultRender(RxOpenGLMeshInstanceData *instanceData, RwTexture *baseTexture, const RwUInt32 flags)
{
    if (flags & (rpGEOMETRYTEXTURED | rpGEOMETRYTEXTURED2))
    {
        if (baseTexture)
        {
            RwRaster *baseRaster = RwTextureGetRaster(baseTexture);

            _rwOpenGLSetRenderStateNoExtras(rwRENDERSTATETEXTURERASTER, (void *)baseRaster);
            _rwOpenGLSetRenderState(rwRENDERSTATETEXTUREFILTER, (void *)RwTextureGetFilterMode(baseTexture));
        }
        else
        {
            _rwOpenGLSetRenderState(rwRENDERSTATETEXTURERASTER, NULL);
        }
    }
    else
    {
        _rwOpenGLSetRenderState(rwRENDERSTATETEXTURERASTER, NULL);
    }

    instanceData->DrawStored();
}

static RxPipeline *openglMatFXWorldSectorPipelineCreate()
{
    RxPipeline *pipe;

    pipe = RxPipelineCreate();

    if (pipe)
    {
        RxLockedPipe *lockedPipe;

        pipe->pluginId = rwID_MATERIALEFFECTSPLUGIN;

        lockedPipe = RxPipelineLock(pipe);

        if (lockedPipe)
        {
            RxNodeDefinition *allinoneNodeDef;
            RxPipelineNode *allinonePipeNode;

            lockedPipe =
                RxLockedPipeAddFragment(lockedPipe, NULL, RxNodeDefinitionGetOpenGLWorldSectorAllInOne(), NULL);
            lockedPipe = RxLockedPipeUnlock(lockedPipe);

            allinoneNodeDef = RxNodeDefinitionGetOpenGLWorldSectorAllInOne();
            allinonePipeNode = RxPipelineFindNodeByName(pipe, allinoneNodeDef->name, NULL, NULL);

            RxOpenGLAllInOneSetRenderCallBack(allinonePipeNode, _rpMatFXOpenGLAllInOneRenderCB);
            RxOpenGLAllInOneSetInstanceDLandVA(allinonePipeNode, TRUE);

            return pipe;
        }

        _rxPipelineDestroy(pipe);
    }

    return NULL;
}

// PC D3D9: effectPipesD3D9.c's ApplyEnvMapTextureMatrix and its stage-1 pass (_rpMatFXD3D9AtomicMatFXEnvRender): the
// map at D3D9's camera-space normal (D3DTSS_TCI_CAMERASPACENORMAL) through the texture transform, which with the map's
// own frame is the inverse of the frame's LTM times the camera's with `right` negated, then the half-scale-and-offset
// matrix; added to what's drawn times the shinyness (D3DTOP_MULTIPLYADD with D3DTA_TFACTOR, or D3DTOP_ADD at 255:
// the same sum). That's the emulator's texture stage 1 of PC's custom pipelines (gl2toes2/ImplPCPipes.cpp), whose
// rows are the transform's columns. Android's set a GL_TEXTURE matrix the ES 2 shaders don't read. PC has no cube
// rasters on this driver, so its cube map arm isn't here
static RwBool openglMatFXApplyEnvMapPC(const MatFXEnvMapData *envMapData, RwUInt32 shinyness)
{
    static const RwMatrix texMat = {{0.5f, 0.0f, 0.0f}, 0, {0.0f, -0.5f, 0.0f}, 0,
                                    {0.0f, 0.0f, 1.0f}, 0, {0.5f, 0.5f, 0.0f},  0};

    RwRaster *envMapRaster = RwTextureGetRaster(envMapData->texture);
    RQTexture *tex = RASTEREXTFROMRASTER(envMapRaster)->tex;
    RwMatrix result;
    const RwMatrix *transform = &texMat;

    if (tex == NULL)
    {
        return FALSE;
    }

    if (envMapData->frame)
    {
        const RwMatrix *camMtx = RwFrameGetLTM(RwCameraGetFrame(RwCameraGetCurrentCamera()));
        const RwMatrix *envMtx = RwFrameGetLTM(envMapData->frame);
        RwMatrix invMtx;
        RwMatrix tmpMtx;

        RwMatrixInvert(&invMtx, envMtx);
        RwMatrixMultiply(&tmpMtx, &invMtx, camMtx);

        RwV3dNegate(&tmpMtx.right, &tmpMtx.right);

        tmpMtx.flags = 0;

        tmpMtx.pos.x = 0.0f;
        tmpMtx.pos.y = 0.0f;
        tmpMtx.pos.z = 0.0f;

        RwMatrixMultiply(&result, &tmpMtx, &texMat);
        transform = &result;
    }

    // a D3DMATRIX's rows are the RwMatrix's vectors (with the pads as the fourth column); D3DTTFF_COUNT2: u and v only
    {
        const float u[4] = {transform->right.x, transform->up.x, transform->at.x, transform->pos.x};
        const float v[4] = {transform->right.y, transform->up.y, transform->at.y, transform->pos.y};
        const float w[4] = {0.0f, 0.0f, 0.0f, 1.0f};

        emu_PCSetEnvMap(tex, GL_FALSE, u, v, w, shinyness / 255.0f, 0.0f, 0.0f);
    }

    return TRUE;
}

// Only sizes the bump map's UV buffer in this build: the per-vertex calculation the locals were for isn't compiled in
static RwBool openglMatFXCalcBumpUVs(RxOpenGLMeshInstanceData *instanceData, const MatFXBumpMapData *bumpMapData)
{
    static RwUInt32 lastBumpUVDataSize = 0;
    RwUInt32 numVerts;
    RpMaterial *material;  // material and inds are unused, as in the original (its DWARF lists them)
    RwUInt8 *processedFlags;
    RwUInt16 *inds;
    RwUInt32 texCoordsOffset = sizeof(RwV3d);

    numVerts = instanceData->numVertices;

    processedFlags = (RwUInt8 *)RwMalloc(numVerts, 0);
    memset(processedFlags, 0, numVerts);

    if (numVerts > lastBumpUVDataSize)
    {
        if (openglBumpMapUVData)
        {
            RwFree(openglBumpMapUVData);
        }

        openglBumpMapUVData = (RwTexCoords *)RwMalloc(numVerts * sizeof(RwTexCoords), 0);
        lastBumpUVDataSize = numVerts;
    }

    RwFree(processedFlags);

    return TRUE;
}

static void openglMatFXEnvMapRenderMP(RxOpenGLMeshInstanceData *instanceData, RwTexture *baseTexture,
                                      const RwUInt32 flags, const void *envMapDataVoid)
{
    const MatFXEnvMapData *envMapData = (const MatFXEnvMapData *)envMapDataVoid;
    RwTexture *envMapTexture = envMapData->texture;
    const RwUInt32 shinyness = (RwUInt8)RwFastRealToUInt32(envMapData->coef * 255.0f);

    // PC: as PC's _rpMatFXD3D9AtomicMatFXEnvRender, no pass for a shinyness that rounds to 0 or a texture with no
    // raster (was `if (envMapTexture)`). PC D3D9: one pass, the map in stage 1 (openglMatFXApplyEnvMapPC). Not yet PC's:
    // its blended second pass for a mesh with vertex alpha, a material alpha under 255 or a base texture with alpha
    // (the map over what's drawn, SRCALPHA/ONE, no lighting, black fog), and the pixel shader for a map with alpha
    if (envMapTexture && RwTextureGetRaster(envMapTexture) && shinyness &&
        openglMatFXApplyEnvMapPC(envMapData, shinyness))
    {

        // _rpMatFXOpenGLDefaultRender's body, spelled out (the original's line table and its matRaster local)
        if (flags & (rpGEOMETRYTEXTURED | rpGEOMETRYTEXTURED2))
        {
            if (baseTexture)
            {
                RwRaster *matRaster;

                matRaster = RwTextureGetRaster(baseTexture);

                _rwOpenGLSetRenderStateNoExtras(rwRENDERSTATETEXTURERASTER, (void *)matRaster);

                _rwOpenGLSetRenderState(rwRENDERSTATETEXTUREFILTER, (void *)RwTextureGetFilterMode(baseTexture));
            }
            else
            {
                _rwOpenGLSetRenderState(rwRENDERSTATETEXTURERASTER, NULL);
            }
        }
        else
        {
            _rwOpenGLSetRenderState(rwRENDERSTATETEXTURERASTER, NULL);
        }

        instanceData->DrawStored();

        emu_PCResetEnvMap();
    }
    else
    {
        _rpMatFXOpenGLDefaultRender(instanceData, baseTexture, flags);
    }
}

static void openglMatFXBumpMapRenderMP(RxOpenGLMeshInstanceData *instanceData, RwTexture *baseTexture,
                                       const RwUInt32 flags, const void *bumpMapDataVoid, const void *envMapDataVoid)
{
    const MatFXBumpMapData *bumpMapData = (const MatFXBumpMapData *)bumpMapDataVoid;
    const MatFXEnvMapData *envMapData = (const MatFXEnvMapData *)envMapDataVoid;
    RwTexture *bumpTexture = bumpMapData->texture;
    RwTexture *envMapTexture;
    RwUInt32 envMapCoeff;
    RwBool vertexAlphaEnabled;
    RwBlendFunction srcBlend;
    RwBlendFunction destBlend;
    RwBool zWriteEnabled;
    GLboolean alphaTestEnabled;

    if (bumpTexture)
    {
        RwRaster *bumpRaster = RwTextureGetRaster(bumpTexture);

        _rwOpenGLSetRenderStateNoExtras(rwRENDERSTATETEXTURERASTER, (void *)bumpRaster);
        _rwOpenGLSetRenderState(rwRENDERSTATETEXTUREFILTER, (void *)RwTextureGetFilterMode(bumpTexture));

        _rwOpenGLGetRenderState(rwRENDERSTATEVERTEXALPHAENABLE, (void *)&vertexAlphaEnabled);
        _rwOpenGLGetRenderState(rwRENDERSTATESRCBLEND, (void *)&srcBlend);
        _rwOpenGLGetRenderState(rwRENDERSTATEDESTBLEND, (void *)&destBlend);

        _rwOpenGLSetRenderState(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
        _rwOpenGLSetRenderState(rwRENDERSTATESRCBLEND, (void *)rwBLENDINVSRCALPHA);
        _rwOpenGLSetRenderState(rwRENDERSTATEDESTBLEND, (void *)rwBLENDZERO);

        alphaTestEnabled = emu_glIsEnabled(GL_ALPHA_TEST);
        emu_glDisable(GL_ALPHA_TEST);

        instanceData->DrawStored();

        _rwOpenGLGetRenderState(rwRENDERSTATEZWRITEENABLE, (void *)&zWriteEnabled);

        _rwOpenGLSetRenderState(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
        _rwOpenGLSetRenderState(rwRENDERSTATEDESTBLEND, (void *)rwBLENDONE);
        _rwOpenGLSetRenderState(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);

        openglMatFXCalcBumpUVs(instanceData, bumpMapData);

        instanceData->DrawStored();

        if (alphaTestEnabled)
        {
            emu_glEnable(GL_ALPHA_TEST);
        }

        _rwOpenGLSetRenderState(rwRENDERSTATEVERTEXALPHAENABLE, (void *)vertexAlphaEnabled);
        _rwOpenGLSetRenderState(rwRENDERSTATESRCBLEND, (void *)srcBlend);
        _rwOpenGLSetRenderState(rwRENDERSTATEDESTBLEND, (void *)destBlend);
        _rwOpenGLSetRenderState(rwRENDERSTATEZWRITEENABLE, (void *)zWriteEnabled);
    }
    else
    {
        _rpMatFXOpenGLDefaultRender(instanceData, baseTexture, flags);
    }
}

static void openglMatFXDualRenderMP(RxOpenGLMeshInstanceData *instanceData, RwTexture *baseTexture,
                                    const RwUInt32 flags, const void *dualDataVoid)
{
    const MatFXDualData *dualData = (const MatFXDualData *)dualDataVoid;
    RwTexture *dualTexture;

    _rpMatFXOpenGLDefaultRender(instanceData, baseTexture, flags);

    dualTexture = dualData->texture;

    if (dualTexture)
    {
        RwBool vertexAlphaEnabled;
        RwBlendFunction srcBlend;
        RwBlendFunction destBlend;
        RwBool zWriteEnabled;

        _rwOpenGLGetRenderState(rwRENDERSTATEVERTEXALPHAENABLE, (void *)&vertexAlphaEnabled);
        _rwOpenGLGetRenderState(rwRENDERSTATESRCBLEND, (void *)&srcBlend);
        _rwOpenGLGetRenderState(rwRENDERSTATEDESTBLEND, (void *)&destBlend);
        _rwOpenGLGetRenderState(rwRENDERSTATEZWRITEENABLE, (void *)&zWriteEnabled);

        _rwOpenGLSetRenderState(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
        _rwOpenGLSetRenderState(rwRENDERSTATESRCBLEND, (void *)dualData->srcBlendMode);
        _rwOpenGLSetRenderState(rwRENDERSTATEDESTBLEND, (void *)dualData->dstBlendMode);
        _rwOpenGLSetRenderState(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);

        if (flags & (rpGEOMETRYTEXTURED | rpGEOMETRYTEXTURED2))
        {
            RwRaster *dualRaster = RwTextureGetRaster(dualTexture);

            _rwOpenGLSetRenderStateNoExtras(rwRENDERSTATETEXTURERASTER, (void *)dualRaster);
            _rwOpenGLSetRenderState(rwRENDERSTATETEXTUREFILTER, (void *)RwTextureGetFilterMode(dualTexture));
        }
        else
        {
            _rwOpenGLSetRenderState(rwRENDERSTATETEXTURERASTER, NULL);
        }

        instanceData->DrawStored();

        _rwOpenGLSetRenderState(rwRENDERSTATEVERTEXALPHAENABLE, (void *)vertexAlphaEnabled);
        _rwOpenGLSetRenderState(rwRENDERSTATESRCBLEND, (void *)srcBlend);
        _rwOpenGLSetRenderState(rwRENDERSTATEDESTBLEND, (void *)destBlend);
        _rwOpenGLSetRenderState(rwRENDERSTATEZWRITEENABLE, (void *)zWriteEnabled);
    }
}

static void openglUVAnimRender(RxOpenGLMeshInstanceData *instanceData, RwTexture *baseTexture, const RwUInt32 flags,
                               const void *uvanimDataVoid)
{
    const MatFXUVAnimData *uvanimData = (const MatFXUVAnimData *)uvanimDataVoid;

    if (uvanimData->baseTransform && !rwMatrixTestFlags(uvanimData->baseTransform, rwMATRIXINTERNALIDENTITY))
    {
        emu_SetTextureMatrixEnabled((float *)uvanimData->baseTransform, TRUE);
        _rpMatFXOpenGLDefaultRender(instanceData, baseTexture, flags);
        emu_SetTextureMatrixEnabled(NULL, FALSE);
    }
    else
    {
        _rpMatFXOpenGLDefaultRender(instanceData, baseTexture, flags);
    }
}
