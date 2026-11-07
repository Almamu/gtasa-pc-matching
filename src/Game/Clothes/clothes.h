// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CPlayerPed;

class CClothes
{
public:
    static void RebuildCutscenePlayer(CPlayerPed *pPlayer, int32 modelId);
    static void RebuildPlayerIfNeeded(CPlayerPed *pPlayer);
    static void RebuildPlayer(CPlayerPed *pPlayer, bool bIgnoreFatAndMuscle);
};
