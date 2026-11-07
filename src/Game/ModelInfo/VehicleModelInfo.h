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
    VEH_UPGRADE_BONNET,
    VEH_UPGRADE_BONNET_LEFT,
    VEH_UPGRADE_BONNET_RIGHT,
    VEH_UPGRADE_BONNET_DAMAGED,
    VEH_UPGRADE_BONNET_LEFT_DAMAGED,
    VEH_UPGRADE_BONNET_RIGHT_DAMAGED,
    VEH_UPGRADE_SPOILER,
    VEH_UPGRADE_SPOILER_DAMAGED,
    VEH_UPGRADE_WING_LEFT,
    VEH_UPGRADE_WING_RIGHT,
    VEH_UPGRADE_FRONTBULLBAR,
    VEH_UPGRADE_BACKBULLBAR,
    VEH_UPGRADE_FRONTLIGHTS,
    VEH_UPGRADE_FRONTLIGHTS_DAMAGED,
    VEH_UPGRADE_ROOF,
    VEH_UPGRADE_NITRO,
    VEH_UPGRADE_HYDRAULICS,
    VEH_UPGRADE_STEREO,
    VEH_UPGRADE_MAX,
};

// the flags of a vehicle's atomics, in CVisibilityPlugins' atomic id
enum
{
    VEHICLE_ATOMIC_NONE,
    VEHICLE_ATOMIC_OK,
    VEHICLE_ATOMIC_DAMAGED,
    VEHICLE_ATOMIC_MASK,
    VEHICLE_ATOMIC_ALPHA = 64,
    VEHICLE_ATOMIC_DONTCULL = 1024,
    VEHICLE_ATOMIC_UPGRADE = 2048,
    VEHICLE_ATOMIC_DONTRENDERALPHA = 4096,
};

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
    class CVehicleStructure
    {
    public:
        CVector m_positions[15];
        UpgradePosnDesc m_upgrades[18];
        RpAtomic *m_pXtraAtomic[6];  // 0x2f4
        int8 m_numXtraAtomics;  // 0x30c
        uint32 m_nFlagDamageModelsAvailable;  // 0x310
    };

    uint8 _pad20[0x24 - sizeof(CBaseModelInfo)];  // not declared yet
    RpMaterial *pCustomPlateMaterial;  // 0x24
    RpMaterial *GetCustomPlateMaterial() { return pCustomPlateMaterial; }
    uint8 _pad28[0x31 - 0x28];  // not declared yet
    uint8 nCarplateDesign;  // 0x31
    char m_gameName[0x3c - 0x32];  // 0x32
    const char *GetGameName() { return m_gameName; }
    int32 m_vehicleType;  // 0x3c
    float GetSteerAngle() { return m_steerAngle; }
    float m_wheelScale;  // 0x40
    float m_wheelScaleRear;  // 0x44
    int16 m_wheelId;  // 0x48
    int16 m_handlingId;  // 0x4a
    int8 m_numDoors;  // 0x4c
    uint8 _pad4d[0x4e - 0x4d];  // not declared yet
    int8 m_flags;  // 0x4e
    int8 m_wheelUpgradeClass;  // 0x4f
    Int8 m_NumTimesUsed;  // 0x50
    uint8 _pad51[0x58 - 0x51];  // not declared yet
    float m_steerAngle;  // 0x58
    CVehicleStructure *m_pStructure;  // 0x5c
    uint8 _pad60[0x230 - 0x60];  // not declared yet
    static RwRGBA ms_vehicleColourTable[128];
    class CLinkedUpgradeList
    {
    public:
        int16 m_model1[30];
        int16 m_model2[30];
        int32 m_number;
        CLinkedUpgradeList() { m_number = 0; }
        void AddUpgradeLink(int16 m1, int16 m2);
        int16 FindOtherUpgrade(int16 modelId) const;
    };
    static CVehicleModelInfo::CLinkedUpgradeList ms_linkedUpgrades;
    // 16 here (CCarFXRenderer::RemapDirt's loop), where Android has 64
    RpMaterial *m_aDirtMaterials[16];  // 0x230
    uint8 _pad270[0x2d6 - 0x270];  // not declared yet
    int16 m_upgradeModels[18];  // 0x2d6

    bool GetFlag(int32 flag) { return (m_flags & (1 << flag)) != 0; }
    void ResetNumTimesUsed() { m_NumTimesUsed = 0; }
    int16 GetHandlingId() const { return m_handlingId; }
    void ChooseVehicleColour(uint8 &col1, uint8 &col2, uint8 &col3, uint8 &col4, int32 inc);
    void SetVehicleColour(uint8 col1, uint8 col2, uint8 col3, uint8 col4);
    static RpAtomic *HideAllComponentsAtomicCB(RpAtomic *pAtomic, void *pData);
    static RpAtomic *SetRenderPipelinesCB(RpAtomic *pAtomic, void *pData);
    static RwObject *SetAtomicFlagCB(RwObject *pObj, void *pData);
    static RwObject *ClearAtomicFlagCB(RwObject *pObj, void *pData);
    static RpMaterial *HasAlphaMaterialCB(RpMaterial *pMaterial, void *pData);
    RpClump *GetClump() { return (RpClump *)m_pRwObject; }
    int32 GetVehicleClass() const { return m_vehicleType; }
    UpgradePosnDesc &GetUpgradeDescriptor(VehicleUpgradePosn upgrade) { return m_pStructure->m_upgrades[upgrade]; }
    int32 GetVehicleUpgrade(int32 index) { return m_upgradeModels[index]; }
    static int32 GetNumWheelUpgrades(int32 wheelClass);
    static int32 GetWheelUpgrade(int32 wheelClass, int32 index);
    int32 GetWheelUpgradeClass() { return m_wheelUpgradeClass; }
    // a boat's front seat is in its first position slot (the slots' names are Android's)
    const CVector &GetFrontSeatPosn()
    {
        return m_vehicleType == 5 /* VEHICLE_TYPE_BOAT */ ? m_pStructure->m_positions[0] : m_pStructure->m_positions[4];
    }
    int32 GetNumberOfDoors() { return m_numDoors; }
    bool IsCompDamageModelAvailable(uint32 nCompIndex)
    {
        return (m_pStructure->m_nFlagDamageModelsAvailable & (1 << nCompIndex)) != 0;
    }
    float GetWheelScale(bool bFrontWheel) { return bFrontWheel ? m_wheelScale : m_wheelScaleRear; }
    const CVector &GetBackSeatPosn() { return m_pStructure->m_positions[5]; }
    RpMaterial *GetDirtMaterial(UInt32 idx) { return m_aDirtMaterials[idx]; }
    void GetWheelPosn(int32 num, CVector &posn, bool bSkipTransforms);
    const CVector &GetPosnOnVehicle(VehiclePartPosn posn) { return m_pStructure->m_positions[posn]; }
    void SetNumberOfDoors(const int32 numDoors) { m_numDoors = numDoors; }
    static void UseCommonVehicleTexDicationary();
    static void StopUsingCommonVehicleTexDicationary();
};
