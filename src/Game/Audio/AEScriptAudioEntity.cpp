#include "AEScriptAudioEntity.h"
#include "AEAudioHardware.h"
#include "AEAudioUtility.h"
#include "AEVehicleAudioEntity.h"
#include "AESoundManager.h"
#include "AEVehicleAudioEntity.h"
#include "AudioEngine.h"
#include "../Core/Physical.h"
#include "../Maths/Maths.h"
#include "../Core/Timer.h"
#include "../Core/localisation.h"
#include "../Peds/Ped.h"

class CAEAmbienceTrackManager
{
public:
    void PlaySpecialMissionAmbienceTrack(int TrackID);
    void StopSpecialMissionAmbienceTrack();
};

extern CAEAmbienceTrackManager AEAmbienceTrackManager;

void CAEScriptAudioEntity::Reset()
{
    for (int i = 0; i < 4; i++)
        ClearMissionAudio(i);

    m_bMiniGameOneShotTriggered = false;
    m_pCrane = NULL;
    m_bInACrane = false;
    m_fMissionSoundEnvelopePhase = 2.0f;
}

void CAEScriptAudioEntity::ClearMissionAudio(UInt8 Slot)
{
    if (Slot < 4)
    {
        AESoundManager.CancelSoundsInBankSlot(Slot + 26, true);
        m_MissionSlotSettings[Slot].pSound = NULL;
        m_MissionSlotSettings[Slot].pAttachedPhysical = NULL;
        m_MissionSlotSettings[Slot].vAudioPosition = CVector(-1000.0f, -1000.0f, -1000.0f);
    }
}

void CAEScriptAudioEntity::Service()
{
    CVector vPosition(-1000.0f, -1000.0f, -1000.0f);

    if (m_pCrane && !AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(1019, this))
        PlayResidentSoundEvent(40, 44, 0, 1019, vPosition, m_pCrane, 0.0f, 1.0f, 0, 2.5f);
}

void CAEScriptAudioEntity::PlayResidentSoundEvent(Int16 BankSlotID, Int16 BankID, Int16 SoundID, UInt16 Event,
                                                  CVector &vPosition, CPhysical *pPhysical, float fVolumeOffsetdB,
                                                  float fFrequencyScaling, Int16 StartPercentage, float fRolloff)
{
    CVector vSoundPosition;
    Bool8 bFrontEnd = false;

    if (!AEAudioHardware.IsSoundBankLoaded(BankID, BankSlotID))
        return;

    float fVolume = m_pAudioEventVolumes[Event] + fVolumeOffsetdB;

    if (pPhysical)
    {
        vSoundPosition = pPhysical->GetPosition();
    }
    else if (vPosition == CVector(-1000.0f, -1000.0f, -1000.0f) || vPosition == CVector(0.0f, 0.0f, 0.0f))
    {
        vSoundPosition = CVector(0.0f, 1.0f, 0.0f);
        bFrontEnd = true;
    }
    else
    {
        vSoundPosition = vPosition;
    }

    ScratchSound.Initialise(BankSlotID, SoundID, this, vSoundPosition, fVolume, fRolloff, fFrequencyScaling, 1.0f, 0, 0,
                            0.0f, 0);
    ScratchSound.SetPlayTime(StartPercentage);
    ScratchSound.SetEnvironment(38);
    ScratchSound.SetIndividualEnvironment(1, bFrontEnd);

    if (pPhysical)
    {
        ScratchSound.SetIndividualEnvironment(128, true);
        ScratchSound.RegisterWithPhysicalEntity(pPhysical);
    }

    ScratchSound.SetAudioEvent(Event);
    AESoundManager.RequestNewSound(&ScratchSound);
}

void CAEScriptAudioEntity::AddAudioEvent(tAudioEvent AudioEvent)
{
}

