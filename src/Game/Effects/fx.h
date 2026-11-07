// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

enum FxQuality_e
{
    FX_QUALITY_LOW,
    FX_QUALITY_MEDIUM,
    FX_QUALITY_HIGH,
    FX_QUALITY_VERY_HIGH,
};

class Fx_c
{
public:
    void AddGlass(CVector &pos, RwRGBA &col, float sizeScale, int32 num);
    FxQuality_e GetFxQuality();
};

extern Fx_c g_fx;
