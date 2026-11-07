// Partial: declarations are added as decompiled units need them.
#pragma once

// the order is CRect::Add's (CRect__includePoint): x against 0x0 and 0x8, y against 0xc and 0x4
#include "Vector2D.h"

class CRect
{
public:
    float left;
    float top;
    float right;
    float bottom;

    CRect() { Init(); }
    CRect(float leftArg, float bottomArg, float rightArg, float topArg)
    {
        left = leftArg;
        bottom = bottomArg;
        right = rightArg;
        top = topArg;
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
    bool IsInvalid() const { return left > right || bottom > top; }

    // empty: any point grows it
    void Init()
    {
        left = 1000000.0f;
        bottom = 1000000.0f;
        right = -1000000.0f;
        top = -1000000.0f;
    }

    // the body is from its inlined copy in CQuadTreeNode::InSector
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
    bool DoesIntersect(const CRect &r) const
    {
        if (left > r.right || right < r.left || bottom > r.top || top < r.bottom)
            return false;
        return true;
    }
};
