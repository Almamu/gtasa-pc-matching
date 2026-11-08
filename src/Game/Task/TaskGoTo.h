// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "TaskTimer.h"
#include "TaskTypes.h"
#include "../Control/pathfind.h"
#include "../Maths/Vector.h"

class CEntity;
class CObject;
class CVehicle;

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
    void SetMoveState(const int iMoveState) { m_iMoveState = iMoveState; }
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
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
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
    const CVector &GetTarget() const { return m_vTarget; }
    CTaskComplexGoToPointAndStandStill(const int, const CVector &, const float, const float, const bool, const bool);
    virtual ~CTaskComplexGoToPointAndStandStill();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetMoveState(const int iMoveState) { m_iMoveState = iMoveState; }
    int GetMoveState() const { return m_iMoveState; }
    // out of line in the original (sub_46fe60)
    void SetTarget(const CVector &vTarget, const float fTargetRadius = ms_fTargetRadius,
                   const float fSlowDownDistance = ms_fSlowDownDistance, const bool bForce = false);
    void SetTrackingEntity(bool b) { m_bTrackingEntity = b; }
    bool WasTaskSuccessful() { return m_bWasSuccessful; }
};

// 0x60 bytes
class CTaskComplexFollowNodeRoute : public CTaskComplex
{
public:
    static const float ms_fSlowDownDistance;
    static const float ms_fFollowNodeThresholdHeightChange;
protected:
    CVector m_vTarget;  // 0xc
    int m_iMoveState;  // 0x18
    float m_fTargetRadius;  // 0x1c
    float m_fSlowDownDistance;  // 0x20
    float m_fFollowNodeThresholdHeightChange;  // 0x24
    CNodeAddress m_startNode;  // 0x28
    uint8 _pad2c[0x60 - 0x2c];  // 0x2c: not declared yet
public:
    CTaskComplexFollowNodeRoute(const int, const CVector &, const float, const float, const float, const bool,
                                const int, const bool);
    virtual ~CTaskComplexFollowNodeRoute();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual void StopTimer(const CEvent *pEvent);
    void SetStartNode(const CNodeAddress &startNode) { m_startNode = startNode; }
};

class CEntity;

class CTaskComplexGoToPointAiming : public CTaskComplex
{
    uint8 _pad0c[0x38 - 0xc];
public:
    static const float ms_fTargetRadius;
    static const float ms_fSlowDownDistance;
    CTaskComplexGoToPointAiming(const int, const CVector &, CEntity *, CVector, const float, const float);
    virtual ~CTaskComplexGoToPointAiming();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexGoToPointShooting : public CTaskComplexGoToPointAiming
{
public:
    CTaskComplexGoToPointShooting(const int, const CVector &, CEntity *, CVector, const float, const float);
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
    void SetDir(const int iDir);
    void ContinueFrom(const CTaskComplexWander &taskWander);
    void SetMoveState(const int iMoveState) { m_iMoveState = iMoveState; }
    static CTaskComplexWander *GetWanderTaskByPedType(const CPed &ped);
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
    virtual int GetWanderType() const { return 2; }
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
    virtual ~CTaskComplexTurnToFaceEntityOrCoord();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexWanderStandard : public CTaskComplex
{
    uint8 _pad0c[0x2c];
public:
    static const int ms_iScanFreeTime;
    void SetNextScanTime(int32 time);
    CTaskComplexWanderStandard(const int iMoveState, const uint8 iDir, const bool bWanderSensibly = true);
    virtual ~CTaskComplexWanderStandard();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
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

// 0x38 bytes, what CEntryExit::TransitionStarted allocates
class CTaskComplexGotoDoorAndOpen : public CTaskComplex
{
    CObject *m_pDoor;
    CVector m_target1;
    CVector m_target2;
    uint8 _pad28[0x10];  // 0x28: m_timer and the flags, not declared yet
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
    virtual CTask *Clone() const;  // inline in Android's
    virtual int GetTaskType() const;  // inline in Android's
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};
