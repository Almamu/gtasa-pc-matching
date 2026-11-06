// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"

class CTaskSimpleShakeFist
{
public:
    static void FinishAnimShakeFistCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleHoldEntity
{
public:
    static void FinishAnimHoldEntityCB(CAnimBlendAssociation *pAnim, void *pData);
};
