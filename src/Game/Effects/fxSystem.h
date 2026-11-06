// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

#include "../Core/dma.h"

typedef struct
{
    char txt[32];
} FxName32_t;

class FxSystem_c
{
public:
    void GetCompositeMatrix(RwMatrix *compMat);
    int32 GetPlayStatus();
};
