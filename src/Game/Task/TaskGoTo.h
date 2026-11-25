// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "TaskAnims.h"
#include "TaskTimer.h"
#include "TaskTypes.h"
#include "TaskAnims.h"
#include "../Control/pathfind.h"
#include "../Maths/Vector.h"

class CEntity;
class CObject;
class CVehicle;
class CColSphere;
class CPed;

class CTaskSimpleGoTo : public CTaskSimple
{
public:
    static const float ms_fTargetRadius;
protected:
    int m_iMoveState;
    CVector m_vTarget;
    float m_fTargetRadius;
    uint8 m_TargetSideFlags : 4;
    uint8 m_bDoingIK : 1;
    uint8 m_bNewTarget : 1;
public:
    CTaskSimpleGoTo(const int, const CVector &, const float);
    virtual ~CTaskSimpleGoTo();
    void SetTarget(const CVector &vTarget, const float fTargetRadius, const bool bForce)
    {
        if (bForce || m_vTarget != vTarget || m_fTargetRadius != fTargetRadius)
        {
            m_vTarget = vTarget;
            m_fTargetRadius = fTargetRadius;
            m_TargetSideFlags = 0;
            m_bNewTarget = true;
        }
    }
    void SetTargetRadius(float r) { m_fTargetRadius = r; }
    void SetMoveState(const int iMoveState) { m_iMoveState = iMoveState; }
    const CVector &GetTarget() const { return m_vTarget; }
    int GetMoveState() const { return m_iMoveState; }
    float GetTargetRadius() const { return m_fTargetRadius; }
    uint8 GetTargetSideFlags() { return m_TargetSideFlags; }
    void SetTargetSideFlags(uint8 sf) { m_TargetSideFlags = sf; }
protected:
    bool HasCircledTarget(CPed *pPed);
    void SetUpIK(CPed *pPed);
    void QuitIK(CPed *pPed);
};

