// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>

class CEntity;
class CPed;
class CPedGroup;
class CVector;

class CEvent
{
    int m_iAccumulatedTime;
    bool m_bIsPersistent;
public:
    CEvent();
    virtual ~CEvent();  // vtable 0
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    void ForcePersistence(const bool b) { m_bIsPersistent = b; }
    virtual int GetEventType() const = 0;  // vtable 1
    virtual int GetEventPriority() const = 0;  // vtable 2
    virtual int GetLifeTime() const = 0;  // vtable 3
    virtual CEvent *Clone() const = 0;  // vtable 4
    virtual bool AffectsPed(CPed *pPed) const { return true; }  // vtable 5
    virtual bool AffectsPedGroup(CPedGroup *pPedGroup) const { return true; }  // vtable 6
    virtual bool IsCriminalEvent() const { return false; }  // vtable 7
    virtual void ReportCriminalEvent(CPed *pPed) const {}  // vtable 8
    virtual bool HasEditableResponse() const { return false; }  // vtable 9
    virtual CEntity *GetSourceEntity() const { return NULL; }  // vtable 10
    virtual bool TakesPriorityOver(const CEvent &otherEvent) const
    {
        return GetEventPriority() >= otherEvent.GetEventPriority();
    }  // vtable 11
    virtual float GetLocalSoundLevel() const { return 0.0f; }  // vtable 12
    virtual bool DoInformVehicleOccupants(CPed *pPed) const { return false; }  // vtable 13
    float GetSoundLevel(const CEntity *pSourceEnt, const CVector &vecMicPos) const;
    static float CalcSoundLevelIncrement(float fOrig, float fAdd);
    void Tick() { m_iAccumulatedTime++; }
    void UnTick() { m_iAccumulatedTime--; }
    virtual bool IsValid(CPed *pPed) const;  // vtable 14
    virtual bool CanBeInterruptedBySameEvent() const { return false; }  // vtable 15
};
