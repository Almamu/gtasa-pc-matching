// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class C2dEffect;
class CEntity;
class CPed;
class CTask;

// 0xc4 bytes, the pool's storage size
class CPedAttractor
{
protected:
    C2dEffect *m_pEffect;  // 0x04
    CEntity *m_pEntity;  // 0x08
    uint8 _pad0c[0x78];  // 0x0c: not declared yet
    char m_scriptName[64];  // 0x84
public:
    C2dEffect *GetEffect() const { return m_pEffect; }
    CEntity *GetEntity() const { return m_pEntity; }
    CTask *GetTaskForPed(CPed *pPed) const;
    virtual int GetType() const = 0;  // vtable 0
    const char *GetScriptName() const { return m_scriptName; }
};

class CPedAttractorManager
{
public:
    CPedAttractor *RegisterPedWithAttractor(CPed *pPed, C2dEffect *pEffect, CEntity *pEntity, const int iMoveState);
    bool BroadcastDeparture(CPed *pPed, CPedAttractor *pAttractor);
    bool RemoveEffect(const C2dEffect *pEffect) const;
    bool HasEmptySlot(const C2dEffect *pEffect, const CEntity *pEntity);
    bool DeRegisterPed(CPed *pPed, CPedAttractor *pAttractor);
    CPed *GetPedUsingEffect(const C2dEffect *pEffect, const CEntity *pEntity);
    const CPedAttractor *GetRelevantAttractor(const CPed *pPed, const C2dEffect *pEffect, const CEntity *pEntity) const;
};

CPedAttractorManager *GetPedAttractorManager();
