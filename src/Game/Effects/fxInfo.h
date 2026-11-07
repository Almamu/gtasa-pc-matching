// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

#include "../Core/dma.h"

#define FX_INFO_HEATHAZE_DATA 0x4008
#define FX_INFO_FLAT_DATA 0x4020

class FxInfo_c;

typedef struct
{
    float count;
    float radius;
    RwV3d sizeMin;
    RwV3d sizeMax;
    RwV2d speed;
    RwV3d dir;
    RwV2d angle;
    RwV2d life;
    RwV3d pos;
    float rot[2];
    float weather[4];
} EmissionInfo_t;

typedef struct
{
    RwV3d pos;
    RwV3d vel;
    float rot[4];
    bool8 hasFloatInfo;
    bool8 hasUnderwaterInfo;
} MovementInfo_t;

typedef struct
{
    RwRGBA colour;
    RwRGBA colour2;
    int32 colId;
    RwV2d size;
    RwV2d sizeBias;
    RwV4d spriteRect;
    int32 trailId;
    float trailTime;
    bool8 hasAnimTextures;
    int8 currTexId;
    bool8 hasHeatHaze;
    bool8 isSelfLit;
    RwMatrix flatMat;
    bool8 isFlat;
    bool8 hasDir;
    bool8 useVel;
    int8 smokeType;
    RwV3d dirVec;
    float smokeRed;
    float smokeGreen;
    float smokeBlue;
    float smokeAlpha;
    float smokeBright;
    float smokeSize;
    float smokeTime;
} RenderInfo_t;

class FxInfo_c
{
    // FxEmitterBP_c::IsFxInfoPresent picks the infos by type
    friend class FxEmitterBP_c;

protected:
    uint16 m_type;
    bool8 m_timeModeParticle;
    virtual ~FxInfo_c() = 0;
    virtual void Load(int32, int32) = 0;
    virtual void GetValue(float, float, float, float, bool8, void *) = 0;
};

class FxInfoManager_c
{
    // FxEmitterBP_c::IsFxInfoPresent walks the infos
    friend class FxEmitterBP_c;

    int32 m_numFxInfos;
    FxInfo_c **m_fxInfoPtrs;
    int8 m_movementOffset;
    int8 m_renderOffset;
public:
    ~FxInfoManager_c();
    void Load(int32 fileId, int32 version);
    void ProcessEmissionInfo(float st, float dt, float len, bool8 useConst, EmissionInfo_t *emissionInfo);
    void ProcessMovementInfo(float st, float pt, float dt, float len, bool8 useConst, MovementInfo_t *movementInfo);
    void ProcessRenderInfo(float st, float pt, float dt, float len, bool8 useConst, RenderInfo_t *renderInfo);
};
