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

// the flags as the DWARF names them: an anonymous enum (AnimBlendAssociation.h:49)
enum
{
    ABA_FLAG_ISPLAYING = 0x1,
    ABA_FLAG_ISLOOPED = 0x2,
};