class CTaskSimpleGoToPoint : public CTaskSimpleGoTo
{
    uint8 m_bSlowSmoothlyApproachTarget : 1;
    uint8 m_bAborting : 1;
    uint8 m_bSuccessful : 1;
    uint8 m_bMustOverShootTarget : 1;
    uint8 m_bDontCompleteThisFrame : 1;
    CVector m_vLastPedPos;
public:
    CTaskSimpleGoToPoint(const int, const CVector &, const float, const bool, const bool);
    virtual ~CTaskSimpleGoToPoint();
    virtual CTask *Clone() const
    {
        return new CTaskSimpleGoToPoint(m_iMoveState, m_vTarget, m_fTargetRadius, m_bSlowSmoothlyApproachTarget,
                                        m_bMustOverShootTarget);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_GO_TO_POINT; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    bool WasTaskSuccessful() { return m_bSuccessful; }
    // libGTASA's DWARF declares this (TaskGoTo.h:147); no libGTASA unit defines it: a payment (#3499)
    void SetMustOverShootTarget(const bool);
    // libGTASA's DWARF declares this (TaskGoTo.h:148); no libGTASA unit defines it: a payment (#3499)
    bool GetMustOverShootTarget();
    void SetDontCompleteThisFrame() { m_bDontCompleteThisFrame = true; }
};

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
    virtual CTask *Clone() const
    {
        return new CTaskSimpleAchieveHeading(m_fDesiredHeading, m_fHeadingChangeRateFrac, m_fHeadingTolerance);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    void SetHeading(const float fDesiredHeading, const float fHeadingChangeRateFrac, const float fHeadingTolerance,
                    const bool bForce)
    {
        if (bForce || m_fDesiredHeading != fDesiredHeading || m_fHeadingChangeRateFrac != fHeadingChangeRateFrac ||
            m_fHeadingTolerance != fHeadingTolerance)
        {
            m_fDesiredHeading = fDesiredHeading;
            m_fHeadingChangeRateFrac = fHeadingChangeRateFrac;
            m_fHeadingTolerance = fHeadingTolerance;
        }
    }
private:
    void SetUpIK(CPed *pPed);
    void QuitIK(CPed *pPed);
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
    const CVector &GetTarget() const { return m_vTarget; }
    CTaskComplexGoToPointAndStandStill(const int, const CVector &, const float, const float, const bool, const bool);
    virtual ~CTaskComplexGoToPointAndStandStill();
    virtual CTask *Clone() const
    {
        return new CTaskComplexGoToPointAndStandStill(m_iMoveState, m_vTarget, m_fTargetRadius, m_fSlowDownDistance,
                                                      m_bMustOverShootTarget, m_bStopExactly);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    // inline, but its out-of-line copy is sub_46fe60. PC compares m_fTargetRadius with itself where Android has no
    // radius test (fcomp st(0) in both copies)
    void SetTarget(const CVector &vTarget, const float fTargetRadius = ms_fTargetRadius,
                   const float fSlowDownDistance = ms_fSlowDownDistance, const bool bForce = false)
    {
        if (bForce || m_vTarget != vTarget || m_fTargetRadius != m_fTargetRadius ||
            m_fSlowDownDistance != fSlowDownDistance)
        {
            m_vTarget = vTarget;
            m_fTargetRadius = fTargetRadius;
            m_fSlowDownDistance = fSlowDownDistance;
            m_bNewTarget = true;
        }
    }
    void SetMoveState(const int iMoveState) { m_iMoveState = iMoveState; }
    int GetMoveState() const { return m_iMoveState; }
    // libGTASA's DWARF declares this (TaskGoTo.h:438); no libGTASA unit defines it: a payment (#3499)
    void SetMustOverShootTarget(const bool);
    // libGTASA's DWARF declares this (TaskGoTo.h:439); no libGTASA unit defines it: a payment (#3499)
    bool GetMustOverShootTarget();
    void SelectMoveState(CTaskSimpleGoToPoint *pGoToPoint, CPed *pPed, float fRunDistance, float fSprintDistance) const;
    void SetTrackingEntity(bool b) { m_bTrackingEntity = b; }
    bool WasTaskSuccessful() { return m_bWasSuccessful; }
protected:
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed) const;
};

class CTaskComplexGoToPointAndStandStillTimed : public CTaskComplexGoToPointAndStandStill
{
public:
    static const int ms_iTime;
private:
    int m_iTime;  // 0x28
    CTaskTimer m_timer;  // 0x2c
public:
    CTaskComplexGoToPointAndStandStillTimed(const int, const CVector &, const float, const float, const int);
    virtual ~CTaskComplexGoToPointAndStandStillTimed();
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *Clone() const
    {
        return new CTaskComplexGoToPointAndStandStillTimed(m_iMoveState, m_vTarget, m_fTargetRadius,
                                                           m_fSlowDownDistance, m_iTime);
    }
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual void StopTimer(const CEvent *pEvent);
};

class CTaskComplexGoToPointUntilCollisionAndStandStill : public CTaskComplexGoToPointAndStandStill
{
public:
    CTaskComplexGoToPointUntilCollisionAndStandStill(const int iMoveState, const CVector &vTarget,
                                                     const float fTargetRadius, const float fSlowDownDistance)
        : CTaskComplexGoToPointAndStandStill(iMoveState, vTarget, fTargetRadius, fSlowDownDistance, false, false)
    {
    }
    virtual ~CTaskComplexGoToPointUntilCollisionAndStandStill() {}
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *Clone() const
    {
        return new CTaskComplexGoToPointUntilCollisionAndStandStill(m_iMoveState, m_vTarget, m_fTargetRadius,
                                                                    m_fSlowDownDistance);
    }
};

// 0x30 bytes
class CTaskComplexGoToPointAndStandStillAndAchieveHeading : public CTaskComplex
{
    int m_iMoveState;  // 0xc
    CVector m_vTarget;  // 0x10
    float m_fTargetRadius;  // 0x1c
    float m_fDesiredHeading;  // 0x20
    float m_fHeadingChangeRateFrac;  // 0x24
    float m_fHeadingTolerance;  // 0x28
    uint8 m_bNewTarget : 1;  // 0x2c
public:
    CTaskComplexGoToPointAndStandStillAndAchieveHeading(const int, const CVector &, const float, const float,
                                                        const float, const float);
    virtual ~CTaskComplexGoToPointAndStandStillAndAchieveHeading();
    virtual CTask *Clone() const
    {
        return new CTaskComplexGoToPointAndStandStillAndAchieveHeading(
            m_iMoveState, m_vTarget, m_fDesiredHeading, m_fTargetRadius, m_fHeadingChangeRateFrac, m_fHeadingTolerance);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL_AND_ACHIEVE_HEADING; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetTargetAndHeading(const CVector &vTarget, const float fTargetRadius, const float fDesiredHeading,
                             const float fHeadingChangeRateFrac, const float fHeadingTolerance, const bool bForce)
    {
        if (bForce || m_vTarget != vTarget || m_fTargetRadius != fTargetRadius ||
            m_fDesiredHeading != fDesiredHeading || m_fHeadingChangeRateFrac != fHeadingChangeRateFrac ||
            m_fHeadingTolerance != fHeadingTolerance)
        {
            m_vTarget = vTarget;
            m_fTargetRadius = fTargetRadius;
            m_fDesiredHeading = fDesiredHeading;
            m_fHeadingChangeRateFrac = fHeadingChangeRateFrac;
            m_fHeadingTolerance = fHeadingTolerance;
            m_bNewTarget = true;
        }
    }
    // Android's TaskGoTo.h:660 and the DWARF; no unit defines it
    void SetMoveState(const int);
private:
    CTask *CreateSubTask(const int iSubTaskType);
};

class CPointRoute;

// 0x3c bytes
class CTaskComplexFollowPointRoute : public CTaskComplex
{
public:
    // m_iMode's values: follow the route once, there and back once, there and back for ever, or round in a loop
    enum
    {
        TICKET_SINGLE,
        TICKET_RETURN,
        TICKET_SEASON,
        TICKET_LOOP,
    };
    static const float ms_fTargetRadius;
    static const float ms_fSlowDownDistance;
    static CPointRoute ms_pointRoute;
private:
    int m_iMode;  // 0xc
    int m_iRouteTraversals;  // 0x10
    int m_iMoveState;  // 0x14
    float m_fTargetRadius;  // 0x18
    float m_fSlowDownDistance;  // 0x1c
    CPointRoute *m_pRoute;  // 0x20
    int m_iProgress;  // 0x24
    uint32 m_bMustOvershootTarget : 1;  // 0x28
    uint32 m_bNewRoute : 1;
    uint32 m_bStandStillAfterMove : 1;
    uint32 m_bUseBlending : 1;
    uint32 m_bWillSlowDown : 1;
    uint32 m_bSlowingDown : 1;
    uint32 m_bSpeedingUp : 1;
    float m_SpeedDecreaseDistance;  // 0x2c
    float m_SpeedIncreaseDistance;  // 0x30
    float m_SpeedDecreaseAmt;  // 0x34
    float m_SpeedIncreaseAmt;  // 0x38
public:
    CTaskComplexFollowPointRoute(const int, const CPointRoute &, const int, const float, const float, const bool,
                                 const bool, const bool);
    virtual ~CTaskComplexFollowPointRoute();
    virtual CTask *Clone() const
    {
        return new CTaskComplexFollowPointRoute(m_iMoveState, *m_pRoute, m_iMode, m_fTargetRadius, m_fSlowDownDistance,
                                                m_bMustOvershootTarget, m_bUseBlending, m_bStandStillAfterMove);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_FOLLOW_POINT_ROUTE; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetRoute(const CPointRoute &route, const float fTargetRadius, const float fSlowDownDistance,
                  const bool bForce);
private:
    int GetSubTaskType();
    CTask *CreateSubTask(const int iTaskType, CPed *pPed);
    int CalcGoToTaskType(CPed *pPed, int iSubTaskType);
    float CalcBlendRatio(CPed *ped, bool slowing);
    CVector GetLastWaypoint(CPed *ped);
    CVector GetNextWaypoint(CPed *ped);
};

class CNodeRoute;

// 0x60 bytes
class CTaskComplexFollowNodeRoute : public CTaskComplex
{
public:
    static const float ms_fTargetRadius;
    static const float ms_fSlowDownDistance;
    static const float ms_fFollowNodeThresholdHeightChange;
    static const int ms_iDefaultTime;
protected:
    CVector m_vTarget;  // 0xc
    int m_iMoveState;  // 0x18
    float m_fTargetRadius;  // 0x1c
    float m_fSlowDownDistance;  // 0x20
    float m_fFollowNodeThresholdHeightChange;  // 0x24
    CNodeAddress m_startNode;  // 0x28
    CNodeRoute *m_pNodeRoute;  // 0x2c
    CPointRoute *m_pPointRoute;  // 0x30
    CNodeAddress m_CurrentNode;  // 0x34
    int m_iProgress;  // 0x38
    int m_iTime;  // 0x3c
    CTaskTimer m_timer;  // 0x40
    uint32 m_bKeepNodesHeadingAwayFromTarget : 1;  // 0x4c
    uint32 m_bLastRoutePointIsTarget : 1;
    uint32 m_bNewTarget : 1;
    uint32 m_bUseBlending : 1;
    uint32 m_bWillSlowDown : 1;
    uint32 m_bSlowingDown : 1;
    uint32 m_bSpeedingUp : 1;
    float m_SpeedDecreaseDistance;  // 0x50
    float m_SpeedIncreaseDistance;  // 0x54
    float m_SpeedDecreaseAmt;  // 0x58
    float m_SpeedIncreaseAmt;  // 0x5c
public:
    CTaskComplexFollowNodeRoute(const int, const CVector &, const float, const float, const float, const bool,
                                const int, const bool);
    virtual ~CTaskComplexFollowNodeRoute();
    virtual CTask *Clone() const
    {
        CTaskComplexFollowNodeRoute *p = new CTaskComplexFollowNodeRoute(
            m_iMoveState, m_vTarget, m_fTargetRadius, m_fSlowDownDistance, m_fFollowNodeThresholdHeightChange,
            m_bKeepNodesHeadingAwayFromTarget, m_iTime, m_bUseBlending);
        p->SetStartNode(m_startNode);
        return p;
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual void StopTimer(const CEvent *pEvent);
    // libGTASA's DWARF declares this (TaskGoTo.h:799); no libGTASA unit defines it: a payment (#3499)
    int GetProgress();
    int GetRouteSize();
    void SetTarget(const CPed *pPed, const CVector &vTarget, const float fTargetRadius, const float fSlowDownDistance,
                   const float fFollowNodeThresholdHeightChange, const bool bForce);
    void SetStartNode(const CNodeAddress &startNode) { m_startNode = startNode; }
protected:
    int CalcGoToTaskType(CPed *pPed, int iSubTaskType);
    float CalcBlendRatio(CPed *ped, bool slowing);
    CVector GetLastWaypoint(CPed *ped);
    CVector GetNextWaypoint(CPed *ped);
    void ComputePathNodes(const CPed *pPed);
    void ComputeRoute();
    bool CanGoStraightThere(const CPed &ped, const CVector &vStart, const CVector &vTarget,
                            const float fFollowNodeThresholdDistance) const;
    static int GetSubTaskType(const int iProgress, const bool bLastRoutePointIsTarget, const CPointRoute &route);
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed) const;
};

class CEntity;

// 0x38 bytes
class CTaskComplexGoToPointAiming : public CTaskComplex
{
public:
    static const float ms_fTargetRadius;
    static const float ms_fSlowDownDistance;
protected:
    int m_iMoveState;  // 0xc
    CEntity *m_pAimEntity;  // 0x10
    CVector m_vecAimPos;  // 0x14
    CVector m_vecMovePos;  // 0x20
    float m_fMoveTargetRadius;  // 0x2c
    float m_fSlowDownDistance;  // 0x30
    uint8 m_bNewTarget : 1;  // 0x34
public:
    CTaskComplexGoToPointAiming(const int, const CVector &, CEntity *, CVector, const float, const float);
    virtual ~CTaskComplexGoToPointAiming();
    virtual CTask *Clone() const
    {
        return new CTaskComplexGoToPointAiming(m_iMoveState, m_vecMovePos, m_pAimEntity, m_vecAimPos,
                                               m_fMoveTargetRadius, m_fSlowDownDistance);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AIMING; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetTarget(const CVector &vTarget, const float fTargetRadius, const float fSlowDownDistance, const bool bForce)
    {
        if (bForce || m_vecMovePos != vTarget || m_fMoveTargetRadius != fTargetRadius ||
            m_fSlowDownDistance != fSlowDownDistance)
        {
            m_vecMovePos = vTarget;
            m_fMoveTargetRadius = fTargetRadius;
            m_fSlowDownDistance = fSlowDownDistance;
            m_bNewTarget = true;
        }
    }
    // Android's TaskGoTo.h:218-219 and the DWARF; no unit defines them
    void SetMoveState(const int);
    int GetMoveState() const;
private:
    CTask *CreateSubTask(const int iSubTaskType) const;
};

// The destructor is the implicit one: its copy only jumps to CTaskComplexGoToPointAiming's (66dfa0)
class CTaskComplexGoToPointShooting : public CTaskComplexGoToPointAiming
{
public:
    CTaskComplexGoToPointShooting(const int, const CVector &, CEntity *, CVector, const float, const float);
    virtual CTask *Clone() const
    {
        return new CTaskComplexGoToPointShooting(m_iMoveState, m_vecMovePos, m_pAimEntity, m_vecAimPos,
                                                 m_fMoveTargetRadius, m_fSlowDownDistance);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GO_TO_POINT_SHOOTING; }
};

class CTaskComplexWander : public CTaskComplex
{
public:
    // GetWanderType's values
    enum
    {
        WANDER_TYPE_STANDARD,
        WANDER_TYPE_COP,
        WANDER_TYPE_MEDIC,
        WANDER_TYPE_CRIMINAL,
        WANDER_TYPE_GANG,
        WANDER_TYPE_SHOP,
        WANDER_TYPE_FLEE,
        WANDER_TYPE_PROSTITUTE,
    };
    static const float ms_fTargetRadius;
    static const int ms_iTrafficLightWaitTime;
    static const int ms_iCrossRoadLookTime;
    static const float ms_fBlockedNodeDistance;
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
    void SetDir(const int iDir);
    void ContinueFrom(const CTaskComplexWander &taskWander);
    void SetMoveState(const int iMoveState) { m_iMoveState = iMoveState; }
    static CTaskComplexWander *GetWanderTaskByPedType(const CPed &ped);
    static CTaskComplexWander *GetWanderTaskByPedType(const int32 pedType);
    virtual ~CTaskComplexWander();
    virtual CTask *Clone() const = 0;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_WANDER; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual int GetWanderType() const = 0;
    virtual void ScanForStuff(CPed *) = 0;
protected:
    virtual void UpdateDir(const CPed *pPed);
    virtual void UpdatePathNodes(const CPed *pPed, const uint8 iDir, CNodeAddress &lastNode, CNodeAddress &nextNode,
                                 uint8 &iNewDir);
    void ComputeTargetPos(const CPed *pPed, CVector &vTargetPos, const CNodeAddress &nextNode) const;
private:
    bool ValidNodes() const;
    float ComputeTargetHeading(const CPed *pPed) const;
    void ScanForBlockedNodes(CPed *pPed);
    bool ScanForBlockedNode(CPed *pPed, const CNodeAddress &nextNode) const;
    bool ScanForBlockedNode(const CVector &vTarget, const CEntity *pBlockEntity) const;
    CTask *CreateSubTask(const CPed *pPed, const int iSubTaskType);
};

class CColSphere;

// 0x60 bytes (Clone's new); its asm labels say CTaskComplexMoveAvoidOtherPedWhileWandering
class CTaskComplexAvoidOtherPedWhileWandering : public CTaskComplex
{
public:
    static const float ms_fPedAvoidRadius;
    static const int ms_iPeriod;
private:
    CPed *m_pOtherPed;  // 0x0c
    CVector m_vStartPoint;  // 0x10
    CVector m_vTarget;  // 0x1c
    CVector m_vDetourTarget;  // 0x28
    CVector m_vNewTarget;  // 0x34
    CTaskTimer m_Timer;  // 0x40
    CTaskTimer m_DontQuitYetTimer;  // 0x4c
    int m_iMoveState;  // 0x58
    uint8 m_bDoingIK : 1;  // 0x5c
    uint8 m_bWantsToQuit : 1;
    uint8 m_bMovingTarget : 1;
public:
    CTaskComplexAvoidOtherPedWhileWandering(CPed *, const CVector &, const int);
    virtual ~CTaskComplexAvoidOtherPedWhileWandering();
    virtual CTask *Clone() const
    {
        CTask *p = new CTaskComplexAvoidOtherPedWhileWandering(m_pOtherPed, m_vTarget, m_iMoveState);
        if (m_bMovingTarget)
            ((CTaskComplexAvoidOtherPedWhileWandering *)p)->SetMovingTarget();
        return p;
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_AVOID_OTHER_PED_WHILE_WANDERING; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    CPed *GetOtherPed() const { return m_pOtherPed; }
    void SetMovingTarget() { m_bMovingTarget = true; }
    void SetQuitFlag() { m_bWantsToQuit = true; }
private:
    void ComputeAvoidSphere(const CPed &ped, CColSphere &sphere);
    bool ComputeDetourTarget(const CPed &ped);
    bool ComputeDetourTarget(const CPed &ped, CColSphere &sphere);
    bool NearbyPedsInSphere(const CPed &ped, const CColSphere &sphere, CPed **nearbyPeds, CPed **accountedPeds);
    void ComputeSphere(CColSphere &sphere, CPed **accountedPeds);
    void SetUpIK(CPed *pPed);
    void QuitIK(CPed *pPed);
};

// 0x5c bytes (Clone's new)
class CTaskComplexAvoidEntity : public CTaskComplex
{
public:
    static const float ms_fEntityAvoidRadius;
    static const int ms_iPeriod;
private:
    CEntity *m_pEntity;  // 0x0c
    int m_iMoveState;  // 0x10
    CVector m_vStartPoint;  // 0x14
    CVector m_vTarget;  // 0x20
    CVector m_vDetourTarget;  // 0x2c
    CVector m_vNewTarget;  // 0x38
    CTaskTimer m_Timer;  // 0x44
    uint8 m_bDoingIK : 1;  // 0x50
public:
    CTaskComplexAvoidEntity(const int, CEntity *, const CVector &);
    virtual ~CTaskComplexAvoidEntity();
    virtual CTask *Clone() const { return new CTaskComplexAvoidEntity(m_iMoveState, m_pEntity, m_vTarget); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_AVOID_ENTITY; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    CEntity *GetEntity() const { return m_pEntity; }
private:
    void ComputeAvoidSphere(const CPed &ped, CColSphere &sphere);
    bool ComputeDetourTarget(const CPed &ped);
    bool ComputeDetourTarget(const CPed &ped, const CColSphere &sphere);
    bool NearbyEntitiesInSphere(const CPed &ped, const CColSphere &sphere, CEntity **nearbyEntities,
                                CEntity **accountedEntities);
    void ComputeSphere(CColSphere &sphere, CEntity **accountedEntities);
    void SetUpIK(CPed *pPed);
    void QuitIK(CPed *pPed);
};

class CTaskComplexWanderMedic : public CTaskComplexWander
{
public:
    CTaskComplexWanderMedic(const int iMoveState, const UINT8 iDir, const bool bWanderSensibly = true)
        : CTaskComplexWander(iMoveState, iDir, bWanderSensibly, ms_fTargetRadius)
    {
    }
    virtual ~CTaskComplexWanderMedic() {}
    virtual CTask *Clone() const
    {
        return new CTaskComplexWanderMedic(m_iMoveState, m_iDir, m_bWanderSensibly);
    }
    virtual int GetWanderType() const { return WANDER_TYPE_MEDIC; }
    virtual void ScanForStuff(CPed *pPed) {}
};

// 0x34 bytes
class CTaskComplexGoToPointAnyMeans : public CTaskComplex
{
public:
    static const float ms_fTargetRadius;
    static const float ms_fOnFootDistance;
private:
    CVector m_vTarget;  // 0x0c
    int m_iMoveState;  // 0x18
    float m_fTargetRadius;  // 0x1c
    CVehicle *m_pTargetVehicle;  // 0x20
    int m_iDesiredCarModel;  // 0x24
    CTaskTimer m_forceMakeCarTimer;  // 0x28
public:
    CTaskComplexGoToPointAnyMeans(const int, const CVector &, const float, const int);
    CTaskComplexGoToPointAnyMeans(const int, const CVector &, CVehicle *, const float, const int);
    virtual ~CTaskComplexGoToPointAnyMeans();
    virtual CTask *Clone() const
    {
        return new CTaskComplexGoToPointAnyMeans(m_iMoveState, m_vTarget, m_pTargetVehicle, m_fTargetRadius,
                                                 m_iDesiredCarModel);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GO_TO_POINT_ANY_MEANS; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetTarget(const CVector &);
private:
    CTask *CreateSubTask(const int iTaskType, CPed *pPed) const;
};

// 0x28 bytes
class CTaskComplexTurnToFaceEntityOrCoord : public CTaskComplex
{
    CEntity *m_pEntity;
    bool m_bFacingEntity;
    CVector m_vTarget;
    float m_fHeadingChangeRateFrac;
    float m_fHeadingTolerance;
public:
    CTaskComplexTurnToFaceEntityOrCoord(CEntity *, const float, const float);
    CTaskComplexTurnToFaceEntityOrCoord(const CVector &, const float, const float);
    virtual ~CTaskComplexTurnToFaceEntityOrCoord();
    virtual CTask *Clone() const
    {
        if (m_bFacingEntity)
            return new CTaskComplexTurnToFaceEntityOrCoord(m_pEntity, m_fHeadingChangeRateFrac, m_fHeadingTolerance);
        return new CTaskComplexTurnToFaceEntityOrCoord(m_vTarget, m_fHeadingChangeRateFrac, m_fHeadingTolerance);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
private:
    float ComputeTargetHeading(CPed *pPed) const;
};

// 0x38 bytes (its constructor's copy in Events.cpp, 48e4f0)
class CTaskComplexWanderStandard : public CTaskComplexWander
{
public:
    static const int ms_iScanPeriod;
    static const float ms_fChatRange;
    static const float ms_fSexyVehicleRange;
    static const int ms_iScanFreeTime;
private:
    CTaskTimer m_timer;  // 0x28
    int m_iMinNextScanTime;  // 0x34
public:
    CTaskComplexWanderStandard(const int iMoveState, const UINT8 iDir, const bool bWanderSensibly = true)
        : CTaskComplexWander(iMoveState, iDir, bWanderSensibly, ms_fTargetRadius),
          m_iMinNextScanTime(0)
    {
    }
    virtual ~CTaskComplexWanderStandard() {}
    virtual CTask *Clone() const
    {
        return new CTaskComplexWanderStandard(m_iMoveState, m_iDir, m_bWanderSensibly);
    }
    virtual int GetWanderType() const { return WANDER_TYPE_STANDARD; }
    virtual void ScanForStuff(CPed *pPed);
    void SetNextScanTime(int32 time);
private:
    void ScanForEffects(CPed *pPed);
    bool LookForChatPartners(CPed *pPed);
    bool LookForSexyCars(CPed *pPed);
    bool LookForGangMembers(CPed *pPed);
    bool WillChat(const CPed &ped, const CPed &otherPed) const;
    void SetNextMinScanTime(CPed *pPed);
};

// 0x50 bytes with CTaskComplexBeCop, which adds nothing
class CTaskComplexWanderCop : public CTaskComplexWander
{
public:
    static const int ms_iScanPeriod;
    static const float ms_fCriminalRange;
    static const float ms_fHasslePedRange;
    static const float ms_fCrimeDetectionRange;
    static const int ms_iCriminalScanFreeTime;
    static const int ms_iHasslePedFreeTime;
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
    virtual CTask *Clone() const { return new CTaskComplexWanderCop(m_iMoveState, m_iDir); }
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual int GetWanderType() const { return WANDER_TYPE_COP; }
    virtual void ScanForStuff(CPed *pPed);
private:
    void LookForCarAlarms(CPed *pPed);
    void LookForStolenCopCars(CPed *pPed);
    bool LookForCriminals(CPed *pPed);
    bool ShouldPursuePlayer(CPed *pPed) const;
};

// 0x38 bytes (its constructor's copy in Events.cpp, 48e610)
class CTaskComplexWanderCriminal : public CTaskComplexWander
{
public:
    static const int ms_iScanPeriod;
    static const int ms_iStealCarScanFreeTime;
private:
    CTaskTimer m_timer;  // 0x28
    int m_iMinNextStealCarScanTime;  // 0x34
public:
    CTaskComplexWanderCriminal(const int iMoveState, const UINT8 iDir, const bool bWanderSensibly = true)
        : CTaskComplexWander(iMoveState, iDir, bWanderSensibly, ms_fTargetRadius),
          m_iMinNextStealCarScanTime(0)
    {
    }
    virtual ~CTaskComplexWanderCriminal() {}
    virtual CTask *Clone() const
    {
        return new CTaskComplexWanderCriminal(m_iMoveState, m_iDir, m_bWanderSensibly);
    }
    virtual int GetWanderType() const { return WANDER_TYPE_CRIMINAL; }
    virtual void ScanForStuff(CPed *pPed);
private:
    void LookForCarsToSteal(CPed *pPed);
};

// 0x3c bytes (Clone's new)
class CTaskComplexWanderProstitute : public CTaskComplexWanderStandard
{
public:
    static const uint32 ms_iPunterScanFreq;
private:
    uint32 m_iTimeToNextScanForPunters;  // 0x38
public:
    CTaskComplexWanderProstitute(const int, const UINT8, const bool);
    virtual ~CTaskComplexWanderProstitute() {}
    virtual CTask *Clone() const
    {
        return new CTaskComplexWanderProstitute(m_iMoveState, m_iDir, m_bWanderSensibly);
    }
    virtual int GetWanderType() const { return WANDER_TYPE_PROSTITUTE; }
    virtual void ScanForStuff(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
};

class CTaskComplexWanderGang : public CTaskComplexWander
{
public:
    CTaskTimer m_timer;  // 0x28
    int32 m_minWanderTime;  // 0x34
    CTaskComplexWanderGang(const int, const UINT8, int32, const bool = true, float = ms_fTargetRadius);
    virtual ~CTaskComplexWanderGang() {}
    virtual CTask *Clone() const
    {
        return new CTaskComplexWanderGang(m_iMoveState, m_iDir, m_minWanderTime, m_bWanderSensibly);
    }
    virtual int GetWanderType() const { return WANDER_TYPE_GANG; }
    virtual void ScanForStuff(CPed *pPed) {}
    bool8 CanJoinGang();
    float GetDistanceSqToNode(CPed *pPed);
};

class CPatrolRoute;

// 0x30 bytes
class CTaskComplexFollowPatrolRoute : public CTaskComplex
{
public:
    static const float ms_fTargetRadius;
    static const float ms_fSlowDownDistance;
    static CPatrolRoute ms_patrolRoute;
private:
    int16 m_iMode;  // 0x0c
    int16 m_iRouteTraversals;  // 0x0e
    int16 m_iMoveState;  // 0x10
    int16 m_iProgress;  // 0x12
    float m_fTargetRadius;  // 0x14
    float m_fSlowDownDistance;  // 0x18
    CPatrolRoute *m_pRoute;  // 0x1c
    uint32 m_bNewRoute : 1;  // 0x20
    uint32 m_bIsAborting : 1;
    CVector m_PedPositionWhenAborted;  // 0x24
public:
    CTaskComplexFollowPatrolRoute(const int, const CPatrolRoute &, const int, const float, const float);
    virtual ~CTaskComplexFollowPatrolRoute();
    virtual CTask *Clone() const
    {
        return new CTaskComplexFollowPatrolRoute(m_iMoveState, *m_pRoute, m_iMode, m_fTargetRadius,
                                                 m_fSlowDownDistance);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_FOLLOW_PATROL_ROUTE; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetRoute(const CPatrolRoute &route, const float fTargetRadius, const float fSlowDownDistance,
                  const bool bForce);
private:
    int GetSubTaskType();
    CTask *CreateSubTask(const int iTaskType);
};

// 0x38 bytes, what CEntryExit::TransitionStarted allocates
class CTaskComplexGotoDoorAndOpen : public CTaskComplex
{
    CObject *m_pDoor;
    CVector m_target1;
    CVector m_target2;
    CTaskTimer m_timer;  // 0x28
    uint8 m_bDoor : 1;  // 0x34
    uint8 m_bOpenedDoor : 1;
    uint8 m_bDoorWasLocked : 1;
    uint8 m_bPlayerControlDisabled : 1;
public:
    CTaskComplexGotoDoorAndOpen(CObject *);
    CTaskComplexGotoDoorAndOpen(const CVector &, const CVector &);
    virtual ~CTaskComplexGotoDoorAndOpen();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GOTO_DOOR_AND_OPEN; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
private:
    // Android's TaskGoTo.h:1705-1706 and the DWARF; no unit defines it
    CTask *CreateSubTask(const int);
};

class CEntryExit;

// nothing on PC constructs it, so only its out-of-line members are in the binary
class CTaskComplexUseEntryExit : public CTaskComplex
{
    CEntryExit *m_pEE;  // 0x0c
    CEntryExit *m_pSpawnEE;  // 0x10
    uint8 m_bUsingEntryExit : 1;  // 0x14
public:
    CTaskComplexUseEntryExit(CEntryExit *pEE)
        : m_pEE(pEE),
          m_pSpawnEE(NULL),
          m_bUsingEntryExit(false)
    {
    }
    virtual ~CTaskComplexUseEntryExit() {}
    virtual CTask *Clone() const { return new CTaskComplexUseEntryExit(m_pEE); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_USE_ENTRYEXIT; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
private:
    void UseEntryExit(CPed *pPed);
};

class CTaskComplexInvestigateDisturbance : public CTaskComplex
{
    CVector m_vTargetPos;
    CEntity *m_pSourceEntity;
public:
    CTaskComplexInvestigateDisturbance(const CVector &, CEntity *);
    virtual ~CTaskComplexInvestigateDisturbance();
    virtual CTask *Clone() const
    {
        return new CTaskComplexInvestigateDisturbance(m_vTargetPos, m_pSourceEntity);
    }
    virtual int GetTaskType() const
    {
        return CTaskTypes::TASK_COMPLEX_INVESTIGATE_DISTURBANCE;
    }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

// Android's; PC's layout isn't checked, as only the constructor is called (CRunningScript::ProcessCommands2000To2099).
class CTaskSimpleSlideToCoord : public CTaskSimpleRunNamedAnim
{
public:
    static const float ms_fPosAccuracy;
    static const float ms_fHeadingAccuracy;
private:
    CVector m_vPos;
    float m_fHeading;
    float m_fSpeed;
    uint8 m_bFirstTime : 1;
    uint8 m_bRunningAnim : 1;
    int m_iTimer;
public:
    CTaskSimpleSlideToCoord(const CVector &, const float, const float);
    CTaskSimpleSlideToCoord(const CVector &, const float, const float, const char *, const char *, const int32,
                            const float, const bool, const int);
    virtual ~CTaskSimpleSlideToCoord();  // vtable 0
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 7
    virtual CTask *Clone() const
    {
        if (m_bRunningAnim)
            return new CTaskSimpleSlideToCoord(m_vPos, m_fHeading, m_fSpeed, m_animName, m_animGroupName, m_flags,
                                               m_fBlendDelta, m_bRunInSequence, m_iTime);
        else
            return new CTaskSimpleSlideToCoord(m_vPos, m_fHeading, m_fSpeed);
    }  // vtable 2 (inline in Android)
    virtual int GetTaskType() const
    {
        return CTaskTypes::TASK_SIMPLE_SLIDE_TO_COORD;
    }  // vtable 5 (inline in Android)
    virtual bool ProcessPed(CPed *pPed);  // vtable 9
};

class CPedAttractor;

// 0x2c bytes (its constructor, 66b640)
class CTaskComplexGoToAttractor : public CTaskComplex
{
    CPedAttractor *m_pAttractor;
    CVector m_vAttractPos;
    float m_fAttractHeading;
    float m_fAttractTime;
    int m_iSlot;
    int m_iMoveState;
public:
    CTaskComplexGoToAttractor(CPedAttractor *, const CVector &, const float, const float, const int, const int);
    virtual ~CTaskComplexGoToAttractor();
    virtual CTask *Clone() const
    {
        return new CTaskComplexGoToAttractor(m_pAttractor, m_vAttractPos, m_fAttractHeading, m_fAttractTime, m_iSlot,
                                             m_iMoveState);
    }  // inline in Android's
    virtual int GetTaskType() const
    {
        return CTaskTypes::TASK_COMPLEX_GO_TO_ATTRACTOR;
    }  // inline in Android's
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    const CVector &GetAttractPos() const { return m_vAttractPos; }
};

class CTaskComplexFollowNodeRouteShooting : public CTaskComplexFollowNodeRoute
{
public:
    static int ms_iShootTime;
    static int ms_iShootRecoverTime;
private:
    CPed *m_pTargetPed;  // 0x60
    CTaskTimer m_gunTimer;  // 0x64
public:
    // inline in Android's, and in none of this file's code
    CTaskComplexFollowNodeRouteShooting(const int iMoveState, const CVector &vTarget, CPed *pTargetPed,
                                        const float fTargetRadius, const float fSlowDownDistance,
                                        const float fFollowNodeThresholdHeightChange,
                                        const bool bKeepNodesHeadingAwayFromTarget, const int iTime);
    virtual ~CTaskComplexFollowNodeRouteShooting();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE_SHOOTING; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};
