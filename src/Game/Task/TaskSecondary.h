// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"

class CPed;

class CTaskSimpleShakeFist
{
public:
    static void FinishAnimShakeFistCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleDuck
{
public:
    static bool CanPedDuck(CPed *pPed);
};

class CTaskSimpleHoldEntity
{
public:
    static void FinishAnimHoldEntityCB(CAnimBlendAssociation *pAnim, void *pData);
};
