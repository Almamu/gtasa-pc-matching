// Partial: declarations are added as decompiled units need them.
#pragma once

#include "WeaponInfo.h"
#include "../Core/dma.h"
#include "../ModelInfo/PedModelInfo.h"

class CEntity;
class CPed;

enum eWeaponState
{
    WEAPONSTATE_READY,
};

// 0x1c bytes, CPed's constructor builds its 13 m_WeaponSlots with that stride
class CWeapon
{
public:
    eWeaponType m_eWeaponType;  // 0x00
    eWeaponState m_eState;  // 0x04
    int32 m_nAmmoInClip;  // 0x08
    int32 m_nAmmoTotal;  // 0x0c
    uint8 _pad10[0xc];  // 0x10: m_nTimer to m_pWeaponFxSys, not declared yet
    void Update(CPed *pOwnerPed);
    eWeaponType GetWeaponType() const { return m_eWeaponType; }
    static void InitialiseWeapons();
    static void ShutdownWeapons();
    static void UpdateWeapons();
    static bool8 GenerateDamageEvent(CPed *pHitPed, CEntity *pEntity, eWeaponType WeaponType, Int32 WeaponDamage,
                                     ePedPieceTypes PieceType, Int32 dir);
    static float EvaluateTargetForHeatSeekingMissile(CEntity *pPotentialTarget, CVector &vOrigin,
                                                     CVector &vAimingVector, float fTolerance, bool bPlanesPriority,
                                                     CEntity *pPreferredExistingTarget);
};
