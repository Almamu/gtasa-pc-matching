// PC's layout, which is 0x308 bytes here and differs from Android's from m_aDirtMaterials on.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include <string.h>

#include "ClumpModelInfo.h"
#include "../Maths/Quaternion.h"
#include "../Maths/Vector.h"
#include "../Templates/Pool.h"

// The DWARF's anonymous enum (VehicleModelInfo.h:98), as Android's VehicleModelInfo.h has it
enum
{
    VEHICLE_MODINFO_FLAGS_STREAM_OUT_QUICKLY,  // streamed out again soon after a car of it is created
};

// The DWARF's VehicleType (VehicleModelInfo.h:104), where Android has it
enum VehicleType
{
    VEHICLE_TYPE_NONE = -1,
    VEHICLE_TYPE_CAR,
    VEHICLE_TYPE_MONSTERTRUCK,
    VEHICLE_TYPE_QUADBIKE,
    VEHICLE_TYPE_HELI,
    VEHICLE_TYPE_PLANE,
    VEHICLE_TYPE_BOAT,
    VEHICLE_TYPE_TRAIN,
    VEHICLE_TYPE_NOT_USED,
    VEHICLE_TYPE_FAKE_PLANE,
    VEHICLE_TYPE_BIKE,
    VEHICLE_TYPE_BMX,
    VEHICLE_TYPE_TRAILER,
};

struct UpgradePosnDesc
{
    CVector posn;
    CQuaternion quat;
    int32 parentCompId;
};

// the atomic ids of a vehicle's parts, as Android has them
enum VehicleAtomicType
{
    VEHICLE_ATOMIC_NONE,
    VEHICLE_ATOMIC_OK,
    VEHICLE_ATOMIC_DAMAGED,
    VEHICLE_ATOMIC_MASK,
    VEHICLE_ATOMIC_LEFT,
    VEHICLE_ATOMIC_RIGHT = 8,
    VEHICLE_ATOMIC_FRONT = 16,
    VEHICLE_ATOMIC_REAR = 32,
    VEHICLE_ATOMIC_ALPHA = 64,
    VEHICLE_ATOMIC_FLAT = 128,
    VEHICLE_ATOMIC_REARDOOR = 256,
    VEHICLE_ATOMIC_FRONTDOOR = 512,
    VEHICLE_ATOMIC_DONTCULL = 1024,
    VEHICLE_ATOMIC_UPGRADE = 2048,
    VEHICLE_ATOMIC_DONTRENDERALPHA = 4096,
    VEHICLE_ATOMIC_UNIQUE_MATERIALS = 8192,
    VEHICLE_ATOMIC_PIPE_NO_EXTRA_PASSES_LOD = 8192,
    VEHICLE_ATOMIC_PIPE_NO_EXTRA_PASSES = 16384,
    VEHICLE_ATOMIC_TOP = 32768,
};

// the positions of a vehicle's upgrades, as Android has them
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

