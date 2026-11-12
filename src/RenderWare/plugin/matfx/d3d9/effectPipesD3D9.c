/* Direct3D 9 first, so that rwcore.h gives the driver's state-caching macros (RwD3D9SetIndices and the rest) */
#include "../../../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include "../../../driver/d3d9/d3d9rendst.h"
#include "../effectPipes.h"
#include <rpcriter.h>

/* The material effects plugin's D3D9 pipelines (the SDK's plugin/matfx/d3d9/effectPipesD3D9.c, rpmatfx.lib's
   effectPipesD3D9.obj, stamped 48 build 9044, which has the game's bytes). Android's effectPipesMBR.cpp is its OpenGL
   counterpart, with the same entry points: the names here are the SDK object's symbols, and the bodies come from the
   asm */

/* The D3D9 driver's render state cache (d3d9rendst.c) */
void _rwD3D9RenderStateVertexAlphaEnable(RwBool enable);
RwBool _rwD3D9RenderStateIsVertexAlphaEnable(void);
void _rwD3D9RenderStateSrcBlend(RwBlendFunction srcBlend);
void _rwD3D9RenderStateDestBlend(RwBlendFunction dstBlend);

/* The D3D9 driver's rasters and textures (d3d9raster.c, d3d9texdic.c) */
RwBool _rwD3D9RasterIsCubeRaster(const RwRaster *raster);
RwBool _rwD3D9TextureHasAlpha(const RwTexture *texture);

/* The pixel shaders' byte code */
const DWORD dwBumpMapPixelShader[] = {
    0xffff0101, 0x00000042, 0xb00f0000, 0x00000042, 0xb00f0001, 0x00000005,
    0x800f0000, 0xb0e40000, 0xb6ff0000, 0x00000005, 0x800f0000, 0x80e40000,
    0x90e40000, 0x00000005, 0x800f0001, 0xb0e40001, 0xb0ff0001, 0x00000004,
    0x800f0000, 0x80e40001, 0x90e40000, 0x80e40000, 0x0000ffff,
};

const DWORD dwEnvMapPixelShader[] = {
    0xffff0101, 0x00000042, 0xb00f0000, 0x00000042, 0xb00f0001, 0x00000005,
    0x800f0000, 0xb0e40000, 0x90e40000, 0x00000005, 0x800f0001, 0xb0e40001,
    0xb0ff0001, 0x00000004, 0x80070000, 0x80e40001, 0xa0e40000, 0x80e40000,
    0x0000ffff,
};

const DWORD dwEnvMapNoBaseTexturePixelShader[] = {
    0xffff0101, 0x00000042, 0xb00f0000, 0x00000005, 0x800f0000, 0xb0e40000,
    0xb0ff0000, 0x00000004, 0x80070000, 0x80e40000, 0xa0e40000, 0x90e40000,
    0x40000001, 0x80080000, 0x90ff0000, 0x0000ffff,
};

const DWORD dwBumpEnvMapPixelShader[] = {
    0xffff0101, 0x00000042, 0xb00f0000, 0x00000042, 0xb00f0001, 0x00000042,
    0xb00f0002, 0x00000005, 0x800f0000, 0xb0e40000, 0xb6ff0000, 0x00000005,
    0x800f0000, 0x80e40000, 0x90e40000, 0x00000005, 0x800f0001, 0xb0e40001,
    0xb0ff0001, 0x00000004, 0x800f0000, 0x80e40001, 0x90e40000, 0x80e40000,
    0x00000005, 0x800f0001, 0xb0e40002, 0xb0ff0002, 0x00000004, 0x800f0000,
    0x80e40001, 0xa0e40000, 0x80e40000, 0x0000ffff,
};

const DWORD dwBumpModulatedEnvMapPixelShader[] = {
    0xffff0101, 0x00000042, 0xb00f0000, 0x00000042, 0xb00f0001, 0x00000042,
    0xb00f0002, 0x00000005, 0x80070000, 0xb0e40000, 0xb6ff0000, 0x40000001,
    0x80080000, 0xb0ff0000, 0x00000005, 0x800f0000, 0x80e40000, 0x90e40000,
    0x00000005, 0x80070001, 0xb0e40001, 0xb0ff0001, 0x40000001, 0x80080001,
    0xb0ff0001, 0x00000004, 0x800f0000, 0x80e40001, 0x90e40000, 0x80e40000,
    0x00000005, 0x800f0001, 0xb0e40002, 0xb0ff0002, 0x00000005, 0x800f0001,
    0x80e40001, 0x80ff0000, 0x00000004, 0x800f0000, 0x80e40001, 0xa0e40000,
    0x80e40000, 0x0000ffff,
};

const DWORD dwBumpModulatedEnvMapNoAlphaPixelShader[] = {
    0xffff0101, 0x00000042, 0xb00f0000, 0x00000042, 0xb00f0001, 0x00000042,
    0xb00f0002, 0x00000005, 0x80070000, 0xb0e40000, 0xb6ff0000, 0x40000001,
    0x80080000, 0xb0ff0000, 0x00000005, 0x800f0000, 0x80e40000, 0x90e40000,
    0x00000005, 0x80070001, 0xb0e40001, 0xb0ff0001, 0x40000001, 0x80080001,
    0xb0ff0001, 0x00000004, 0x800f0000, 0x80e40001, 0x90e40000, 0x80e40000,
    0x00000005, 0x800f0001, 0xb0e40002, 0x80ff0000, 0x00000004, 0x800f0000,
    0x80e40001, 0xa0e40000, 0x80e40000, 0x0000ffff, 0x40404040, 0x24292328,
    0x203a6449, 0x65522f2f, 0x7265646e, 0x65726157, 0x7665642f, 0x7377722f,
    0x702f6b64, 0x6967756c, 0x616d2f6e, 0x2f786674, 0x39643364, 0x6666652f,
    0x50746365, 0x73657069, 0x39443344, 0x3723632e, 0x00242038,
};

static RxPipeline *MatFXAtomicPipe;
static RxPipeline *MatFXWorldSectorPipe;

static void *BumpMapPixelShader;
static void *EnvMapPixelShader;
static void *EnvMapNoBaseTexturePixelShader;
static void *BumpEnvMapPixelShader;
static void *BumpModulatedEnvMapPixelShader;
static void *BumpModulatedEnvMapNoAlphaPixelShader;

/* What the video card can do, from its caps */
static RwBool VideoCardSupportsMultitexture;
static RwBool VideoCardSupportsMultiplyAdd;
static RwBool VideoCardSupportsModulate2X;
static RwBool VideoCardSupportsDiffuseInStage0;
static RwUInt32 VideoCardMaxTextureBlendStages;
static RwBool VideoCardSupportsTangents;

static RwBool NeedToValidateModulate2X = TRUE;
static RwBool NeedToValidateDiffuseInStage0 = TRUE;

/* The all-in-one nodes' own instance callbacks, which the plugin's call */
static RxD3D9AllInOneInstanceCallBack D3D9DefaultInstanceCallbackAtomic;
static RxD3D9AllInOneInstanceCallBack D3D9DefaultInstanceCallbackWorldSector;

/* Sets a texture stage's transform to a UV animation's matrix */
static void ApplyAnimTextureMatrix(RwUInt32 stage, const RwMatrix *matrix)
{
    static D3DMATRIX texMat = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                               0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

    RwD3D9SetTextureStageState(stage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);

    texMat._11 = matrix->right.x;
    texMat._12 = matrix->right.y;
    texMat._21 = matrix->up.x;
    texMat._22 = matrix->up.y;
    texMat._31 = matrix->pos.x;
    texMat._32 = matrix->pos.y;

    RwD3D9SetTransform(D3DTS_TEXTURE0 + stage, &texMat);
}

/* The default render: the base texture modulated by the vertex colours, through its UV animation's base transform if
   it has one. The effect data is read through MATFXMATERIALGETDATA each time, not through a local, so VC6 copies it
   to uvAnim before reading the transform through it, as the original does */
void _rpMatFXD3D9AtomicMatFXDefaultRender(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData,
                                          RwUInt32 flags, RwTexture *baseTexture)
{
    const MatFXUVAnimData *uvAnim = NULL;

    if (flags & (rxGEOMETRY_TEXTURED | rxGEOMETRY_TEXTURED2))
    {
        RwD3D9SetTexture(baseTexture, 0);

        if (*MATFXMATERIALGETDATA(instancedData->material) != NULL &&
            (*MATFXMATERIALGETDATA(instancedData->material))->flags == rpMATFXEFFECTUVTRANSFORM)
        {
            uvAnim = &(*MATFXMATERIALGETDATA(instancedData->material))->data[rpSECONDPASS].data.uvAnim;

            if (uvAnim->baseTransform != NULL && !rwMatrixTestFlags(uvAnim->baseTransform, rwMATRIXINTERNALIDENTITY))
            {
                ApplyAnimTextureMatrix(0, uvAnim->baseTransform);
            }
        }

        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }
    else
    {
        RwD3D9SetTexture(NULL, 0);

        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }

    RwD3D9SetPixelShader(NULL);

    RwD3D9SetVertexShader(instancedData->vertexShader);

    if (resEntryHeader->indexBuffer != NULL)
    {
        RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                   instancedData->startIndex, instancedData->numPrimitives);
    }
    else
    {
        RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
    }

    if (uvAnim != NULL)
    {
        RwD3D9SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    }
}

void _rpMatFXD3D9AtomicMatFXRenderBlack(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData)
{
    RwD3D9SetPixelShader(NULL);

    RwD3D9SetVertexShader(instancedData->vertexShader);

    if (resEntryHeader->indexBuffer != NULL)
    {
        RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                   instancedData->startIndex, instancedData->numPrimitives);
    }
    else
    {
        RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
    }
}

/* Sets a texture stage to an environment map: a cube map from the camera's reflection vectors, or a sphere map from
   the camera-space normals, turned by the map's frame if it has one. Matches under VC6 as it was written; it's only
   emitted while its callers (the EnvRender and BumpMapRender drafts below) are compiled, so they're kept out of
   #ifdef NONMATCHING (still drafts, their asm is linked) */
