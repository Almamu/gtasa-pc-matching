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
    CWanted *m_pWanted;  // 0x00
    uint8 _pad04[0x1c];  // 0x04: not declared yet
    Int8 m_nChosenWeapon;  // 0x20
    uint8 _pad21[0x17];  // 0x21: the members before m_PlayerGroup, not declared yet
    Int32 m_PlayerGroup;  // 0x38
};

// 0x190 bytes: CWorld::Players[2] runs up to CWorld::ms_aSectors
class CPlayerInfo
{
public:
    CPlayerPed *pPed;  // 0x00
    uint8 _pad004[0xb4];  // 0x04: not declared yet
    Int32 Score;  // 0xb8
    uint8 _pad0bc[0x20];  // 0xbc: not declared yet
    UInt8 PlayerState;  // 0xdc
    uint8 _pad0dd[0x67];  // 0xdd: the members up to HavocCaused, not declared yet
    Int16 TimeLastEaten;  // 0x144
    float CurrentChaseValue;  // 0x148
    bool DoesNotGetTired;  // 0x14c
    bool FastReload;  // 0x14d
    bool FireProof;  // 0x14e
    UInt8 MaxHealth;  // 0x14f
    uint8 _pad150[0x40];  // 0x150: MaxArmour and the rest, not declared yet
};

CVector FindPlayerCoors(Int32 Player);
const CVector &FindPlayerCentreOfWorld(Int32 Player);
CVehicle *FindPlayerVehicle(Int32 Player, bool bReturnRemoteVehicle);
CPlayerPed *FindPlayerPed(Int32 Player = -1);
CWanted *FindPlayerWanted(Int32 Player);
