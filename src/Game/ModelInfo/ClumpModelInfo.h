// Partial: declarations are added as decompiled units need them.
#pragma once

#include "BaseModelInfo.h"

#define MI_CLUMP_COLLISION_STREAMED_WITH_MODEL 0x800

class CClumpModelInfo : public CBaseModelInfo
{
public:
    void SetCollisionWasStreamedWithModel(uint32 coll)
    {
        if (coll)
            m_flags |= MI_CLUMP_COLLISION_STREAMED_WITH_MODEL;
        else
            m_flags &= ~MI_CLUMP_COLLISION_STREAMED_WITH_MODEL;
    }
};