static RwBool ApplyEnvMapTextureMatrix(RwTexture *texture, RwUInt32 stage, RwFrame *frame)
{
    static const RwMatrix texMat = {{0.5f, 0.0f, 0.0f}, 0, {0.0f, -0.5f, 0.0f}, 0,
                                    {0.0f, 0.0f, 1.0f}, 0, {0.5f, 0.5f, 0.0f}, 0};

    RwD3D9SetTexture(texture, stage);

    if (_rwD3D9RasterIsCubeRaster(RwTextureGetRaster(texture)))
    {
        const RwMatrix *camMtx;
        D3DMATRIX invMtx;

        RwD3D9SetTextureStageState(stage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT3);
        RwD3D9SetTextureStageState(stage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR);

        camMtx = RwFrameGetLTM(RwCameraGetFrame((RwCamera *)RWSRCGLOBAL(curCamera)));

        invMtx._11 = -camMtx->right.x;
        invMtx._12 = -camMtx->right.y;
        invMtx._13 = -camMtx->right.z;
        invMtx._21 = camMtx->up.x;
        invMtx._22 = camMtx->up.y;
        invMtx._23 = camMtx->up.z;
        invMtx._31 = camMtx->at.x;
        invMtx._32 = camMtx->at.y;
        invMtx._33 = camMtx->at.z;
        invMtx._41 = 0.0f;
        invMtx._42 = 0.0f;
        invMtx._43 = 0.0f;
        invMtx._14 = 0.0f;
        invMtx._24 = 0.0f;
        invMtx._34 = 0.0f;
        invMtx._44 = 1.0f;

        RwD3D9SetTransform(D3DTS_TEXTURE0 + stage, &invMtx);
    }
    else
    {
        RwD3D9SetTextureStageState(stage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
        RwD3D9SetTextureStageState(stage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACENORMAL);

        if (frame != NULL)
        {
            const RwMatrix *camMtx = RwFrameGetLTM(RwCameraGetFrame((RwCamera *)RWSRCGLOBAL(curCamera)));
            const RwMatrix *envMtx = RwFrameGetLTM(frame);
            RwMatrix invMtx;
            RwMatrix tmpMtx;
            RwMatrix result;

            RwMatrixInvert(&invMtx, envMtx);
            RwMatrixMultiply(&tmpMtx, &invMtx, camMtx);

            tmpMtx.right.x = -tmpMtx.right.x;
            tmpMtx.right.y = -tmpMtx.right.y;
            tmpMtx.right.z = -tmpMtx.right.z;

            tmpMtx.flags = 0;

            tmpMtx.pos.x = 0.0f;
            tmpMtx.pos.y = 0.0f;
            tmpMtx.pos.z = 0.0f;

            RwMatrixMultiply(&result, &tmpMtx, &texMat);

            RwD3D9SetTransform(D3DTS_TEXTURE0 + stage, &result);
        }
        else
        {
            RwD3D9SetTransform(D3DTS_TEXTURE0 + stage, &texMat);
        }
    }

    return TRUE;
}

/* The environment map pass of the fixed function pipeline: in the base pass one pass with the environment map's pixel
   shader or the map in stage 1 where the card can, or else (and in a later pass) the map blended over what's drawn.
   Draft, compiled with ApplyEnvMapTextureMatrix's draft: the flow and calls are the original's (5 bytes short), but
   its frame is 0x10, the pixel shader constant alone, as it keeps every other local in a dead argument's slot (the two
   flags in instancedData's and pass's, the saved states in flags', baseTexture's, envMapTexture's and
   resEntryHeader's), where cl's is 0x20 with the last pass's locals in their own block (0x14 with the arguments but
   resEntryHeader copied to locals); and it keeps the effect data in ebp and the shinyness in edi, where cl swaps them */
void _rpMatFXD3D9AtomicMatFXEnvRender(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData,
                                      RwUInt32 flags, RwUInt32 pass, RwTexture *baseTexture, RwTexture *envMapTexture)
{
    const MatFXEnvMapData *envMapData;
    RwUInt32 shinyness;

    envMapData = &(*MATFXMATERIALGETDATA(instancedData->material))->data[pass].data.envMap;

    shinyness = (RwUInt8)RwFastRealToUInt32(envMapData->coef * 255.0f);

    if (shinyness && envMapTexture != NULL && RwTextureGetRaster(envMapTexture) != NULL)
    {
        RwBool useBaseTexture = FALSE;
        RwBool useMultitexture = FALSE;

        RwD3D9SetVertexShader(instancedData->vertexShader);

        if (pass == rpSECONDPASS)
        {
            if ((flags & (rxGEOMETRY_TEXTURED | rxGEOMETRY_TEXTURED2)) && baseTexture != NULL)
            {
                RwD3D9SetTexture(baseTexture, 0);

                useBaseTexture = TRUE;

                if ((RwRasterGetFormat(RwTextureGetRaster(baseTexture)) & rwRASTERFORMATPAL8) &&
                    (RwRasterGetFormat(RwTextureGetRaster(envMapTexture)) & rwRASTERFORMATPAL8) &&
                    baseTexture != envMapTexture)
                {
                    _rwD3D9RasterConvertToNonPalettized(RwTextureGetRaster(envMapTexture));
                }
            }
            else
            {
                RwD3D9SetTexture(NULL, 0);
            }

            if (envMapData->useFrameBufferAlpha ||
                (!instancedData->vertexAlpha && instancedData->material->color.alpha == 0xFF &&
                 (!useBaseTexture || !_rwD3D9TextureHasAlpha(baseTexture))))
            {
                if (_rwD3D9TextureHasAlpha(envMapTexture))
                {
                    if (EnvMapPixelShader != NULL)
                    {
                        RwReal shaderConstant[4];

                        shaderConstant[3] = shaderConstant[2] = shaderConstant[1] = shaderConstant[0] = envMapData->coef;

                        IDirect3DDevice9_SetPixelShaderConstantF(_RwD3DDevice, 0, shaderConstant, 1);

                        if (useBaseTexture)
                        {
                            ApplyEnvMapTextureMatrix(envMapTexture, 1, envMapData->frame);

                            RwD3D9SetPixelShader(EnvMapPixelShader);

                            if (resEntryHeader->indexBuffer != NULL)
                            {
                                RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0,
                                                           instancedData->numVertices, instancedData->startIndex,
                                                           instancedData->numPrimitives);
                            }
                            else
                            {
                                RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex,
                                                    instancedData->numPrimitives);
                            }

                            RwD3D9SetTexture(NULL, 1);
                            RwD3D9SetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                            RwD3D9SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);
                        }
                        else
                        {
                            ApplyEnvMapTextureMatrix(envMapTexture, 0, envMapData->frame);

                            RwD3D9SetPixelShader(EnvMapNoBaseTexturePixelShader);

                            if (resEntryHeader->indexBuffer != NULL)
                            {
                                RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0,
                                                           instancedData->numVertices, instancedData->startIndex,
                                                           instancedData->numPrimitives);
                            }
                            else
                            {
                                RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex,
                                                    instancedData->numPrimitives);
                            }

                            RwD3D9SetTexture(NULL, 0);
                            RwD3D9SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                            RwD3D9SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
                        }

                        return;
                    }
                }
                else if (VideoCardSupportsMultiplyAdd ||
                         (shinyness == 0xFF &&
                          (!useBaseTexture || VideoCardSupportsDiffuseInStage0 || NeedToValidateDiffuseInStage0)))
                {
                    useMultitexture = TRUE;
                }
            }

            RwD3D9SetPixelShader(NULL);

            if (useBaseTexture)
            {
                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }
            else
            {
                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }

            if (useMultitexture)
            {
                if (shinyness == 0xFF && !useBaseTexture)
                {
                    /* The map added to the diffuse colour in stage 0 */
                    ApplyEnvMapTextureMatrix(envMapTexture, 0, envMapData->frame);

                    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_ADD);

                    if (resEntryHeader->indexBuffer != NULL)
                    {
                        RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0,
                                                   instancedData->numVertices, instancedData->startIndex,
                                                   instancedData->numPrimitives);
                    }
                    else
                    {
                        RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex,
                                            instancedData->numPrimitives);
                    }

                    RwD3D9SetTexture(NULL, 0);
                    RwD3D9SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                    RwD3D9SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);

                    return;
                }

                ApplyEnvMapTextureMatrix(envMapTexture, 1, envMapData->frame);

                if (shinyness != 0xFF)
                {
                    RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR,
                                         (shinyness << 24) | (shinyness << 16) | (shinyness << 8) | shinyness);

                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MULTIPLYADD);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG0, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_TFACTOR);
                }
                else
                {
                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_ADD);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);

                    if (NeedToValidateDiffuseInStage0)
                    {
                        DWORD numPasses = 0;

                        _rwD3D9RenderStateFlushCache();

                        if (SUCCEEDED(IDirect3DDevice9_ValidateDevice(_RwD3DDevice, &numPasses)) && numPasses == 1)
                        {
                            VideoCardSupportsDiffuseInStage0 = TRUE;
                        }
                        else
                        {
                            VideoCardSupportsDiffuseInStage0 = FALSE;
                        }

                        NeedToValidateDiffuseInStage0 = FALSE;
                    }
                }

                if (resEntryHeader->indexBuffer != NULL)
                {
                    RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0,
                                               instancedData->numVertices, instancedData->startIndex,
                                               instancedData->numPrimitives);
                }
                else
                {
                    RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
                }

                RwD3D9SetTexture(NULL, 1);
                RwD3D9SetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                RwD3D9SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);

                return;
            }

            if (resEntryHeader->indexBuffer != NULL)
            {
                RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0,
                                           instancedData->numVertices, instancedData->startIndex,
                                           instancedData->numPrimitives);
            }
            else
            {
                RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
            }
        }

        {
        RwBlendFunction srcBlend;
        RwBlendFunction destBlend;
        RwUInt32 shinynessColor;
        RwUInt32 lighting;
        RwUInt32 zWriteEnable;
        RwUInt32 fogEnable;
        RwUInt32 fogColor;

        /* The map blended over what's drawn */
        ApplyEnvMapTextureMatrix(envMapTexture, 0, envMapData->frame);

        if (!_rwD3D9RenderStateIsVertexAlphaEnable())
        {
            _rwD3D9RenderStateVertexAlphaEnable(TRUE);
        }

        RwRenderStateGet(rwRENDERSTATESRCBLEND, (void *)&srcBlend);
        RwRenderStateGet(rwRENDERSTATEDESTBLEND, (void *)&destBlend);

        _rwD3D9RenderStateSrcBlend(rwBLENDSRCALPHA);
        _rwD3D9RenderStateDestBlend(rwBLENDONE);

        shinynessColor = (shinyness << 24) | (shinyness << 16) | (shinyness << 8) | shinyness;

        if (shinynessColor != 0xFFFFFFFF)
        {
            RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR, shinynessColor);

            RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
        }
        else
        {
            RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        }

        RwD3D9GetRenderState(D3DRS_LIGHTING, &lighting);
        RwD3D9GetRenderState(D3DRS_ZWRITEENABLE, &zWriteEnable);
        RwD3D9GetRenderState(D3DRS_FOGENABLE, &fogEnable);

        RwD3D9SetRenderState(D3DRS_LIGHTING, FALSE);
        RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, FALSE);

        if (fogEnable)
        {
            RwD3D9GetRenderState(D3DRS_FOGCOLOR, &fogColor);
            RwD3D9SetRenderState(D3DRS_FOGCOLOR, 0);
        }

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                       instancedData->startIndex, instancedData->numPrimitives);
        }
        else
        {
            RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
        }

        if (fogEnable)
        {
            RwD3D9SetRenderState(D3DRS_FOGCOLOR, fogColor);
        }

        RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, zWriteEnable);
        RwD3D9SetRenderState(D3DRS_LIGHTING, lighting);

        if (shinynessColor != 0xFFFFFFFF)
        {
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        }
        else
        {
            RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        }

        _rwD3D9RenderStateVertexAlphaEnable(FALSE);

        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)srcBlend);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)destBlend);

        RwD3D9SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
        RwD3D9SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
        }
    }
    else if (pass == rpSECONDPASS)
    {
        _rpMatFXD3D9AtomicMatFXDefaultRender(resEntryHeader, instancedData, flags, baseTexture);
    }
}

