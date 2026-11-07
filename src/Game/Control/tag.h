// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "../Core/dma.h"

class CEntity;

class CTagManager
{
public:
    static void SetupAtomic(RpAtomic *pAtomic);
    static void UpdateNumTagged();
    static bool Save();
    static bool Load();
    static bool IsTag(const CEntity *pEntity);
    static UInt8 GetAlpha(CEntity *pEntity);
};
