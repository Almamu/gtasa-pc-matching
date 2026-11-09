// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../Maths/matrix.h"
#include "../Weapons/Weapon.h"

class CPlayerInfo;

class CPlayerInfoSaveStructure
{
public:
    Int32 m_Score;
    UInt16 m_CarDensityForCurrentZone;
    UInt8 m_PlayerState;
    float m_RoadDensityAroundPlayer;
    Int32 m_DisplayScore;
    UInt8 m_TimeLastEaten;
    Int32 m_CollectablesPickedUp;
    Int32 m_TotalNumCollectables;
    bool m_DoesNotGetTired;
    bool m_FastReload;
    bool m_FireProof;
    UInt8 m_MaxHealth;
    UInt8 m_MaxArmour;
    bool m_bGetOutOfJailFree;
    bool m_bFreeHealthCare;
    bool m_bCanDoDriveBy;
    UInt8 m_nBustedAudioStatus;
    UInt16 m_nLastBustMessageNumber;
    void Construct(CPlayerInfo *pPlayerInfo);
    void Extract(CPlayerInfo *pPlayerInfo);
};

// 0x58 bytes: PC's ends after the territory percentage and one more float, where Android's goes on to the difficulty
// and the training mission
class CGangWarsSaveStructure
{
    bool m_bGangWarsActive;
    Int32 m_State;
    UInt32 m_TimeStarted;
    Int32 m_ZoneInfoToFightOver;
    Int32 m_ZoneToFightOver;
    CVector m_CoorsOfPlayerAtStartOfWar;
    Int32 m_Gang1;
    Int32 m_Gang2;
    Int32 m_WarFerocity;
    UInt32 m_LastTimeInArea;
    Int32 m_State2;
    float m_TimeTillNextAttack;
    CVector m_PointOfAttack;
    Int32 m_FightTimer;
    Int32 m_RadarBlip;
    bool m_bPlayerIsCloseby;
    float m_TerritoryUnderControlPercentage;
    float m_f54;  // 0x54: CGangWars::Difficulty, absent from Android's save structure
public:
    void Construct();
    void Extract();
};

class CObject;

// 0x30 bytes (CObject::Save writes it with that size)
class CObjectSaveStructure
{
    uint8 _pad00[0x30];  // 0x00: not declared yet
public:
    void Construct(CObject *pObject);
    void Extract(CObject *pObject);
};

class CVehicle;

// 0x68 bytes (CVehicle::Save writes it with that size). PC's is smaller than Android's field list, so only its matrix
// is declared yet
class CVehicleSaveStructure
{
public:
    CMatrix m_Matrix;  // 0x00
private:
    uint8 _pad48[0x68 - 0x48];  // 0x48: not declared yet

public:
    void Construct(CVehicle *pVehicle);
    void Extract(CVehicle *pVehicle);
};

class CPed;

// 0x18c bytes (CPed::Save writes it with that size). Only its weapons are declared yet: PC's has 0x14 bytes before
// them, where Android's has 0x1c
class CPedSaveStructure
{
private:
    uint8 _pad00[0x14];  // 0x00: not declared yet

public:
    CWeapon m_WeaponSlots[13];  // 0x14
private:
    uint8 _pad180[0x18c - 0x180];  // 0x180: not declared yet

public:
    void Construct(CPed *pPed);
    void Extract(CPed *pPed);
};
