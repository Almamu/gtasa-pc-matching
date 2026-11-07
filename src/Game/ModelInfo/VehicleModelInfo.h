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
    uint8 _pad4d[0x5c - 0x4d];  // not declared yet
    class CVehicleStructure
    {
    public:
        CVector m_positions[15];
    };
    CVehicleStructure *m_pStructure;  // 0x5c
    uint8 _pad60[0x230 - 0x60];  // not declared yet
    // 16 here (CCarFXRenderer::RemapDirt's loop), where Android has 64
    RpMaterial *m_aDirtMaterials[16];  // 0x230

    int32 GetVehicleClass() const { return m_vehicleType; }
    // a boat's front seat is in its first position slot (the slots' names are Android's)
    const CVector &GetFrontSeatPosn()
    {
        return m_vehicleType == 5 /* VEHICLE_TYPE_BOAT */ ? m_pStructure->m_positions[0] : m_pStructure->m_positions[4];
    }
    int32 GetNumberOfDoors() { return m_numDoors; }
    const CVector &GetBackSeatPosn() { return m_pStructure->m_positions[5]; }
    RpMaterial *GetDirtMaterial(UInt32 idx) { return m_aDirtMaterials[idx]; }
};
