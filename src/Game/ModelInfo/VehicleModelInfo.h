// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rpworld.h>

#include "BaseModelInfo.h"

class CVehicleModelInfo : public CBaseModelInfo
{
public:
    uint8 _pad20[0x3c - sizeof(CBaseModelInfo)];  // not declared yet
    int32 m_vehicleType;  // 0x3c
    uint8 _pad40[0x4c - 0x40];  // not declared yet
    int8 m_numDoors;  // 0x4c
    uint8 _pad4d[0x230 - 0x4d];  // not declared yet
    // 16 here (CCarFXRenderer::RemapDirt's loop), where Android has 64
    RpMaterial *m_aDirtMaterials[16];  // 0x230

    int32 GetVehicleClass() const { return m_vehicleType; }
    RpMaterial *GetDirtMaterial(UInt32 idx) { return m_aDirtMaterials[idx]; }
    void SetNumberOfDoors(const int32 numDoors) { m_numDoors = numDoors; }
    static void UseCommonVehicleTexDicationary();
    static void StopUsingCommonVehicleTexDicationary();
};
