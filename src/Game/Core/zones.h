// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Game.h"

class CVector;

class CTheZones
{
public:
    static eLevelName GetLevelFromPosition(const CVector *pPoint);
};
