// Partial: declarations are added as decompiled units need them.
#pragma once

#include "DamageMgr.h"

class CAutomobile
{
public:
    char pad0[0x5a0];  // CVehicle
    CDamageManager Damage;

    void SetBumperDamage(ePanels PanelID, bool bDontSpawnStuff);
    void SetPanelDamage(ePanels PanelID, bool bDontSpawnStuff);
};
