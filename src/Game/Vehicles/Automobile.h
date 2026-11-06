// Partial: declarations are added as decompiled units need them.
#pragma once

#include "DamageMgr.h"
#include "Vehicle.h"

class CAutomobile : public CVehicle
{
public:
    uint8 _pad4a8[0xf8];  // 0x4a8: the rest of CVehicle's members, not declared yet
    CDamageManager Damage;  // 0x5a0

    void SetBumperDamage(ePanels PanelID, bool bDontSpawnStuff);
    void SetPanelDamage(ePanels PanelID, bool bDontSpawnStuff);
};
