// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEAudioEntity.h"
#include "AEBasicDefinitions.h"
#include "AETwinLoopSoundManager.h"
#include "../Core/dma.h"

class CEntity;
class CPed;
class CPhysical;

// 0x15c bytes: CPed has it at 0x138 and m_PedSpeechAudioEntity at 0x294
class CAEPedAudioEntity : public CAEAudioEntity
{
    Bool8 m_bInitialised;  // 0x7c
    short m_nLastSwimSplashSoundID;  // 0x7e
    UInt32 m_nLastSwimWakeTriggerTimeMs;  // 0x80
    float m_fCurrentJetPackThrustVolume;  // 0x84
    float m_fCurrentJetPackGasVolume;  // 0x88
    float m_fCurrentJetPackRoarVolume;  // 0x8c
    float m_fCurrentJetPackRoarFrequency;  // 0x90
    CPed *m_pParentPed;  // 0x94
    Bool8 m_bJetPackOn;  // 0x98
    CAESound *m_pJetPackThrustSound;  // 0x9c
    CAESound *m_pJetPackGasSound;  // 0xa0
    CAESound *m_pJetPackRoarSound;  // 0xa4
    CAETwinLoopSoundEntity m_ShirtFlapTwinLoopSound;  // 0xa8
    CAESound *m_pWindRushSound;  // 0x150
    float m_fCurrentWindRushVolume;  // 0x154
    float m_fCurrentShirtFlapVolume;  // 0x158
public:
    CAEPedAudioEntity()
    {
        m_pParentPed = NULL;
        m_bInitialised = false;
        m_pJetPackThrustSound = NULL;
        m_pJetPackGasSound = NULL;
        m_pJetPackRoarSound = NULL;
    }
    ~CAEPedAudioEntity();
    virtual void UpdateParameters(CAESound *pSound, Int16 PlayTime);  // vtable 0
    static void StaticInitialise();
    void Initialise(CEntity *pEntity);
    void Terminate();
    void Service();
    Bool8 IsInitialised() { return m_bInitialised; }
    void AddAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fRelativeFrequency, CPhysical *pPhysical,
                       UInt8 SurfaceType, int ClientVariable, UInt32 Delay);
};
