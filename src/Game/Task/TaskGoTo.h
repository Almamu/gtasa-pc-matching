// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "TaskTimer.h"
#include "../Control/pathfind.h"
#include "../Maths/Vector.h"

class CTaskSimpleAchieveHeading : public CTaskSimple
{
public:
    static const float ms_fHeadingChangeRateFrac;
    static const float ms_fHeadingTolerance;
private:
    float m_fDesiredHeading;
    float m_fHeadingChangeRateFrac;
    float m_fHeadingTolerance;
    uint8 m_bDoingIK : 1;
public:
    CTaskSimpleAchieveHeading(const float, const float, const float);
    virtual ~CTaskSimpleAchieveHeading();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};

// 0x28 bytes: what CSetPiece::Update's new asks for
class CTaskComplexGoToPointAndStandStill : public CTaskComplex
{
public:
    static const float ms_fTargetRadius;
    static const float ms_fSlowDownDistance;
protected:
    int m_iMoveState;  // 0xc
    CVector m_vTarget;  // 0x10
    float m_fTargetRadius;  // 0x1c
    float m_fSlowDownDistance;  // 0x20
    uint8 m_bMustOverShootTarget : 1;  // 0x24
    uint8 m_bStopExactly : 1;
    uint8 m_bNewTarget : 1;
    uint8 m_bTrackingEntity : 1;
    uint8 m_bWasSuccessful : 1;
public:
    CTaskComplexGoToPointAndStandStill(const int, const CVector &, const float, const float, const bool, const bool);
    virtual ~CTaskComplexGoToPointAndStandStill();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexWander : public CTaskComplex
{
public:
    static const float ms_fTargetRadius;
protected:
    int m_iMoveState;  // 0xc
    UINT8 m_iDir;  // 0x10
    float m_targetRadius;  // 0x14
    CNodeAddress m_LastNode;  // 0x18
    CNodeAddress m_NextNode;  // 0x1c
    int m_lastUpdateDirFrameCount;  // 0x20
    uint8 m_bWanderSensibly : 1;  // 0x24
private:
    uint8 m_bNewDir : 1;
    uint8 m_bNewNodes : 1;
    uint8 m_bAllNodesBlocked : 1;
public:
    CTaskComplexWander(const int, const UINT8, const bool, float);
    virtual ~CTaskComplexWander();
    virtual CTask *Clone() const = 0;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual int GetWanderType() const = 0;
    virtual void ScanForStuff(CPed *) = 0;
protected:
    virtual void UpdateDir(const CPed *pPed);
    virtual void UpdatePathNodes(const CPed *pPed, const uint8 iDir, CNodeAddress &lastNode, CNodeAddress &nextNode,
                                 uint8 &iNewDir);
};

// 0x50 bytes with CTaskComplexBeCop, which adds nothing
class CTaskComplexWanderCop : public CTaskComplexWander
{
protected:
    CTask *m_pTaskToPerform;  // 0x28
private:
    CTaskTimer m_timer;  // 0x2c
    int m_iMinNextCriminalScanTime;  // 0x38
    int m_iMinNextCrimeScanTime;  // 0x3c
    CPed *m_pLastPed;  // 0x40
    CTaskTimer m_pursuitWaitTimer;  // 0x44
public:
    CTaskComplexWanderCop(const int iMoveState, const UINT8 iDir)
        : CTaskComplexWander(iMoveState, iDir, true, ms_fTargetRadius),
          m_pTaskToPerform(NULL),
          m_iMinNextCriminalScanTime(0),
          m_iMinNextCrimeScanTime(0),
          m_pLastPed(NULL)
    {
    }
    virtual ~CTaskComplexWanderCop()
    {
        if (m_pTaskToPerform)
            delete m_pTaskToPerform;
    }
    virtual CTask *Clone() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual int GetWanderType() const { return 1; }
    virtual void ScanForStuff(CPed *pPed);
};
