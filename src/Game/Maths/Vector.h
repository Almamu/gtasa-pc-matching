#pragma once

#include <rwplcore.h>

class CVector : public RwV3d
{
public:
    CVector() {}
    CVector(float X, float Y, float Z)
    {
        x = X;
        y = Y;
        z = Z;
    }
    CVector(const RwV3d &v)
        : RwV3d(v)
    {
    }
};
