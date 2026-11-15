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
    CVector2D &operator=(const CVector &v)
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

// the zero case first, as CVector::Normalise has it here (Android tests MagSqr > 0.0f): the branch layout of its copies
// (sub_44e480 and the one inlined in IsVecIn2dAngledArea) needs it
inline void CVector2D::Normalise()
{
    float MagSqr = MagnitudeSqr();
    if (MagSqr <= 0.0f)
        x = 1.0f;
    else
        *this *= CMaths::RecipSqrt(MagSqr);
}

// The parentheses round the sum are CTaskComplexPartner::CreateNextSubTask's (683ad0, matched): 12 bytes off without
// them (#1706)
inline float DotProduct(const CVector2D &v1, const CVector2D &v2)
{
    return (v1.x * v2.x + v1.y * v2.y);
}

inline CVector2D operator-(const CVector2D &v)
{
    return CVector2D(-v.x, -v.y);
}
inline CVector2D operator+(const CVector2D &v1, const CVector2D &v2)
{
    return CVector2D(v1.x + v2.x, v1.y + v2.y);
}
inline CVector2D operator-(const CVector2D &v1, const CVector2D &v2)
{
    return CVector2D(v1.x - v2.x, v1.y - v2.y);
}
