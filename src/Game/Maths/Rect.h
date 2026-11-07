// Partial: declarations are added as decompiled units need them.
#pragma once

// the order is CRect::Add's (CRect__includePoint): x against 0x0 and 0x8, y against 0xc and 0x4
class CRect
{
public:
    float left;
    float top;
    float right;
    float bottom;

    CRect() {}
    CRect(float l, float b, float r, float t)
    {
        left = l;
        bottom = b;
        right = r;
        top = t;
    }

    // the body is from its inlined copy in CQuadTreeNode::InSector
    bool DoesIntersect(const CRect &r) const
    {
        if (left > r.right || right < r.left || bottom > r.top || top < r.bottom)
            return false;
        return true;
    }
};
