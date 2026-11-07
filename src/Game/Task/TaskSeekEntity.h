// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Maths/Vector2D.h"

class CFollowLeaderOffSets
{
    CVector2D m_offsets[8];
public:
    const CVector2D &GetOffSet(const int i) const { return m_offsets[i]; }
};

class CTaskComplexFollowLeaderInFormation
{
public:
    static CFollowLeaderOffSets ms_offsets;
};