void CAEScriptAudioEntity::UpdateParameters(CAESound *pSound, Int16 PlayTime)
{
    Int32 CurrentTimeMs;
    float fEventVolume, fOldEmittedVolume, fOldFrequencyScaling;
    CVector vNull(-1000.0f, -1000.0f, -1000.0f);

    if (!pSound)
        return;

    for (int i = 0; i < 4; i++)
    {
        if (pSound == m_MissionSlotSettings[i].pSound)
        {
            if (PlayTime == -1)
            {
                m_MissionSlotSettings[i].pSound = NULL;
                return;
            }

            if (m_MissionSlotSettings[i].pAttachedPhysical)
                pSound->SetPosition(m_MissionSlotSettings[i].pAttachedPhysical->GetPosition());
        }
        else
        {
            CurrentTimeMs = CTimer::GetTimeInMilliseconds();

            switch (pSound->GetAudioEvent())
            {
            case 1042:
            case 1167:
            case 1177:
                if (CurrentTimeMs > m_nLastMiniGameLoopTriggerTimeMs + 300)
                {
                    pSound->StopSoundAndForget();
                    m_nLastMiniGameLoopTriggerTimeMs = 0;
                }
                break;
            case 1086:
                if (CurrentTimeMs > m_nLastMiniGameLoopTriggerTimeMs + 4500)
                {
                    fOldEmittedVolume = pSound->GetEmittedVolume();
                    if (fOldEmittedVolume > -40.0f)
                        pSound->SetEmittedVolume(fOldEmittedVolume - 0.1f);
                    else
                    {
                        pSound->StopSoundAndForget();
                        m_nLastMiniGameLoopTriggerTimeMs = 0;
                    }

                    fOldFrequencyScaling = pSound->GetRelativeFrequency();
                    if (fOldFrequencyScaling > 0.0f)
                        {
                        float fNewFrequencyScaling = fOldFrequencyScaling - 0.001f;
                        pSound->SetRelativeFrequency(0.0f > fNewFrequencyScaling ? 0.0f : fNewFrequencyScaling);
                    }
                }

                if (CurrentTimeMs > m_nLastMiniGameLoopTriggerTimeMs + 4800 && !m_bMiniGameOneShotTriggered)
                {
                    PlayMissionBankSound(1160, vNull, NULL, CAEAudioUtility::GetRandomNumberInRange(1, 3), 3, false,
                                         0.0f, 2.0f, 1.0f);
                    m_bMiniGameOneShotTriggered = true;
                }
                break;
            case 104:
                if (CurrentTimeMs > m_nLastMiniGameLoopTriggerTimeMs + 300)
                {
                    pSound->StopSoundAndForget();
                    m_nLastMiniGameLoopTriggerTimeMs = 0;
                    PlayResidentSoundEvent(40, 44, 2, 1021, *pSound->GetpPosition(),
                                           (CPhysical *)pSound->GetpPhysicalEntity(), -12.0f, 1.0f, 0, 2.5f);
                }
                else
                {
                    pSound->SetEmittedVolume(m_fCraneVolume);
                    pSound->SetRelativeFrequency(m_fCraneFrequencyScaling);
                }
                break;
            case 1113:
                fEventVolume = m_pAudioEventVolumes[1113];
                if (m_fMissionSoundEnvelopePhase == 1.0f)
                {
                    fOldEmittedVolume = pSound->GetEmittedVolume();
                    if (fOldEmittedVolume < fEventVolume)
                    {
                        float fNewVolume = fOldEmittedVolume + 0.1f;
                        pSound->SetEmittedVolume(fNewVolume < fEventVolume ? fNewVolume : fEventVolume);
                    }
                }
                else if (m_fMissionSoundEnvelopePhase == 2.0f)
                {
                    fEventVolume -= 18.0f;
                    fOldEmittedVolume = pSound->GetEmittedVolume();
                    if (fOldEmittedVolume > fEventVolume)
                    {
                        float fNewVolume = fOldEmittedVolume - 0.1f;
                        pSound->SetEmittedVolume(fNewVolume > fEventVolume ? fNewVolume : fEventVolume);
                    }
                    else
                        pSound->StopSoundAndForget();
                }
                break;
            case 1118:
                fEventVolume = m_pAudioEventVolumes[1118];
                if (m_fMissionSoundEnvelopePhase == 1.0f)
                {
                    fOldEmittedVolume = pSound->GetEmittedVolume();
                    if (fOldEmittedVolume < fEventVolume)
                    {
                        float fNewVolume = fOldEmittedVolume + 0.1f;
                        pSound->SetEmittedVolume(fNewVolume < fEventVolume ? fNewVolume : fEventVolume);
                    }
                }
                else if (m_fMissionSoundEnvelopePhase == 2.0f)
                {
                    fEventVolume -= 18.0f;
                    fOldEmittedVolume = pSound->GetEmittedVolume();
                    if (fOldEmittedVolume > fEventVolume)
                    {
                        float fNewVolume = fOldEmittedVolume - 0.1f;
                        pSound->SetEmittedVolume(fNewVolume > fEventVolume ? fNewVolume : fEventVolume);
                    }
                    else
                        pSound->StopSoundAndForget();
                }
                break;
            case 1147:
                if (CurrentTimeMs > m_nLastMiniGameLoopTriggerTimeMs + 500)
                {
                    pSound->StopSoundAndForget();
                    m_nLastMiniGameLoopTriggerTimeMs = 0;
                }
                break;
            }
        }
    }
}

