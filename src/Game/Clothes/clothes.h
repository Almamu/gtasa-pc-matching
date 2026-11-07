// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CPlayerPed;

class CPedClothesDesc
{
    uint32 modelsKeyArray[10];
    uint32 texturesKeyArray[18];
    float m_fatStat;
    float m_strengthStat;
public:
    void SetTextureAndModel(uint32 tex, uint32 model, int32 texType);
    uint32 GetTexture(int32 tex) const { return texturesKeyArray[tex]; }
};

class CClothes
{
public:
    static void RebuildCutscenePlayer(CPlayerPed *pPlayer, int32 modelId);
    static int32 GetTextureDependency(int32 texType);
    static void RebuildPlayerIfNeeded(CPlayerPed *pPlayer);
    static void RebuildPlayer(CPlayerPed *pPlayer, bool bIgnoreFatAndMuscle);
};
