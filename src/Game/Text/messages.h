// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CMessages
{
public:
    static void AddMessage(GxtChar *pText, UInt32 Duration, UInt16 Colour, bool bAddToPrevBriefs);
};
