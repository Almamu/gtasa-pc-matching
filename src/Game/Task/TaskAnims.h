// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "Task.h"
#include "TaskTimer.h"
#include "TaskTypes.h"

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

class CTaskSimpleAnim : public CTaskSimple
{
protected:
    CAnimBlendAssociation *m_pAnim;
    uint8 m_bIsFinished : 1;
    uint8 m_bDontInterrupt : 1;
    uint8 m_bHoldLastFrame : 1;
    uint8 m_bDontBlendOut : 1;
    uint8 m_bRunInSequence : 1;
    uint8 m_bOffsetAtEnd : 1;
    uint8 m_bOffsetAvailable : 1;
public:
    CTaskSimpleAnim(const bool);
    virtual ~CTaskSimpleAnim();
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    static void FinishRunAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleRunAnim : public CTaskSimpleAnim
{
protected:
    AssocGroupId m_animGroup;
    AnimationId m_animID;
    float m_fBlendDelta;
    uint16 m_iTaskType;
public:
    CTaskSimpleRunAnim(const AssocGroupId, const AnimationId, const float, const bool);
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskSimpleRunTimedAnim : public CTaskSimpleAnim
{
protected:
    AssocGroupId m_animGroup;
    AnimationId m_animID;
    float m_fBlendDelta;
    float m_fBlendOutDelta;
    int m_iDuration;
    CTaskTimer m_timer;
    uint16 m_iTaskType;
public:
    CTaskSimpleRunTimedAnim(const AssocGroupId, const AnimationId, const float, const float, const int, const int,
                            const char *, const bool);
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskSimpleCower : public CTaskSimpleRunAnim
{
public:
    CTaskSimpleCower();
    virtual CTask *Clone() const;
};

class CTaskSimpleHandsUp : public CTaskSimpleRunTimedAnim
{
public:
    CTaskSimpleHandsUp(const int iDuration)
        : CTaskSimpleRunTimedAnim(ANIM_STD_PED, (AnimationId)142, 4.0f, -4.0f, iDuration,
                                  CTaskTypes::TASK_SIMPLE_HANDS_UP, "HandsUp", false)
    {
    }
    virtual CTask *Clone() const;
};
