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
    void Normalise();
    static CVector2D ConvertTo2D(const CVector &v) { return CVector2D(v.x, v.y); }
    float Magnitude() const { return CMaths::Sqrt(x * x + y * y); }
    float MagnitudeSqr() const { return x * x + y * y; }
    CVector2D &operator=(const CVector2D &v)
    {
        x = v.x;
        y = v.y;
        return *this;
    }
    CVector2D &operator+=(const CVector2D &v)
    {
        x += v.x;
        y += v.y;
        return *this;
    }
    CVector2D &operator*=(float f)
    {
        x *= f;
        y *= f;
        return *this;
    }
    CVector2D &operator/=(float f)
    {
        float oof = 1.0f / f;
        x *= oof;
        y *= oof;
        return *this;
    }
};

inline void CVector2D::Normalise()
{
    float MagSqr = MagnitudeSqr();
    if (MagSqr > 0.0f)
        *this *= CMaths::RecipSqrt(MagSqr);
    else
        x = 1.0f;
}

inline float DotProduct(const CVector2D &v1, const CVector2D &v2)
{
    return v1.x * v2.x + v1.y * v2.y;
}

inline CVector2D operator+(const CVector2D &v1, const CVector2D &v2)
{
    return CVector2D(v1.x + v2.x, v1.y + v2.y);
}
inline CVector2D operator-(const CVector2D &v1, const CVector2D &v2)
{
    return CVector2D(v1.x - v2.x, v1.y - v2.y);
}
