// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "Task.h"
#include "TaskTimer.h"
#include "TaskTypes.h"

class CEvent;
class CPed;
class CTask;

class CTaskComplexPartner : public CTaskComplex
{
    friend class CTaskComplexPartnerChat;
public:
    enum
    {
        PT_DRUG_DEAL,
        PT_GREET_A,
        PT_GREET_B,
        PT_GREET_C,
        PT_GREET_D,
        PT_GREET_E,
        PT_GREET_F,
        PT_CHAT,
        PT_SHOVE,
    } PartnerType_e;  // a member, not a type
    enum
    {
        PS_NOT_READY,
        PS_WAITING_TO_SYNC,
        PS_WAITING_FOR_TARGET_PT,
        PS_GOING_TO_TARGET,
        PS_AT_TARGET,
        PS_FINE_TUNING,
        PS_DOING_PARTNER_SEQ,
    } PartnerState_e;  // a member too
protected:
    char m_idString[32];  // 0x14
    int32 m_taskType;  // 0x34
    CPed *m_pPartner;  // 0x38
    float m_meetDist;  // 0x3c
    CVector m_targetPos;  // 0x40
    CVector m_targetPosOther;  // 0x4c
    bool8 m_isLeader;  // 0x58
    int8 m_state;  // 0x59
    int8 m_firstToTarget;  // 0x5a
    int8 m_numLoops;  // 0x5b
    bool8 m_abortTask;  // 0x5c
    bool8 m_fineTune;  // 0x5d
    char m_animString[16];  // 0x5e
    bool8 m_animsReferenced;  // 0x6e
    int16 m_timeout;  // 0x70
public:
    CTaskComplexPartner(char *idString, CPed *pPartner, bool8 isLeader, float meetDist, bool8 fineTune, int32 numLoops,
                        CVector targetPos);
    virtual ~CTaskComplexPartner();
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_PARTNER; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual void StreamRequiredAnims();
    virtual void RemoveStreamedAnims();
private:
    void CalcTargetPositions(CPed *pPed, CVector *target1, CVector *target2);
    bool8 IsPartnerStillValid(CPed *pPed);
    int32 GetPartnerState();
    virtual CTask *GetPartnerSequence() = 0;
    void SetTargetPos(CVector *targetPos);
    void SetFirstToTargetFlag(bool8 val);
};

class CTaskComplexPartnerDeal : public CTaskComplexPartner
{
public:
    CTaskComplexPartnerDeal(char *idString, CPed *pPartner, bool8 isLeader, float meetDist, CVector targetPos);
    virtual ~CTaskComplexPartnerDeal();
    virtual CTask *Clone() const
    {
        return new CTaskComplexPartnerDeal((char *)m_idString, m_pPartner, m_isLeader, m_meetDist, m_targetPos);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_PARTNER_DEAL; }
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual void StreamRequiredAnims();
private:
    virtual CTask *GetPartnerSequence();
};

class CTaskComplexPartnerGreet : public CTaskComplexPartner
{
    int32 m_subType;  // 0x74
public:
    CTaskComplexPartnerGreet(char *idString, CPed *pPartner, bool8 isLeader, float meetDist, int32 subType,
                             CVector targetPos);
    virtual ~CTaskComplexPartnerGreet();
    virtual CTask *Clone() const
    {
        return new CTaskComplexPartnerGreet((char *)m_idString, m_pPartner, m_isLeader, m_meetDist, m_subType,
                                            m_targetPos);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_PARTNER_GREET; }
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual void StreamRequiredAnims();
private:
    virtual CTask *GetPartnerSequence();
};

class CTaskComplexPartnerChat : public CTaskComplexPartner
{
    friend class CTaskComplexPartner;
protected:
    bool8 m_useAudio;  // 0x74
    bool8 m_defaultToNonAudio;  // 0x75
    bool8 m_chatStarted;  // 0x76
public:
    CTaskComplexPartnerChat(char *idString, CPed *pPartner, bool8 isLeader, float meetDist, int32 numLoops,
                            bool8 useAudio, bool8 defaultToNonAudio, CVector targetPos);
    virtual ~CTaskComplexPartnerChat();
    virtual CTask *Clone() const
    {
        return new CTaskComplexPartnerChat((char *)m_idString, m_pPartner, m_isLeader, m_meetDist, m_numLoops,
                                           m_useAudio, m_defaultToNonAudio, m_targetPos);
    }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_PARTNER_CHAT; }
