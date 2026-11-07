// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rpworld.h>

#include "BaseModelInfo.h"

enum VehiclePartPosn
{
    VEHICLE_HEADLIGHTS_POSN,
    VEHICLE_TAILLIGHTS_POSN,
    VEHICLE_HEADLIGHTS2_POSN,
    VEHICLE_TAILLIGHTS2_POSN,
    VEHICLE_FRONTSEAT_POSN,
    VEHICLE_BACKSEAT_POSN,
    VEHICLE_EXHAUST_POSN,
    VEHICLE_ENGINE_POSN,
    VEHICLE_PETROLCAP_POSN,
    VEHICLE_HOOKUP_POSN,
    VEHICLE_PEDARM_POSN,
    VEHICLE_MISC_C_POSN,
    VEHICLE_MISC_D_POSN,
    VEHICLE_MISC_A_POSN,
    VEHICLE_MISC_B_POSN,
    VEHICLE_MAX_POSNS,
};

class CVehicleModelInfo : public CBaseModelInfo
{
public:
    uint8 _pad20[0x3c - sizeof(CBaseModelInfo)];  // not declared yet
    int32 m_vehicleType;  // 0x3c
    float m_wheelScale;  // 0x40
    float m_wheelScaleRear;  // 0x44
    int16 m_wheelId;  // 0x48
    int16 m_handlingId;  // 0x4a
    uint8 _pad4c[0x5c - 0x4c];  // not declared yet
    class CVehicleStructure
    {
    public:
        CVector m_positions[15];
    };
    CVehicleStructure *m_pStructure;  // 0x5c
    uint8 _pad60[0x230 - 0x60];  // not declared yet
    // 16 here (CCarFXRenderer::RemapDirt's loop), where Android has 64
    RpMaterial *m_aDirtMaterials[16];  // 0x230

    int16 GetHandlingId() const { return m_handlingId; }
    static RpAtomic *HideAllComponentsAtomicCB(RpAtomic *pAtomic, void *pData);
    int32 GetVehicleClass() const { return m_vehicleType; }
    RpMaterial *GetDirtMaterial(UInt32 idx) { return m_aDirtMaterials[idx]; }
    void GetWheelPosn(int32 num, CVector &posn, bool bSkipTransforms);
    const CVector &GetPosnOnVehicle(VehiclePartPosn posn) { return m_pStructure->m_positions[posn]; }
};
