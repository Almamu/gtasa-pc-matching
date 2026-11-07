// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CPickups
{
public:
    static void RemovePickupObjects();
    static void PassTime(UInt32 Time);
    static bool Save();
    static bool Load();
};
