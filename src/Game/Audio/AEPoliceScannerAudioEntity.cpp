// FAKEMATCH (#802): declared ahead of the includes to fix the number the compiler gives it, as the registers of
// FinishedPlayingScannerDialogue depend on that number modulo 64, by
// docs/symptoms/2026-11-07-0510-a-global-address-and-a-constant-share-a-64-slot-order.md. The original would just have
// included AudioEngine.h, and with this gone any header change can swap them again.
// FAKEMATCH (#853): unused names, for the number AudioEngine gets: PlayLoadedDialogue needs 16 to 24 of them ahead of it
struct D1; struct D2; struct D3; struct D4; struct D5; struct D6; struct D7; struct D8; struct D9; struct D10;
struct D11; struct D12; struct D13; struct D14; struct D15; struct D16; struct D17; struct D18; struct D19; struct D20;
extern "C" class CAudioEngine AudioEngine;

#include "AEPoliceScannerAudioEntity.h"
#include "AEAudioHardware.h"
#include "AEAudioUtility.h"
#include "AESoundManager.h"
#include "AEVehicleAudioEntity.h"
#include "AudioEngine.h"
#include "../Core/Camera.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/player.h"
#include "../Core/zones.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/Streaming.h"
#include "../Vehicles/Vehicle.h"
#include "AEVehicleAudioEntity.h"

// the delays and volumes, from this binary: Android has them as constants
int unk_8c8140 = 10000;
int unk_8c8144 = 2000;
int unk_8c8148 = 5000;
Int16 unk_8c814c = 40;
float unk_8c8150 = 6.0f;
int unk_8c8154 = 300;
float unk_8c8158 = -6.0f;
float unk_8c815c = -8.0f;
float unk_b61d54;

enum ePoliceScannerPlaybackState
{
    AE_PS_IDLE,
    AE_PS_INITIALISED,
    AE_PS_LOADING,
    AE_PS_LOADED,
    AE_PS_WAITING_TO_PLAY,
    AE_PS_WAITING_TO_PLAY_SPEECH,
    AE_PS_REQUESTED,
    AE_PS_PLAYING,
    AE_PS_FINISHED_PLAYING,
};

enum ePoliceScannerSlotState
{
    AE_PS_SLOT_EMPTY,
    AE_PS_SLOT_UNUSED,
    AE_PS_SLOT_LOADING,
    AE_PS_SLOT_LOADED,
    AE_PS_SLOT_REQUESTED,
    AE_PS_SLOT_PLAYING,
    AE_PS_SLOT_PLAYED,
};

enum ePoliceScannerCrimeSlots
{
    AE_PS_INSTRUCTION_SLOT,
    AE_PS_NUMBER_SLOT,
    AE_PS_DIRECTION_SLOT1,
    AE_PS_DIRECTION_SLOT2,
    AE_PS_AREA_SLOT,
};


uint32 CAEPoliceScannerAudioEntity::s_NextNewScannerDialogueTime;
Bool8 CAEPoliceScannerAudioEntity::s_bScannerDisabled;
Int16 CAEPoliceScannerAudioEntity::s_nScannerPlaybackState;
CAEPoliceScannerAudioEntity *CAEPoliceScannerAudioEntity::s_pPSControlling;
tScannerSlot CAEPoliceScannerAudioEntity::s_ScannerSlotFirst[5];
tScannerSlot CAEPoliceScannerAudioEntity::s_ScannerSlotSecond[5];
Int16 CAEPoliceScannerAudioEntity::s_SlotState[5];
tScannerSlot *CAEPoliceScannerAudioEntity::s_pCurrentSlots;
uint32 CAEPoliceScannerAudioEntity::s_nPlaybackStartTime;
uint32 CAEPoliceScannerAudioEntity::s_nAbortPlaybackTime;
Int16 CAEPoliceScannerAudioEntity::s_nSectionPlaying;
CAESound *CAEPoliceScannerAudioEntity::s_pSound;
Bool8 CAEPoliceScannerAudioEntity::s_bStoppingScanner;
float CAEPoliceScannerAudioEntity::s_fVolumeOffset;

CAEPoliceScannerAudioEntity::~CAEPoliceScannerAudioEntity()
{
    if (s_pPSControlling == this)
        StopScanner(true);
}

void CAEPoliceScannerAudioEntity::Reset()
{
    StopScanner(true);
    FinishedPlayingScannerDialogue();
}

void CAEPoliceScannerAudioEntity::UpdateParameters(CAESound *pSound, Int16 PlayTime)
{
    if (PlayTime == -1)
    {
        s_pSound = NULL;

        if (s_bStoppingScanner)
            StopScanner(true);
        else
            PlayLoadedDialogue();
    }
    else if (s_bStoppingScanner)
        pSound->SetEmittedVolume(pSound->GetEmittedVolume() - unk_8c8150);
    else if (pSound->GetLength() > 0 && PlayTime > pSound->GetLength() - unk_8c814c && pSound->GetBankSlotID() != 37)
    {
        pSound->SetIndividualEnvironment(4, false);
        s_pSound = NULL;
        PlayLoadedDialogue();
    }
}

