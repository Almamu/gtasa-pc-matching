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

CVector FindPlayerCoors(Int32 Player);
CVehicle *FindPlayerVehicle(Int32 Player, bool bReturnRemoteVehicle);
CPlayerPed *FindPlayerPed(Int32 Player = -1);
CWanted *FindPlayerWanted(Int32 Player);
