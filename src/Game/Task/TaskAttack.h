// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"

class CTaskSimpleThrowProjectile
{
public:
    static void FinishAnimThrowProjectileCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleBeKickedOnGround
{
public:
    static void FinishAnimBeKickedOnGroundCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleBeHitWhileMoving
{
public:
    static void FinishAnimBeHitWhileMovingCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleBeHit
{
public:
    static void FinishAnimBeHitCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleFight
{
public:
    static void FinishMeleeAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleUseGun
{
public:
    static void FinishGunAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};
