// Partial: declarations are added as decompiled units need them.
#pragma once

#include "WeaponInfo.h"
#include "../Core/dma.h"
#include "../ModelInfo/PedModelInfo.h"

class CEntity;
class CPed;

// 0x1c bytes, CPed's constructor builds its 13 m_WeaponSlots with that stride
class CWeapon
{
public:
    uint8 _pad00[0x1c];  // 0x00: m_eWeaponType to m_pWeaponFxSys, not declared yet
    void Update(CPed *pOwnerPed);
    static bool8 GenerateDamageEvent(CPed *pHitPed, CEntity *pEntity, eWeaponType WeaponType, Int32 WeaponDamage,
                                     ePedPieceTypes PieceType, Int32 dir);
};