/* The dual pass's draft is below, and the environment map pass's above */
void _rpMatFXD3D9AtomicMatFXDualPassRender(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData,
                                           RwUInt32 flags, RwTexture *baseTexture, RwTexture *dualTexture);
void _rpMatFXD3D9AtomicMatFXEnvRender(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData,
                                      RwUInt32 flags, RwUInt32 pass, RwTexture *baseTexture, RwTexture *envMapTexture);

/* The fixed function pipeline's dual pass: the second texture in stage 1 (stage 0 without a base texture) where the
   card can blend it there with its blend functions, or else a second pass blended over the first. Written from the
   asm (the SDK's effectPipesD3D9.obj has the game's bytes) */
void _rpMatFXD3D9AtomicMatFXDualPassRender(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData,
                                           RwUInt32 flags, RwTexture *baseTexture, RwTexture *dualTexture)
{
    const rpMatFXMaterialData *matFXData;
    const MatFXDualData *dualData;
    const MatFXUVAnimData *uvAnim;
    RwBool secondPass;
    RwUInt32 fogColor;
    RwBlendFunction srcBlend;
    RwBlendFunction destBlend;

    if (dualTexture == NULL || RwTextureGetRaster(dualTexture) == NULL)
    {
        _rpMatFXD3D9AtomicMatFXDefaultRender(resEntryHeader, instancedData, flags, baseTexture);

        return;
    }

    matFXData = *MATFXMATERIALGETDATA(instancedData->material);
    uvAnim = NULL;
    secondPass = TRUE;

    if (matFXData->flags != rpMATFXEFFECTDUALUVTRANSFORM)
    {
        dualData = &matFXData->data[rpSECONDPASS].data.dual;
    }
    else
    {
        dualData = &matFXData->data[rpTHIRDPASS].data.dual;
        uvAnim = &matFXData->data[rpSECONDPASS].data.uvAnim;
    }

    if (flags & (rxGEOMETRY_TEXTURED | rxGEOMETRY_TEXTURED2))
    {
        RwD3D9SetTexture(baseTexture, 0);

        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }
    else
    {
        RwD3D9SetTexture(NULL, 0);

        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }

    if (uvAnim != NULL && uvAnim->baseTransform != NULL &&
        !rwMatrixTestFlags(uvAnim->baseTransform, rwMATRIXINTERNALIDENTITY))
    {
        ApplyAnimTextureMatrix(0, uvAnim->baseTransform);
    }

    if (baseTexture != NULL && (RwRasterGetFormat(RwTextureGetRaster(baseTexture)) & rwRASTERFORMATPAL8) &&
        (RwRasterGetFormat(RwTextureGetRaster(dualTexture)) & rwRASTERFORMATPAL8) && baseTexture != dualTexture)
    {
        _rwD3D9RasterConvertToNonPalettized(RwTextureGetRaster(dualTexture));
    }

    if (VideoCardSupportsMultitexture)
    {
        if ((dualData->srcBlendMode == rwBLENDDESTCOLOR && dualData->dstBlendMode == rwBLENDZERO) ||
            (dualData->srcBlendMode == rwBLENDZERO && dualData->dstBlendMode == rwBLENDSRCCOLOR))
        {
            if (baseTexture != NULL)
            {
                RwD3D9SetTexture(dualTexture, 1);

                if (VideoCardMaxTextureBlendStages == 3)
                {
                    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);

                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

                    RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(2, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(2, D3DTSS_COLORARG2, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(2, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(2, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
                }
                else
                {
                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
                }
            }
            else
            {
                RwD3D9SetTexture(dualTexture, 0);

                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }

            secondPass = FALSE;
        }
        else if (dualData->srcBlendMode == rwBLENDSRCALPHA && dualData->dstBlendMode == rwBLENDINVSRCALPHA)
        {
            if (baseTexture != NULL)
            {
                if (VideoCardMaxTextureBlendStages >= 3)
                {
                    RwD3D9SetTexture(dualTexture, 1);

                    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);

                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_BLENDTEXTUREALPHA);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_BLENDTEXTUREALPHA);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

                    RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(2, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(2, D3DTSS_COLORARG2, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(2, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(2, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

                    secondPass = FALSE;
                }
            }
            else
            {
                RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR, 0xFFFFFFFF);

                RwD3D9SetTexture(dualTexture, 0);

                /* The second COLOROP is the original's, where the alpha's op would be */
                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_BLENDTEXTUREALPHA);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_BLENDTEXTUREALPHA);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);

                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

                secondPass = FALSE;
            }
        }
        else if (dualData->srcBlendMode == rwBLENDDESTCOLOR && dualData->dstBlendMode == rwBLENDSRCCOLOR)
        {
            if (VideoCardSupportsModulate2X)
            {
                if (baseTexture != NULL)
                {
                    RwD3D9SetTexture(dualTexture, 1);

                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);

                    if (VideoCardMaxTextureBlendStages == 3)
                    {
                        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);

                        RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                        RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

                        RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_MODULATE);
                        RwD3D9SetTextureStageState(2, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                        RwD3D9SetTextureStageState(2, D3DTSS_COLORARG2, D3DTA_CURRENT);
                        RwD3D9SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                        RwD3D9SetTextureStageState(2, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
                        RwD3D9SetTextureStageState(2, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
                    }
                    else
                    {
                        RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                        RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
                    }
                }
                else
                {
                    RwD3D9SetTexture(dualTexture, 0);

                    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                }

                /* The first time, check the card really does it in one pass */
                if (NeedToValidateModulate2X)
                {
                    DWORD numPasses = 0;

                    _rwD3D9RenderStateFlushCache();

                    if (SUCCEEDED(IDirect3DDevice9_ValidateDevice(_RwD3DDevice, &numPasses)) && numPasses == 1)
                    {
                        secondPass = FALSE;
                    }
                    else
                    {
                        VideoCardSupportsModulate2X = FALSE;

                        RwD3D9SetTexture(baseTexture, 0);

                        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

                        RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                        RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
                        RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
                        RwD3D9SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

                        RwD3D9SetTexture(NULL, 1);
                    }

                    NeedToValidateModulate2X = FALSE;
                }
                else
                {
                    secondPass = FALSE;
                }
            }
        }
        else if (dualData->srcBlendMode == rwBLENDONE && dualData->dstBlendMode == rwBLENDONE)
        {
            if (baseTexture != NULL)
            {
                if (VideoCardSupportsMultiplyAdd)
                {
                    RwD3D9SetTexture(dualTexture, 1);

                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MULTIPLYADD);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG0, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

                    secondPass = FALSE;
                }
            }
            else
            {
                RwD3D9SetTexture(dualTexture, 0);

                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_ADD);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

                secondPass = FALSE;
            }
        }
        else if (dualData->srcBlendMode == rwBLENDZERO && dualData->dstBlendMode == rwBLENDSRCALPHA)
        {
            if (baseTexture != NULL)
            {
                RwD3D9SetTexture(dualTexture, 1);

                if (VideoCardMaxTextureBlendStages == 3)
                {
                    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);

                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE | D3DTA_ALPHAREPLICATE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

                    RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(2, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(2, D3DTSS_COLORARG2, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(2, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(2, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
                }
                else
                {
                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE | D3DTA_ALPHAREPLICATE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
                }
            }
            else
            {
                RwD3D9SetTexture(dualTexture, 0);

                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE | D3DTA_ALPHAREPLICATE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }

            secondPass = FALSE;
        }

        if (!secondPass)
        {
            /* The second texture's coordinates are the first set's when the geometry has only one */
            if (!(flags & rxGEOMETRY_TEXTURED2))
            {
                RwD3D9SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 0);
            }

            if (uvAnim != NULL && uvAnim->dualTransform != NULL &&
                !rwMatrixTestFlags(uvAnim->dualTransform, rwMATRIXINTERNALIDENTITY))
            {
                ApplyAnimTextureMatrix(1, uvAnim->dualTransform);
            }
        }
    }

    RwD3D9SetPixelShader(NULL);

    RwD3D9SetVertexShader(instancedData->vertexShader);

    if (resEntryHeader->indexBuffer != NULL)
    {
        RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                   instancedData->startIndex, instancedData->numPrimitives);
    }
    else
    {
        RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
    }

    if (secondPass)
    {
        RwUInt32 zWriteEnable;
        RwUInt32 fogEnabled;
        RwUInt32 texCoordTwo;

        RwD3D9SetTexture(dualTexture, 0);

        if (uvAnim != NULL && uvAnim->dualTransform != NULL &&
            !rwMatrixTestFlags(uvAnim->dualTransform, rwMATRIXINTERNALIDENTITY))
        {
            ApplyAnimTextureMatrix(0, uvAnim->dualTransform);
        }

        if (!_rwD3D9RenderStateIsVertexAlphaEnable())
        {
            _rwD3D9RenderStateVertexAlphaEnable(TRUE);
        }

        if ((dualData->srcBlendMode == rwBLENDDESTCOLOR && dualData->dstBlendMode == rwBLENDZERO) ||
            (dualData->srcBlendMode == rwBLENDZERO && dualData->dstBlendMode == rwBLENDSRCCOLOR) ||
            (dualData->srcBlendMode == rwBLENDDESTCOLOR && dualData->dstBlendMode == rwBLENDSRCCOLOR))
        {
            RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        }

        RwRenderStateGet(rwRENDERSTATESRCBLEND, (void *)&srcBlend);
        RwRenderStateGet(rwRENDERSTATEDESTBLEND, (void *)&destBlend);

        _rwD3D9RenderStateSrcBlend(dualData->srcBlendMode);
        _rwD3D9RenderStateDestBlend(dualData->dstBlendMode);

        RwD3D9GetRenderState(D3DRS_ZWRITEENABLE, &zWriteEnable);
        RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, FALSE);

        RwD3D9GetRenderState(D3DRS_FOGENABLE, &fogEnabled);
        if (fogEnabled)
        {
            RwD3D9GetRenderState(D3DRS_FOGCOLOR, &fogColor);

            if (dualData->dstBlendMode == rwBLENDONE)
            {
                RwD3D9SetRenderState(D3DRS_FOGCOLOR, 0);
            }
            else if (dualData->srcBlendMode == rwBLENDDESTCOLOR || dualData->dstBlendMode == rwBLENDSRCCOLOR)
            {
                RwD3D9SetRenderState(D3DRS_FOGCOLOR, 0xFFFFFFFF);
            }
        }

        /* The second pass draws with the second set of texture coordinates */
        texCoordTwo = (flags & rxGEOMETRY_TEXTURED2);
        if (texCoordTwo)
        {
            RwD3D9SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 1);
        }

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                       instancedData->startIndex, instancedData->numPrimitives);
        }
        else
        {
            RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
        }

        RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, zWriteEnable);

        if (fogEnabled)
        {
            RwD3D9SetRenderState(D3DRS_FOGCOLOR, fogColor);
        }

        if (texCoordTwo)
        {
            RwD3D9SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
        }

        _rwD3D9RenderStateVertexAlphaEnable(FALSE);

        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)srcBlend);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)destBlend);
    }
    else
    {
        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);

        RwD3D9SetTexture(NULL, 1);

        RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
        RwD3D9SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

        if (!(flags & rxGEOMETRY_TEXTURED2))
        {
            RwD3D9SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);
        }
    }

    if (uvAnim != NULL)
    {
        RwD3D9SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
        RwD3D9SetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    }
}

