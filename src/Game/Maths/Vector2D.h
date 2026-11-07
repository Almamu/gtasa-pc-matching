// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Vector.h"

class CVector2D
{
public:
    float x;
    float y;

    CVector2D() {}
    CVector2D(float X, float Y)
    {
        x = X;
        y = Y;
    }
    CVector2D(const CVector &v)
    {
        x = v.x;
        y = v.y;
    }
};
