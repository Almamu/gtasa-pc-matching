// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>

class CPedClothesDesc;

class CClothesBuilder
{
public:
    static RwTexture *CopyTexture(RwTexture *pSrc);
    static RpClump *CreateSkinnedClump(RpClump *pBonesClump, RwTexDictionary *pTxd, CPedClothesDesc &clothesDesc,
                                       const CPedClothesDesc *pOldClothesDesc, bool bCutsceneVersion);
};
