// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Core/Entity.h"
#include "../Core/Timer.h"
#include "../Maths/Vector.h"
#include "../Maths/Vector2D.h"
#include "Task.h"
#include "TaskCar.h"
#include "TaskTimer.h"
#include "TaskTypes.h"

class CPed;
class CPedGroup;
class CPointRoute;

// the seek position calculators' types, as their GetSeekType()s return them: the DWARF's anonymous enum
// (TaskSeekEntity.h:18)
enum
{
    eCEntitySeekPosCalculator,
    eCEntitySeekPosCalculatorStandard,
    eCEntitySeekPosCalculatorRadiusAngleOffset,
    eCEntitySeekPosCalculatorXYOffset,
    eCEntitySeekPosCalculatorEntitySurface,
    eCEntitySeekPosCalculatorVehicleId,
    eCEntitySeekPosCalculatorDriving,
    eCEntitySeekPosCalculatorFixedPos,
};

class CEntitySeekPosCalculator
{
public:
    CEntitySeekPosCalculator() {}
    ~CEntitySeekPosCalculator() {}
    virtual void ComputeEntitySeekPos(const CPed &ped, const CEntity &entity, CVector &vSeekPos) const {}  // vtable 0
    static int GetSeekType() { return eCEntitySeekPosCalculator; }
};

class CEntitySeekPosCalculatorStandard : public CEntitySeekPosCalculator
{
public:
    CEntitySeekPosCalculatorStandard() {}
    ~CEntitySeekPosCalculatorStandard() {}
    virtual void ComputeEntitySeekPos(const CPed &ped, const CEntity &entity, CVector &vSeekPos) const
    {
        vSeekPos = entity.GetPosition();
    }  // vtable 0
    static int GetSeekType() { return eCEntitySeekPosCalculatorStandard; }
};

class CEntitySeekPosCalculatorRadiusAngleOffset : public CEntitySeekPosCalculator
{
    float m_fRadius;
    float m_fAngle;
public:
    // inline: CTaskComplexSeekCoverUntilTargetDead::CreateFirstSubTask inlines both constructors
    CEntitySeekPosCalculatorRadiusAngleOffset()
        : m_fRadius(0.0f),
          m_fAngle(0.0f)
    {
    }
    CEntitySeekPosCalculatorRadiusAngleOffset(const float fRadius, const float fAngle)
        : m_fRadius(fRadius),
          m_fAngle(fAngle)
    {
    }
    ~CEntitySeekPosCalculatorRadiusAngleOffset() {}
    virtual void ComputeEntitySeekPos(const CPed &ped, const CEntity &entity, CVector &vSeekPos) const;  // vtable 0
    static int GetSeekType() { return eCEntitySeekPosCalculatorRadiusAngleOffset; }
};

class CEntitySeekPosCalculatorXYOffset : public CEntitySeekPosCalculator
{
    CVector m_vOffset;
public:
    CEntitySeekPosCalculatorXYOffset()
        : m_vOffset(0.0f, 0.0f, 0.0f)
    {
    }
    CEntitySeekPosCalculatorXYOffset(const CVector &vOffset)
        : m_vOffset(vOffset)
    {
    }
    ~CEntitySeekPosCalculatorXYOffset() {}
    void SetOffset(CVector offset) { m_vOffset = offset; }
    virtual void ComputeEntitySeekPos(const CPed &ped, const CEntity &entity, CVector &vSeekPos) const;  // vtable 0
    static int GetSeekType() { return eCEntitySeekPosCalculatorXYOffset; }
};

class CEntitySeekPosCalculatorEntitySurface : public CEntitySeekPosCalculator
{
public:
    CEntitySeekPosCalculatorEntitySurface() {}
    ~CEntitySeekPosCalculatorEntitySurface() {}
    virtual void ComputeEntitySeekPos(const CPed &ped, const CEntity &entity, CVector &vSeekPos) const;  // vtable 0
    static int GetSeekType() { return eCEntitySeekPosCalculatorEntitySurface; }
};