/* Still in asm (static in the SDK's object): the bumped texture coordinates, into a vertex buffer of
   D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE | D3DFVF_TEX2 vertices */
void CalculatePerturbedUVs(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData,
                           RwUInt8 *vertexData);

/* (rw5b) 29 instructions: the environment map is the second effect's, data[rpTHIRDPASS] (add ebx, 0x18 in the original),
   not data[rpSECONDPASS] as this draft had it. Still: the DefaultRender fallback (an else after the lock, the test
   written as one `bumpTexture != NULL || ((bumpTexture = baseTexture) != NULL && ...)`, a goto to the end, a return at
   the end of the lock's body all give VC6 the same layout) and the frame */
/* Under VC6, 30 instructions off (59 before): the shinyness test in a local of its own after the envMapData pointer,
   the four shader constants as one chained store (fld once, fst four times) and RwD3D9SetPixelShader in each branch
   give the original's code there. Left: the original puts the DefaultRender fallback at the end of the function,
   falling into the epilogue the failed lock shares (VC6 puts it right after the tests, with an epilogue of its own,
   whether written as an early return, an else after the body, an inverted if, or with a return after the EnvRender
   pass); it keeps envMapData as a pointer to the second pass (add ebx, 0x18), where VC6 folds the 0x18 into each
   offset; and its frame is 0x20 to VC6's 0x1c (the RwFastRealToUInt32 temporaries). The effect data's load is also
   [eax + edx] to the original's [edx + eax]: a local for the material or the material data, the offset sum the other
   way round and data + rpSECONDPASS all give the same bytes (nbix) */
void _rpMatFXD3D9AtomicMatFXBumpMapRender(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData,
                                          RwUInt32 flags, RwTexture *baseTexture, RwTexture *bumpTexture,
                                          RwTexture *envMapTexture)
{
    LPDIRECT3DVERTEXBUFFER9 vertexBuffer;
    RwUInt8 *vertexData;
    RwUInt32 baseIndex;

    /* Without a bump map of its own, the base texture's alpha is the height */
    if (bumpTexture == NULL)
    {
        bumpTexture = baseTexture;

        if (bumpTexture == NULL || !_rwD3D9TextureHasAlpha(bumpTexture))
        {
            _rpMatFXD3D9AtomicMatFXDefaultRender(resEntryHeader, instancedData, flags, baseTexture);

            return;
        }
    }

    if (!RwD3D9DynamicVertexBufferLock(44, instancedData->numVertices, (void **)&vertexBuffer, (void **)&vertexData,
                                       &baseIndex))
    {
        return;
    }

    CalculatePerturbedUVs(resEntryHeader, instancedData, vertexData);

    RwD3D9DynamicVertexBufferUnlock(vertexBuffer);

    RwD3D9SetTexture(bumpTexture, 0);

    RwD3D9SetFVF(D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE | D3DFVF_TEX2);

    RwD3D9SetStreamSource(0, vertexBuffer, 0, 44);

    RwD3D9SetVertexShader(instancedData->vertexShader);

    if ((envMapTexture != NULL && BumpEnvMapPixelShader != NULL) || BumpMapPixelShader != NULL)
    {
        RwUInt32 alphaBlend;
        RwUInt32 alphaTest;
        const MatFXEnvMapData *envMapData;
        RwUInt8 shinyness = 0;

        _rwD3D9RenderStateVertexAlphaEnable(FALSE);

        RwD3D9SetTexture(bumpTexture, 1);

        RwD3D9GetRenderState(D3DRS_ALPHABLENDENABLE, &alphaBlend);
        RwD3D9GetRenderState(D3DRS_ALPHATESTENABLE, &alphaTest);

        RwD3D9SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);

        if (envMapTexture != NULL && BumpEnvMapPixelShader != NULL)
        {
            envMapData = &(*MATFXMATERIALGETDATA(instancedData->material))->data[rpTHIRDPASS].data.envMap;
            shinyness = (RwUInt8)RwFastRealToUInt32(envMapData->coef * 255.0f);
        }

        if (shinyness)
        {
            RwReal shaderConstant[4];

            shaderConstant[0] = shaderConstant[1] = shaderConstant[2] = shaderConstant[3] = envMapData->coef;

            ApplyEnvMapTextureMatrix(envMapTexture, 2, envMapData->frame);

            if (envMapData->useFrameBufferAlpha)
            {
                if (_rwD3D9TextureHasAlpha(envMapTexture))
                {
                    RwD3D9SetPixelShader(BumpModulatedEnvMapPixelShader);
                }
                else
                {
                    RwD3D9SetPixelShader(BumpModulatedEnvMapNoAlphaPixelShader);
                }
            }
            else
            {
                RwD3D9SetPixelShader(BumpEnvMapPixelShader);
            }

            IDirect3DDevice9_SetPixelShaderConstantF(_RwD3DDevice, 0, shaderConstant, 1);

            if (resEntryHeader->indexBuffer != NULL)
            {
                RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, baseIndex, 0, instancedData->numVertices,
                                           instancedData->startIndex, instancedData->numPrimitives);
            }
            else
            {
                RwD3D9DrawPrimitive(resEntryHeader->primType, baseIndex, instancedData->numPrimitives);
            }

            RwD3D9SetTexture(NULL, 2);
            RwD3D9SetTextureStageState(2, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
            RwD3D9SetTextureStageState(2, D3DTSS_TEXCOORDINDEX, 2);
        }
        else
        {
            RwD3D9SetPixelShader(BumpMapPixelShader);

            if (resEntryHeader->indexBuffer != NULL)
            {
                RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, baseIndex, 0, instancedData->numVertices,
                                           instancedData->startIndex, instancedData->numPrimitives);
            }
            else
            {
                RwD3D9DrawPrimitive(resEntryHeader->primType, baseIndex, instancedData->numPrimitives);
            }
        }

        RwD3D9SetRenderState(D3DRS_ALPHABLENDENABLE, alphaBlend);
        RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, alphaTest);

        RwD3D9SetTexture(NULL, 1);
    }
    else
    {
        RwBlendFunction srcBlend;
        RwBlendFunction destBlend;
        RwUInt32 zWriteEnable;

        /* Two passes: the texture darkened by its alpha, then shifted and brightened by it */
        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

        RwD3D9SetPixelShader(NULL);

        if (!_rwD3D9RenderStateIsVertexAlphaEnable())
        {
            _rwD3D9RenderStateVertexAlphaEnable(TRUE);
        }

        RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);

        RwRenderStateGet(rwRENDERSTATESRCBLEND, (void *)&srcBlend);
        RwRenderStateGet(rwRENDERSTATEDESTBLEND, (void *)&destBlend);

        _rwD3D9RenderStateSrcBlend(rwBLENDINVSRCALPHA);
        _rwD3D9RenderStateDestBlend(rwBLENDZERO);

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, baseIndex, 0, instancedData->numVertices,
                                       instancedData->startIndex, instancedData->numPrimitives);
        }
        else
        {
            RwD3D9DrawPrimitive(resEntryHeader->primType, baseIndex, instancedData->numPrimitives);
        }

        RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);

        _rwD3D9RenderStateSrcBlend(rwBLENDSRCALPHA);
        _rwD3D9RenderStateDestBlend(rwBLENDONE);

        RwD3D9GetRenderState(D3DRS_ZWRITEENABLE, &zWriteEnable);
        RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, FALSE);

        RwD3D9SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 1);

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, baseIndex, 0, instancedData->numVertices,
                                       instancedData->startIndex, instancedData->numPrimitives);
        }
        else
        {
            RwD3D9DrawPrimitive(resEntryHeader->primType, baseIndex, instancedData->numPrimitives);
        }

        RwD3D9SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);

        RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, zWriteEnable);

        _rwD3D9RenderStateVertexAlphaEnable(FALSE);

        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)srcBlend);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)destBlend);
    }

    /* The streams of the next mesh */
    _rwD3D9SetStreams(resEntryHeader->vertexStream, resEntryHeader->useOffsets);

    RwD3D9SetVertexDeclaration(resEntryHeader->vertexDeclaration);

    /* Without the pixel shader, the environment map is a pass of its own */
    if (envMapTexture != NULL && BumpEnvMapPixelShader == NULL)
    {
        _rpMatFXD3D9AtomicMatFXEnvRender(resEntryHeader, instancedData, flags, 1, baseTexture, envMapTexture);
    }
}

