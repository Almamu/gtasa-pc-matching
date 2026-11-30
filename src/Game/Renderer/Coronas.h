// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CEntity;

struct CFlareDefinition
{
    float Position;
    float Size;
    Int16 RedMult;
    Int16 GreenMult;
    Int16 BlueMult;
    Int16 IntensityMult;
    Int16 Sprite;
};

// 0x3c bytes: CCoronas::Init clears the Identifiers 0x3c apart
class CRegisteredCorona
{
public:
    CVector Coordinates;  // 0x0
    u_native Identifier;  // 0xc
    RwTexture *pTex;  // 0x10
    float Size;  // 0x14
    float NormalAngle;  // 0x18
    float Range;  // 0x1c
    float PullTowardsCam;  // 0x20
    float HeightAboveGround;  // 0x24
    float FadeSpeed;  // 0x28
    UInt8 Red;  // 0x2c
    UInt8 Green;  // 0x2d
    UInt8 Blue;  // 0x2e
    UInt8 Intensity;  // 0x2f
    UInt8 FadedIntensity;  // 0x30
    UInt8 RegisteredThisFrame;  // 0x31
    UInt8 FlareType;  // 0x32
    UInt8 ReflectionType;  // 0x33
    UInt8 LOSCheck : 1;  // 0x34
    UInt8 OffScreen : 1;
    UInt8 JustCreated;  // 0x35
    UInt8 NeonFade : 1;  // 0x36
    UInt8 OnlyFromBelow : 1;
    UInt8 bHasValidHeightAboveGround : 1;
    UInt8 WhiteCore : 1;
    UInt8 bIsAttachedToEntity : 1;
    CEntity *pEntityAttachedTo;  // 0x38
    void Update();
};

// libGTASA's DWARF name, from an anonymous enum inside CCoronas (a define here, as an enum constant would cost every
// including unit a symbol)
#define MAX_NUM_CORONAS 64
// The coronas' IDs are usually their owner's address; these two small ones are the sun's. The DWARF's names, from an
// anonymous enum of Coronas.h (SPECIALCORONA_NONE to SPECIALCORONA_SUNMOON)
#define SPECIALCORONA_SUNCORE 1
#define SPECIALCORONA_SUNCORONA 2

class CCoronas
{
public:
    // The DWARF's (anonymous, in the original's Coronas.h at lines 92, 94, 95, 102 and 104)
    enum
    {
        CORONATYPE_SHINYSTAR,
        CORONATYPE_HEADLIGHT,
        CORONATYPE_MOON,
        CORONATYPE_REFLECTION,
        CORONATYPE_HEADLIGHTLINE,
        CORONATYPE_HEX,
        CORONATYPE_CIRCLE,
        CORONATYPE_RING,
        CORONATYPE_STREAK,
        CORONATYPE_TORUS,
        CORONATYPE_NONE,
    };
    enum
    {
        FLARETYPE_NONE,
        FLARETYPE_SUN,
        FLARETYPE_HEADLIGHTS,
    };
    enum
    {
        LOSCHECK_OFF,
        LOSCHECK_ON,
    };
    enum
    {
        CORREFL_NONE,
        CORREFL_SIMPLE,
    };
    enum
    {
        TRAIL_OFF,
        TRAIL_ON,
    };

    // PC has one float here, where Android has LightsMult and ScreenMult: CCoronas::Update and CRegisteredCorona::Update
    // do to it what Android's do to ScreenMult, and lights.cpp and CTimeCycle::CalcColoursForPoint read it as LightsMult
    static float LightsMult;
    static float SunScreenX;
    static float SunScreenY;
    static bool SunBlockedByClouds;
    static Int32 bChangeBrightnessImmediately;
    static UInt32 MoonSize;
    static Int32 NumCoronas;
    static CRegisteredCorona aCoronas[MAX_NUM_CORONAS];
    static void Update();
    static void Render();
    static void RenderReflections();
    static void RenderOutGeometryBufferForReflections();
    static void RenderSunReflection();
    static void Init();
    static void Shutdown();
    static void RegisterCorona(u_native ID, CEntity *pAttachedToEntity, UInt8 R, UInt8 G, UInt8 B, UInt8 Intensity,
                               const CVector &Coors, float Size, float Range, UInt8 CoronaType, UInt8 FlareType,
                               UInt8 ReflType, UInt8 LOSCheck, UInt8 UsesTrails, float fNormalAngle, bool bNeonFade,
                               float ArgPullTowardsCam, bool bFullBrightAtStart, float FadeSpeed, bool bOnlyFromBelow,
                               bool bWhiteCore);
    static void RegisterCorona(u_native ID, CEntity *pAttachedToEntity, UInt8 R, UInt8 G, UInt8 B, UInt8 Intensity,
                               const CVector &Coors, float Size, float Range, RwTexture *pCoronaTex, UInt8 FlareType,
                               UInt8 ReflType, UInt8 LOSCheck, UInt8 UsesTrails, float fNormalAngle, bool bNeonFade,
                               float ArgPullTowardsCam, bool bFullBrightAtStart, float FadeSpeed, bool bOnlyFromBelow,
                               bool bWhiteCore);
    static void UpdateCoronaCoors(u_native ID, const CVector &Coors, float Range, float fNormalAngle);
    static void DoSunAndMoon();
    // libGTASA's DWARF declares this (Coronas.h:142); no libGTASA unit defines it
    static Int32 NumFreeCoronas();
};

// defined in Coronas.cpp
extern RwTexture *gpCoronaTexture[10];
