// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Maths/Vector.h"
#include "Task.h"
#include "TaskTimer.h"

class CEntity;

class CTaskComplexFleeEntity : public CTaskComplex
{
protected:
    CEntity *m_pFleeEntity;
public:
    virtual ~CTaskComplexFleeEntity();
    const CEntity *GetFleeEntity() const { return m_pFleeEntity; }
};

class CTaskComplexSmartFleeEntity : public CTaskComplex
{
public:
    static const float ms_fSafeDistance;
    static const int ms_iFleeTime;
    static const int ms_iEntityPosCheckPeriod;
    static const float ms_fEntityPosChangeThreshold;
protected:
    CEntity *m_pFleeEntity;
    CVector m_vFleePos;
    int m_iFleeTime;
    float m_fSafeDistance;
    bool m_bScream;
    int m_iEntityPosCheckPeriod;
    float m_fEntityPosChangeThreshold;
    int m_iMoveState;
private:
    CTaskTimer m_timer;
public:
    CTaskComplexSmartFleeEntity(CEntity *pFleeEntity, const bool bScream, const float fSafeDistance,
                                const int iFleeTime, const int iEntityPosCheckPeriod,
                                const float fEntityPosChangeThreshold);
    virtual ~CTaskComplexSmartFleeEntity();
    const CEntity *GetFleeEntity() const { return m_pFleeEntity; }
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};