#ifdef NONMATCHING
// 23 bytes differ: the original keeps its one tail call of FinishedPlayingScannerDialogue at the top of the last case, and this has
// it after that case's other arm. The case tests in either order, an early return or break and a test of the stop flag either
// way round were tried, and the rest is the same.
void CAEPoliceScannerAudioEntity::Service()
{
    if (TheCamera.m_WideScreenOn)
        StopScanner(false);

    switch (s_nScannerPlaybackState)
    {
    case AE_PS_IDLE:
    case AE_PS_INITIALISED:
    case AE_PS_LOADED:
    case AE_PS_REQUESTED:
    case AE_PS_PLAYING:
        return;
    case AE_PS_LOADING:
        if (CTimer::GetTimeInMilliseconds() > s_nAbortPlaybackTime)
            FinishedPlayingScannerDialogue();
        else if (s_bStoppingScanner)
            FinishedPlayingScannerDialogue();
        else
            LoadSlots();
        break;
    case AE_PS_WAITING_TO_PLAY:
        if (s_bStoppingScanner)
            FinishedPlayingScannerDialogue();
        else if (CTimer::GetTimeInMilliseconds() >= s_nPlaybackStartTime)
        {
            s_fVolumeOffset = CAEVehicleAudioEntity::s_pPlayerAttachedForRadio ? 0.0f : unk_8c815c;
            AudioEngine.ReportFrontendAudioEvent(49, s_fVolumeOffset + unk_b61d54, 1.0f);
            AudioEngine.ReportFrontendAudioEvent(47, s_fVolumeOffset + unk_8c8158, 1.0f);
            s_nPlaybackStartTime = CTimer::GetTimeInMilliseconds() + unk_8c8154;
            s_nScannerPlaybackState = AE_PS_WAITING_TO_PLAY_SPEECH;
        }
        break;
    case AE_PS_WAITING_TO_PLAY_SPEECH:
        if (!s_bStoppingScanner)
        {
            if (CTimer::GetTimeInMilliseconds() >= s_nPlaybackStartTime)
            {
                if (s_pPSControlling)
                {
                    s_nScannerPlaybackState = AE_PS_PLAYING;
                    s_pPSControlling->PlayLoadedDialogue();
                }
            }
        }
        else
            FinishedPlayingScannerDialogue();
        break;
    }
}
#endif

void CAEPoliceScannerAudioEntity::PlayPoliceScannerDialogue(tScannerSlot *pCrimeSlots, tScannerSlot *pLastSeenSlots)
{
    if (CanWePlayNewScannerDialogue())
    {
        PopulateScannerDialogueLists(pCrimeSlots, pLastSeenSlots);
        s_pPSControlling = this;
        s_nSectionPlaying = 0;
        s_pCurrentSlots = s_ScannerSlotFirst;
        PrepSlots();
        s_nScannerPlaybackState = AE_PS_LOADING;
        s_nPlaybackStartTime = CTimer::GetTimeInMilliseconds() + unk_8c8144;
        s_nAbortPlaybackTime = CTimer::GetTimeInMilliseconds() + unk_8c8148;
    }
}

void CAEPoliceScannerAudioEntity::PopulateScannerDialogueLists(tScannerSlot *pScannerSlotFirst,
                                                               tScannerSlot *pScannerSlotSecond)
{
    if (s_nScannerPlaybackState == AE_PS_IDLE)
    {
        for (Int16 i = 0; i < 5; i++)
        {
            s_ScannerSlotFirst[i] = pScannerSlotFirst[i];
            s_ScannerSlotSecond[i] = pScannerSlotSecond[i];
        }
    }
}

void CAEPoliceScannerAudioEntity::PrepSlots()
{
    if (s_pCurrentSlots)
    {
        for (Int16 i = 0; i < 5; i++)
        {
            if (s_pCurrentSlots[i].BankID < 0 || s_pCurrentSlots[i].SoundID < 0)
                s_SlotState[i] = AE_PS_SLOT_UNUSED;
            else
                s_SlotState[i] = AE_PS_SLOT_EMPTY;
        }
    }
}

Bool8 CAEPoliceScannerAudioEntity::CanWePlayNewScannerDialogue()
{
    if (s_nScannerPlaybackState != AE_PS_IDLE)
        return false;

    if (CTimer::GetTimeInMilliseconds() < s_NextNewScannerDialogueTime)
        return false;

    if (TheCamera.m_WideScreenOn)
        return false;

    if (s_bScannerDisabled)
        return false;

    return true;
}

