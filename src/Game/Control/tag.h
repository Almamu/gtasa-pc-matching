// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>

class CTagManager
{
public:
    static void SetupAtomic(RpAtomic *pAtomic);
    static void UpdateNumTagged();
    static bool Save();
    static bool Load();
};