struct VehicleDesc
{
    RwObjectNameIdAssocation *pAssocArray;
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

#define NUM_VEHICLE_STRUCTURES 50  // real name unknown: CVehicleStructure's pool size (Android has the literal)

// CVehicleModelInfo::m_compRules: two rules, one per 16 bits, each with up to three extras' numbers in its low
// nibbles (15: none) and its kind in the top nibble (0: no rule). Android's names, not confirmed as the original's;
// defines, as VehicleModelInfo.cpp's DWARF has no enum for them
#define COMPRULE_ONE_OF 1  // one of the listed extras
#define COMPRULE_ONE_OF_IF_RAIN 2  // the same, only while it rains (IsValidCompRule)
#define COMPRULE_ONE_OF_OR_NONE 3  // one of the listed extras or none
#define COMPRULE_ANY 4  // any of the first five extras

class CVehicle;

// real name unknown: named from what it does: a txd named after a vehicle with digits is one of its remaps (was sub_4c9360)
void AddVehicleRemapTxd(const char *pName, int32 txdIndex);
// the common vehicle textures (VehicleModelInfo.cpp)
extern RwTexDictionary *vehicleTxd;

// Each run of member functions is in libGTASA's DWARF declaration order, the order of the original's copies of the
// inline bodies (cl 13 writes them out in definition order; the virtuals keep the vtable's order)
class CVehicleModelInfo : public CClumpModelInfo
{
private:
    RpMaterial *pCustomPlateMaterial;  // 0x24
    char tabCustomPlateText[9];  // 0x28
    uint8 nCarplateDesign;  // 0x31
    char m_gameName[8];  // 0x32
    int32 m_vehicleType;  // 0x3c
public:
    float m_wheelScale;  // 0x40
    float m_wheelScaleRear;  // 0x44
private:
    int16 m_wheelId;  // 0x48
public:
    int16 m_handlingId;  // 0x4a
private:
    int8 m_numDoors;  // 0x4c
    int8 m_inList;  // 0x4d
    int8 m_flags;  // 0x4e
    int8 m_wheelUpgradeClass;  // 0x4f
    int8 m_NumTimesUsed;  // 0x50
    int16 m_freq;  // 0x52
    uint32 m_compRules;  // 0x54
    float m_steerAngle;  // 0x58

public:
    // no LOD atomics here, where Android has an array of them after m_pXtraAtomic
    class CVehicleStructure
    {
    public:
        CVector m_positions[15];  // 0x0
        UpgradePosnDesc m_upgrades[18];  // 0xb4
        RpAtomic *m_pXtraAtomic[6];  // 0x2f4
        int8 m_numXtraAtomics;  // 0x30c
        uint32 m_nFlagDamageModelsAvailable;  // 0x310
        static CPool<CVehicleModelInfo::CVehicleStructure, CVehicleModelInfo::CVehicleStructure> *m_pInfoPool;
        CVehicleStructure();
        ~CVehicleStructure();
        static void *operator new(size_t nSize) { return m_pInfoPool->New(); }
        static void operator delete(void *pVoid) { m_pInfoPool->Delete((CVehicleModelInfo::CVehicleStructure *)pVoid); }
    };

private:
    CVehicleStructure *m_pStructure;  // 0x5c
    RpMaterial *m_firstColour[49];  // 0x60
    RpMaterial *m_secondColour[33];  // 0x124
    RpMaterial *m_thirdColour[17];  // 0x1a8
    RpMaterial *m_fourthColour[17];  // 0x1ec
    // 32 here by what's left for it, where Android has 64. CCarFXRenderer::RemapDirt's loop goes through 16 of them
    RpMaterial *m_aDirtMaterials[32];  // 0x230
    uint8 m_possibleColours[4][8];  // 0x2b0
    uint8 m_numPossibleColours;  // 0x2d0
    uint8 m_lastColUsed;  // 0x2d1
    uint8 m_lastCol[4];  // 0x2d2
    int16 m_upgradeModels[18];  // 0x2d6
    // texture dictionary slots here, where Android has the textures' names
    int16 m_remaps[4];  // 0x2fa
    // the name of the animation file, until ConvertAnimFileIndex swaps it for the animation block's index, as in CClumpModelInfo
    char *m_animFileIndex;  // 0x304

    static RwRGBA ms_vehicleColourTable[128];
    static VehicleDesc ms_vehicleDescs[];
    static RwTexture *ms_pLightsTexture;
    static RwTexture *ms_pLightsOnTexture;
    static int16 ms_numWheelUpgrades[4];
    static int16 ms_upgradeWheels[4][15];
    static uint8 ms_currentCol[4];
    static RwTexture *ms_pRemapTexture;
    static int8 ms_compsUsed[2];
    static int8 ms_compsToUse[2];
public:
    // ms_lightsOn's indices: the DWARF's anonymous enum in the class (VehicleModelInfo.h:274)
    enum
    {
        FRONT_LEFT_LIGHT,
        FRONT_RIGHT_LIGHT,
        REAR_LEFT_LIGHT,
        REAR_RIGHT_LIGHT,
    };
private:
    static bool ms_lightsOn[4];
public:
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

