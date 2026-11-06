// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"

class CCamera : public CPlaceable
{
public:
    Bool8 Get_Just_Switched_Status();
};

extern CCamera TheCamera;
