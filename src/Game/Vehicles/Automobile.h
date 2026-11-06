// Partial: declarations are added as decompiled units need them.
#pragma once

#include "DamageMgr.h"
#include "Vehicle.h"

class CAutomobile : public CVehicle
{
public:
    uint8 _pad38[0x568];  // 0x38: CPhysical's members and CVehicle's, not declared yet
    CDamageManager Damage;  // 0x5a0

    void SetBumperDamage(ePanels PanelID, bool bDontSpawnStuff);
    void SetPanelDamage(ePanels PanelID, bool bDontSpawnStuff);
};
