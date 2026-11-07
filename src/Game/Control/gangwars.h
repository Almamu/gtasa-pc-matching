// Partial: declarations are added as decompiled units need them.
#pragma once

class CZoneInfo;

class CGangWars
{
public:
    static bool CanPlayerStartAGangWarHere(CZoneInfo *pZoneInfo);
    static void EndGangWar(const bool bMakePedsWanderAway);
};