void _rwD3D9AtomicMatFXRenderCallback(RwResEntry *repEntry, void *object, RwUInt8 type, RwUInt32 flags)
{
    RxD3D9ResEntryHeader *resEntryHeader;
    RxD3D9InstanceData *instancedData;
    RwInt32 numMeshes;
    RwBool lighting;
    RwBool forceBlack;

    _rwD3D9EnableClippingIfNeeded(object, type);

    RwD3D9GetRenderState(D3DRS_LIGHTING, &lighting);

    if (!lighting && !(flags & rxGEOMETRY_PRELIT))
    {
        /* Nothing to light it with: draw it black */
        forceBlack = TRUE;

        RwD3D9SetTexture(NULL, 0);

        RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR, 0xff000000);

        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
    }
    else
    {
        forceBlack = FALSE;
    }

    resEntryHeader = (RxD3D9ResEntryHeader *)(repEntry + 1);
    instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

    if (resEntryHeader->indexBuffer != NULL)
    {
        RwD3D9SetIndices(resEntryHeader->indexBuffer);
    }

    _rwD3D9SetStreams(resEntryHeader->vertexStream, resEntryHeader->useOffsets);

    RwD3D9SetVertexDeclaration(resEntryHeader->vertexDeclaration);

    numMeshes = resEntryHeader->numMeshes;
    while (numMeshes--)
    {
        if (instancedData->vertexAlpha || 0xFF != instancedData->material->color.alpha)
        {
            _rwD3D9RenderStateVertexAlphaEnable(TRUE);
        }
        else
        {
            _rwD3D9RenderStateVertexAlphaEnable(FALSE);
        }

        if (!forceBlack)
        {
            const rpMatFXMaterialData *matFXData;
            RpMatFXMaterialFlags effects;

            if (lighting)
            {
                RwD3D9SetSurfaceProperties(&instancedData->material->surfaceProps, &instancedData->material->color,
                                           flags);
            }

            matFXData = *MATFXMATERIALGETDATA(instancedData->material);
            if (matFXData == NULL)
            {
                effects = rpMATFXEFFECTNULL;
            }
            else
            {
                effects = matFXData->flags;
            }

            switch (effects)
            {
                case rpMATFXEFFECTBUMPMAP:
                    _rpMatFXD3D9AtomicMatFXBumpMapRender(resEntryHeader, instancedData, flags,
                                                         instancedData->material->texture,
                                                         matFXData->data[rpSECONDPASS].data.bumpMap.texture, NULL);
                    break;

                case rpMATFXEFFECTENVMAP:
                    _rpMatFXD3D9AtomicMatFXEnvRender(resEntryHeader, instancedData, flags, rpSECONDPASS,
                                                     instancedData->material->texture,
                                                     matFXData->data[rpSECONDPASS].data.envMap.texture);
                    break;

                case rpMATFXEFFECTBUMPENVMAP:
                    _rpMatFXD3D9AtomicMatFXBumpMapRender(resEntryHeader, instancedData, flags,
                                                         instancedData->material->texture,
                                                         matFXData->data[rpSECONDPASS].data.bumpMap.texture,
                                                         matFXData->data[rpTHIRDPASS].data.envMap.texture);
                    break;

                case rpMATFXEFFECTDUAL:
                    _rpMatFXD3D9AtomicMatFXDualPassRender(resEntryHeader, instancedData, flags,
                                                          instancedData->material->texture,
                                                          matFXData->data[rpSECONDPASS].data.dual.texture);
                    break;

                case rpMATFXEFFECTDUALUVTRANSFORM:
                    _rpMatFXD3D9AtomicMatFXDualPassRender(resEntryHeader, instancedData, flags,
                                                          instancedData->material->texture,
                                                          matFXData->data[rpTHIRDPASS].data.dual.texture);
                    break;

                case rpMATFXEFFECTUVTRANSFORM:
                default:
                    _rpMatFXD3D9AtomicMatFXDefaultRender(resEntryHeader, instancedData, flags,
                                                         instancedData->material->texture);
                    break;
            }
        }
        else
        {
            _rpMatFXD3D9AtomicMatFXRenderBlack(resEntryHeader, instancedData);
        }

        instancedData++;
    }
}


RwBool _rwD3D9MaterialMatFXHasBumpMap(const RpMaterial *material)
{
    const rpMatFXMaterialData *matFXData = *MATFXMATERIALGETDATA(material);

    if (matFXData != NULL)
    {
        const RpMatFXMaterialFlags effects = matFXData->flags;

        if (effects == rpMATFXEFFECTBUMPMAP || effects == rpMATFXEFFECTBUMPENVMAP)
        {
            return TRUE;
        }
    }

    return FALSE;
}

void _rwD3D9AtomicMatFXRenderCallback(RwResEntry *repEntry, void *object, RwUInt8 type, RwUInt32 flags);
static RwBool D3D9AtomicMatFXInstanceCallback(void *object, RxD3D9ResEntryHeader *resEntryHeader, RwBool reinstance);
static RwBool D3D9WorldSectorMatFXInstanceCallback(void *object, RxD3D9ResEntryHeader *resEntryHeader,
                                                   RwBool reinstance);

/* Android's openglMatFXWorldSectorPipelineCreate and _rpMatFXOpenGLAtomicPipelineCreate, in the D3D9 driver's shape. Both
   are static here (the SDK's object has neither) and inlined into _rpMatFXPipelinesCreate; the names are ours */
static RxPipeline *
D3D9MatFXAtomicPipelineCreate(void)
{
    RxPipeline *pipe;

    pipe = RxPipelineCreate();
    if (pipe != NULL)
    {
        RxLockedPipe *lpipe;

        pipe->pluginId = rwID_MATERIALEFFECTSPLUGIN;

        lpipe = RxPipelineLock(pipe);
        if (lpipe != NULL)
        {
            RxNodeDefinition *nodeDef = RxNodeDefinitionGetD3D9AtomicAllInOne();

            RxLockedPipeUnlock(RxLockedPipeAddFragment(lpipe, NULL, nodeDef, NULL));

            return pipe;
        }

        RxPipelineDestroy(pipe);
    }

    return NULL;
}

static RxPipeline *
D3D9MatFXWorldSectorPipelineCreate(void)
{
    RxPipeline *pipe;

    pipe = RxPipelineCreate();
    if (pipe != NULL)
    {
        RxLockedPipe *lpipe;

        pipe->pluginId = rwID_MATERIALEFFECTSPLUGIN;

        lpipe = RxPipelineLock(pipe);
        if (lpipe != NULL)
        {
            RxNodeDefinition *nodeDef = RxNodeDefinitionGetD3D9WorldSectorAllInOne();

            RxLockedPipeUnlock(RxLockedPipeAddFragment(lpipe, NULL, nodeDef, NULL));

            return pipe;
        }

        RxPipelineDestroy(pipe);
    }

    return NULL;
}