void CAEScriptAudioEntity::PlayMissionBankSound(UInt16 Event, CVector &vPosition, CPhysical *pPhysical, Int16 SoundID,
                                                UInt8 Slot, Bool8 bInhibitOverlap, float fVolumeOffsetdB,
                                                float fRolloff, float fFrequencyScaling)
{
    Bool8 bFrontend = false;
    float fEventVolume;
    CVector vSoundPosition;

    if (Slot < 2 || Slot >= 4)
        return;

    if (bInhibitOverlap && AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(Event, this))
        return;

    if (!AEAudioHardware.IsSoundBankLoaded(m_MissionSlotSettings[Slot].BankID, Slot + 26))
        return;

    fEventVolume = m_pAudioEventVolumes[Event] + fVolumeOffsetdB;

    if (pPhysical)
    {
        vSoundPosition = pPhysical->GetPosition();
    }
    else if (vPosition == CVector(-1000.0f, -1000.0f, -1000.0f) || vPosition == CVector(0.0f, 0.0f, 0.0f))
    {
        vSoundPosition = CVector(0.0f, 1.0f, 0.0f);
        bFrontend = true;
    }
    else if (vPosition == CVector(-1.0f, 0.0f, 0.0f) || vPosition == CVector(1.0f, 0.0f, 0.0f))
    {
        vSoundPosition = vPosition;
        bFrontend = true;
    }
    else
    {
        vSoundPosition = vPosition;
    }

    ScratchSound.Initialise(Slot + 26, SoundID, this, vSoundPosition, fEventVolume, fRolloff, fFrequencyScaling, 1.0f,
                            0, 0, 0.0f, 0);
    ScratchSound.SetEnvironment(6);
    ScratchSound.SetIndividualEnvironment(1, bFrontend);

    if (pPhysical)
    {
        ScratchSound.SetIndividualEnvironment(128, true);
        ScratchSound.RegisterWithPhysicalEntity(pPhysical);
    }

    ScratchSound.SetAudioEvent(Event);
    AESoundManager.RequestNewSound(&ScratchSound);
}

void CAEScriptAudioEntity::PreloadMissionAudio(UInt8 Slot, tAudioEvent ScriptSlotAudioEvent)
{
    // A range check where Android tests Slot >= 4 alone (#646): the Slot < 0 half folds away (Slot is unsigned), but
    // the test's second level lowers the logging compiler's guess of how often the code below runs, and
    // IsMissionAudioSampleFinished's call scores weighted=84 against inlT=74 and stays a call, as in the original
    // (67 without it, which inlines)
    if (Slot < 0 || Slot >= 4)
        return;

    if (IsMissionAudioSampleFinished(Slot))
    {
        if (CAEAudioUtility::GetBankAndSoundFromScriptSlotAudioEvent(
                &ScriptSlotAudioEvent, &m_MissionSlotSettings[Slot].BankID, &m_MissionSlotSettings[Slot].SoundID, Slot))
        {
            if (m_MissionSlotSettings[Slot].SoundID >= 0)
                AEAudioHardware.LoadSound(m_MissionSlotSettings[Slot].BankID, m_MissionSlotSettings[Slot].SoundID,
                                          Slot + 26);
            else
                AEAudioHardware.LoadSoundBank(m_MissionSlotSettings[Slot].BankID, Slot + 26);

            m_MissionSlotSettings[Slot].AudioEvent = ScriptSlotAudioEvent;
            m_MissionSlotSettings[Slot].pAttachedPhysical = NULL;
            m_MissionSlotSettings[Slot].vAudioPosition = CVector(-1000.0f, -1000.0f, -1000.0f);
        }
    }
}

Bool8 CAEScriptAudioEntity::IsMissionAudioSampleFinished(UInt8 Slot)
{
    if (Slot >= 4)
        return true;

    if (Slot >= 2)
        return !AESoundManager.AreSoundsPlayingInBankSlot(Slot + 26);

    return m_MissionSlotSettings[Slot].pSound == NULL;
}

UInt8 CAEScriptAudioEntity::GetMissionAudioLoadingStatus(UInt8 Slot)
{
    UInt8 Status = 1;

    if (Slot < 4 && m_MissionSlotSettings[Slot].BankID >= 0)
    {
        if (m_MissionSlotSettings[Slot].SoundID >= 0)
            Status = AEAudioHardware.GetSoundLoadingStatus(m_MissionSlotSettings[Slot].BankID,
                                                           m_MissionSlotSettings[Slot].SoundID, Slot + 26);
        else
            Status = AEAudioHardware.GetSoundBankLoadingStatus(m_MissionSlotSettings[Slot].BankID, Slot + 26);
    }

    return Status;
}

