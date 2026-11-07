// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rpworld.h>

#include "BaseModelInfo.h"
#include "../Maths/Quaternion.h"
#include "../Maths/Vector.h"

struct UpgradePosnDesc
{
    CVector posn;
    CQuaternion quat;
    int32 parentCompId;
};

// the positions of a vehicle's upgrades, as Android has them up to the last one used
enum VehicleUpgradePosn
{
    UPGRADE_FIRST,  // not declared yet
};

class CVehicleModelInfo : public CBaseModelInfo
{
public:
    class CVehicleStructure
    {
    public:
        CVector m_positions[15];
        UpgradePosnDesc m_upgrades[18];
    };

    uint8 _pad20[0x3c - sizeof(CBaseModelInfo)];  // not declared yet
    int32 m_vehicleType;  // 0x3c
    uint8 _pad40[0x4f - 0x40];  // not declared yet
    int8 m_wheelUpgradeClass;  // 0x4f
    uint8 _pad50[0x5c - 0x50];  // not declared yet
    CVehicleStructure *m_pStructure;  // 0x5c
    uint8 _pad60[0x230 - 0x60];  // not declared yet
    // 16 here (CCarFXRenderer::RemapDirt's loop), where Android has 64
    RpMaterial *m_aDirtMaterials[16];  // 0x230
    uint8 _pad270[0x2d6 - 0x270];  // not declared yet
    int16 m_upgradeModels[18];  // 0x2d6

    int32 GetVehicleClass() const { return m_vehicleType; }
    UpgradePosnDesc &GetUpgradeDescriptor(VehicleUpgradePosn upgrade) { return m_pStructure->m_upgrades[upgrade]; }
    int32 GetVehicleUpgrade(int32 index) { return m_upgradeModels[index]; }
    static int32 GetNumWheelUpgrades(int32 wheelClass);
    static int32 GetWheelUpgrade(int32 wheelClass, int32 index);
    int32 GetWheelUpgradeClass() { return m_wheelUpgradeClass; }
    RpMaterial *GetDirtMaterial(UInt32 idx) { return m_aDirtMaterials[idx]; }
};
