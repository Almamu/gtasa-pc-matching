// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "Task.h"

class CTaskSimpleGetUp
{
public:
    static void FinishAnimGetUpCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleFall
{
public:
    static void FinishAnimFallCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleJump
{
public:
    static void FinishAnimLaunchCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleInAir
{
public:
    static void DeleteInAirAnimCB(CAnimBlendAssociation *pAnim, void *pData);
    void ApplyRollAndPitch(CPed *pPed);
};

class CTaskSimpleLand
{
public:
    static void FinishAnimLandCB(CAnimBlendAssociation *pAnim, void *pData);
    bool8 LeftFootLanded();
    bool8 RightFootLanded();
};

class CTaskComplexFallAndGetUp : public CTaskComplex
{
    AnimationId m_animID;  // 0x0c
    AssocGroupId m_animGroup;  // 0x10
    int m_iDownTime;  // 0x14
public:
    CTaskComplexFallAndGetUp(const int, const int);
    virtual ~CTaskComplexFallAndGetUp();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetDownTime(const int iDownTime);
    bool IsFalling() const;
};

class CTaskSimpleJetPack
{
public:
    void RenderJetPack(CPed *pPed);
    void ApplyRollAndPitch(CPed *pPed);
};
