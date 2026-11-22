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
    CVector2D Normal() const;  // Android's, its body after operator* as Android has it (the DWARF's Vector2D.h:27)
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
    CVector2D &operator-=(const CVector2D &v);  // Android's, declared at the DWARF's Vector2D.h:39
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

    // Android's (the DWARF's Vector2D.h:53)
    void Set(float withX, float withY)
    {
        x = withX;
        y = withY;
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
// Android's operators, in its order (the DWARF's Vector2D.h:46-50; its operator!= at 51 isn't here, which keeps the
// count-fragile units' symbol totals in their windows: docs/journal/2026-11-19-1828-inl-header-inlines.md). It would be
// +5 in every unit (the precompiled header): crX's cwpredict on main 7d6acca58 has Camera.cpp's 51a740 (room -11..+0)
// and PedGroup.cpp's 5f8180 (-5..+0) differ, and neither unit's own stream has a backed payment (blk2)
inline CVector2D operator*(float f, const CVector2D &v)
{
    return CVector2D(f * v.x, f * v.y);
}
inline CVector2D operator*(const CVector2D &v, float f)
{
    return f * v;
}
inline CVector2D CVector2D::Normal() const
{
    float MagSqr = MagnitudeSqr();
    return *this * CMaths::RecipSqrt(MagSqr);
}
inline CVector2D operator/(const CVector2D &v, float f)
{
    return v * (1.0f / f);
}
inline bool operator==(const CVector2D &v1, const CVector2D &v2)
{
    return v1.x == v2.x && v1.y == v2.y;
}
