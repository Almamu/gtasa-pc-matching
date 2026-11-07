// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Maths/Vector.h"
#include "Task.h"

class CEntity;

class CTaskSimpleGunControl : public CTaskSimple
{
    bool m_bIsFinished;
    CEntity *m_pTargetEntity;
    CVector m_vecTargetPos;
    CVector m_vecMoveTarget;
    int32 m_nDuration;
    int16 m_nBurstLength;
    int8 m_nFiringTask;
    float m_fAttackFreq;
    uint32 m_nNextAttackTime;
    bool m_bFirstTime;
    bool m_bBlockedLOS;
    bool8 m_bAimImmediate;
public:
    CTaskSimpleGunControl(CEntity *, const CVector *, const CVector *, int8, int16, int32);
    virtual ~CTaskSimpleGunControl();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};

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

enum eGunCommand
{
    GCOMMAND_NONE,
    GCOMMAND_AIM,
    GCOMMAND_FIRE,
    GCOMMAND_FIREBURST,
    GCOMMAND_RELOAD,
    GCOMMAND_PISTOLWHIP,
    GCOMMAND_END_LEISURE,
    GCOMMAND_END_NOW,
};

class CTaskSimpleUseGun : public CTaskSimple
{
    uint8 _pad08[0x3c - 8];
public:
    CTaskSimpleUseGun(CEntity *, CVector, int8, int16, bool8);
    virtual ~CTaskSimpleUseGun();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    bool ControlGun(CPed *pPed, CEntity *pTargetEntity, int8 nCommand);
    static void FinishGunAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};
