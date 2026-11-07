// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0x25];  // 0x18: not declared yet
    bool m_WideScreenOn;  // 0x3d

    Bool8 Get_Just_Switched_Status();
};

extern CCamera TheCamera;