    // pCustomPlateMaterial, nCarplateDesign and ms_linkedUpgrades are private in libGTASA's DWARF, which has no friend
    // records. CVehicle's plate and upgrade functions read them directly, and Android's VehicleModelInfo.h makes
    // CVehicle a friend. ms_linkedUpgrades stays public: CRunningScript's ProcessCommands1700To1799 reads it too, and
    // Android's other friend here, `friend class CRunningScript;`, is a name more in every unit reading this header
    // (+1 on Stats.cpp's keys, which have no room)
    friend class CVehicle;
    static CLinkedUpgradeList ms_linkedUpgrades;

    CVehicleModelInfo();
    static void SetupCommonData();
    static void ShutdownLightTexture();
    virtual void Init()
    {
        CClumpModelInfo::Init();
        m_vehicleType = -1;
        m_wheelId = -1;
        m_steerAngle = 999.99f;
    }
    virtual uint8 GetModelType()
    {
        return MI_TYPE_VEHICLE;
    }
    virtual void SetClump(RpClump *pClump);
    virtual void DeleteRwObject();
    virtual RwObject *CreateInstance();
    static void LoadVehicleColours();
    static void LoadVehicleUpgrades();
    using CClumpModelInfo::CreateInstance;
    virtual void SetAnimFile(const char *pName);
    virtual void ConvertAnimFileIndex();
    virtual int32 GetAnimFileIndex()
    {
        return (int32)m_animFileIndex;
    }
    int32 GetVehicleClass() const { return m_vehicleType; }
    void GetWheelPosn(int32 num, CVector &posn, bool bSkipTransforms);
    // libGTASA's DWARF declares it here (VehicleModelInfo.h:343, between :342 and :345); Automobile.cpp's copies run
    // GetWheelScale 6a06f0, GetWheelModelId 6a0710
    float GetWheelScale(bool bFrontWheel) { return bFrontWheel ? m_wheelScale : m_wheelScaleRear; }
    int32 GetWheelModelId() { return m_wheelId; }
    bool GetOriginalCompPosition(CVector &posn, int32 nId);
    int32 GetNumberOfDoors() { return m_numDoors; }
    void SetNumberOfDoors(const int32 numDoors) { m_numDoors = numDoors; }
    const CVector &GetPosnOnVehicle(VehiclePartPosn posn) { return m_pStructure->m_positions[posn]; }
    // a boat's front seat is in its first position slot (the slots' names are Android's). An if and two returns, where
    // Android has a ?:, as CWeapon::FireInstantHitFromCar's `seat.y + box.y` loads the box first only this way
    const CVector &GetFrontSeatPosn()
    {
        if (m_vehicleType == 5 /* VEHICLE_TYPE_BOAT */)
            return m_pStructure->m_positions[VEHICLE_HEADLIGHTS_POSN];
        return m_pStructure->m_positions[VEHICLE_FRONTSEAT_POSN];
    }
    const CVector &GetBackSeatPosn() { return m_pStructure->m_positions[VEHICLE_BACKSEAT_POSN]; }