void CAEScriptAudioEntity::PlayLoadedMissionAudio(UInt8 Slot)
{
    Bool8 bFrontend = false, bDialogue = false;
    float fEventVolume;
    CVector vPosition;
    CAESound newSound;

    if (Slot < 4 && m_MissionSlotSettings[Slot].BankID >= 0 && m_MissionSlotSettings[Slot].SoundID >= 0 &&
        GetMissionAudioLoadingStatus(Slot) == 1)
    {
        if (m_MissionSlotSettings[Slot].AudioEvent == 0xffff)
            fEventVolume = -100.0f;
        else
        {
            fEventVolume = m_pAudioEventVolumes[m_MissionSlotSettings[Slot].AudioEvent];

            if (Slot < 2)
            {
                bDialogue = true;
                if (fEventVolume == -128.0f)
                    fEventVolume = 6.0f;
            }
        }

        if (m_MissionSlotSettings[Slot].pAttachedPhysical)
            vPosition = m_MissionSlotSettings[Slot].pAttachedPhysical->GetPosition();
        else if (m_MissionSlotSettings[Slot].vAudioPosition == CVector(-1000.0f, -1000.0f, -1000.0f) ||
                 m_MissionSlotSettings[Slot].vAudioPosition == CVector(0.0f, 0.0f, 0.0f))
        {
            vPosition = CVector(0.0f, 1.0f, 0.0f);
            bFrontend = true;
        }
        else
            vPosition = m_MissionSlotSettings[Slot].vAudioPosition;

        newSound.Initialise(Slot + 26, m_MissionSlotSettings[Slot].SoundID, this, vPosition, fEventVolume, 2.0f, 1.0f,
                            1.0f, 0, 0, 0.0f, 0);
        newSound.SetEnvironment(14);
        newSound.SetIndividualEnvironment(1, bFrontend);
        newSound.SetIndividualEnvironment(256, bDialogue);
        newSound.SetIndividualEnvironment(512, bDialogue);
        newSound.SetIndividualEnvironment(2048, bDialogue);
        m_MissionSlotSettings[Slot].pSound = AESoundManager.RequestNewSound(&newSound);
    }
}

tAudioEvent CAEScriptAudioEntity::GetMissionAudioEvent(UInt8 Slot)
{
    return m_MissionSlotSettings[Slot].AudioEvent;
}

CVector *CAEScriptAudioEntity::GetMissionAudioPosition(UInt8 Slot)
{
    if (m_MissionSlotSettings[Slot].pAttachedPhysical)
        return &m_MissionSlotSettings[Slot].pAttachedPhysical->GetPosition();

    if (!(m_MissionSlotSettings[Slot].vAudioPosition == CVector(-1000.0f, -1000.0f, -1000.0f)) &&
        !(m_MissionSlotSettings[Slot].vAudioPosition == CVector(0.0f, 0.0f, 0.0f)))
        return &m_MissionSlotSettings[Slot].vAudioPosition;

    return NULL;
}

void CAEScriptAudioEntity::SetMissionAudioPosition(UInt8 Slot, CVector &vPosition)
{
    m_MissionSlotSettings[Slot].vAudioPosition = vPosition;
    m_MissionSlotSettings[Slot].pAttachedPhysical = NULL;
}

void CAEScriptAudioEntity::AttachMissionAudioToPhysical(UInt8 Slot, CPhysical *pPhysical)
{
    m_MissionSlotSettings[Slot].pAttachedPhysical = pPhysical;
    m_MissionSlotSettings[Slot].vAudioPosition = CVector(-1000.0f, -1000.0f, -1000.0f);
}

void CAEScriptAudioEntity::ReportMissionAudioEvent(UInt16 Event, CVector &vPosition)
{
    ProcessMissionAudioEvent(Event, vPosition, NULL, 0.0f, 1.0f);
}

