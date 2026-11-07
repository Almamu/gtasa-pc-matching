// Partial: declarations are added as decompiled units need them.
#pragma once

#include "ClumpModelInfo.h"

// Android's CWeaponModelInfo, with only what's used yet: the weapon type at 0x24 (CPickups::WeaponForModel)
class CWeaponModelInfo : public CClumpModelInfo
{
    int32 m_weaponInfo;  // 0x24

public:
    int32 GetWeaponInfo() const { return m_weaponInfo; }
};