class CEntitySeekPosCalculatorVehicleId : public CEntitySeekPosCalculator
{
    int32 m_posId;
public:
    CEntitySeekPosCalculatorVehicleId()
        : m_posId(0)
    {
    }
    CEntitySeekPosCalculatorVehicleId(int32);
    ~CEntitySeekPosCalculatorVehicleId() {}
    virtual void ComputeEntitySeekPos(const CPed &ped, const CEntity &entity, CVector &vSeekPos) const;  // vtable 0
    static int GetSeekType() { return eCEntitySeekPosCalculatorVehicleId; }
};

class CEntitySeekPosCalculatorDriving : public CEntitySeekPosCalculator
{
    CVector m_vOffset;
public:
    CEntitySeekPosCalculatorDriving()
        : m_vOffset(0.0f, 0.0f, 0.0f)
    {
    }
    ~CEntitySeekPosCalculatorDriving() {}
    virtual void ComputeEntitySeekPos(const CPed &ped, const CEntity &entity, CVector &vSeekPos) const;  // vtable 0
    static int GetSeekType() { return eCEntitySeekPosCalculatorDriving; }
};

class CEntitySeekPosCalculatorFixedPos : public CEntitySeekPosCalculator
{
    CVector m_vecPos;
public:
    CEntitySeekPosCalculatorFixedPos()
        : m_vecPos(0.0f, 0.0f, 0.0f)
    {
    }
    CEntitySeekPosCalculatorFixedPos(const CVector &vecPos)
        : m_vecPos(vecPos)
    {
    }
    ~CEntitySeekPosCalculatorFixedPos() {}
    virtual void ComputeEntitySeekPos(const CPed &ped, const CEntity &entity, CVector &vSeekPos) const;  // vtable 0
    static int GetSeekType() { return eCEntitySeekPosCalculatorFixedPos; }
};


// declared only: the original's copies are outside this file, and nothing here needs their bodies. Android defines
// the members below in this header; script9.cpp, whose copies of the CEntitySeekPosCalculatorRadiusAngleOffset
// instance are the original's, defines them for itself, as this file's callers call the constructor. The three static
// constants are defined after the class, as the original's header has them
template <typename T>
class CTaskComplexSeekEntity : public CTaskComplex
{
public:
    static const float ms_fTargetRadius;
    static const float ms_fSlowDownDistance;
    static const float ms_fFollowNodeThresholdHeightChange;
    CTaskComplexSeekEntity(CEntity *pEntity, const int iMaxSeekTime, const int iPeriod, const float fTargetRadius,
                           const float fSlowDownDistance, const float fFollowNodeThresholdHeightChange,
                           const bool8 bPlayTiredAnim, const bool8 bFaceEntityWhenDone = true);
    virtual ~CTaskComplexSeekEntity();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetEntitySeekPosCalculator(const T &seekPosCalculator) { m_entitySeekPosCalculator = seekPosCalculator; }
    CEntity *GetSeekEntity() const { return m_pEntity; }
    void SetTargetRadius(const float fTargetRadius)
    {
        if (fTargetRadius != m_fTargetRadius)
        {
            m_fTargetRadius = fTargetRadius;
            m_scanTimer.Set(CTimer::GetTimeInMilliseconds(), 0);
        }
    }
    void SetMoveState(const int iMoveState) { m_iMoveState = iMoveState; }
    bool AchievedSeekEntity() const { return m_bAchievedSeekEntity; }
    void SetMaximumMoveState(int m) { m_iMoveState = m; }
    void SetTrackingEntity(bool8 bTrackingEntity) { m_bTrackingEntity = bTrackingEntity; }
    void SetGoToPointDistance(float fDistance) { m_fGoToPointDistance = fDistance; }
    T *GetEntitySeekPosCalculator() { return &m_entitySeekPosCalculator; }
    float GetSlowDownDistance() const { return m_fSlowDownDistance; }
protected:
    CEntity *m_pEntity;
    int m_iMaxSeekTime;
    int m_iPeriod;
    float m_fTargetRadius;
    float m_fSlowDownDistance;
    float m_fGoToPointDistance;
    float m_fFollowNodeThresholdHeightChange;
    CTaskTimer m_scanTimer;
    CTaskTimer m_seekTimer;
    T m_entitySeekPosCalculator;
    int m_iMoveState;
    uint8 m_bPlayTiredAnim : 1;
    uint8 m_bFaceEntityWhenDone : 1;
    uint8 m_bAchievedSeekEntity : 1;
    uint8 m_bTrackingEntity : 1;
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed) const;
    CVector ComputeSeekPos(const CPed *pPed) const;
};