RwBool _rpMatFXPipelinesCreate(void)
{
    RxPipeline *pipe;
    RxPipelineNode *node;
    const D3DCAPS9 *d3dCaps;

    /* The atomic pipeline */
    MatFXAtomicPipe = D3D9MatFXAtomicPipelineCreate();

    node = RxPipelineFindNodeByName(MatFXAtomicPipe, RxNodeDefinitionGetD3D9AtomicAllInOne()->name, NULL, NULL);

    D3D9DefaultInstanceCallbackAtomic = RxD3D9AllInOneGetInstanceCallBack(node);

    RxD3D9AllInOneSetInstanceCallBack(node, D3D9AtomicMatFXInstanceCallback);

    RxD3D9AllInOneSetRenderCallBack(node, _rwD3D9AtomicMatFXRenderCallback);

    /* The world sector pipeline */
    MatFXWorldSectorPipe = D3D9MatFXWorldSectorPipelineCreate();

    node = RxPipelineFindNodeByName(MatFXWorldSectorPipe, RxNodeDefinitionGetD3D9WorldSectorAllInOne()->name, NULL,
                                    NULL);

    D3D9DefaultInstanceCallbackWorldSector = RxD3D9AllInOneGetInstanceCallBack(node);

    RxD3D9AllInOneSetInstanceCallBack(node, D3D9WorldSectorMatFXInstanceCallback);

    RxD3D9AllInOneSetRenderCallBack(node, _rwD3D9AtomicMatFXRenderCallback);

    /* What the video card can do */
    d3dCaps = (const D3DCAPS9 *)RwD3D9GetCaps();

    VideoCardMaxTextureBlendStages = d3dCaps->MaxTextureBlendStages;

    if (VideoCardMaxTextureBlendStages >= 2)
    {
        VideoCardSupportsMultitexture = (d3dCaps->MaxSimultaneousTextures >= 2);

        VideoCardSupportsMultiplyAdd = (d3dCaps->TextureOpCaps & D3DTEXOPCAPS_MULTIPLYADD);

        VideoCardSupportsModulate2X = (d3dCaps->TextureOpCaps & D3DTEXOPCAPS_MODULATE2X);
    }
    else
    {
        VideoCardSupportsMultitexture = FALSE;
        VideoCardSupportsMultiplyAdd = FALSE;
        VideoCardSupportsModulate2X = FALSE;
        VideoCardSupportsDiffuseInStage0 = FALSE;

        NeedToValidateModulate2X = FALSE;
        NeedToValidateDiffuseInStage0 = FALSE;
    }

    if ((d3dCaps->PixelShaderVersion & 0xffff) >= (D3DPS_VERSION(1, 1) & 0xffff))
    {
        VideoCardSupportsTangents = TRUE;

        RwD3D9CreatePixelShader(dwBumpMapPixelShader, &BumpMapPixelShader);
        RwD3D9CreatePixelShader(dwEnvMapPixelShader, &EnvMapPixelShader);
        RwD3D9CreatePixelShader(dwEnvMapNoBaseTexturePixelShader, &EnvMapNoBaseTexturePixelShader);
        RwD3D9CreatePixelShader(dwBumpEnvMapPixelShader, &BumpEnvMapPixelShader);
        RwD3D9CreatePixelShader(dwBumpModulatedEnvMapPixelShader, &BumpModulatedEnvMapPixelShader);
        RwD3D9CreatePixelShader(dwBumpModulatedEnvMapNoAlphaPixelShader, &BumpModulatedEnvMapNoAlphaPixelShader);
    }
    else
    {
        VideoCardSupportsTangents = FALSE;

        BumpMapPixelShader = NULL;
        EnvMapPixelShader = NULL;
        EnvMapNoBaseTexturePixelShader = NULL;
        BumpEnvMapPixelShader = NULL;
        BumpModulatedEnvMapPixelShader = NULL;
        BumpModulatedEnvMapNoAlphaPixelShader = NULL;
    }

    return TRUE;
}

static RwBool D3D9AtomicMatFXInstanceCallback(void *object, RxD3D9ResEntryHeader *resEntryHeader, RwBool reinstance)
{
    if (!reinstance)
    {
        RpAtomic *atomic = (RpAtomic *)object;
        const RxD3D9InstanceData *instancedData = (const RxD3D9InstanceData *)(resEntryHeader + 1);
        RwUInt32 numMeshes = resEntryHeader->numMeshes;

        do
        {
            const rpMatFXMaterialData *matFXData = *MATFXMATERIALGETDATA(instancedData->material);

            if (matFXData != NULL)
            {
                switch (matFXData->flags)
                {
                    case rpMATFXEFFECTBUMPMAP:
                    case rpMATFXEFFECTBUMPENVMAP:
                        if (VideoCardSupportsTangents)
                        {
                            RpGeometry *geometry = atomic->geometry;

                            RpD3D9GeometrySetUsageFlags(geometry, RpD3D9GeometryGetUsageFlags(geometry) |
                                                                      rpD3D9GEOMETRYUSAGE_CREATETANGENTS);
                        }
                        break;

                    default:
                        break;
                }
            }

            instancedData++;
        } while (--numMeshes);
    }

    return D3D9DefaultInstanceCallbackAtomic(object, resEntryHeader, reinstance);
}

static RwBool D3D9WorldSectorMatFXInstanceCallback(void *object, RxD3D9ResEntryHeader *resEntryHeader,
                                                   RwBool reinstance)
{
    RpWorldSector *worldSector = (RpWorldSector *)object;
    const RxD3D9InstanceData *instancedData = (const RxD3D9InstanceData *)(resEntryHeader + 1);
    RwUInt32 numMeshes = resEntryHeader->numMeshes;

    do
    {
        const rpMatFXMaterialData *matFXData = *MATFXMATERIALGETDATA(instancedData->material);

        if (matFXData != NULL)
        {
            switch (matFXData->flags)
            {
                case rpMATFXEFFECTBUMPMAP:
                case rpMATFXEFFECTBUMPENVMAP:
                    if (VideoCardSupportsTangents)
                    {
                        RpD3D9WorldSectorSetUsageFlags(worldSector, RpD3D9WorldSectorGetUsageFlags(worldSector) |
                                                                        rpD3D9WORLDSECTORUSAGE_CREATETANGENTS);
                    }
                    break;

                default:
                    break;
            }
        }

        instancedData++;
    } while (--numMeshes);

    return D3D9DefaultInstanceCallbackWorldSector(object, resEntryHeader, reinstance);
}

RwBool _rpMatFXPipelinesDestroy(void)
{
    if (MatFXAtomicPipe)
    {
        RxPipelineDestroy(MatFXAtomicPipe);
        MatFXAtomicPipe = NULL;
    }

    if (MatFXWorldSectorPipe)
    {
        RxPipelineDestroy(MatFXWorldSectorPipe);
        MatFXWorldSectorPipe = NULL;
    }

    if (BumpMapPixelShader)
    {
        RwD3D9DeletePixelShader(BumpMapPixelShader);
        BumpMapPixelShader = NULL;
    }

    if (EnvMapPixelShader)
    {
        RwD3D9DeletePixelShader(EnvMapPixelShader);
        EnvMapPixelShader = NULL;
    }

    if (EnvMapNoBaseTexturePixelShader)
    {
        RwD3D9DeletePixelShader(EnvMapNoBaseTexturePixelShader);
        EnvMapNoBaseTexturePixelShader = NULL;
    }

    if (BumpEnvMapPixelShader)
    {
        RwD3D9DeletePixelShader(BumpEnvMapPixelShader);
        BumpEnvMapPixelShader = NULL;
    }

    if (BumpModulatedEnvMapPixelShader)
    {
        RwD3D9DeletePixelShader(BumpModulatedEnvMapPixelShader);
        BumpModulatedEnvMapPixelShader = NULL;
    }

    if (BumpModulatedEnvMapNoAlphaPixelShader)
    {
        RwD3D9DeletePixelShader(BumpModulatedEnvMapNoAlphaPixelShader);
        BumpModulatedEnvMapNoAlphaPixelShader = NULL;
    }

    return TRUE;
}

RpAtomic *_rpMatFXPipelineAtomicSetup(RpAtomic *atomic)
{
    RpAtomicSetPipeline(atomic, MatFXAtomicPipe);

    return atomic;
}

RpWorldSector *_rpMatFXPipelineWorldSectorSetup(RpWorldSector *worldSector)
{
    RpWorldSectorSetPipeline(worldSector, MatFXWorldSectorPipe);

    return worldSector;
}

RwBool _rpMatFXSetupDualRenderState(MatFXDualData *dualData, RwRenderState nState)
{
    return TRUE;
}

RwTexture *_rpMatFXSetupBumpMapTexture(const RwTexture *baseTexture, const RwTexture *effectTexture)
{
    RwTexture *texture = NULL;

    if (effectTexture != NULL)
    {
        RwBool compressed;

        if (baseTexture != NULL)
        {
            compressed = RwD3D9RasterIsCompressed(baseTexture->raster) ||
                         RwD3D9RasterIsCompressed(effectTexture->raster);
        }
        else
        {
            compressed = RwD3D9RasterIsCompressed(effectTexture->raster);
        }

        if (!compressed)
        {
            texture = _rpMatFXTextureMaskCreate(baseTexture, effectTexture);
        }
    }
    else
    {
        texture = (RwTexture *)baseTexture;
    }

    return texture;
}


RxPipeline *RpMatFXGetD3D9Pipeline(RpMatFXD3D9Pipeline d3d9Pipeline)
{
    RxPipeline *pipeline;

    switch (d3d9Pipeline)
    {
        case rpMATFXD3D9ATOMICPIPELINE:
            pipeline = MatFXAtomicPipe;
            break;

        case rpMATFXD3D9WORLDSECTORPIPELINE:
            pipeline = MatFXWorldSectorPipe;
            break;

        default:
            pipeline = NULL;
            break;
    }

    return pipeline;
}

/* The vertex shader pipeline's bump map pass, with the environment map in stage 2 when there's one. Each of the three
   pixel shaders is set with its own RwD3D9SetPixelShader, which VC6 merges, loading _rwD3D9LastPixelShaderUsed in
   each path as the original does. The constant is assigned in a chain from [3] down to [0], as the original keeps
   coef on the FPU stack and stores it with fst from [0] up. */
