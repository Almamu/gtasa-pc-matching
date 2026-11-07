// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CPlayerInfo;

// 0x28 bytes (CPlayerInfo::Save writes it with that size)
class CPlayerInfoSaveStructure
{
    uint8 _pad00[0x28];  // 0x00: not declared yet
public:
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
