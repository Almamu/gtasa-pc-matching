// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

#include "../Core/dma.h"

typedef struct
{
    char txt[32];
} FxName32_t;

class FxPrtMult_c;

class FxSystem_c
{
public:
    void GetCompositeMatrix(RwMatrix *compMat);
    int32 GetPlayStatus();
    void AddParticle(RwV3d *pos, RwV3d *vel, float timeSince, FxPrtMult_c *fxMults, float zRot, float lightMult,
                     float lightMultLimit, bool8 createLocal);
};