#ifdef NONMATCHING
// (steamw, 2026-11-14) Steam's VC10 build (4f86d0, certain) as a witness: both exes lay out the mesh gate cases' 69
// arm first (1.0 `test al, al; je` to the 70 arm), so the tests are `!= 0` with the arms the other way round, and
// both put case 1131 ahead of 1145 (1.0 1131, 1145, 1101; Steam 1131, 1145, 1100, 1101), so it moved there: cl 13 433 ->
// 367 masked. Steam's other differences are case blocks laid out or tail-merged in other orders (many calls share
// their pushes), still to be read case by case against Steam's layout; 1.0 can't show them as SecuROM rewrote it.
// Triage (tri3, 2026-11-13): source, M. The AreSoundsOfThisEventPlayingForThisEntity(AndPhysical) calls of cases 104,
// 1012, 1020 and 1147 pass Event now (the original pushes it from edi; 4947 -> 4108 bytes). Next: cases whose calls have
// other arguments than the original's (at 4ed441 the original pushes 3, 1 where this pushes 2, 2), which cl then
// tail-merges with another case's identical call: the original keeps each call with its own epilogue, 0x1b4 bytes more.
// 0x1aa8 bytes against the original's 0x1c50. The original keeps most calls with their own arguments and return, where this
// merges their tails with a jmp, and a few calls have other sounds or slots than Android's. Each call passes Event rather
// than the case's constant, and 72 hunks differ. Not gone through yet.
void CAEScriptAudioEntity::ProcessMissionAudioEvent(UInt16 Event, CVector &vPosition, CPhysical *pPhysical,
                                                    float fVolumeOffsetdB, float fFrequencyScaling)
{
    CVector vSoundPosition;

    switch (Event)
    {
    case 1000:
        CAEVehicleAudioEntity::DisableHelicoptors();
        break;
    case 1001:
        CAEVehicleAudioEntity::EnableHelicoptors();
        break;
    case 1042:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, true, 0.0f, 2.0f, 1.0f);
        m_nLastMiniGameLoopTriggerTimeMs = CTimer::GetTimeInMilliseconds();
        break;
    case 1043:
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1044:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1045:
        PlayMissionBankSound(Event, vPosition, pPhysical, 5, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1046:
        PlayMissionBankSound(Event, vPosition, pPhysical, 4, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1047:
        PlayMissionBankSound(Event, vPosition, pPhysical, 3, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1048:
        PlayMissionBankSound(Event, vPosition, pPhysical, 7, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1049:
        PlayMissionBankSound(Event, vPosition, pPhysical, 6, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1050:
        PlayMissionBankSound(Event, vPosition, pPhysical, 9, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1051:
        PlayMissionBankSound(Event, vPosition, pPhysical, 10, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1041:
        PlayMissionBankSound(Event, vPosition, pPhysical, 8, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1068:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(150);
        break;
    case 1069:
        AEAmbienceTrackManager.StopSpecialMissionAmbienceTrack();
        break;
    case 1059:
        PlayMissionBankSound(Event, vPosition, pPhysical, 5, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1060:
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1061:
        PlayMissionBankSound(Event, vPosition, pPhysical, 3, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1064:
        PlayMissionBankSound(Event, vPosition, pPhysical, 6, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1065:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1066:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1067:
        PlayMissionBankSound(Event, vPosition, pPhysical, 4, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1062:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(153);
        break;
    case 1063:
        AEAmbienceTrackManager.StopSpecialMissionAmbienceTrack();
        break;
    case 1120:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1121:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1122:
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1123:
        PlayMissionBankSound(Event, vPosition, pPhysical, 4, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1124:
        PlayMissionBankSound(Event, vPosition, pPhysical, 5, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1158:
        PlayMissionBankSound(Event, vPosition, pPhysical, 3, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1142:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(160);
        break;
    case 1143:
        AEAmbienceTrackManager.StopSpecialMissionAmbienceTrack();
        break;
    case 1070:
        PlayMissionBankSound(Event, vPosition, pPhysical, 6, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1071:
        PlayMissionBankSound(Event, vPosition, pPhysical, 4, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1072:
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1073:
        PlayMissionBankSound(Event, vPosition, pPhysical, 5, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1074:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1075:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, false, 0.0f, 2.0f, 0.79f);
        break;
    case 1078:
        PlayMissionBankSound(Event, vPosition, pPhysical, 3, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1167:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, true, 0.0f, 2.0f, 1.0f);
        m_nLastMiniGameLoopTriggerTimeMs = CTimer::GetTimeInMilliseconds();
        break;
    case 1076:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(141);
        break;
    case 1077:
        AEAmbienceTrackManager.StopSpecialMissionAmbienceTrack();
        break;
    case 1170:
        PlayMissionBankSound(Event, vPosition, pPhysical, 6, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1171:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1172:
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1173:
        PlayMissionBankSound(Event, vPosition, pPhysical, 5, 3, false, 0.0f, 2.0f, 0.67f);
        break;
    case 1174:
        PlayMissionBankSound(Event, vPosition, pPhysical, 5, 3, false, 0.0f, 2.0f, 0.79f);
        break;
    case 1175:
        PlayMissionBankSound(Event, vPosition, pPhysical, 5, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1176:
        PlayMissionBankSound(Event, vPosition, pPhysical, 8, 3, true, 0.0f, 2.0f, 0.38f);
        break;
    case 1177:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, true, 0.0f, 2.0f, 1.0f);
        m_nLastMiniGameLoopTriggerTimeMs = CTimer::GetTimeInMilliseconds();
        break;
    case 1178:
        PlayMissionBankSound(Event, vPosition, pPhysical, 3, 3, true, 0.0f, 2.0f, 1.0f);
        break;
    case 1179:
        PlayMissionBankSound(Event, vPosition, pPhysical, 4, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1180:
        PlayMissionBankSound(Event, vPosition, pPhysical, 7, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1181:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(172);
        break;
    case 1182:
        AEAmbienceTrackManager.StopSpecialMissionAmbienceTrack();
        break;
    case 1035:
    case 1153:
        if (pPhysical)
            m_DoorAudioEntity.AddAudioEvent(159, pPhysical->GetPosition(), 0.0f, 1.0f);
        else
            m_DoorAudioEntity.AddAudioEvent(159, vPosition, 0.0f, 1.0f);
        break;
    case 1036:
    case 1154:
    case 1166:
        if (pPhysical)
            m_DoorAudioEntity.AddAudioEvent(160, pPhysical->GetPosition(), 0.0f, 1.0f);
        else
            m_DoorAudioEntity.AddAudioEvent(160, vPosition, 0.0f, 1.0f);
        break;
    case 1157:
        if (pPhysical)
            AudioEngine.ReportWeaponEvent(145, (eWeaponType)31, pPhysical);
        break;
    case 1132:
        if (pPhysical)
            AudioEngine.ReportWeaponEvent(145, (eWeaponType)43, pPhysical);
        else
            PlayResidentSoundEvent(5, 143, 45, Event, vPosition, NULL, 0.0f, 1.0f, 0, 1.0f);
        break;
    case 1159:
        if (pPhysical)
            m_ExplosionAudioEntity.AddAudioEvent(129, pPhysical->GetPosition(), 0.0f);
        else
            m_ExplosionAudioEntity.AddAudioEvent(129, vPosition, 0.0f);
        break;
    case 1131:
        PlayResidentSoundEvent(2, 39, 33, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 1.0f);
        PlayResidentSoundEvent(2, 39, 50, Event, vPosition, pPhysical, 0.0f, 0.79f, 22, 1.0f);
        break;
    case 1145:
        PlayResidentSoundEvent(2, 39, 19, Event, vPosition, pPhysical, 0.0f, 1.0f, 65, 1.0f);
        break;
    case 1100:
        if (m_nMeshGateTriggerCount != 0)
            PlayResidentSoundEvent(2, 39, 69, Event, vPosition, pPhysical, 0.0f, 1.0f, 63, 1.0f);
        else
            PlayResidentSoundEvent(2, 39, 70, Event, vPosition, pPhysical, 0.0f, 1.0f, 62, 1.0f);
        m_nMeshGateTriggerCount = (m_nMeshGateTriggerCount + 1) % 2;
        break;
    case 1101:
        if (m_nMeshGateTriggerCount != 0)
            PlayResidentSoundEvent(2, 39, 69, Event, vPosition, pPhysical, 0.0f, 0.94f, 33, 1.0f);
        else
            PlayResidentSoundEvent(2, 39, 70, Event, vPosition, pPhysical, 0.0f, 1.0f, 25, 1.0f);
        m_nMeshGateTriggerCount = (m_nMeshGateTriggerCount + 1) % 2;
        break;
    case 1135:
        PlayResidentSoundEvent(5, 143, 34, Event, vPosition, pPhysical, 5.0f, 1.0f, 0, 1.0f);
        PlayResidentSoundEvent(5, 143, 40, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 1.0f);
        break;
    case 1136:
        PlayResidentSoundEvent(5, 143, 82, Event, vPosition, pPhysical, -3.0f, 1.0f, 0, 1.0f);
        break;
    case 1009:
    case 1148:
        PlayResidentSoundEvent(2, 39, CAEAudioUtility::GetRandomNumberInRange(20, 28), Event, vPosition, pPhysical,
                               0.0f, 1.0f, 0, 1.0f);
        break;
    case 1189:
        if (CLocalisation::Blood() && pPhysical && pPhysical->GetIsTypePed())
            ((CPed *)pPhysical)->m_PedAudioEntity.AddAudioEvent(119, 0.0f, 1.0f, pPhysical, 0, 0, 0);
        break;
    case 1129:
        if (pPhysical)
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(1128, this, pPhysical);
        else
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(1128, this);
        PlayMissionBankSound(Event, vPosition, pPhysical, 3, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1130:
        PlayResidentSoundEvent(5, 143, 58, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 1.0f);
        PlayResidentSoundEvent(5, 143, 40, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 1.0f);
        break;
    case 1161:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1162:
        if (pPhysical)
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(1161, this, pPhysical);
        else
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(1161, this);
        break;
    case 1087:
        PlayMissionBankSound(Event, vPosition, pPhysical, 3, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1089:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1088:
        if (pPhysical)
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(1089, this, pPhysical);
        else
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(1089, this);
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1090:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1083:
        AudioEngine.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
        break;
    case 1084:
        AudioEngine.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
        break;
    case 1085:
        AudioEngine.ReportFrontendAudioEvent(4, 0.0f, 1.0f);
        break;
    case 1086:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, false, 0.0f, 2.0f, 1.0f);
        m_nLastMiniGameLoopTriggerTimeMs = CTimer::GetTimeInMilliseconds();
        m_bMiniGameOneShotTriggered = false;
        break;
    case 1014:
        PlayMissionBankSound(Event, vPosition, pPhysical, 10, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1016:
        PlayMissionBankSound(Event, vPosition, pPhysical, 8, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1017:
        PlayMissionBankSound(Event, vPosition, pPhysical, CAEAudioUtility::GetRandomNumberInRange(3, 5), 3, false, 0.0f,
                             2.0f, 1.0f);
        break;
    case 1018:
        PlayMissionBankSound(Event, vPosition, pPhysical, 7, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1109:
        AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(1108, this);
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1010:
        PlayMissionBankSound(Event, vPosition, pPhysical, CAEAudioUtility::GetRandomNumberInRange(0, 2), 3, false, 0.0f,
                             2.0f, 1.0f);
        break;
    case 1011:
        PlayMissionBankSound(Event, vPosition, pPhysical, 3, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1012:
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(Event, this))
            PlayMissionBankSound(Event, vPosition, pPhysical, 4, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1007:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1008:
        AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(1007, this);
        break;
    case 1005:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1006:
        AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(1005, this);
        break;
    case 1105:
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1107:
        if (AEAudioHardware.IsSoundBankLoaded(167, 28))
            PlayMissionBankSound(Event, vPosition, pPhysical, 3, 2, false, 0.0f, 2.0f, 1.0f);
        else if (AEAudioHardware.IsSoundBankLoaded(345, 28))
            PlayMissionBankSound(Event, vPosition, pPhysical, 4, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1108:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, false, 0.0f, 2.0f, 1.0f);
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1039:
        PlayResidentSoundEvent(5, 143, 65, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 1.0f);
        break;
    case 1164:
        vSoundPosition = CVector(-1.0f, 0.0f, 0.0f);
        PlayMissionBankSound(1164, vSoundPosition, NULL, 0, 3, false, 0.0f, 2.0f, 1.0f);
        vSoundPosition = CVector(1.0f, 0.0f, 0.0f);
        PlayMissionBankSound(1164, vSoundPosition, NULL, 1, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1165:
        if (pPhysical)
            m_DoorAudioEntity.AddAudioEvent(159, pPhysical->GetPosition(), 0.0f, 0.79f);
        else
            m_DoorAudioEntity.AddAudioEvent(159, vPosition, 0.0f, 0.79f);
        break;
    case 1163:
        PlayResidentSoundEvent(41, 0, 0, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 1.0f);
        break;
    case 1095:
        PlayResidentSoundEvent(2, 39, 65, Event, vPosition, pPhysical, 0.0f, 1.0f, 16, 1.0f);
        break;
    case 1019:
        if (!AEAudioHardware.IsSoundBankLoaded(44, 40))
        {
            if (AESoundManager.AreSoundsPlayingInBankSlot(40))
                AESoundManager.CancelSoundsInBankSlot(40, false);
            AEAudioHardware.LoadSoundBank(44, 40);
        }
        m_pCrane = pPhysical;
        m_bInACrane = true;
        break;
    case 1022:
        if (m_bInACrane)
        {
            AESoundManager.CancelSoundsInBankSlot(40, true);
            PlayResidentSoundEvent(40, 44, 3, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 2.5f);
            m_pCrane = NULL;
            m_bInACrane = false;
        }
        break;
    case 1020:
        if (m_bInACrane && !AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical(Event, this, pPhysical))
            PlayResidentSoundEvent(40, 44, 1, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 2.5f);
        break;
    case 1021:
        if (m_bInACrane)
        {
            if (pPhysical)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(1020, this, pPhysical);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(1020, this);
            PlayResidentSoundEvent(40, 44, 2, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 2.5f);
        }
        break;
    case 104:
        if (m_bInACrane)
        {
            if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical(Event, this, pPhysical))
                PlayResidentSoundEvent(40, 44, 1, Event, vPosition, pPhysical, fVolumeOffsetdB, fFrequencyScaling, 0,
                                       2.5f);
            m_fCraneVolume = m_pAudioEventVolumes[Event] + fVolumeOffsetdB;
            m_fCraneFrequencyScaling = fFrequencyScaling;
            m_nLastMiniGameLoopTriggerTimeMs = CTimer::GetTimeInMilliseconds();
        }
        break;
    case 1027:
        PlayResidentSoundEvent(2, 39, 19, Event, vPosition, pPhysical, 0.0f, 1.0f, 70, 1.0f);
        break;
    case 1113:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, true, -18.0f, 2.0f, 1.0f);
        m_fMissionSoundEnvelopePhase = 1.0f;
        break;
    case 1115:
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1116:
        PlayMissionBankSound(Event, vPosition, pPhysical, 3, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1117:
        PlayMissionBankSound(Event, vPosition, pPhysical, 7, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1118:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, true, -18.0f, 2.0f, 1.0f);
        m_fMissionSoundEnvelopePhase = 1.0f;
        break;
    case 1028:
        if (AEAudioHardware.IsSoundBankLoaded(242, 28))
            PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 2.0f, 1.0f);
        else if (AEAudioHardware.IsSoundBankLoaded(345, 28))
            PlayMissionBankSound(Event, vPosition, pPhysical, 3, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1030:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1029:
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1140:
        PlayResidentSoundEvent(2, 39, CAEAudioUtility::GetRandomNumberInRange(20, 28), 1140, vPosition, pPhysical, 0.0f,
                               1.0f, 0, 1.0f);
        break;
    case 1141:
        PlayResidentSoundEvent(2, 39, CAEAudioUtility::GetRandomNumberInRange(20, 28), 1141, vPosition, pPhysical, 0.0f,
                               1.0f, 0, 1.0f);
        PlayResidentSoundEvent(2, 39, 65, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 1.0f);
        break;
    case 1102:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1103:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1002:
        PlayResidentSoundEvent(2, 39, 64, Event, vPosition, pPhysical, 0.0f, 0.79f, 35, 1.0f);
        break;
    case 1125:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1104:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1155:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1156:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1126:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, false, 0.0f, 2.0f, 1.0f);
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1127:
        AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(1126, this);
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1128:
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 2, false, 0.0f, 2.0f, 1.0f);
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1032:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1033:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1034:
        if (pPhysical)
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(1033, this, pPhysical);
        else
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(1033, this);
        break;
    case 1031:
        PlayMissionBankSound(Event, vPosition, pPhysical, CAEAudioUtility::GetRandomNumberInRange(2, 6), 3, false, 0.0f,
                             2.0f, 1.0f);
        break;
    case 1147:
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(Event, this))
        {
            PlayResidentSoundEvent(17, 74, 7, Event, vPosition, pPhysical, 0.0f, 1.0f, 0, 1.0f);
            m_nLastMiniGameLoopTriggerTimeMs = CTimer::GetTimeInMilliseconds();
        }
        break;
    case 1110:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1111:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1080:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, true, 0.0f, 3.0f, 1.0f);
        break;
    case 1079:
        PlayMissionBankSound(Event, vPosition, pPhysical, 2, 2, true, 0.0f, 3.0f, 1.0f);
        break;
    case 1081:
        PlayMissionBankSound(Event, vPosition, pPhysical, 3, 2, true, 0.0f, 3.0f, 1.0f);
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 3.0f, 1.0f);
        break;
    case 1082:
        AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(1081, this);
        PlayMissionBankSound(Event, vPosition, pPhysical, 4, 2, true, 0.0f, 3.0f, 1.0f);
        break;
    case 1026:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1025:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1151:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1152:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 2, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1144:
        if (pPhysical)
            AudioEngine.ReportWaterSplash(pPhysical, -6.0f, false);
        else
            AudioEngine.ReportWaterSplash(vPosition, -6.0f);
        break;
    case 1168:
        PlayMissionBankSound(Event, vPosition, pPhysical, 0, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1169:
        PlayMissionBankSound(Event, vPosition, pPhysical, 1, 3, false, 0.0f, 2.0f, 1.0f);
        break;
    case 1097:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(145);
        break;
    case 1098:
        AEAmbienceTrackManager.StopSpecialMissionAmbienceTrack();
        break;
    case 1183:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(149);
        break;
    case 1184:
        AEAmbienceTrackManager.StopSpecialMissionAmbienceTrack();
        break;
    case 1185:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(142);
        break;
    case 1186:
        AEAmbienceTrackManager.StopSpecialMissionAmbienceTrack();
        break;
    case 1187:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(161);
        break;
    case 1188:
        AEAmbienceTrackManager.StopSpecialMissionAmbienceTrack();
        break;
    case 1138:
        AudioEngine.ReportFrontendAudioEvent(43, 0.0f, 1.0f);
        break;
    case 1137:
        AudioEngine.ReportFrontendAudioEvent(43, 0.0f, 1.12f);
        break;
    case 1139:
        AudioEngine.ReportFrontendAudioEvent(43, 0.0f, 1.26f);
        break;
    case 1052:
    case 1054:
        AudioEngine.ReportFrontendAudioEvent(40, 0.0f, 1.0f);
        break;
    case 1053:
    case 1055:
        AudioEngine.ReportFrontendAudioEvent(14, 0.0f, 1.0f);
        break;
    case 1133:
        AudioEngine.ReportFrontendAudioEvent(46, 0.0f, 1.0f);
        break;
    case 1134:
        AudioEngine.ReportFrontendAudioEvent(16, 0.0f, 1.0f);
        break;
    case 1056:
        AudioEngine.ReportFrontendAudioEvent(44, 0.0f, 1.0f);
        break;
    case 1057:
        AudioEngine.ReportFrontendAudioEvent(45, 0.0f, 1.0f);
        break;
    case 1058:
    case 1149:
        AudioEngine.ReportFrontendAudioEvent(43, 0.0f, 1.0f);
        break;
    case 1114:
    case 1119:
        m_fMissionSoundEnvelopePhase = 2.0f;
        break;
    case 1150:
        AudioEngine.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
        break;
    case 1190:
        PlayResidentSoundEvent(5, 143, CAEAudioUtility::GetRandomNumberInRange(78, 80), 1190, vPosition, pPhysical,
                               0.0f, 1.0f, 0, 1.0f);
        break;
    }
}
#endif

void CAEScriptAudioEntity::ReportMissionAudioEvent(UInt16 Event, CPhysical *pPhysical, float fVolumeOffsetdB,
                                                   float fFrequencyScaling)
{
    CVector vPosition(-1000.0f, -1000.0f, -1000.0f);

    ProcessMissionAudioEvent(Event, vPosition, pPhysical, fVolumeOffsetdB, fFrequencyScaling);
}
