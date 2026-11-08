// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Maths/Vector.h"
#include "Task.h"
#include "TaskTypes.h"

class CTaskSimpleGetUp
{
public:
    static void FinishAnimGetUpCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleFall : public CTaskSimple
{
public:
    static const float ms_fFallingLoopStart;
    static const float ms_fFallingLoopEnd;
private:
    bool m_bIsFinished;  // 0x08
    AnimationId m_animID;  // 0x0c
    AssocGroupId m_animGroup;  // 0x10
    CAnimBlendAssociation *m_pAnim;  // 0x14
    uint32 m_nPauseLength;
    uint32 m_nPauseCountdown;
public:
    CTaskSimpleFall(const AnimationId, const AssocGroupId, uint32);
    virtual ~CTaskSimpleFall();  // vtable 0
    // FAKEMATCH (#1157): Clone and GetTaskType are inline in Android, but their inline bodies swap two loads in
    // CEventHandler::ComputePotentialPedCollideResponse (4c2610), so they're declared out of line
    virtual CTask *Clone() const;  // vtable 2
    virtual int GetTaskType() const;  // vtable 5
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 7
    virtual bool ProcessPed(CPed *pPed);  // vtable 9
    CAnimBlendAssociation *GetAnim() { return m_pAnim; }
    static void FinishAnimFallCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleJump
{
public:
    static void FinishAnimLaunchCB(CAnimBlendAssociation *pAnim, void *pData);
};

// Android's eClimbHeights
enum
{
    CLIMB_NOT_READY,
    CLIMB_GRAB,
    CLIMB_PULLUP,
    CLIMB_STANDUP,
    CLIMB_FINISHED,
    CLIMB_VAULT,
    CLIMB_FINISHED_V,
};

class CTaskSimpleClimb
{
public:
    // sub_6803a0: it calls ScanToGrab (sub_67fd30) with the last three arguments false, as Android's does
    static CEntity *TestForClimb(CPed *pPed, CVector &vecTargetPos, float &fGrabHeading, uint8 &nSurfaceType,
                                 bool bLaunch);
    // CPhysical::CheckCollision reads it inline, a byte at 0xe, as Android's
    bool GetSkipLegCollision()
    {
        return m_nHeightForPos == CLIMB_GRAB || m_nHeightForPos == CLIMB_PULLUP || m_nHeightForPos == CLIMB_STANDUP ||
               m_nHeightForPos == CLIMB_VAULT;
    }
private:
    uint8 _pad0[0xe];  // 0x0: CTaskSimple and Android's flags, not declared yet
    int8 m_nHeightForPos;  // 0xe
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
    CTaskComplexFallAndGetUp(const AnimationId, const AssocGroupId, const int);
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

// 0x24 bytes, as CTaskComplexDie::CreateFirstSubTask allocates it
class CTaskComplexFallToDeath : public CTaskComplex
{
    CVector m_NudgeVec;
    AnimationId m_KnockedBackAnimID;
    AnimationId m_DeathAnimID;
    uint8 m_NudgeDir;
    uint8 m_bReadyToDie : 1;
    uint8 m_bDying : 1;
    uint8 m_bLandedWithImpact : 1;
    uint8 m_bFallingOverRailing : 1;
    uint8 m_bTumbleWhilstFalling : 1;
public:
    CTaskComplexFallToDeath(const int, const CVector &, bool, bool);
    virtual ~CTaskComplexFallToDeath();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexGetUpAndStandStill : public CTaskComplex
{
public:
    CTaskComplexGetUpAndStandStill();
    virtual ~CTaskComplexGetUpAndStandStill();  // vtable 0
    virtual CTask *Clone() const { return new CTaskComplexGetUpAndStandStill(); }  // vtable 1
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GET_UP_AND_STAND_STILL; }  // vtable 4
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 8
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 9
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 10
};

class CTaskComplexInAirAndLand : public CTaskComplex
{
    uint8 m_bIsJumping;
    uint8 m_bIsFallingToDeath;
    uint8 m_bDisableClimb;
public:
    CTaskComplexInAirAndLand(bool, bool);
    virtual ~CTaskComplexInAirAndLand();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexStuckInAir : public CTaskComplex
{
public:
    CTaskComplexStuckInAir();
    virtual ~CTaskComplexStuckInAir();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexJump : public CTaskComplex
{
    int32 m_nForceClimb;
    bool m_bUsePlayerLaunchForce;
public:
    // m_nForceClimb's values (the DWARF's anonymous enum, TaskJumpFall.h:597): no climbing, climb if an edge is found,
    // always try to climb
    enum
    {
        CLIMB_DISABLE = -1,
        CLIMB_OK,
        CLIMB_FORCE,
    };

    CTaskComplexJump(int32);
    virtual ~CTaskComplexJump();
    virtual CTask *Clone() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetUsePlayerLaunchForce(const bool b) { m_bUsePlayerLaunchForce = b; }
};

// 0x14 bytes (ProcessCommands1900To1999's new)
class CTaskComplexClimb : public CTaskComplexJump
{
public:
    // inline in Android's, with Clone, GetTaskType and the destructor; ProcessCommands1900To1999 calls a copy (46a630)
    CTaskComplexClimb();
};

class FxSystem_c;
struct RpClump;

// 0x70 bytes (ProcessCommands1900To1999's new)
class CTaskSimpleJetPack : public CTaskSimple
{
    bool8 m_bIsFinished;
    bool8 m_bAddedIdleAnim;
    bool8 m_bAnimsReferenced;
    bool8 m_bAttackButtonPressed;
    bool8 m_bSwitchedWeapons;
    int8 m_nThrustStop;
    int8 m_nThrustFwd;
    float m_fThrustStrafe;
    float m_fThrustAngle;
    float m_fLegSwingFwd;
    float m_fLegSwingSide;
    float m_fLegTwist;
    float m_fLegSwingFwdSpeed;
    float m_fLegSwingSideSpeed;
    float m_fLegTwistSpeed;
    CVector m_vecOldSpeed;  // 0x30
    float m_fOldHeading;
    RpClump *m_pJetPackClump;
    CAnimBlendAssociation *m_pAnim;
    CVector m_vecTargetPos;  // 0x48
    float m_fCruiseHeight;
    int32 m_nHoverTime;
    uint32 m_nStartHover;
    CEntity *m_pTargetEnt;  // 0x60
    FxSystem_c *m_pFxSysL;
    FxSystem_c *m_pFxSysR;
    float m_fxKeyTime;  // 0x6c
public:
    CTaskSimpleJetPack(const CVector *, float, int32, CEntity *);
    virtual ~CTaskSimpleJetPack();  // vtable 0
    virtual CTask *Clone() const;  // inline in Android's
    virtual int GetTaskType() const;  // inline in Android's
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    void RenderJetPack(CPed *pPed);
    void ApplyRollAndPitch(CPed *pPed);
    void DropJetPack(CPed *pPed);
};
