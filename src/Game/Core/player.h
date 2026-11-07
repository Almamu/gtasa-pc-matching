// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"
#include "../Animation/AnimManager.h"
#include "../Maths/Vector.h"
#include "../Maths/Vector2D.h"

class CAutomobile;
class CCopPed;
class CEntity;
class CObject;
class CPad;
class CPed;
class CPedClothesDesc;
class CPlayerPed;
class CPtrList;
class CTrain;
class CVehicle;
class CWanted;
struct RpAtomic;
struct RwTexture;

class CPlayerPedData
{
public:
    CWanted *m_pWanted;  // 0x00
    CPedClothesDesc *m_pClothes;  // 0x04
    CCopPed *m_ArrestingOfficer;  // 0x08
    CVector2D m_vecFightMovement;  // 0x0c
    float m_moveBlendRatio;  // 0x14
    float m_fSprintEnergy;  // 0x18
    float m_fSprintControlCounter;  // 0x1c
    int8 m_nChosenWeapon;  // 0x20
    uint8 m_nCarDangerCounter;  // 0x21
    int32 m_nStandStillTimer;  // 0x24
    uint32 m_nHitAnimDelayTimer;  // 0x28
    float m_fAttackButtonCounter;  // 0x2c
    class CAutomobile *m_pDangerCar;  // 0x30
    uint32 m_bStoppedMoving : 1;  // 0x34
    uint32 m_bAdrenaline : 1;
    uint32 m_bHaveTargetSelected : 1;
    uint32 m_bFreeAiming : 1;
    uint32 bCanBeDamaged : 1;
    uint32 bAllMeleeAttackPtsBlocked : 1;
    uint32 m_JustBeenSnacking : 1;
    uint32 m_bRequireHandleBreath : 1;
    uint32 m_GroupStuffDisabled : 1;
    uint32 m_GroupAlwaysFollow : 1;
    uint32 m_GroupNeverFollow : 1;
    uint32 m_bInVehicleDontAllowWeaponChange : 1;
    uint32 m_bRenderWeapon : 1;
    Int32 m_PlayerGroup;  // 0x38
    UInt32 m_AdrenalineEndTime;  // 0x3c
    UInt8 m_nDrunkenness;  // 0x40
    Bool8 m_bFadeDrunkenness;  // 0x41
    UInt8 m_nDrugLevel;  // 0x42
    UInt8 m_nScriptLimitToGangSize;  // 0x43
    float m_fBreath;  // 0x44
    AssocGroupId m_MeleeWeaponAnimReferenced;  // 0x48
    AssocGroupId m_MeleeWeaponAnimReferencedExtra;  // 0x4c
    float m_fFPSMoveHeading;  // 0x50
    float m_fLookPitch;  // 0x54
    float m_fSkateBoardSpeed;  // 0x58
    float m_fSkateBoardLean;  // 0x5c
    RpAtomic *m_pSpecialAtomic;  // 0x60
    float m_fGunSpinSpeed;  // 0x64
    float m_fGunSpinAngle;  // 0x68
    UInt32 m_LastTimeFiring;  // 0x6c
    uint32 m_nTargetBone;  // 0x70
    CVector m_vecTargetBoneOffset;  // 0x74
    UInt32 m_busFaresCollected;  // 0x80
    bool m_bPlayerSprintDisabled;  // 0x84
    bool m_bDontAllowWeaponChange;  // 0x85
    bool m_bForceInteriorLighting;  // 0x86
    UInt16 m_DPadDownPressedInMilliseconds;  // 0x88
    UInt16 m_DPadUpPressedInMilliseconds;  // 0x8a
    int8 m_wetness;  // 0x8c
    bool8 m_playersGangActive;  // 0x8d
    uint8 m_waterCoverPerc;  // 0x8e
    float m_waterHeight;  // 0x90
    uint32 m_FireHSMissilePressedTime;  // 0x94
    CEntity *m_LastHSMissileTarget;  // 0x98
    Int32 m_nModelIndexOfLastBuildingShot;  // 0x9c
    uint32 m_LastHSMissileLOSTime : 31;  // 0xa0
    uint32 m_bLastHSMissileLOS : 1;
    CPed *m_pCurrentProstitutePed;  // 0xa4
    CPed *m_pLastProstituteShagged;  // 0xa8
    CPlayerPedData();
    ~CPlayerPedData();
    void SetInitialState();
    void AllocateData();
    void DeAllocateData();
};

// 0x190 bytes: CWorld::Players[2] runs up to CWorld::ms_aSectors
class CPlayerInfo
{
public:
    CPlayerPed *pPed;  // 0x00
    CPlayerPedData PlayerPedData;  // 0x04
    CVehicle *pRemoteVehicle;  // 0xb0
    uint8 _pad0b4[0x4];  // 0xb4: not declared yet
    Int32 Score;  // 0xb8
    Int32 DisplayScore;  // 0xbc
    uint8 _pad0c0[0x1c];  // 0xc0: not declared yet
    UInt8 PlayerState;  // 0xdc
    bool bAfterRemoteVehicleExplosion;  // 0xdd
    bool bCreateRemoteVehicleExplosion;  // 0xde
    bool bFadeAfterRemoteVehicleExplosion;  // 0xdf
    UInt32 TimeOfRemoteVehicleExplosion;  // 0xe0
    UInt32 LastTimeEnergyLost;  // 0xe4
    uint8 _pad0e8[0x58];  // 0xe8: the members up to HavocCaused, not declared yet
    Int32 HavocCaused;  // 0x140
    Int16 TimeLastEaten;  // 0x144
    float CurrentChaseValue;  // 0x148
    bool DoesNotGetTired;  // 0x14c
    bool FastReload;  // 0x14d
    bool FireProof;  // 0x14e
    UInt8 MaxHealth;  // 0x14f
    UInt8 MaxArmour;  // 0x150
    bool bGetOutOfJailFree;  // 0x151
    bool bFreeHealthCare;  // 0x152
    bool bCanDoDriveBy;  // 0x153
    uint8 _pad154[0x30];  // 0x154: not declared yet
    RwTexture *m_pSkinTexture;  // 0x184
    uint8 _pad188[0x8];  // 0x188: not declared yet
    void Clear();
    void MakePlayerSafe(bool bSafeState, float ExtinguishRange);
    bool IsPlayerInRemoteMode();
    void DeletePlayerSkin();
    void CancelPlayerEnteringCars(CVehicle *pVehicle);
    bool Save();
    bool Load();
};

CVector FindPlayerCoors(Int32 Player);
const CVector &FindPlayerCentreOfWorld(Int32 Player);
const CVector &FindPlayerSpeed(Int32 Player);
CTrain *FindPlayerTrain(Int32 Player);
CVehicle *FindPlayerVehicle(Int32 Player, bool bReturnRemoteVehicle);
float FindPlayerHeading(Int32 Player);
CVector FindPlayerCentreOfWorldForMap(Int32 Player);
CPlayerPed *FindPlayerPed(Int32 Player = -1);
class CEntity *FindPlayerEntity(Int32 Player);
CWanted *FindPlayerWanted(Int32 Player);
