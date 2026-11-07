// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Ped.h"

class CPlayerPed : public CPed
{
public:
    void ResetSprintEnergy();
    void SetWantedLevel(Int32 NewLevel);
    void MakeChangesForNewWeapon(eWeaponType Type);
    void ClearWeaponTarget();
};
