// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CPed;

// 0x1c bytes, CPed's constructor builds its 13 m_WeaponSlots with that stride
class CWeapon
{
public:
    uint8 _pad00[0x1c];  // 0x00: m_eWeaponType to m_pWeaponFxSys, not declared yet
    void Update(CPed *pOwnerPed);
};
