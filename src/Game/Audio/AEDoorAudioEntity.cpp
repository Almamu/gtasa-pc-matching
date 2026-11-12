#include "AEDoorAudioEntity.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "../Core/Physical.h"
#include "../Core/Timer.h"
#include "../Maths/Vector.h"
// Android's file reaches Camera.h through Physical.h, Entity.h, ModelInfo.h and BaseModelInfo.h, and the original's works
// out its MIN_HORIZONTAL_ACCEL at startup (84c520, #383): its 0.005 at 85f0f4 is the first .rdata after AEDataStream.cpp's
// and its store, b612e8, the first .bss after it
#include "../Core/Camera.h"

void CAEDoorAudioEntity::Reset()
{
    m_nLastGarageDoorEventTimeMs = 0;
    m_nLastEntryExitDoorEventTimeMs = 0;

    AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);
}

#ifdef NONMATCHING
// 120 bytes differ, and it's 0xd bytes short. The original has this in ebp, AudioEvent in edi and the position's z in esi,
// which takes all four saved registers, so its zero is only in eax until the first call. Here the zero gets ebp for the
// whole function, z falls to ecx and ebp is what points at the arguments. Three orders of the locals and an early return
// made no difference.
// Tried (n4a): Android's text (44 instructions), it with bFrontend false at the top (42), fEventVolume initialised
// where declared, 1-7 valued locals: the zero keeps ebp.
void CAEDoorAudioEntity::PlayDoorSound(short SoundID, tAudioEvent AudioEvent, CVector &vPosition, float fVolumeOffsetdB,
                                       float fFrequencyScaling)
{
    CVector vSoundPosition;
    Bool8 bFrontend = false;
    CAESound LocalSound;

    if (!AEAudioHardware.IsSoundBankLoaded(51, 31))
    {
        AEAudioHardware.LoadSoundBank(51, 31);
    }
    else
    {
        float fEventVolume = m_pAudioEventVolumes[AudioEvent] + fVolumeOffsetdB;

        if (vPosition == CVector(-1000.0f, -1000.0f, -1000.0f) || vPosition == CVector(0.0f, 0.0f, 0.0f))
        {
            bFrontend = true;
            vSoundPosition = CVector(0.0f, 1.0f, 0.0f);
        }
        else
            vSoundPosition = vPosition;

        LocalSound.Initialise(31, SoundID, this, vSoundPosition, fEventVolume, 2.0f, fFrequencyScaling, 1.0f, 0, 4, 0.0f,
                              0);
        LocalSound.SetIndividualEnvironment(1, bFrontend);
        LocalSound.SetAudioEvent(AudioEvent);
        AESoundManager.RequestNewSound(&LocalSound);
    }
}

#endif

void CAEDoorAudioEntity::AddAudioEvent(tAudioEvent AudioEvent, CVector &vPosition, float fVolumeOffsetdB,
                                       float fFrequencyScaling)
{
    UInt32 CurrentTimeMs = CTimer::GetTimeInMilliseconds();

    switch (AudioEvent)
    {
    case 159:
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(AudioEvent, this))
        {
            AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);

            if (CurrentTimeMs > m_nLastGarageDoorEventTimeMs + 300)
                PlayDoorSound(2, AudioEvent, vPosition, fVolumeOffsetdB, 0.79f);

            PlayDoorSound(0, AudioEvent, vPosition, fVolumeOffsetdB, fFrequencyScaling);
        }
        m_nLastGarageDoorEventTimeMs = CurrentTimeMs;
        break;
    case 160:
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(AudioEvent, this))
        {
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(159, this))
            {
                AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);
                PlayDoorSound(2, AudioEvent, vPosition, fVolumeOffsetdB, 1.0f);
            }
        }
        m_nLastGarageDoorEventTimeMs = CurrentTimeMs;
        break;
    case 161:
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(AudioEvent, this))
        {
            if (CurrentTimeMs > m_nLastGarageDoorEventTimeMs + 300)
                PlayDoorSound(2, AudioEvent, vPosition, fVolumeOffsetdB, 1.0f);

            PlayDoorSound(0, AudioEvent, vPosition, fVolumeOffsetdB, fFrequencyScaling);
        }
        m_nLastGarageDoorEventTimeMs = CurrentTimeMs;
        break;
    case 162:
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(AudioEvent, this))
        {
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(161, this))
            {
                AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);
                PlayDoorSound(2, AudioEvent, vPosition, fVolumeOffsetdB, 0.79f);
            }
        }
        m_nLastGarageDoorEventTimeMs = CurrentTimeMs;
        break;
    }
}

void CAEDoorAudioEntity::AddAudioEvent(tAudioEvent AudioEvent, CPhysical *pPhysical)
{
    UInt32 CurrentTimeMs = CTimer::GetTimeInMilliseconds();

    if (AudioEvent == 163)
    {
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(163, this) &&
            CurrentTimeMs > m_nLastEntryExitDoorEventTimeMs + 4000)
        {
            PlayDoorSound(1, 163, pPhysical->GetPosition(), 0.0f, 1.0f);

            m_nLastEntryExitDoorEventTimeMs = CurrentTimeMs;
        }
    }
}

void CAEDoorAudioEntity::UpdateParameters(CAESound *pSound, Int16 PlayTime)
{
    UInt32 CurrentTimeMs = CTimer::GetTimeInMilliseconds();

    if (PlayTime > 0)
    {
        tAudioEvent AudioEvent = pSound->GetAudioEvent();

        if (AudioEvent == 159)
        {
            if (CurrentTimeMs > m_nLastGarageDoorEventTimeMs + 10000)
            {
                AddAudioEvent(160, *pSound->GetpPosition(), 0.0f, 1.0f);
                pSound->StopSoundAndForget();
            }
            else if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(160, this))
                pSound->StopSoundAndForget();
        }
        else if (AudioEvent == 161)
        {
            if (CurrentTimeMs > m_nLastGarageDoorEventTimeMs + 10000)
            {
                AddAudioEvent(162, *pSound->GetpPosition(), 0.0f, 1.0f);
                pSound->StopSoundAndForget();
            }
            else if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(162, this))
                pSound->StopSoundAndForget();
        }
    }
}
