// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AnimBlendSequence.h"
#include "../Core/dma.h"

class CAnimBlendHierarchy
{
protected:
    uint32 m_hashKey;
    CAnimBlendSequence *m_pSequences;

public:
    CAnimBlendSequence *GetAnimSequence(int32 i) { return &m_pSequences[i]; }
};
