// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Ped.h"
#include "../Core/Wanted.h"
#include "../Core/player.h"

class CPad;

inline CWanted *CPed::GetPlayerWanted() const
{
    return m_pPlayerData ? m_pPlayerData->m_pWanted : NULL;
}

class CPlayerPed : public CPed
{
public:
    void DrawTriangleForMouseRecruitPed() const;
    void ResetSprintEnergy();
    CPad *GetPadFromPlayer();
    bool CanPlayerStartMission();
    void SetWantedLevel(Int32 NewLevel);
    void MakeChangesForNewWeapon(eWeaponType Type);
    void ClearWeaponTarget();
    void SetWantedLevelNoDrop(Int32 NewLevel);
    void PickWeaponAllowedFor2Player();
    Int32 GetWantedLevel() { return GetPlayerWanted()->GetWantedLevel(); }
};
