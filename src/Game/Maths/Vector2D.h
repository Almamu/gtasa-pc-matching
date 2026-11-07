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
    static CVector2D ConvertTo2D(const CVector &v) { return CVector2D(v.x, v.y); }
    CVector2D &operator=(const CVector2D &v)
    {
        x = v.x;
        y = v.y;
        return *this;
    }
    float Magnitude() const { return CMaths::Sqrt(x * x + y * y); }
    float MagnitudeSqr() const { return x * x + y * y; }
    void operator*=(float f)
    {
        x *= f;
        y *= f;
    }
};

inline CVector2D operator-(const CVector2D &v1, const CVector2D &v2)
{
    return CVector2D(v1.x - v2.x, v1.y - v2.y);
}
