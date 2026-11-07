// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"

class CAnimNameDescriptor
{
    char m_animName[24];
    char m_animGroupName[16];
};

class CDefaultAnimCallback
{
public:
    static void DefaultAnimCB(CAnimBlendAssociation *pAnim, void *pData) {}
};

class CTaskSimpleAnim
{
public:
    static void FinishRunAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};
