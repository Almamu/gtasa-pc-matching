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

    CRect() { Init(); }
    CRect(float leftArg, float bottomArg, float rightArg, float topArg)
    {
        left = leftArg;
        bottom = bottomArg;
        right = rightArg;
        top = topArg;
    }

    // empty: any point grows it
    void Init()
    {
        left = 1000000.0f;
        bottom = 1000000.0f;
        right = -1000000.0f;
        top = -1000000.0f;
    }

    // the body is from its inlined copy in CQuadTreeNode::InSector
    bool DoesIntersect(const CRect &r) const
    {
        if (left > r.right || right < r.left || bottom > r.top || top < r.bottom)
            return false;
        return true;
    }
};
