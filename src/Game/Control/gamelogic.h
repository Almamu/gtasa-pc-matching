// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CGameLogic
{
public:
    static UInt8 GameState;
    static UInt32 TimeOfLastEvent;
    static void PassTime(UInt32 GameMinutes);
    static void ClearSkip(bool bAfterDeath);
    static bool IsCoopGameGoingOn();
    static void DoWeaponStuffAtStartOf2PlayerGame(bool bKeepWeapons);
    static bool LaRiotsActiveHere();
    static void SetPlayerWantedLevelForForbiddenTerritories(bool bAlways);
};
