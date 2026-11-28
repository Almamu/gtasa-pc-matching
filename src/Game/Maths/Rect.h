// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Vector2D.h"

// the order is CRect::Add's (CRect__includePoint): x against 0x0 and 0x8, y against 0xc and 0x4
class CRect
{
public:
    float left;
    float top;
    float right;
    float bottom;

    // In libGTASA's definition order, which cl 13 writes the copies out in: the DWARF has IsInvalid's body in the class
    // (Rect.h:39) and the others defined after it, in this order (:47-180). IplStore.obj's copies agree (IsInvalid ahead
    // of CRect(float, float, float, float), Grow ahead of IsInside)
    bool IsInvalid() const { return left > right || bottom > top; }

    CRect() { Init(); }

    CRect(float leftArg, float bottomArg, float rightArg, float topArg)
    {
        left = leftArg;
        bottom = bottomArg;
        right = rightArg;
        top = topArg;
    }

    CRect(const CVector2D pos, float size)
    {
        left = pos.x - size;
        bottom = pos.y - size;
        right = pos.x + size;
        top = pos.y + size;
    }

    // empty: any point grows it
    void Init()
    {
        left = 1000000.0f;
        bottom = 1000000.0f;
        right = -1000000.0f;
        top = -1000000.0f;
    }

    CRect &Add(float x, float y)
    {
        if (x < left)
            left = x;
        if (x > right)
            right = x;
        if (y < bottom)
            bottom = y;
        if (y > top)
            top = y;
        return *this;
    }

    CRect &operator+=(const CRect &r)
    {
        if (r.left < left)
            left = r.left;
        if (r.right > right)
            right = r.right;
        if (r.bottom < bottom)
            bottom = r.bottom;
        if (r.top > top)
            top = r.top;
        return *this;
    }

    void Grow(float x, float y)
    {
        left -= x;
        right += x;
        bottom -= y;
        top += y;
    }

    bool IsInside(const CVector2D &v) const
    {
        if (v.x < left || v.x > right || v.y < bottom || v.y > top)
            return false;
        return true;
    }

    bool DoesIntersect(const CVector2D &v, float radius) const
    {
        if (v.x < left - radius || v.x > right + radius || v.y < bottom - radius || v.y > top + radius)
            return false;
        return true;
    }

    // the body is from its inlined copy in CQuadTreeNode::InSector
    bool DoesIntersect(const CRect &r) const
    {
        if (left > r.right || right < r.left || bottom > r.top || top < r.bottom)
            return false;
        return true;
    }

    void GetCentre(float &x, float &y) const
    {
        x = (left + right) * 0.5f;
        y = (top + bottom) * 0.5f;
    }

    // Android's; the DWARF's Rect.h:37, inlined in 30 units
    CVector2D GetCenter() const { return CVector2D((left + right) * 0.5f, (top + bottom) * 0.5f); }
};

// Android's (the DWARF's Rect.h:40 and 41)
inline bool operator==(const CRect &r1, const CRect &r2)
{
    return r1.left == r2.left && r1.bottom == r2.bottom && r1.right == r2.right && r1.top == r2.top;
}
inline bool operator!=(const CRect &r1, const CRect &r2)
{
    return !(r1 == r2);
}