void CAEPoliceScannerAudioEntity::PlayLoadedDialogue()
{
    Int16 i;
    CAESound newSound;
    CVector vFront(0.0f, 1.0f, 0.0f);

    for (i = 0; i < 5; i++)
    {
        if (s_SlotState[i] == AE_PS_SLOT_PLAYING)
            break;
    }

    if (i == 5)
        i = 0;

    for (; i < 5; i++)
    {
        if (s_SlotState[i] == AE_PS_SLOT_LOADED)
            break;
    }

    if (i < 5)
    {
        float fEventVolume = s_fVolumeOffset + m_pAudioEventVolumes[164];

        newSound.Initialise(i + 33, s_pCurrentSlots[i].SoundID, this, vFront, fEventVolume, 1.0f, 1.0f, 1.0f, 0, 0,
                            0.0f, 0);
        newSound.SetEnvironment(263);
        newSound.SetAudioEvent(164);
        newSound.SetClientVariable(i);

        s_pSound = AESoundManager.RequestNewSound(&newSound);
        if (s_pSound)
        {
            s_SlotState[i] = AE_PS_SLOT_PLAYING;
            s_nScannerPlaybackState = AE_PS_PLAYING;
        }
    }
    else
    {
        AudioEngine.ReportFrontendAudioEvent(49, s_fVolumeOffset + unk_b61d54, 1.0f);
        AudioEngine.ReportFrontendAudioEvent(48, 0.0f, 1.0f);

        if (s_nSectionPlaying == 0)
        {
            s_pCurrentSlots = s_ScannerSlotSecond;
            s_nSectionPlaying = 1;
            PrepSlots();
            s_nPlaybackStartTime = 0;
            s_nAbortPlaybackTime = unk_8c8148 + CTimer::GetTimeInMilliseconds();
            s_nScannerPlaybackState = AE_PS_LOADING;
        }
        else
            FinishedPlayingScannerDialogue();
    }
}

void CAEPoliceScannerAudioEntity::FinishedPlayingScannerDialogue()
{
    Int16 i;

    AudioEngine.ReportFrontendAudioEvent(48, 0.0f, 1.0f);

    s_NextNewScannerDialogueTime = CTimer::GetTimeInMilliseconds() + unk_8c8140;
    s_nScannerPlaybackState = AE_PS_IDLE;
    s_pPSControlling = NULL;
    s_pCurrentSlots = NULL;
    s_bStoppingScanner = false;
    s_fVolumeOffset = 0.0f;

    for (i = 0; i < 5; i++)
    {
        s_ScannerSlotFirst[i].BankID = s_ScannerSlotFirst[i].SoundID = -1;
        s_ScannerSlotSecond[i].BankID = s_ScannerSlotSecond[i].SoundID = -1;
        s_SlotState[i] = AE_PS_SLOT_UNUSED;
    }
}

void CAEPoliceScannerAudioEntity::LoadSlots()
{
    Int16 i;
    Bool8 bAllLoaded = true;

    if (!s_pCurrentSlots)
        return;

    for (i = 0; i < 5; i++)
    {
        switch (s_SlotState[i])
        {
        case AE_PS_SLOT_EMPTY:
            if (s_pCurrentSlots[i].BankID >= 0 && s_pCurrentSlots[i].SoundID >= 0)
            {
                if (!CStreaming::IsVeryBusy())
                {
                    AEAudioHardware.LoadSound(s_pCurrentSlots[i].BankID, s_pCurrentSlots[i].SoundID, i + 33);
                    s_SlotState[i] = AE_PS_SLOT_LOADING;
                }
                bAllLoaded = false;
            }
            else
                s_SlotState[i] = AE_PS_SLOT_UNUSED;
            break;
        case AE_PS_SLOT_LOADING:
            if (AEAudioHardware.IsSoundLoaded(s_pCurrentSlots[i].BankID, s_pCurrentSlots[i].SoundID, i + 33))
                s_SlotState[i] = AE_PS_SLOT_LOADED;
            else
                bAllLoaded = false;
            break;
        }
    }

    if (bAllLoaded)
        s_nScannerPlaybackState = AE_PS_WAITING_TO_PLAY;
}

void CAEPoliceScannerAudioEntity::DisableScanner(Bool8 bCurtail, Bool8 bInstantCurtail)
{
    s_bScannerDisabled = true;

    if (bCurtail && s_nScannerPlaybackState != AE_PS_IDLE && s_pPSControlling)
        StopScanner(bInstantCurtail);
}

void CAEPoliceScannerAudioEntity::EnableScanner()
{
    s_bScannerDisabled = false;
}

void CAEPoliceScannerAudioEntity::StopScanner(Bool8 bInstantStop)
{
    if (s_nScannerPlaybackState != AE_PS_IDLE)
    {
        s_bStoppingScanner = true;

        if (bInstantStop)
        {
            if (s_pSound)
            {
                s_pSound->StopSoundAndForget();
                s_pSound = NULL;
            }

            FinishedPlayingScannerDialogue();
        }
    }
}
