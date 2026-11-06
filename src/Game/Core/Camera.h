// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "../Maths/Vector.h"
#include "dma.h"

class CCamera : public CPlaceable
{
public:
    Bool8 Get_Just_Switched_Status();
    bool IsSphereVisible(const CVector &Centre, float Radius);
};

extern CCamera TheCamera;