// libGTASA has a definition of these for each instance in every unit that uses it (script8/9/10, EventHandler,
// PedGroup, TaskAttack, TaskGangs, TaskGoTo, TaskPartner, TaskPolice, TaskSeekEntity, train), so they're the
// header's. Its clang folded them away; the values are PC's (each instance's copy sits in the first unit in link order
// that uses it: Standard's in script10.cpp and EventHandler.cpp, RadiusAngleOffset's in script9.cpp, XYOffset's in
// TaskGangs.cpp, FixedPos' in TaskGoTo.cpp)
template <typename T>
const float CTaskComplexSeekEntity<T>::ms_fTargetRadius = 1.0f;
template <typename T>
const float CTaskComplexSeekEntity<T>::ms_fSlowDownDistance = 2.0f;
template <typename T>
const float CTaskComplexSeekEntity<T>::ms_fFollowNodeThresholdHeightChange = 2.0f;

typedef class CTaskComplexSeekEntity<CEntitySeekPosCalculator> TTaskComplexSeekEntityBase;
typedef class CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> TTaskComplexSeekEntityStandard;
typedef class CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset> TTaskComplexSeekEntityXYOffset;
typedef class CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset> TTaskComplexSeekEntityRadiusAngleOffset;
typedef class CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos> TTaskComplexSeekEntityFixedPos;

class CFollowLeaderOffSets
{
public:
    // Android's names: the DWARF's anonymous enum in CFollowLeaderOffSets (TaskSeekEntity.h:829)
    enum
    {
        LEFT_FRONT,
        CENTRE_FRONT,
        RIGHT_FRONT,
        LEFT_CENTRE,
        RIGHT_CENTRE,
        LEFT_REAR,
        CENTRE_REAR,
        RIGHT_REAR,
        MAX_NUM_OFFSETS,
    };
private:
    CVector2D m_offsets[MAX_NUM_OFFSETS];
    CVector2D m_movingOffsets[MAX_NUM_OFFSETS];
    float m_fScale;
public:
    // an if chain: the out-of-line copy (611f20, filed under Population.cpp) compares one value after another with the
    // index preset to 0, where Android has switches
    const CVector2D &GetOffSet(const int x, const int y) const
    {
        int index = LEFT_FRONT;
        if (x == -1)
        {
            if (y == -1)
                index = LEFT_REAR;
            else if (y == 0)
                index = LEFT_CENTRE;
            else if (y == 1)
                index = LEFT_FRONT;
        }
        else if (x == 0)
        {
            if (y == -1)
                index = CENTRE_REAR;
            else if (y == 1)
                index = CENTRE_FRONT;
        }
        else if (x == 1)
        {
            if (y == -1)
                index = RIGHT_REAR;
            else if (y == 0)
                index = RIGHT_CENTRE;
            else if (y == 1)
                index = RIGHT_FRONT;
        }
        return GetOffSet(index);
    }
    const CVector2D &GetOffSet(const int i) const { return m_offsets[i]; }
    const CVector2D &GetMovingOffSet(const int i) const { return m_movingOffsets[i]; }
    float GetScale() const { return m_fScale; }
private:
    friend class CTaskComplexFollowLeaderInFormation;
    CFollowLeaderOffSets();
    // empty, but the static initialiser (852f10) hands it to atexit (nullsub_138)
    ~CFollowLeaderOffSets() {}
};

