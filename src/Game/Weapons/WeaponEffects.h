// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

#include "../Core/dma.h"
#include "../Maths/Vector.h"

// from the DWARF (Weapons/WeaponEffects.h:23): CWeaponEffects::m_type, the crosshair's kind (on foot, or a
// flying vehicle's lock-on)
enum
{
    TARGET_STANDARD,
    TARGET_FLIGHT,
};

class CWeaponEffects
{
public:
    bool m_bRender;
    uint32 clearTargetTimer;
    CVector m_vecTargetPos;
    uint8 m_red;
    uint8 m_green;
    uint8 m_blue;
    uint8 m_alpha;
    float m_fScale;
    float m_fRotate;
    float m_fRadius;
    float m_bLockedOn;
    uint8 m_type;
    CWeaponEffects();
    ~CWeaponEffects();
    static void Init();
    static void Shutdown();
    static bool8 IsLockedOn(int32 Index);
    static void MarkTarget(int32 Index, CVector vecTargetPos, uint8 red, uint8 green, uint8 blue, uint8 alpha,
                           float fScale, uint8 type);
    static void ClearCrossHair(int32 Index);
    static void ClearCrossHairs();
    static void ClearCrossHairImmediately(int32 Index);
    static void ClearCrossHairsImmediately();
    static void DrawCrossHair(uint32, float);
#ifdef NONMATCHING
    // only the draft in WeaponEffects.cpp defines it
    static void Render();
#endif
};

extern CWeaponEffects gCrossHair[2];
