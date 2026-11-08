#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "ClumpModelInfo.h"

// 0x28 bytes
class CWeaponModelInfo : public CClumpModelInfo
{
    int32 m_weaponInfo;  // 0x24
public:
    CWeaponModelInfo() {}
    virtual void Init();
    virtual uint8 GetModelType() { return MI_TYPE_WEAPON; }
    virtual void SetClump(RpClump *pClump);
    void SetWeaponInfo(int32 weapon) { m_weaponInfo = weapon; }
    int32 GetWeaponInfo() { return m_weaponInfo; }
};