class CTaskComplexFollowLeaderInFormation : public CTaskComplex
{
public:
    static const CFollowLeaderOffSets ms_offsets;
    static const float ms_fMaxDistanceToLeader;
protected:
    CPedGroup *m_pPedGroup;
    CPed *m_pLeader;
    CVector m_vOffset;
    int m_iMoveState;
    float m_fMaxDistanceToLeader;
public:
    CTaskComplexFollowLeaderInFormation(CPedGroup *, CPed *, const int, const int, const float);
    CTaskComplexFollowLeaderInFormation(CPedGroup *, CPed *, const CVector &, const float);
    virtual ~CTaskComplexFollowLeaderInFormation();  // vtable 0
    virtual CTask *Clone() const
    {
        return new CTaskComplexFollowLeaderInFormation(m_pPedGroup, m_pLeader, m_vOffset, m_fMaxDistanceToLeader);
    }  // vtable 2
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_FOLLOW_LEADER_IN_FORMATION; }  // vtable 5
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 10
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 11
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 12
    const CPed *GetLeader() const { return m_pLeader; }
protected:
    CTask *CreateSubTask(const int iSubTaskType, const CPed *pPed);
};

template <typename T>
class CTaskComplexSeekEntityAnyMeans : public CTaskComplex
{
public:
    static const int ms_iPeriod;
    static const float ms_fTargetRadius;
    CTaskComplexSeekEntityAnyMeans(CEntity *pEntity, const int iPeriod = ms_iPeriod,
                                   const float fTargetRadius = ms_fTargetRadius);
    virtual ~CTaskComplexSeekEntityAnyMeans();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_SEEK_ENTITY_ANY_MEANS; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetEntitySeekPosCalculator(const T &entitySeekPosCalculator)
    {
        m_entitySeekPosCalculator = entitySeekPosCalculator;
    }
private:
    CEntity *m_pEntity;
    int m_iPeriod;
    float m_fTargetRadius;
    CTaskTimer m_scanTimer;
    T m_entitySeekPosCalculator;
    void ComputeSeekPos(const CPed *pPed, CVector &vSeekPos);
};

template <typename T>
const int CTaskComplexSeekEntityAnyMeans<T>::ms_iPeriod = 1000;
template <typename T>
const float CTaskComplexSeekEntityAnyMeans<T>::ms_fTargetRadius = 8.0f;

template <typename T>
CTaskComplexSeekEntityAnyMeans<T>::CTaskComplexSeekEntityAnyMeans(CEntity *pEntity, const int iPeriod,
                                                                  const float fTargetRadius)
    : m_pEntity(pEntity),
      m_iPeriod(iPeriod),
      m_fTargetRadius(fTargetRadius)
{
    if (m_pEntity)
    {
        m_pEntity->RegisterReference(&m_pEntity);
    }
}

template <typename T>
CTaskComplexSeekEntityAnyMeans<T>::~CTaskComplexSeekEntityAnyMeans()
{
    if (m_pEntity)
    {
        CLEAN_UP_REFERENCE(m_pEntity, &m_pEntity);
    }
}

template <typename T>
CTask *CTaskComplexSeekEntityAnyMeans<T>::Clone() const
{
    CTaskComplexSeekEntityAnyMeans<T> *pClone = new CTaskComplexSeekEntityAnyMeans<T>(m_pEntity);
    pClone->SetEntitySeekPosCalculator(m_entitySeekPosCalculator);
    return pClone;
}

template <typename T>
CTask *CTaskComplexSeekEntityAnyMeans<T>::CreateNextSubTask(CPed *pPed)
{
    return NULL;
}

template <typename T>
CTask *CTaskComplexSeekEntityAnyMeans<T>::CreateFirstSubTask(CPed *pPed)
{
    CVector vSeekPos;
    ComputeSeekPos(pPed, vSeekPos);
    const float fTargetRadius = m_fTargetRadius;
    m_scanTimer.Set(CTimer::GetTimeInMilliseconds(), m_iPeriod);
    return new CTaskComplexDriveToPoint(NULL, vSeekPos, 30.0f, 0, -1, fTargetRadius, 0);
}

