// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CZoneInfo;

class CGangWars
{
public:
    static bool CanPlayerStartAGangWarHere(CZoneInfo *pZoneInfo);
    static bool bGangWarsActive;
    static void EndGangWar(const bool bMakePedsWanderAway);
    static void AddKillToProvocation(int32 PedType);
    static bool GangWarFightingGoingOn();
};