    int32 GetHandlingId() const { return m_handlingId; }
    int32 ChooseComponent();
    int32 ChooseSecondComponent();
    static int32 GetMaximumNumberOfPassengersFromNumberOfDoors(int32 model_index);
    static void DeleteVehicleColourTextures();
    static RwRGBA &GetVehicleColour(int32 col) { return ms_vehicleColourTable[col]; }
    void FindEditableMaterialList();
    void SetVehicleColour(uint8 col1, uint8 col2, uint8 col3, uint8 col4);
    uint8 GetNumPossibleColours() { return m_numPossibleColours; }
    void ChooseVehicleColour(uint8 &col1, uint8 &col2, uint8 &col3, uint8 &col4, int32 inc);
    // libGTASA's DWARF declares these two (VehicleModelInfo.h:389, 394), as Android's VehicleModelInfo.h does, and no
    // unit of libGTASA defines them; they pay for the count-fragile units' header moves (#3499)
    void AvoidSameVehicleColour(UInt8 *, UInt8 *, UInt8 *, UInt8 *);
    static void UpdateVehicleColour(RpClump *, CVehicleModelInfo *);
    void DisableEnvMap();
    void SetEnvMapCoeff(float coeff);
    RpMaterial *GetDirtMaterial(UInt32 idx) { return m_aDirtMaterials[idx]; }
    int32 GetNumRemaps();
    void AddRemap(int16 txdIndex);
    int32 GetRemapTxdIndex(int16 index) { return m_remaps[index]; }
    // GetVehicleColour, SetRemapTexture and GetComponentsUsed come in Android's and the DWARF's order (:374, :413, :424):
    // they touch the statics first, and VehicleModelInfo.cpp's .bss has those statics in the reverse of that order
    static void SetRemapTexture(RwTexture *pRemap) { ms_pRemapTexture = pRemap; }
    static void LoadEnvironmentMaps();
    void SetRenderPipelines();
    void SetCarCustomPlate();
    static void ShutdownEnvironmentMaps();
    static RpAtomic *SetRenderPipelinesCB(RpAtomic *pAtomic, void *pData);
    // SetComponentsToUse at libGTASA's DWARF place (VehicleModelInfo.h:423, ahead of :424); garages.cpp's copies run
    // GetHandlingId 447080, GetVehicleColour 447090, SetComponentsToUse 4470a0
    static void SetComponentsToUse(int8 comp1, int8 comp2)
    {
        ms_compsToUse[0] = comp1;
        ms_compsToUse[1] = comp2;
    }
    static void GetComponentsUsed(int8 &comp1, int8 &comp2)
    {
        comp1 = ms_compsUsed[0];
        comp2 = ms_compsUsed[1];
    }
    bool IsUpgradeAvailable(VehicleUpgradePosn upgrade);
    UpgradePosnDesc &GetUpgradeDescriptor(VehicleUpgradePosn upgrade) { return m_pStructure->m_upgrades[upgrade]; }
    int32 GetVehicleUpgrade(int32 index) { return m_upgradeModels[index]; }
    static void AddWheelUpgrade(int32 wheelClass, int32 model);
    static int32 GetNumWheelUpgrades(int32 wheelClass);
    static int32 GetWheelUpgrade(int32 wheelClass, int32 index);
    int32 GetWheelUpgradeClass() { return m_wheelUpgradeClass; }
    static RwObject *SetAtomicFlagCB(RwObject *pObj, void *pData);
    static RwObject *ClearAtomicFlagCB(RwObject *pObj, void *pData);
    static RpAtomic *HideAllComponentsAtomicCB(RpAtomic *pAtomic, void *pData);
    static void UseCommonVehicleTexDicationary();
    static void StopUsingCommonVehicleTexDicationary();
    static void SetupLightFlags(CVehicle *pVehicle);
    void SetCustomCarPlateText(char *pText);
    char *GetCustomCarPlateText();
    // ahead of SetCustomCarPlateDesign, where libGTASA's DWARF declares it after GetCustomCarPlateDesign (:299):
    // script10.cpp's copies run CustomCarPlatingAvailable 46a540, SetCustomCarPlateDesign 46a550
    bool8 CustomCarPlatingAvailable() { return pCustomPlateMaterial != NULL; }
    void SetCustomCarPlateDesign(uint8 carplateDesign) { nCarplateDesign = carplateDesign; }
    uint8 GetCustomCarPlateDesign() { return nCarplateDesign; }
    static RpMaterial *HasAlphaMaterialCB(RpMaterial *pMaterial, void *pData);
    static void SetEditableMaterials(RpClump *pClump);
    static RpAtomic *SetEditableMaterialsCB(RpAtomic *pAtomic, void *pData);
    void SetAtomicRenderCallbacks();
    void SetVehicleComponentFlags(RwFrame *pFrame, uint32 flags);
    // libGTASA's DWARF declares this (VehicleModelInfo.h:482 private); no libGTASA unit defines it
private:
    void SetVehicleComponentFlags();
public:
    void SetGameName(const char *pName) { strncpy(m_gameName, pName, 8); }
    const char *GetGameName() { return m_gameName; }
    void SetVehicleClass(int32 type) { m_vehicleType = type; }
    void SetWheels(int32 id, float scale, float scaleRear)
    {
        m_wheelId = id;
        m_wheelScale = scale;
        m_wheelScaleRear = scaleRear;
    }
    void SetBikeVars(int32 nAngle, float scale, float scaleRear)
    {
        m_steerAngle = nAngle;
        m_wheelScale = scale;
        m_wheelScaleRear = scaleRear;
    }
    float GetSteerAngle() { return m_steerAngle; }
    void SetHandlingId(int32 id) { m_handlingId = id; }
    void SetVehicleList(int32 id) { m_inList = id; }
    int32 GetVehicleList() { return m_inList; }
    void SetVehicleFreq(int32 freq) { m_freq = freq; }
    int32 GetVehicleFreq() { return m_freq; }
    void SetFlags(int32 flags) { m_flags = flags; }
    // Android's declarations (VehicleModelInfo.h:298), with no body there either
    void SetFlag(int32);
    void ClearFlag(int32);
    bool GetFlag(int32 flag) { return (m_flags & (1 << flag)) ? true : false; }
    void SetComponentRulesMask(uint32 rules) { m_compRules = rules; }
    // GetClump is CClumpModelInfo's only, as in Android and the DWARF (4c73a0 is its copy, in this unit's range)
    bool IsCompDamageModelAvailable(uint32 nCompIndex)
    {
        return m_pStructure->m_nFlagDamageModelsAvailable & (1 << nCompIndex);
    }
    void SetVehicleUpgrade(int32 index, int32 modelId) { m_upgradeModels[index] = modelId; }
    static const CLinkedUpgradeList &GetLinkedUpgradeList() { return ms_linkedUpgrades; }
    void SetWheelUpgradeClass(int8 wheelClass) { m_wheelUpgradeClass = wheelClass; }
    RpMaterial *GetCustomPlateMaterial() { return pCustomPlateMaterial; }
    Int32 GetNumTimesUsed() { return m_NumTimesUsed; }
    void ResetNumTimesUsed() { m_NumTimesUsed = 0; }
    void IncreaseNumTimesUsed() { m_NumTimesUsed = MIN(m_NumTimesUsed + 1, 120); }
    void PreprocessHierarchy();
    void ReduceMaterialsInVehicle();
    static void ResetEditableMaterials(RpClump *pClump);
    static RwFrame *CollapseFramesCB(RwFrame *pFrame, void *pData);
    static RwObject *MoveObjectsCB(RwObject *pObj, void *pData);
    static RpAtomic *SetAtomicRendererCB(RpAtomic *pAtomic, void *pData);
    static RpAtomic *SetAtomicRendererCB_RealHeli(RpAtomic *pAtomic, void *pData);
    static RpAtomic *SetAtomicRendererCB_Heli(RpAtomic *pAtomic, void *pData);
    static RpAtomic *SetAtomicRendererCB_Boat(RpAtomic *pAtomic, void *pData);
    static RpAtomic *SetAtomicRendererCB_Train(RpAtomic *pAtomic, void *pData);
    static RpAtomic *SetAtomicRendererCB_BigVehicle(RpAtomic *pAtomic, void *pData);
    static RpAtomic *HideDamagedAtomicCB(RpAtomic *pAtomic, void *pData);
    static RpMaterial *SetEditableMaterialsCB(RpMaterial *pMat, void *pData);
    static RpMaterial *SetEnvironmentMapCB(RpMaterial *pMaterial, void *pData);
    static RpAtomic *SetEnvironmentMapAtomicCB(RpAtomic *pAtomic, void *pData);
    static RpMaterial *GetMatFXEffectMaterialCB(RpMaterial *pMaterial, void *pData);
    static RpAtomic *SetEnvMapCoeffAtomicCB(RpAtomic *pAtomic, void *pData);
    static RpMaterial *SetEnvMapCoeffCB(RpMaterial *pMaterial, void *pData);
    static RwTexture *FindTextureCB(const char *pTexname);
};
