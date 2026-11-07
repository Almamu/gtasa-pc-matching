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
    uint8 _pad00[0x38];  // 0x00: the members before m_PlayerGroup, not declared yet
    Int32 m_PlayerGroup;  // 0x38
};

// 0x190 bytes: CWorld::Players[2] runs up to CWorld::ms_aSectors
class CPlayerInfo
{
public:
    CPlayerPed *pPed;  // 0x00
    uint8 _pad004[0xac];  // 0x04: PlayerPedData, not declared here yet
    CVehicle *pRemoteVehicle;  // 0xb0
    uint8 _pad0b4[0x28];  // 0xb4: the members up to PlayerState, not declared yet
    UInt8 PlayerState;  // 0xdc
    bool bAfterRemoteVehicleExplosion;  // 0xdd
    bool bCreateRemoteVehicleExplosion;  // 0xde
    bool bFadeAfterRemoteVehicleExplosion;  // 0xdf
    UInt32 TimeOfRemoteVehicleExplosion;  // 0xe0
    uint8 _pad0e4[0x60];  // 0xe4: the members up to HavocCaused, not declared yet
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