private:
    virtual CTask *GetPartnerSequence();
};

class CTaskComplexChat : public CTaskComplex
{
    bool8 m_isChatter;  // 0x0c
    CPed *m_pPartner;  // 0x10
    int32 m_stage;  // 0x14
    Int16 m_GlobalSpeechContext;  // 0x18
    bool8 m_taskFinished;  // 0x1a
    int32 m_timeout;  // 0x1c
public:
    CTaskComplexChat(bool8 isChatter, CPed *pPartner, int32 stage, Int16 globalSpeechContext);
    virtual ~CTaskComplexChat();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_CHAT; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexPartnerShove : public CTaskComplexPartner
{
public:
    CTaskComplexPartnerShove(char *idString, CPed *pPartner, bool8 isLeader, float meetDist, int32 numLoops,
                             CVector targetPos);
    virtual ~CTaskComplexPartnerShove();
    virtual CTask *Clone() const
    {
        return new CTaskComplexPartnerShove((char *)m_idString, m_pPartner, m_isLeader, m_meetDist, m_numLoops,
                                            m_targetPos);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_PARTNER_SHOVE; }
private:
    virtual CTask *GetPartnerSequence();
};

class CTaskComplexWalkAlongsidePed : public CTaskComplex
{
public:
    static const float ms_fTargetSlowDownDist;
private:
    CPed *m_pTargetPed;  // 0x0c
    float m_giveUpDist;  // 0x10
    CVector m_Offset;  // 0x14
public:
    CTaskComplexWalkAlongsidePed(CPed *pTargetPed, float giveUpDist);
    virtual ~CTaskComplexWalkAlongsidePed();
    virtual CTask *Clone() const { return new CTaskComplexWalkAlongsidePed(m_pTargetPed, m_giveUpDist); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_WALK_ALONGSIDE_PED; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    CVector GetTargetOffset() { return m_Offset; }
    void SetTargetOffset(CVector offset) { m_Offset = offset; }
private:
    void SetPartnerAnimSpeed();
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed) const;
};

class CTaskComplexWaitForPed : public CTaskComplex
{
    CPed *m_pPed;  // 0x0c
    float m_targetDist;  // 0x10
    int32 m_timeout;  // 0x14
    bool8 m_lookAtPed;  // 0x18
    CTaskTimer m_timer;  // 0x1c
    int32 m_frameCounter;  // 0x28
public:
    CTaskComplexWaitForPed(CPed *pPed, float targetDist, int32 timeout, bool8 lookAtPed);
    virtual ~CTaskComplexWaitForPed();
    virtual CTask *Clone() const { return new CTaskComplexWaitForPed(m_pPed, m_targetDist, m_timeout, m_lookAtPed); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_WAIT_FOR_PED; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexBeInCouple : public CTaskComplex
{
public:
    enum
    {
        SIDE_NONE,
        SIDE_RIGHT,
        SIDE_LEFT,
    } PartnerType_e;  // a member, not a type
private:
    CPed *m_pPed;  // 0x10
    bool8 m_isLeader;  // 0x14
    bool8 m_holdHands;  // 0x15
    bool8 m_lookAtEachOther;  // 0x16
    float m_giveUpDist;  // 0x18
    uint8 m_prevSide;  // 0x1c
public:
    CTaskComplexBeInCouple(CPed *pPed, bool8 isLeader, bool8 holdHands, bool8 lookAtEachOther, float giveUpDist);
    virtual ~CTaskComplexBeInCouple();
    virtual CTask *Clone() const
    {
        return new CTaskComplexBeInCouple(m_pPed, m_isLeader, m_holdHands, m_lookAtEachOther, m_giveUpDist);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_BE_IN_COUPLE; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    int32 GetPartnerSide(CPed *pPed);
private:
    void AbortArmIK(CPed *pPed);
};
