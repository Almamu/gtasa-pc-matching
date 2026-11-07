// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>

#include "../../Core/dma.h"
#include "../../Collision/CompressedFloat.h"
#include "../../Templates/Pool.h"

// the pipeline's ID (GetPipelineID) (name ours, not the original's (unconfirmed))
#define CUSTOM_CAR_ENVMAP_PIPE_ID 0x53F2009A

struct CustomEnvMapPipeMaterialData
{
    CompressedFloat8 cfEnvScaleX;
    CompressedFloat8 cfEnvScaleY;
    CompressedFloat8 cfEnvTransSclX;
    CompressedFloat8 cfEnvTransSclY;
    uint8 cfShininess;
    uint8 __pad0;
    uint16 nCurrentRenderFrame;
    RwTexture *pEnvTexture;
    float GetfEnvScaleX() { return DecompressTranslationFloat8(cfEnvScaleX); }
    float GetfEnvScaleY() { return DecompressTranslationFloat8(cfEnvScaleY); }
    void SetfEnvScaleX(float sx) { cfEnvScaleX = CompressTranslationFloat8(sx); }
    void SetfEnvScaleY(float sy) { cfEnvScaleY = CompressTranslationFloat8(sy); }

    float GetfEnvTransSclX() { return DecompressTranslationFloat8(cfEnvTransSclX); }
    float GetfEnvTransSclY() { return DecompressTranslationFloat8(cfEnvTransSclY); }
    void SetfEnvTransSclX(float tx) { cfEnvTransSclX = CompressTranslationFloat8(tx); }
    void SetfEnvTransSclY(float ty) { cfEnvTransSclY = CompressTranslationFloat8(ty); }

    float GetfShininess() { return cfShininess * (1.0f / 255.0f); }
    void SetfShininess(float s) { cfShininess = s * 255.0f; }
};

typedef class CPool<CustomEnvMapPipeMaterialData, CustomEnvMapPipeMaterialData> CustomEnvMapPipeMaterialDataPool;

class CCustomCarEnvMapPipeline
{
public:
    static int32 ms_envMapPluginOffset;
    static CustomEnvMapPipeMaterialDataPool *m_gEnvMapPipeMatDataPool;
    static CustomEnvMapPipeMaterialData fakeEnvMapPipeMatData;
    static float m_EnvMapLightingMult;
    static RwBool CreatePipe();
    static void DestroyPipe();
    static RwBool RegisterPlugin();
    static float GetEnvMapLightingMult() { return m_EnvMapLightingMult; }
    static void SetEnvMapLightingMult(float m) { m_EnvMapLightingMult = m; }
    static CustomEnvMapPipeMaterialData *DuplicateCustomEnvMapPipeMaterialData(CustomEnvMapPipeMaterialData **ppData);
    static RpAtomic *CustomPipeAtomicSetup(RpAtomic *pAtomic);
};

// 0x5DA640 and 0x5DA6A0, in CustomCarEnvMapPipeline.cpp's chunk: PC's D3D9 drawing of one mesh, without lighting and with
// the prelit colours. Not in Android's source, so they keep the asm's names; CCustomBuildingPipeline::CustomPipeRenderCB
// calls them
void D3D9RenderNotLit(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData);
void D3D9RenderPreLit(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData, RwUInt32 flags,
                      RwTexture *texture);
