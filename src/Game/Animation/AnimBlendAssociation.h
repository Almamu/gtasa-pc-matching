// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CAnimBlendAssociation;
class CAnimBlendSequence;

typedef void (*CAnimBlendAssocationCallback)(CAnimBlendAssociation *, void *);

class CAnimBlendHierarchy;

class CAnimBlendStaticAssociation
{
    int16 m_iNumAnimBlendNodes;
    int16 m_animId;
    int16 m_animGrp;
    uint16 m_bitsFlag;
    CAnimBlendSequence **m_pAnimBlendSequences;
    CAnimBlendHierarchy *m_pAnimBlendHierarchy;

public:
    virtual ~CAnimBlendStaticAssociation();
    CAnimBlendHierarchy *GetAnimHierarchy() { return m_pAnimBlendHierarchy; }
};