void _rpMatFXD3D9VertexShaderAtomicBumpMapRender(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData,
                                                 RwUInt32 flags, RwTexture *bumpTexture, RwTexture *envMapTexture)
{
    RwUInt32 alphaBlend;
    RwUInt32 alphaTest;

    RwD3D9SetTexture(bumpTexture, 0);
    RwD3D9SetTexture(bumpTexture, 1);

    RwD3D9SetVertexShader(instancedData->vertexShader);

    _rwD3D9RenderStateVertexAlphaEnable(FALSE);

    RwD3D9GetRenderState(D3DRS_ALPHABLENDENABLE, &alphaBlend);
    RwD3D9GetRenderState(D3DRS_ALPHATESTENABLE, &alphaTest);

    RwD3D9SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);

    if (envMapTexture != NULL && BumpEnvMapPixelShader != NULL)
    {
        const MatFXEnvMapData *envMapData =
            &(*MATFXMATERIALGETDATA(instancedData->material))->data[rpTHIRDPASS].data.envMap;

        if ((RwUInt8)RwFastRealToUInt32(envMapData->coef * 255.0f))
        {
            RwReal shaderConstant[4];

            shaderConstant[3] = shaderConstant[2] = shaderConstant[1] = shaderConstant[0] = envMapData->coef;

            RwD3D9SetTexture(envMapTexture, 2);

            if (envMapData->useFrameBufferAlpha)
            {
                if (_rwD3D9TextureHasAlpha(envMapTexture))
                {
                    RwD3D9SetPixelShader(BumpModulatedEnvMapPixelShader);
                }
                else
                {
                    RwD3D9SetPixelShader(BumpModulatedEnvMapNoAlphaPixelShader);
                }
            }
            else
            {
                RwD3D9SetPixelShader(BumpEnvMapPixelShader);
            }

            IDirect3DDevice9_SetPixelShaderConstantF(_RwD3DDevice, 0, shaderConstant, 1);
        }
        else
        {
            RwD3D9SetPixelShader(BumpMapPixelShader);
        }
    }
    else
    {
        RwD3D9SetPixelShader(BumpMapPixelShader);
    }

    if (resEntryHeader->indexBuffer != NULL)
    {
        RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                   instancedData->startIndex, instancedData->numPrimitives);
    }
    else
    {
        RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
    }

    RwD3D9SetRenderState(D3DRS_ALPHABLENDENABLE, alphaBlend);
    RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, alphaTest);

    RwD3D9SetTexture(NULL, 1);
    RwD3D9SetTexture(NULL, 2);
}


#ifdef NONMATCHING
/* The D3D9 driver's vertex shaders (d3d9vertexshader.c) */
void *_rpD3D9GetVertexShader(const _rpD3D9VertexShaderDescriptor *desc, _rpD3D9VertexShaderDispatchDescriptor *dispatch);

/* The vertex shader pipeline's environment map pass: one pass with the environment map's pixel shader, one with the
   map in stage 1, or, failing both, the base pass and then the map blended over it with a vertex shader of its own.
   Draft: the flow, the calls and the constants are the original's, but not its frame or registers. The original's frame
   is 0x1c: the last pass keeps its blend functions in the two flags' slots, the lighting state in the float conversion's
   and zWriteEnable, fogEnable and fogColor in the dead slots of instancedData, resEntryHeader and baseTexture. cl's is
   0x28 (0x20 with resEntryHeader and baseTexture copied to locals, which frees their slots), and no declaration order
   moved which local goes where. The original keeps instancedData in edi, the effect data in ebp and the shinyness in
   esi, where cl has ebp, esi and edi, and it puts the RwD3D9SetTexture(NULL, 0) of a missing base texture after the
   flags are set, jumping back */
void _rpMatFXD3D9VertexShaderAtomicEnvRender(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData,
                                             RwTexture *baseTexture, RwTexture *envMapTexture,
                                             const _rpD3D9VertexShaderDescriptor *desc)
{
    const MatFXEnvMapData *envMapData;
    RwUInt32 shinyness;
    RwBool useBaseTexture = FALSE;
    RwBool usePixelShader = FALSE;
    RwBool useMultitexture = FALSE;

    envMapData = &(*MATFXMATERIALGETDATA(instancedData->material))->data[rpSECONDPASS].data.envMap;

    shinyness = (RwUInt8)RwFastRealToUInt32(envMapData->coef * 255.0f);

    if (desc->numTexCoords && baseTexture != NULL)
    {
        RwD3D9SetTexture(baseTexture, 0);

        useBaseTexture = TRUE;

        if ((RwRasterGetFormat(RwTextureGetRaster(baseTexture)) & rwRASTERFORMATPAL8) &&
            (RwRasterGetFormat(RwTextureGetRaster(envMapTexture)) & rwRASTERFORMATPAL8) && baseTexture != envMapTexture)
        {
            _rwD3D9RasterConvertToNonPalettized(RwTextureGetRaster(envMapTexture));
        }
    }
    else
    {
        RwD3D9SetTexture(NULL, 0);
    }

    if (envMapData->useFrameBufferAlpha ||
        (!instancedData->vertexAlpha && instancedData->material->color.alpha == 0xFF &&
         (!useBaseTexture || !_rwD3D9TextureHasAlpha(baseTexture))))
    {
        if (_rwD3D9TextureHasAlpha(envMapTexture))
        {
            if (EnvMapPixelShader != NULL)
            {
                usePixelShader = TRUE;
            }
        }
        else
        {
            useMultitexture = TRUE;
        }
    }

    if (!usePixelShader)
    {
        RwD3D9SetPixelShader(NULL);

        if (useBaseTexture)
        {
            RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        }
        else
        {
            RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        }
    }

    RwD3D9SetVertexShader(instancedData->vertexShader);

    if (usePixelShader)
    {
        RwReal shaderConstant[4];

        shaderConstant[3] = shaderConstant[2] = shaderConstant[1] = shaderConstant[0] = envMapData->coef;

        RwD3D9SetTexture(envMapTexture, 1);

        RwD3D9SetPixelShader(EnvMapPixelShader);

        IDirect3DDevice9_SetPixelShaderConstantF(_RwD3DDevice, 0, shaderConstant, 1);

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                       instancedData->startIndex, instancedData->numPrimitives);
        }
        else
        {
            RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
        }

        RwD3D9SetTexture(NULL, 1);
    }
    else if (useMultitexture)
    {
        if (desc->numTexCoords)
        {
            RwD3D9SetTexture(envMapTexture, 1);

            if (shinyness != 0xFF)
            {
                RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR,
                                     (shinyness << 24) | (shinyness << 16) | (shinyness << 8) | shinyness);

                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MULTIPLYADD);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG0, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_TFACTOR);
            }
            else
            {
                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_ADD);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
            }

            RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
            RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
        }
        else
        {
            RwD3D9SetTexture(envMapTexture, 0);

            if (shinyness != 0xFF)
            {
                RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR,
                                     (shinyness << 24) | (shinyness << 16) | (shinyness << 8) | shinyness);

                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MULTIPLYADD);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG0, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
            }
            else
            {
                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_ADD);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            }
        }

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                       instancedData->startIndex, instancedData->numPrimitives);
        }
        else
        {
            RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
        }

        if (desc->numTexCoords)
        {
            RwD3D9SetTexture(NULL, 1);
            RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
            RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        }
    }
    else
    {
        _rpD3D9VertexShaderDescriptor envMapDesc;
        _rpD3D9VertexShaderDispatchDescriptor dispatch;
        RwBlendFunction srcBlend;
        RwBlendFunction destBlend;
        RwUInt32 shinynessColor;
        RwUInt32 lighting;
        RwUInt32 zWriteEnable;
        RwUInt32 fogEnable;
        RwUInt32 fogColor;

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                       instancedData->startIndex, instancedData->numPrimitives);
        }
        else
        {
            RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
        }

        envMapDesc = *desc;
        envMapDesc.numTexCoords = 0;
        envMapDesc.effect = 2;

        instancedData->vertexShader = _rpD3D9GetVertexShader(&envMapDesc, &dispatch);

        RwD3D9SetVertexShader(instancedData->vertexShader);

        if (!_rwD3D9RenderStateIsVertexAlphaEnable())
        {
            _rwD3D9RenderStateVertexAlphaEnable(TRUE);
        }

        RwD3D9SetTexture(envMapTexture, 0);

        RwRenderStateGet(rwRENDERSTATESRCBLEND, (void *)&srcBlend);
        RwRenderStateGet(rwRENDERSTATEDESTBLEND, (void *)&destBlend);

        _rwD3D9RenderStateSrcBlend(rwBLENDSRCALPHA);
        _rwD3D9RenderStateDestBlend(rwBLENDONE);

        shinynessColor = (shinyness << 24) | (shinyness << 16) | (shinyness << 8) | shinyness;

        if (shinynessColor != 0xFFFFFFFF)
        {
            RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR, shinynessColor);

            RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
        }
        else
        {
            RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        }

        RwD3D9GetRenderState(D3DRS_LIGHTING, &lighting);
        RwD3D9GetRenderState(D3DRS_ZWRITEENABLE, &zWriteEnable);
        RwD3D9GetRenderState(D3DRS_FOGENABLE, &fogEnable);

        RwD3D9SetRenderState(D3DRS_LIGHTING, FALSE);
        RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, FALSE);

        if (fogEnable)
        {
            RwD3D9GetRenderState(D3DRS_FOGCOLOR, &fogColor);
            RwD3D9SetRenderState(D3DRS_FOGCOLOR, 0);
        }

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                       instancedData->startIndex, instancedData->numPrimitives);
        }
        else
        {
            RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
        }

        if (fogEnable)
        {
            RwD3D9SetRenderState(D3DRS_FOGCOLOR, fogColor);
        }

        RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, zWriteEnable);
        RwD3D9SetRenderState(D3DRS_LIGHTING, lighting);

        if (shinynessColor != 0xFFFFFFFF)
        {
            RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        }
        else
        {
            RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        }

        _rwD3D9RenderStateVertexAlphaEnable(FALSE);

        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)srcBlend);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)destBlend);

        RwD3D9SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
        RwD3D9SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
    }
}
#endif

