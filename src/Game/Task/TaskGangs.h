// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimManager.h"
#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../Peds/Ped.h"
#include "Task.h"
#include "TaskGoTo.h"
#include "TaskTimer.h"
#include "TaskTypes.h"

class CEntity;
class CEvent;
class CPed;
class CPedGroup;
class CTask;
class CVehicle;

// 0x38 bytes
class CTaskComplexGangLeader : public CTaskComplex
{
    CPedGroup *m_pPedGroup;  // 0xc
    CTaskTimer m_wanderTimer;  // 0x10
    CTaskTimer m_scanTimer;  // 0x1c
    CTaskTimer m_exhaleTimer;  // 0x28
    bool8 m_animsReferenced;  // 0x34
public:
    CTaskComplexGangLeader(CPedGroup *);
    virtual ~CTaskComplexGangLeader();
    virtual CTask *Clone() const { return new CTaskComplexGangLeader(m_pPedGroup); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GANG_LEADER; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual void ScanForStuff(CPed *pPed);
    static AnimationId GetRandomGangAmbientAnim(CPed *pPed, CEntity *objectBeingHeld);
    static AnimationId GetDrinkAnim(CPed *pPed);
    static AnimationId GetSmokeAnim(CPed *pPed);
    static bool8 ShouldLoadGangAnims();
    static void DoGangAbuseSpeech(CPed *pPed1, CPed *pPed2);
    static void DoGangAttackSpeech(CPed *pPed1, CPed *pPed2);
    static CPed *TryToPassObject(CPed *pPed, CPedGroup *pPedGroup);
};

class CTaskSimpleGoToPointFine : public CTaskSimpleGoTo
{
    float m_moveBlendRatio;
public:
    CTaskSimpleGoToPointFine(float, CVector, float, CEntity *);
    virtual ~CTaskSimpleGoToPointFine();
    virtual CTask *Clone() const
    {
        return new CTaskSimpleGoToPointFine(m_moveBlendRatio, m_vTarget, m_fTargetRadius, NULL);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE; }
    void Finish(CPed *pPed);
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    void SetTargetPos(CVector targetPos);
    void SetMoveRatio(float moveRatio);
    static float BaseRatio(eMoveState movestate);
private:
    void SetBlendedMoveAnim(CPed *pPed);
};

// 0x58 bytes
class CTaskComplexTrackEntity : public CTaskComplex
{
    CEntity *m_pEntity;  // 0xc
    CVector m_offsetPos;  // 0x10
    bool8 m_useSprint;  // 0x1c
    int32 m_giveUpTime;  // 0x20
    float m_nodeRouteDist;  // 0x24
    float m_giveUpDist;  // 0x28
    bool8 m_localOffset;  // 0x2c
    CTaskTimer m_timer;  // 0x30
    float m_moveBlendRatio;  // 0x3c
    float m_targetBlendRatio;  // 0x40
    CVector m_targetPos;  // 0x44
    float m_distToTargetSq;  // 0x50
    bool8 m_entityStopped;  // 0x54
public:
    CTaskComplexTrackEntity(CEntity *, CVector, bool8, int32, float, float, bool8);
    virtual ~CTaskComplexTrackEntity();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_TRACK_ENTITY; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    float GetDistToTargetSq();
    void SetOffsetPos(CVector offsetPos);
private:
    void CalcTargetPos(CPed *pPed);
    void CalcMoveRatio(CPed *pPed);
};

// 0x44 bytes
class CTaskGangHassleVehicle : public CTaskComplex
{
public:
    enum
    {
        HVS_TRACKING_VEHICLE,
        HVS_ALIGNING_TO_VEHICLE,
        HVS_HASSLING_VEHICLE,
        HVS_ATTACKING_DRIVER,
    } PartnerType_e;  // 0xc
private:
    CVehicle *m_pVehicle;  // 0x10
    int32 m_posId;  // 0x14
    bool8 m_beAggressive;  // 0x18
    float m_targetRadius;  // 0x1c
    float m_bbOffset;  // 0x20
    CVector m_entityOffset;  // 0x24
    bool8 m_animsReferenced;  // 0x30
    int8 m_state;  // 0x31
    CPed *m_pDriver;  // 0x34
    CTaskTimer m_timer;  // 0x38
public:
    CTaskGangHassleVehicle(CVehicle *, int32, bool8, float, float);
    virtual ~CTaskGangHassleVehicle();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GANG_HASSLE_VEHICLE; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void CalcTargetOffset();
    float GetTargetHeading(CPed *pPed);
};

class CTaskGangHasslePed : public CTaskComplex
{
    CPed *m_pPed;  // 0xc
    int32 m_hassleType;  // 0x10
    int32 m_hassleTimeMin;  // 0x14
    int32 m_hassleTimeMax;  // 0x18
    bool8 m_animsReferenced;  // 0x1c
    CTaskTimer m_timer;  // 0x20
public:
    CTaskGangHasslePed(CPed *, int32, int32, int32);
    virtual ~CTaskGangHasslePed();
    virtual CTask *Clone() const
    {
        return new CTaskGangHasslePed(m_pPed, m_hassleType, m_hassleTimeMin, m_hassleTimeMax);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GANG_HASSLE_PED; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexStareAtPed : public CTaskComplex
{
    CPedGroup *m_pPedGroup;  // 0xc
    CPed *m_pPed;  // 0x10
    int32 m_timeout;  // 0x14
    CTaskTimer m_timer;  // 0x18
    bool8 m_lookInitialised;  // 0x24
    bool8 m_animsReferenced;  // 0x25
public:
    CTaskComplexStareAtPed(CPedGroup *, CPed *, int32);
    virtual ~CTaskComplexStareAtPed();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_STARE_AT_PED; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskSimpleDoHandSignal : public CTaskSimple
{
    bool8 m_initialised;
public:
    CTaskSimpleDoHandSignal();
    virtual ~CTaskSimpleDoHandSignal();
    virtual CTask *Clone() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_DO_HAND_SIGNAL; }
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskComplexSignalAtPed : public CTaskComplex
{
    CPed *m_pPed;
    int32 m_initialPause;
    bool8 m_playAnimAtEnd;
    bool8 m_animsReferenced;
public:
    CTaskComplexSignalAtPed(CPed *, int32, bool8);
    virtual ~CTaskComplexSignalAtPed();
    virtual CTask *Clone() const { return new CTaskComplexSignalAtPed(m_pPed, m_initialPause, m_playAnimAtEnd); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_SIGNAL_AT_PED; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskLeanOnVehicle : public CTaskSimple
{
    CEntity *m_pEntity;  // 0x8
    int32 m_duration;  // 0xc
    bool8 m_doInstantly;  // 0x10
    CAnimBlendAssociation *m_pAnim;  // 0x14
    AnimationId m_prevAnimId;  // 0x18
    CTaskTimer m_taskTimer;  // 0x1c
    bool8 m_taskFinished;  // 0x28
    bool8 m_taskAborting;  // 0x29
    bool8 m_taskAborted;  // 0x2a
public:
    CTaskLeanOnVehicle(CEntity *, int32, bool8);
    virtual ~CTaskLeanOnVehicle();
    virtual CTask *Clone() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_LEAN_ON_VEHICLE; }
    virtual bool ProcessPed(CPed *pPed);
private:
    static void FinishAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};

// 0x30 bytes
class CTaskComplexPassObject : public CTaskComplex
{
    CPed *m_pPed;  // 0xc
    bool8 m_isPasser;  // 0x10
    CVector m_targetPos;  // 0x14
    CTaskTimer m_timer;  // 0x20
    CEntity *m_pEntity;  // 0x2c
public:
    CTaskComplexPassObject(CPed *, bool8);
    virtual ~CTaskComplexPassObject();
    virtual CTask *Clone() const { return new CTaskComplexPassObject(m_pPed, m_isPasser); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_PASS_OBJECT; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void AbortIK(CPed *pPed);
};

// 0x30 bytes
class CTaskComplexProstituteSolicit : public CTaskComplex
{
public:
    static const float ms_fMaxSolicitDistanceSqr;
    static const int ms_iGiveUpTime;
    static const float ms_fMaxSolicitSpeedSqr;
    static const float ms_fSlowEnoughSpeedForSexSqr;
    static const float ms_fMinSecludedDistForSexSqr;
    static const float ms_fTooCloseDistForSexSqr;
    static const int ms_iScanForPedsFreq;
    static const float ms_fGiveUpDistanceSqr;
    static const int ms_iChargePerSec;
    static const int ms_iHealthPerSec;
    static const int ms_iShagFreqSlow;
    static const int ms_iShagFreqMid;
    static const int ms_iShagFreqFast;
private:
    CPed *m_pPunterPed;  // 0xc
    CVector m_InitialVehiclePos;  // 0x10
    uint32 m_iLastTimeCarMoving;  // 0x1c
    uint32 m_iNextTimeToScanForPeds;  // 0x20
    uint32 m_iSecondsCounter;  // 0x24
    int16 m_iShaggingFreq;  // 0x28
    int16 m_iShagTimeLeft;  // 0x2a
    uint16 m_bWaitingToStopInSecludedSpot : 1;  // 0x2c
    uint16 m_bHavingSex : 1;
    uint16 m_bHadEnough : 1;
    uint16 m_bPedsNearby : 1;
    uint16 m_bPedsReallyNear : 1;
    uint16 m_bCopNearby : 1;
    uint16 m_bFirstTime : 1;
    uint16 m_bWaitAfterEnteringCar : 1;
    uint16 m_bSexCamModeEnabled : 1;
    uint16 m_bDoSexAudio : 1;
    uint16 m_bAgreedToSex : 1;
    uint16 m_bNoMoreHealth : 1;
    uint16 m_bHavePrintedSecludedMessage : 1;
public:
    CTaskComplexProstituteSolicit(CPed *);
    virtual ~CTaskComplexProstituteSolicit();
    virtual CTask *Clone() const { return new CTaskComplexProstituteSolicit(m_pPunterPed); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_PROSTITUTE_SOLICIT; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    static bool IsTaskValid(CPed *pProzzyPed, CPed *pPunterPed);
    static void GetRidOfPlayerProstitute();
    bool IsInSexCamMode() { return m_bSexCamModeEnabled; }
    // libGTASA's DWARF declares this (TaskGangs.h:888); no libGTASA unit defines it
    static CTask *CreateTask();
private:
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed);
    void SetHadEnough()
    {
        m_iShagTimeLeft = 0;
        m_bHadEnough = true;
    }
};

// 0x14 bytes
class CTaskComplexGangJoinRespond : public CTaskComplex
{
    bool8 m_response;  // 0xc
    bool8 m_animsReferenced;  // 0xd
    int32 m_attempts;  // 0x10
public:
    CTaskComplexGangJoinRespond(bool8);
    virtual ~CTaskComplexGangJoinRespond();
    virtual CTask *Clone() const { return new CTaskComplexGangJoinRespond(m_response); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GANG_JOIN_RESPOND; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    // libGTASA's DWARF declares this (TaskGangs.h:763); no libGTASA unit defines it
    static CTask *CreateTask();
};

class CTaskComplexGangFollower : public CTaskComplex
{
public:
    static const float ms_fDistFromLeaderCanStop;
    static const float ms_fDistFromLeaderCanStopSqr;
    static const float ms_fTargetSlowDownDist;
    static const float ms_fTargetSlowDownDistSqr;
    static const float ms_fLeaderIsMovingDeltaDistSqr;
    static const int ms_iMaxStaticCounter;
    static uint32 ms_nUseClimbing;
private:
    // only m_pLeader's offset is checked (CTaskComplexAvoidOtherPedWhileWandering::ControlSubTask)
    CPedGroup *m_pPedGroup;  // 0x0c
    CPed *m_pLeader;  // 0x10
    CVector m_leaderInitialPos;
    CVector m_offsetPos;
    CVector m_initialOffsetPos;
    float m_targetRadius;
    uint8 m_groupMembershipIndex;
    uint8 m_animsReferenced : 1;
    uint8 m_leaveGroup : 1;
    uint8 m_followLeader : 1;
    uint8 m_inPlayersGroup : 1;
    uint8 m_usingStandingStillOffsets : 1;
    CTaskTimer m_exhaleTimer;
public:
    CTaskComplexGangFollower(CPedGroup *, CPed *, uint8, CVector, float);
    virtual ~CTaskComplexGangFollower();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GANG_FOLLOWER; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    CPed *GetLeader() { return m_pLeader; }
    void SetFollowLeader(bool8 val);
    CVector GetOffset();
    void SetOffset(CVector offset) { m_offsetPos = offset; }
    void CalculateOffsetPosition(CVector &outVec);
};

// 0x24 bytes
class CTaskGoToVehicleAndLean : public CTaskComplex
{
    CVehicle *m_pVehicle;  // 0xc
    int32 m_time;  // 0x10
    bool8 m_animsReferenced;  // 0x14
    bool8 m_onRHS;  // 0x15
    CVector m_targetPos;  // 0x18
public:
    CTaskGoToVehicleAndLean(CVehicle *, int32);
    virtual ~CTaskGoToVehicleAndLean();
    virtual CTask *Clone() const { return new CTaskGoToVehicleAndLean(m_pVehicle, m_time); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GOTO_VEHICLE_AND_LEAN; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    CVector CalcTargetPos(CPed *pPed);
    void DoTidyUp(CPed *pPed);
};
