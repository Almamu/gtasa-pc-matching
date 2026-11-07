/* Partial: declarations are added as decompiled units need them. */
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include <rpmatfx.h>

/* The material plugin's data, which the SDK headers don't declare. Android's effectPipes.h and effectPipesMBR.h, with
   sizes this build's RpMatFXMaterialGetEffects proves: it reads the flags at 0x30, after two 0x18-byte passes */
typedef struct rpMatFXMaterialData rpMatFXMaterialData;

enum MatFXPass
{
    rpSECONDPASS,
    rpTHIRDPASS,
    rpMAXPASS
};

typedef struct MatFXBumpMapData MatFXBumpMapData;

struct MatFXBumpMapData
{
    RwFrame *frame;
    RwTexture *texture;
    RwTexture *bumpTexture;
    RwReal coef;
    RwReal invBumpWidth;
};

typedef struct MatFXEnvMapData MatFXEnvMapData;

struct MatFXEnvMapData
{
    RwFrame *frame;
    RwTexture *texture;
    RwReal coef;
    RwBool useFrameBufferAlpha;
};

typedef struct MatFXUVAnimData MatFXUVAnimData;

struct MatFXUVAnimData
{
    RwMatrix *baseTransform;
    RwMatrix *dualTransform;
};

typedef struct MatFXDualData MatFXDualData;

struct MatFXDualData
{
    RwTexture *texture;
    RwBlendFunction srcBlendMode;
    RwBlendFunction dstBlendMode;
};

typedef union MatFXEffectUnion MatFXEffectUnion;

union MatFXEffectUnion
{
    MatFXBumpMapData bumpMap;
    MatFXEnvMapData envMap;
    MatFXDualData dual;
    MatFXUVAnimData uvAnim;
};

typedef struct MatFXEffectData MatFXEffectData;

struct MatFXEffectData
{
    MatFXEffectUnion data;
    RpMatFXMaterialFlags flag;
};

struct rpMatFXMaterialData
{
    MatFXEffectData data[rpMAXPASS];
    RpMatFXMaterialFlags flags;
};

#ifdef __cplusplus
extern "C"
{
#endif

/* Android's matfx.h: the plugin's engine globals */
typedef struct RwMatFXInfo RwMatFXInfo;

struct RwMatFXInfo
{
    RwModuleInfo Module;
    RwFreeList *MaterialData;
};

/* defined in rpmatfx.c (0xC9AB74) */
extern RwInt32 MatFXMaterialDataOffset;
/* defined in rpmatfx.c (0xC9AB78) */
extern RwMatFXInfo MatFXInfo;

/* rpmatfx.c */
extern RwStream *_rpMatFXStreamWriteTexture(RwStream *stream, const RwTexture *texture);
extern RwStream *_rpMatFXStreamReadTexture(RwStream *stream, RwTexture **texture);
extern RwUInt32 _rpMatFXStreamSizeTexture(const RwTexture *texture);
extern RwTexture *_rpMatFXTextureMaskCreate(const RwTexture *baseTexture, const RwTexture *maskTexture);

/* the platform's pipelines (Android's effectPipesMBR.h; effectPipesD3D9 on PC) */
extern RwBool _rpMatFXPipelinesCreate(void);
extern RwBool _rpMatFXPipelinesDestroy(void);
extern RpAtomic *_rpMatFXPipelineAtomicSetup(RpAtomic *atomic);
extern RpWorldSector *_rpMatFXPipelineWorldSectorSetup(RpWorldSector *worldSector);
extern RwTexture *_rpMatFXSetupBumpMapTexture(const RwTexture *baseTexture, const RwTexture *effectTexture);
extern RwBool _rpMatFXSetupDualRenderState(MatFXDualData *dualData, RwRenderState nState);

#ifdef __cplusplus
}
#endif

#define MATFXMATERIALGETDATA(_material) ((rpMatFXMaterialData **)(((RwUInt8 *)(_material)) + MatFXMaterialDataOffset))