template <typename T>
CTask *CTaskComplexSeekEntityAnyMeans<T>::ControlSubTask(CPed *pPed)
{
    if (m_pEntity == NULL)
    {
        return new CTaskComplexLeaveAnyCar(0, true, false);
    }

    if (m_scanTimer.IsOutOfTime())
    {
        m_scanTimer.Set(CTimer::GetTimeInMilliseconds(), m_iPeriod);
        CTaskComplexDriveToPoint *pTask = (CTaskComplexDriveToPoint *)m_pSubTask;
        CVector vSeekPos;
        ComputeSeekPos(pPed, vSeekPos);
        pTask->SetTarget(vSeekPos);
    }

    return m_pSubTask;
}

template <typename T>
void CTaskComplexSeekEntityAnyMeans<T>::ComputeSeekPos(const CPed *pPed, CVector &vSeekPos)
{
    m_entitySeekPosCalculator.ComputeEntitySeekPos(*pPed, *m_pEntity, vSeekPos);
}

typedef class CTaskComplexSeekEntityAnyMeans<CEntitySeekPosCalculatorXYOffset> TTaskComplexSeekEntityAnyMeansXYOffset;

class CTaskComplexFollowLeaderAnyMeans : public CTaskComplex
{
    CPedGroup *m_pPedGroup;
    CPed *m_pLeader;
    CVector m_vOffset;
    bool m_bUseAnyMeans;
public:
    CTaskComplexFollowLeaderAnyMeans(CPedGroup *, CPed *, const CVector &);
    virtual ~CTaskComplexFollowLeaderAnyMeans();  // vtable 0
    virtual CTask *Clone() const
    {
        return new CTaskComplexFollowLeaderAnyMeans(m_pPedGroup, m_pLeader, m_vOffset);
    }  // vtable 2
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_FOLLOW_LEADER_ANY_MEANS; }  // vtable 5
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 10
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 11
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 12
private:
    CTask *CreateSubTask(const int iSubTaskType, const CPed *pPed) const;
};

class CTaskComplexSeekEntityAiming : public CTaskComplex
{
    CEntity *m_pTargetEntity;
    float m_fSeekRadius;
    float m_fAimRadius;
public:
    CTaskComplexSeekEntityAiming(CEntity *pTargetEntity, const float fSeekRadius, const float fAimRadius);
    virtual ~CTaskComplexSeekEntityAiming();  // vtable 0
    virtual CTask *Clone() const
    {
        return new CTaskComplexSeekEntityAiming(m_pTargetEntity, m_fSeekRadius, m_fAimRadius);
    }  // vtable 2
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_SEEK_ENTITY_AIMING; }  // vtable 5
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 10
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 11
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 12
};

class CTaskComplexFollowPedFootsteps : public CTaskComplex
{
public:
    static const float ms_fKeepWithinRadius;
    static const float ms_fTooCloseRadius;
    static const float ms_fGotoPointRadius;
    static const float ms_fRunToKeepUpRadius;
    static const uint32 ms_iMsecsInterval;
    static const uint32 ms_iLosFreq;
    static const float ms_fSeekEntityRadius;
private:
    CPed *m_pTargetPed;
    uint32 m_LastTime;
    uint32 m_LastLosTime;
    CPointRoute *m_PointRoute;
    int16 m_MoveState;
    uint16 m_bLastLosClear : 1;
public:
    CTaskComplexFollowPedFootsteps(CPed *pTargetPed);
    virtual ~CTaskComplexFollowPedFootsteps();  // vtable 0
    virtual CTask *Clone() const { return new CTaskComplexFollowPedFootsteps(m_pTargetPed); }  // vtable 2
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_FOLLOW_PED_FOOTSTEPS; }  // vtable 5
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 7
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 10
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 11
    virtual CTask *CreateSubTask(const int iTaskType, const CPed *pPed);  // vtable 13
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 12
    CPed *GetTargetPed() const { return m_pTargetPed; }
};