#ifdef NONMATCHING
/* (rw5b) Reading the flags, uvAnim and dualData through MATFXMATERIALGETDATA instead of matFXData, in all 15
   combinations and with no matFXData local at all (what matched _rpMatFXD3D9AtomicMatFXDefaultRender, and Android's
   form), gives 6 to 16 instructions, none fewer */
/* (rw3a, VC6) Still 6 instructions: the three register choices are one rotation (eax->ecx->edx), as if the original
   had one more temporary before the uvAnim call. No change from: the matrix through matFXData or a local, dualData set
   first, a positive flags test, matFXData initialised where declared, no dispatch copy, secondPass/uvAnim set apart,
   dead int probes at the top or after the call, a material local, an effect-type local, `numTexCoords != 0`. */
/* The vertex shader pipeline's dual pass: the second texture in stage 1 (stage 0 without a base texture) where its
   blend functions have a texture stage equivalent and there's no UV animation, or else a second pass blended over the
   first, with a vertex shader of its own.
   Draft, 6 bytes off under VC6: the flags are read through the material's data pointer again, not through matFXData
   (VC6 drops the uvAnim != NULL test, as the original keeps it, once matFXData has been dereferenced: 1448 bytes
   otherwise). What's left is registers: the original loads uvAnim->baseTransform into ecx and desc into edx for the
   numTexCoords test (VC6: eax and ecx), and the base raster into eax for the palette test (VC6: edx). The uvAnim test
   after the if/else, a positive flags test, no dispatch copy, the second pass's locals in their block (frame 0x10),
   nested palette tests and != 0 / > 0 numTexCoords tests didn't move them. dispatch is copied so that dualDesc keeps
   its dead argument slot, and the second pass's locals are declared at the top for the original's frame */
void _rpMatFXD3D9VertexShaderAtomicDualRender(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData,
                                              RwTexture *baseTexture, RwTexture *dualTexture,
                                              const _rpD3D9VertexShaderDescriptor *desc,
                                              const _rpD3D9VertexShaderDispatchDescriptor *dispatchArg)
{
    const _rpD3D9VertexShaderDispatchDescriptor *dispatch = dispatchArg;
    const rpMatFXMaterialData *matFXData;
    const MatFXUVAnimData *uvAnim = NULL;
    const MatFXDualData *dualData;
    RwBool secondPass = TRUE;
    _rpD3D9VertexShaderDescriptor dualDesc;
    _rpD3D9VertexShaderDispatchDescriptor dualDispatch;
    RwBlendFunction srcBlend;
    RwBlendFunction destBlend;
    RwUInt32 zWriteEnable;
    RwUInt32 fogColor;

    matFXData = *MATFXMATERIALGETDATA(instancedData->material);

    if ((*MATFXMATERIALGETDATA(instancedData->material))->flags != rpMATFXEFFECTDUALUVTRANSFORM)
    {
        dualData = &matFXData->data[rpSECONDPASS].data.dual;
    }
    else
    {
        uvAnim = &matFXData->data[rpSECONDPASS].data.uvAnim;
        dualData = &matFXData->data[rpTHIRDPASS].data.dual;

        if (uvAnim != NULL)
        {
            _rpD3DVertexShaderSetUVAnimMatrix(uvAnim->baseTransform, dispatch);
        }
    }

    if (desc->numTexCoords)
    {
        RwD3D9SetTexture(baseTexture, 0);

        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }
    else
    {
        RwD3D9SetTexture(NULL, 0);

        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }

    if (uvAnim == NULL)
    {
        if ((dualData->srcBlendMode == rwBLENDDESTCOLOR && dualData->dstBlendMode == rwBLENDZERO) ||
            (dualData->srcBlendMode == rwBLENDZERO && dualData->dstBlendMode == rwBLENDSRCCOLOR))
        {
            if (baseTexture != NULL)
            {
                RwD3D9SetTexture(dualTexture, 1);

                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            }
            else
            {
                RwD3D9SetTexture(dualTexture, 0);

                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }

            secondPass = FALSE;
        }
        else if (dualData->srcBlendMode == rwBLENDSRCALPHA && dualData->dstBlendMode == rwBLENDINVSRCALPHA)
        {
            if (baseTexture != NULL)
            {
                RwD3D9SetTexture(dualTexture, 1);

                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);

                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_BLENDTEXTUREALPHA);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_BLENDTEXTUREALPHA);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

                RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(2, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(2, D3DTSS_COLORARG2, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(2, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(2, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            }
            else
            {
                RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR, 0xFFFFFFFF);

                RwD3D9SetTexture(dualTexture, 0);

                /* The second COLOROP is the original's, where the alpha's op would be */
                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_BLENDTEXTUREALPHA);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_BLENDTEXTUREALPHA);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);

                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            }

            secondPass = FALSE;
        }
        else if (dualData->srcBlendMode == rwBLENDDESTCOLOR && dualData->dstBlendMode == rwBLENDSRCCOLOR)
        {
            if (baseTexture != NULL)
            {
                RwD3D9SetTexture(dualTexture, 1);

                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            }
            else
            {
                RwD3D9SetTexture(dualTexture, 0);

                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }

            secondPass = FALSE;
        }
        else if (dualData->srcBlendMode == rwBLENDONE && dualData->dstBlendMode == rwBLENDONE)
        {
            if (baseTexture != NULL)
            {
                RwD3D9SetTexture(dualTexture, 1);

                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MULTIPLYADD);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG0, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            }
            else
            {
                RwD3D9SetTexture(dualTexture, 0);

                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_ADD);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            }

            secondPass = FALSE;
        }
        else if (dualData->srcBlendMode == rwBLENDZERO && dualData->dstBlendMode == rwBLENDSRCALPHA)
        {
            if (baseTexture != NULL)
            {
                RwD3D9SetTexture(dualTexture, 1);

                RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE | D3DTA_ALPHAREPLICATE);
                RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            }
            else
            {
                RwD3D9SetTexture(dualTexture, 0);

                RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE | D3DTA_ALPHAREPLICATE);
                RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }

            secondPass = FALSE;
        }

        if (!secondPass)
        {
            if (baseTexture != NULL && (RwRasterGetFormat(RwTextureGetRaster(baseTexture)) & rwRASTERFORMATPAL8) &&
                (RwRasterGetFormat(RwTextureGetRaster(dualTexture)) & rwRASTERFORMATPAL8) && baseTexture != dualTexture)
            {
                _rwD3D9RasterConvertToNonPalettized(RwTextureGetRaster(dualTexture));
            }

            if (desc->numTexCoords == 1)
            {
                dualDesc = *desc;
                dualDesc.effect = 5;

                instancedData->vertexShader = _rpD3D9GetVertexShader(&dualDesc, &dualDispatch);
            }
        }
    }

    RwD3D9SetPixelShader(NULL);

    RwD3D9SetVertexShader(instancedData->vertexShader);

    if (resEntryHeader->indexBuffer != NULL)
    {
        RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                   instancedData->startIndex, instancedData->numPrimitives);
    }
    else
    {
        RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
    }

    if (secondPass)
    {
        RwD3D9SetTexture(dualTexture, 0);

        dualDesc = *desc;

        if (uvAnim != NULL)
        {
            if (desc->numTexCoords > 1)
            {
                dualDesc.effect = 7;
            }
            else
            {
                dualDesc.effect = 6;
            }
        }
        else
        {
            if (desc->numTexCoords > 1)
            {
                dualDesc.effect = 4;
            }
            else
            {
                dualDesc.effect = 0;
            }
        }

        instancedData->vertexShader = _rpD3D9GetVertexShader(&dualDesc, &dualDispatch);

        RwD3D9SetVertexShader(instancedData->vertexShader);

        if (uvAnim != NULL)
        {
            _rpD3DVertexShaderSetUVAnimMatrix(uvAnim->dualTransform, &dualDispatch);
        }

        if (!_rwD3D9RenderStateIsVertexAlphaEnable())
        {
            _rwD3D9RenderStateVertexAlphaEnable(TRUE);
        }

        if ((dualData->srcBlendMode == rwBLENDDESTCOLOR && dualData->dstBlendMode == rwBLENDZERO) ||
            (dualData->srcBlendMode == rwBLENDZERO && dualData->dstBlendMode == rwBLENDSRCCOLOR) ||
            (dualData->srcBlendMode == rwBLENDDESTCOLOR && dualData->dstBlendMode == rwBLENDSRCCOLOR))
        {
            RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        }

        RwRenderStateGet(rwRENDERSTATESRCBLEND, (void *)&srcBlend);
        RwRenderStateGet(rwRENDERSTATEDESTBLEND, (void *)&destBlend);

        _rwD3D9RenderStateSrcBlend(dualData->srcBlendMode);
        _rwD3D9RenderStateDestBlend(dualData->dstBlendMode);

        RwD3D9GetRenderState(D3DRS_ZWRITEENABLE, &zWriteEnable);
        RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, FALSE);

        if (desc->fogMode)
        {
            RwD3D9GetRenderState(D3DRS_FOGCOLOR, &fogColor);

            if (dualData->dstBlendMode == rwBLENDONE)
            {
                RwD3D9SetRenderState(D3DRS_FOGCOLOR, 0);
            }
            else if (dualData->srcBlendMode == rwBLENDDESTCOLOR || dualData->dstBlendMode == rwBLENDSRCCOLOR)
            {
                RwD3D9SetRenderState(D3DRS_FOGCOLOR, 0xFFFFFFFF);
            }
        }

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                       instancedData->startIndex, instancedData->numPrimitives);
        }
        else
        {
            RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
        }

        RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, zWriteEnable);

        if (desc->fogMode)
        {
            RwD3D9SetRenderState(D3DRS_FOGCOLOR, fogColor);
        }

        _rwD3D9RenderStateVertexAlphaEnable(FALSE);

        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)srcBlend);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)destBlend);
    }
    else
    {
        RwD3D9SetTexture(NULL, 1);
        RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
        RwD3D9SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    }
}
#endif
