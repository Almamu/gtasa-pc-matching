// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/Physical.h"

class CPlayerPedData;

class CPed : public CPhysical
{
public:
    uint8 _pad28[0x458];  // 0x28: CPhysical's members and CPed's first ones, not declared yet
protected:
    CPlayerPedData *m_pPlayerData;  // 0x480
public:
    CPlayerPedData *GetPlayerData() const { return m_pPlayerData; }
};
