// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwplcore.h>

#include "../Core/dma.h"

class CRGBA : public RwRGBA
{
public:
    CRGBA() {}
    CRGBA(UInt8 r, UInt8 g, UInt8 b, UInt8 a);
    ~CRGBA() {}
};
