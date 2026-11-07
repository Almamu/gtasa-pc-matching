// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"
#include "../Maths/Vector.h"

class CPlayerPed;
class CVehicle;

class CWanted;

class CPlayerPedData
{
public:
    uint8 _pad00[0x20];  // 0x00: not declared yet
    int8 m_nChosenWeapon;  // 0x20
    uint8 _pad21[0x17];  // 0x21: the members before m_PlayerGroup, not declared yet
    Int32 m_PlayerGroup;  // 0x38
};

// 0x190 bytes: CWorld::Players[2] runs up to CWorld::ms_aSectors
class CPlayerInfo
{
public:
    CPlayerPed *pPed;  // 0x00
    uint8 _pad004[0x140];  // 0x04: the members up to HavocCaused, not declared yet
    Int16 TimeLastEaten;  // 0x144
    float CurrentChaseValue;  // 0x148
    bool DoesNotGetTired;  // 0x14c
    bool FastReload;  // 0x14d
    bool FireProof;  // 0x14e
    UInt8 MaxHealth;  // 0x14f
    uint8 _pad150[0x40];  // 0x150: MaxArmour and the rest, not declared yet
};

CVector FindPlayerCoors(Int32 Player);
CVehicle *FindPlayerVehicle(Int32 Player, bool bReturnRemoteVehicle);
CPlayerPed *FindPlayerPed(Int32 Player = -1);
CWanted *FindPlayerWanted(Int32 Player);
