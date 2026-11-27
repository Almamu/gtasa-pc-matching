// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

#include "../Animation/AnimManager.h"
#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "Task.h"
#include "TaskTypes.h"

class CEntity;
class CEvent;
class CPed;
class CPlayerPed;
class FxSystem_c;

// 0x1c bytes (Clone's operator new). PC has no m_vecEdge, m_fEdgeHeading, m_nEdgeSurfaceType or m_pClimbEnt
class CTaskSimplePlayerOnFoot : public CTaskSimple
{
public:
    int32 m_nPlayerIdlesAnimBlock;  // 0x08
    uint32 m_nLastFrameProcessed;  // 0x0c
    uint32 m_nFightIdleMoveCount;  // 0x10
    float m_fControlSprint;  // 0x14
    CEntity *m_lastLookAtEntity;  // 0x18
    static float FIGHTER_HEADING_CHANGE_RATE;
    static float DUCK_HEADING_CHANGE_RATE;
    static float SPRINT_THRESHOLD;
    static float SPRINT_MAX;
    static float SPRINT_TAPADD;
    static float SPRINT_HOLDSUB;
    static float SPRINT_RELEASESUB;
    CTaskSimplePlayerOnFoot();
    virtual ~CTaskSimplePlayerOnFoot();  // vtable 0
    virtual CTask *Clone() const { return new CTaskSimplePlayerOnFoot(); }  // vtable 1
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_PLAYER_ON_FOOT; }  // vtable 4
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 6
    virtual bool ProcessPed(CPed *pPed);  // vtable 7
    void ProcessPlayerWeapon(CPlayerPed *pPlayerPed);
    // libGTASA's DWARF declares this (TaskPlayer.h:64); no libGTASA unit defines it: a payment (#2103)
    static CTask *CreateTask();
    void PlayerControlZelda(CPlayerPed *pPlayerPed, const bool bMoveOnly);
private:
    void PlayIdleAnimations(CPlayerPed *pPlayerPed);
    void PlayerControlZeldaWeapon(CPlayerPed *pPlayerPed);
    void PlayerControlFighter(CPlayerPed *pPlayerPed);
    void PlayerControlDucked(CPlayerPed *pPlayerPed);
};

enum eSwimStates
{
    SWIM_IDLE,
    SWIM_BREAST,
    SWIM_CRAWL,
    SWIM_DIVE,
    SWIM_UNDERWATER,
    SWIM_JUMP,
    SWIM_JUST_ENTERED_WATER,
};

// 0x64 bytes (Clone's operator new). PC has no m_nLastParticleTime
class CTaskSimpleSwim : public CTaskSimple
{
public:
    bool m_bAddedIdleAnim;  // 0x08
    bool m_bAnimsReferenced;  // 0x09
    int16 m_nSwimState;  // 0x0a
    AnimationId m_nSwimAnim;  // 0x0c
    float m_fControlSpeed;  // 0x10
    CVector m_vecTargetPos;  // 0x14
    CPed *m_pTargetPed;  // 0x20
    float m_fDiveAngle;  // 0x24
    float m_fRollAngle;  // 0x28
    float m_fPitchTorso;  // 0x2c
    float m_fRollTorso;  // 0x30
    float m_fDiveSurfaceSpeed;  // 0x34
    CEntity *m_pClimbEnt;  // 0x38
    CVector m_vecEdge;  // 0x3c
    float m_fEdgeHeading;  // 0x48
    uint8 m_nEdgeSurfaceType;  // 0x4c
    float fDistanceOffset;  // 0x50
    static float SWIM_BREAST_FORCE;
    static float SWIM_CRAWL_FORCE;
    static float SWIM_STOP_TIME;
    static float SWIM_DIVE_UNDER_ANGLE;
    static float SWIM_CRAWL_THRESHOLD;
    static float SWIM_CRAWL_TAPADD;
    static float SWIM_CRAWL_HOLDSUB;
    static float SWIM_CRAWL_RELEASESUB;
    static float SWIM_UWATER_THRESHOLD;
    static float SWIM_UWATER_TAPADD;
    static float SWIM_UWATER_HOLDSUB;
    static float SWIM_UWATER_RELEASESUB;
private:
    float m_fStopTimer;  // 0x54
    uint32 m_nSwimTimer;  // 0x58
    FxSystem_c *m_pFxSys;  // 0x5c
    bool8 m_playedDiveSplash;  // 0x60
public:
    CTaskSimpleSwim(const CVector *pTargetPos, CPed *pTargetPed);
    virtual ~CTaskSimpleSwim();  // vtable 0
    virtual CTask *Clone() const { return new CTaskSimpleSwim(&m_vecTargetPos, m_pTargetPed); }  // vtable 1
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_SWIM; }  // vtable 4
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 6
    virtual bool ProcessPed(CPed *pPed);  // vtable 7
    // not declared: a GetStopTimer, which PC has nothing of (#2746, mvt)
    void SetStopTimer(float fTime) { m_fStopTimer = fTime; }
    float AddToStopTimer(float fTime) { return m_fStopTimer += fTime; }
    void SetTargetPos(CVector &vecTarget) { m_vecTargetPos = vecTarget; }
    void SetSwimSpeed(float fSpeed) { m_fControlSpeed = fSpeed; }
    void SetPlayerSwimToTarget(CVector &vecTarget, uint32 nTime)
    {
        m_vecTargetPos = vecTarget;
        m_nSwimTimer = nTime;
    }
    void ApplyRollAndPitch(CPed *pPed);
private:
    void ProcessControlInput(CPlayerPed *pPlayerPed);
    void ProcessControlAI(CPed *pPed);
    void ProcessSwimAnims(CPed *pPed);
    void ProcessSwimmingResistance(CPed *pPed);
    void ProcessEffects(CPed *pPed);
    void CreateFxSystem(CPed *pPed, RwMatrix *pMat);
    void DestroyFxSystem();
};
