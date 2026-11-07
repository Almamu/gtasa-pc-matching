// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CGameLogic
{
public:
    static void PassTime(UInt32 GameMinutes);
    static bool LaRiotsActiveHere();
    static void SetPlayerWantedLevelForForbiddenTerritories(bool bAlways);
};
