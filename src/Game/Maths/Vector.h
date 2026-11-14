#pragma once

#include <rwplcore.h>
#include "Maths.h"

class CMatrix;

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

    void Normalise();
    void FromMultiply(const CMatrix &m, const CVector &v);
    float NormaliseAndMag();
    void FromMultiply3X3(const class CMatrix &m, const CVector &v);

    // The squared length goes into Sqrt in parentheses, as Sqrt(DotProduct(*this, *this)) with the bracketed DotProduct
    // below gives it (that spelling compiles the same, but as an out-of-class definition it adds a declaration and
    // flips count-fragile functions). With them Android's text matches in CPickups::CreatePickupCoorsCloseToCoors,
    // CPhysical::ApplyFriction and CEscalator::Update, and lone (v.Magnitude()) brackets aren't needed
    // (docs/symptoms, "a bracketed sum inside Magnitude"). The original's DWARF has Magnitude in the class (line 28)
    // inlining MagnitudeSqr and Sqrt, so it's this body; brackets leave no row to check. It defines MagnitudeSqr after
    // the class (176, the sum on 178), but that definition adds a symbol and flips count-fragile functions, and a
    // bracketed return there instead of here breaks seven matched functions (docs/symptoms/2026-11-14-1034-*)
    float Magnitude() const { return CMaths::Sqrt((MagnitudeSqr())); }
    float Magnitude2D() const { return CMaths::Sqrt(x * x + y * y); }
    float MagnitudeSqr() const { return x * x + y * y + z * z; }
    float Magnitude2DSqr() const { return x * x + y * y; }

    // A friend in the class, where the original's DWARF has it (Vector.h:33, between Magnitude2DSqr and operator+=;
    // its rows' columns fit `\tfriend float DotProduct(const CVector& v1, const CVector& v2) { return (v1.x * v2.x ...`
    // on one line). The returned sum is in parentheses (as RenderWare's RwV3dDotProductMacro has it): with them eighteen
    // matched functions no longer need parentheses round their DotProduct calls, and Android's own text matches in
    // LiesInsideBoundingBox, ComputeRouteRoundSmallCar and CAutomobile::ProcessControl (docs/symptoms, "a bracketed
    // DotProduct")
    friend float DotProduct(const CVector &v1, const CVector &v2)
    {
        return (v1.x * v2.x + v1.y * v2.y + v1.z * v2.z);
    }

    CVector &operator+=(const CVector &v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    CVector &operator-=(const CVector &v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    CVector &operator*=(float f)
    {
        x *= f;
        y *= f;
        z *= f;
        return *this;
    }
    CVector &operator/=(float f)
    {
        float oof = 1.0f / f;
        x *= oof;
        y *= oof;
        z *= oof;
        return *this;
    }

    void FromAdd(const CVector &a, const CVector &b)
    {
        x = a.x + b.x;
        y = a.y + b.y;
        z = a.z + b.z;
    }
    void FromSubtract(const CVector &a, const CVector &b)
    {
        x = a.x - b.x;
        y = a.y - b.y;
        z = a.z - b.z;
    }
    void FromMultiply(const CVector &a, const float f)
    {
        x = a.x * f;
        y = a.y * f;
        z = a.z * f;
    }
    void FromCross(const CVector &a, const CVector &b);  // inline on PC; defined in StencilShadows.cpp, where its copy is

    void Set(const float xx, const float yy, const float zz)
    {
        x = xx;
        y = yy;
        z = zz;
    }
};

inline bool operator==(const CVector &v1, const CVector &v2)
{
    return v1.x == v2.x && v1.y == v2.y && v1.z == v2.z;
}

// Android's: the out-of-line copy (509760) inlines operator==
inline bool operator!=(const CVector &v1, const CVector &v2)
{
    return !(v1 == v2);
}

inline CVector operator+(const CVector &v1, const CVector &v2)
{
    return CVector(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
}
inline CVector operator-(const CVector &v1, const CVector &v2)
{
    return CVector(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}
inline CVector operator-(const CVector &v)
{
    return CVector(-v.x, -v.y, -v.z);
}
inline CVector operator*(float f, const CVector &v)
{
    return CVector(f * v.x, f * v.y, f * v.z);
}
inline CVector operator*(const CVector &v, float f)
{
    return f * v;
}
inline CVector operator/(const CVector &v, float f)
{
    return v * (1.0f / f);
}

CVector CrossProduct(const CVector &v1, const CVector &v2);
