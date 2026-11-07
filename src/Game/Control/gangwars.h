// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CGangWars
{
public:
    static void EndGangWar(const bool bMakePedsWanderAway);
    static void AddKillToProvocation(int32 PedType);
};
