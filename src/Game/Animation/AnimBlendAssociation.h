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

class CAnimBlendAssociation
{
public:
    uint8 _pad00[0x18];  // 0x00: not declared yet
    float m_fBlendAmount;  // 0x18
    float m_fBlendDelta;  // 0x1c
    uint8 _pad20[0xe];  // 0x20: not declared yet
    uint16 m_bitsFlag;  // 0x2e
    void SetFlag(uint32 flag) { m_bitsFlag |= flag; }
    float GetBlendAmount() { return m_fBlendAmount; }
    void SetBlendDelta(float fDelta) { m_fBlendDelta = fDelta; }
};
