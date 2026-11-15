#include "AEPedAudioEntity.h"
#include "PC/SoundBankSlots.h"
#include "PC/SoundBanks.h"
#include "PC/GameAudioEvents.h"
#include "PC/Sounds.h"
#include "AEAudioHardware.h"
#include "AEAudioUtility.h"
#include "AECollisionAudioEntity.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/RpAnimBlend.h"
#include "../Core/SurfaceTable.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/Weapon.h"

// CAESound's environment flags, as AESoundManager.cpp declares them (unconfirmed names): only the two used here. Moving
// that file's list into AESoundManager.h swaps registers in AEPoliceScannerAudioEntity.cpp (the 64-slot symbol order in
// docs/decompiling.md), so it stays where it is.
enum
{
    SOUND_REQUEST_UPDATES = 0x4,
    SOUND_START_PERCENTAGE = 0x20,
    SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY = 0x80,
};

// CAESoundManager::AreSoundsPlayingInBankSlot's results, as Android's AESoundManager.h has them (kept here for the same
// reason as the flags above)
enum
{
    AE_SOUND_NOT_PLAYING,
    AE_SOUND_VIRTUALLY_PLAYING,
    AE_SOUND_PHYSICALLY_PLAYING,
};

// Not const: the DWARF types these file-scope tuning values as plain float (with `_ZL` linkage names), and here they're
// loads from .data. PC's values aren't all Android's: the decrements are positive and subtracted, and the thrust's
// frequencies are the other way round (1.0 at its minimum, 0.93 at its maximum), with the same range. PC also works out a
// range for each pair at startup (the file's static initializers, 84c780 to 84c820), where Android has only the thrust's;
// those Android doesn't name keep placeholders, from the addresses of their values.
static float AE_JETPACK_MASTER_VOLUME = 0.0f;
static float AE_JETPACK_GAS_MIN_VOLUME = -100.0f;
static float AE_JETPACK_GAS_MAX_VOLUME = -17.0f;
static float unk_b613a4 = AE_JETPACK_GAS_MAX_VOLUME - AE_JETPACK_GAS_MIN_VOLUME;
static float AE_JETPACK_GAS_MIN_FREQ = 0.56f;
static float unk_8ae5fc = 0.56f;
static float unk_b613a8 = unk_8ae5fc - AE_JETPACK_GAS_MIN_FREQ;
static float AE_JETPACK_THRUST_MIN_VOLUME = -100.0f;
static float AE_JETPACK_THRUST_MAX_VOLUME = -15.0f;
static float unk_b613ac = AE_JETPACK_THRUST_MAX_VOLUME - AE_JETPACK_THRUST_MIN_VOLUME;
static float AE_JETPACK_THRUST_MIN_FREQ = 1.0f;
static float AE_JETPACK_THRUST_MAX_FREQ = 0.93f;
static float AE_JETPACK_THRUST_FREQ_RANGE = AE_JETPACK_THRUST_MAX_FREQ - AE_JETPACK_THRUST_MIN_FREQ;
static float AE_JETPACK_ROAR_MIN_VOLUME = 2.0f;
static float AE_JETPACK_ROAR_MAX_VOLUME = 11.0f;
static float unk_b613b4 = AE_JETPACK_ROAR_MAX_VOLUME - AE_JETPACK_ROAR_MIN_VOLUME;
static float AE_JETPACK_ROAR_MIN_FREQ = 0.4f;
static float AE_JETPACK_ROAR_MAX_FREQ = 0.71f;
static float unk_b613b8 = AE_JETPACK_ROAR_MAX_FREQ - AE_JETPACK_ROAR_MIN_FREQ;
static float AE_JETPACK_ROAR_FREQ_RANGE_ANGLE = 0.2f;
static float AE_ROAR_DEC = 0.3f;
static float AE_ROAR_INC = 0.3f;
static float AE_ROAR_FREQ_INC = 0.031f;
static float AE_ROAR_FREQ_DEC = 0.031f;
static float AE_GAS_DEC = 7.1f;
static float AE_GAS_INC = 6.0f;
static float AE_THRUST_DEC = 5.0f;
static float AE_THRUST_INC = 15.0f;

// More ranges worked out at startup (84c840 to 84c8c0), from values that only sub_4e2ee0 (still in asm) reads, which Android
// has as literals. Only the values the ranges are made from are here.
static float unk_8ae658 = 0.8f;
static float unk_8ae65c = 1.2f;
static float unk_b613bc = unk_8ae65c - unk_8ae658;
static float unk_8ae668 = 0.8f;
static float unk_8ae66c = 1.6f;
static float unk_b613c0 = unk_8ae66c - unk_8ae668;
static float unk_8ae67c = 0.8f;
static float unk_8ae680 = 1.2f;
static float unk_b613c4 = unk_8ae680 - unk_8ae67c;
static float unk_8ae68c = 1.0f;
static float unk_8ae690 = 1.6f;
static float unk_b613c8 = unk_8ae690 - unk_8ae68c;
static float unk_8ae69c = 0.5f;
static float unk_b613cc = 1.0f - unk_8ae69c;

// Service's other tuning values (8ae644 to 8ae6a4), also loads from .data where Android has literals
static float unk_8ae644 = 0.5f;
static float unk_8ae648 = 4.0f;
static float unk_8ae64c = -6.0f;
static float unk_8ae650 = -10.0f;
static float unk_8ae654 = -17.0f;
static float unk_8ae660 = -16.0f;
static float unk_8ae664 = -7.0f;
static float unk_8ae670 = 5.0f;
static float unk_8ae674 = 2.0f;
static float unk_8ae6a0 = -20.0f;
static float unk_8ae6a4 = 0.7f;

void CAEPedAudioEntity::Initialise(CEntity *pPed)
{
    m_pParentPed = (CPed *)pPed;
    m_nLastSwimSplashSoundID = 0;
    m_nLastSwimWakeTriggerTimeMs = 0;
    m_bJetPackOn = false;
    m_pJetPackThrustSound = NULL;
    m_fCurrentJetPackThrustVolume = -100.0f;
    m_pJetPackGasSound = NULL;
    m_fCurrentJetPackGasVolume = -100.0f;
    m_pWindRushSound = NULL;
    m_fCurrentWindRushVolume = -100.0f;
    m_fCurrentShirtFlapVolume = -100.0f;
    m_bInitialised = true;
}

void CAEPedAudioEntity::UpdateJetPack(float fThrust, float fAngle)
{
    float fThrustFrequency;
    float fGasFrequency;
    float fRoarFrequency;

    if (m_bJetPackOn && m_pJetPackGasSound && m_pJetPackThrustSound && m_pJetPackRoarSound)
    {
        if (fThrust > 0.5)
        {
            m_fCurrentJetPackThrustVolume =
                MIN(AE_THRUST_INC + m_fCurrentJetPackThrustVolume, AE_JETPACK_THRUST_MAX_VOLUME);
            m_fCurrentJetPackGasVolume = MAX(m_fCurrentJetPackGasVolume - AE_GAS_DEC, AE_JETPACK_GAS_MIN_VOLUME);
            m_fCurrentJetPackRoarVolume = MIN(AE_ROAR_INC + m_fCurrentJetPackRoarVolume, AE_JETPACK_ROAR_MAX_VOLUME);
            m_fCurrentJetPackRoarFrequency =
                MIN(AE_ROAR_FREQ_INC + m_fCurrentJetPackRoarFrequency, AE_JETPACK_ROAR_MAX_FREQ);
        }
        else
        {
            m_fCurrentJetPackThrustVolume =
                MAX(m_fCurrentJetPackThrustVolume - AE_THRUST_DEC, AE_JETPACK_THRUST_MIN_VOLUME);
            m_fCurrentJetPackGasVolume = MIN(AE_GAS_INC + m_fCurrentJetPackGasVolume, AE_JETPACK_GAS_MAX_VOLUME);
            m_fCurrentJetPackRoarVolume = MAX(m_fCurrentJetPackRoarVolume - AE_ROAR_DEC, AE_JETPACK_ROAR_MIN_VOLUME);
            m_fCurrentJetPackRoarFrequency =
                MAX(m_fCurrentJetPackRoarFrequency - AE_ROAR_FREQ_DEC, AE_JETPACK_ROAR_MIN_FREQ);
        }

        fThrustFrequency = ABS(CMaths::Sin(fAngle)) * AE_JETPACK_THRUST_FREQ_RANGE + AE_JETPACK_THRUST_MIN_FREQ;
        fRoarFrequency = ABS(CMaths::Sin(fAngle)) * AE_JETPACK_ROAR_FREQ_RANGE_ANGLE + 1.0f;
        fGasFrequency = AE_JETPACK_GAS_MIN_FREQ;

        m_pJetPackThrustSound->SetEmittedVolume(m_fCurrentJetPackThrustVolume + AE_JETPACK_MASTER_VOLUME);
        m_pJetPackThrustSound->SetRelativeFrequency(fThrustFrequency);

        m_pJetPackGasSound->SetEmittedVolume(m_fCurrentJetPackGasVolume + AE_JETPACK_MASTER_VOLUME);
        m_pJetPackGasSound->SetRelativeFrequency(fGasFrequency);

        m_pJetPackRoarSound->SetEmittedVolume(m_fCurrentJetPackRoarVolume + AE_JETPACK_MASTER_VOLUME);
        m_pJetPackRoarSound->SetRelativeFrequency(fRoarFrequency * m_fCurrentJetPackRoarFrequency);
    }
}

void CAEPedAudioEntity::StopJetPackSound()
{
    if (m_pJetPackThrustSound)
    {
        m_pJetPackThrustSound->StopSoundAndForget();
        m_pJetPackThrustSound = NULL;
    }

    if (m_pJetPackGasSound)
    {
        m_pJetPackGasSound->StopSoundAndForget();
        m_pJetPackGasSound = NULL;
    }

    if (m_pJetPackRoarSound)
    {
        m_pJetPackRoarSound->StopSoundAndForget();
        m_pJetPackRoarSound = NULL;
    }
}

// Empty in this build, as in Android's: nothing starts m_pWindRushSound. PC has it here (nullsub_266, a bare `ret 8` for
// the two floats), where Android's file has it last.
void CAEPedAudioEntity::PlayWindRush(float fVolume, float fFrequency)
{
}

void CAEPedAudioEntity::UpdateParameters(CAESound *pSound, Int16 PlayTime)
{
    float fEventVolume, fOldEmittedVolume;

    if (pSound == m_pJetPackGasSound)
    {
        if (PlayTime == -1)
            m_pJetPackGasSound = NULL;
        else if (m_pParentPed)
            pSound->SetPosition(m_pParentPed->GetPosition());
    }
    else if (pSound == m_pJetPackThrustSound)
    {
        if (PlayTime == -1)
            m_pJetPackThrustSound = NULL;
        else if (m_pParentPed)
            pSound->SetPosition(m_pParentPed->GetPosition());
    }
    else if (pSound == m_pJetPackRoarSound)
    {
        if (PlayTime == -1)
            m_pJetPackRoarSound = NULL;
        else if (m_pParentPed)
            pSound->SetPosition(m_pParentPed->GetPosition());
    }
    else if (pSound == m_pWindRushSound)
    {
        if (PlayTime == -1)
            m_pWindRushSound = NULL;
    }
    else if (PlayTime >= 0)
    {
        // Delayed hits start at frequency 0 (silent) with their start time in the client variable; they play from then
        // on. The swim wake fades out once no stroke has triggered it for 100 ms.
        switch (pSound->GetAudioEvent())
        {
        case AUDIO_EVENT_PED_JACKED_CAR_PUNCH:
        case AUDIO_EVENT_PED_JACKED_CAR_HEAD_BANG:
        case AUDIO_EVENT_PED_JACKED_CAR_KICK:
        case AUDIO_EVENT_PED_JACKED_BIKE:
        case AUDIO_EVENT_PED_JACKED_DOZER:
            if (CTimer::GetTimeInMilliseconds() >= (UInt32)pSound->GetClientVariable())
                pSound->SetRelativeFrequency(1.0f);
            break;
        case AUDIO_EVENT_PED_SWIM_WAKE:
            fEventVolume = m_pAudioEventVolumes[AUDIO_EVENT_PED_SWIM_WAKE];
            if (CTimer::GetTimeInMilliseconds() > m_nLastSwimWakeTriggerTimeMs + 100)
            {
                fEventVolume -= 20.0f;
                fOldEmittedVolume = pSound->GetEmittedVolume();
                if (fOldEmittedVolume > fEventVolume)
                {
                    pSound->SetEmittedVolume(MAX(fOldEmittedVolume - 0.6f, fEventVolume));
                }
                else
                {
                    pSound->StopSoundAndForget();
                    m_nLastSwimWakeTriggerTimeMs = 0;
                }
            }
            else
            {
                fOldEmittedVolume = pSound->GetEmittedVolume();
                if (fOldEmittedVolume < fEventVolume)
                {
                    pSound->SetEmittedVolume(MIN(fOldEmittedVolume + 0.6f, fEventVolume));
                }
            }
            break;
        case AUDIO_EVENT_PED_SWING:
        case AUDIO_EVENT_PED_HIT_HIGH:
        case AUDIO_EVENT_PED_HIT_LOW:
        case AUDIO_EVENT_PED_HIT_GROUND:
        case AUDIO_EVENT_PED_HIT_GROUND_KICK:
        case AUDIO_EVENT_PED_HIT_HIGH_UNARMED:
        case AUDIO_EVENT_PED_HIT_LOW_UNARMED:
        case AUDIO_EVENT_PED_HIT_MARTIAL_PUNCH:
        case AUDIO_EVENT_PED_HIT_MARTIAL_KICK:
            if (CTimer::GetTimeInMilliseconds() >= (UInt32)pSound->GetClientVariable())
                pSound->SetRelativeFrequency(1.0f);
            break;
        }
    }
}

void CAEPedAudioEntity::Terminate()
{
    m_bInitialised = false;
    m_pParentPed = NULL;
    StopJetPackSound();
    AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);
    if (m_ShirtFlapTwinLoopSound.GetCurrentlyInUse())
        m_ShirtFlapTwinLoopSound.StopSoundAndForget();
}

// Each bank switch's VIRTUALLY_PLAYING case is an empty statement that falls into PHYSICALLY_PLAYING's call. Two
// labels on one body give a range test (test/jle/cmp/jg), and two copies of the call are cross-jumped (`merge sunk`),
// which puts `mov ecx` between the pushes; the empty statement keeps the original's dec/je/dec/jne with one call whose
// pushes come first (as `case 0:;` does for a jump table).
void CAEPedAudioEntity::HandleFootstepEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fRelativeFrequency,
                                            UInt8 ForcedSurfaceType)
{
    short BankSlotID, SoundID;
    Int16 PlayPercentage = 0;
    float fEventVolume;

    if (m_pParentPed->m_nPedFlags.bIsInTheAir)
        return;

    fEventVolume = m_pAudioEventVolumes[AudioEvent] + fVolumeOffsetdB;

    fEventVolume += CAEAudioUtility::GetRandomNumberInRange(-3, 3);

    // The player's steps come from the surface's own bank in the player footstep slot (or the swimming bank, started
    // halfway in); while that bank loads, cancelling whatever the slot still plays, the generic concrete steps stand
    // in. Other peds always use the generic ones, 3 dB quieter.
    if (FindPlayerPed(-1) == (CPlayerPed *)m_pParentPed)
    {
        if (g_surfaceInfos.IsAudioWater(ForcedSurfaceType) || g_surfaceInfos.IsAudioWater(m_pParentPed->m_LastMaterialToHaveBeenStandingOn))
        {
            if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_SWIMMING, SND_BANK_SLOT_SWIMMING))
            {
                AEAudioHardware.LoadSoundBank(SND_BANK_GENRL_SWIMMING, SND_BANK_SLOT_SWIMMING);
                if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
                {
                    AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
                    return;
                }
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
                SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GENERIC_CONCRETE1, SND_FEET_GENERIC_CONCRETE5);
            }
            else
            {
                BankSlotID = SND_BANK_SLOT_SWIMMING;
                SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_SWIMMING_SWIM1, SND_GENRL_SWIMMING_SWIM5);
                PlayPercentage = 50;
            }
        }
        else if (g_surfaceInfos.IsAudioConcrete(m_pParentPed->m_LastMaterialToHaveBeenStandingOn))
        {
            if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
            {
                AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
                return;
            }
            BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
            SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GENERIC_CONCRETE1, SND_FEET_GENERIC_CONCRETE5);
        }
        else if (g_surfaceInfos.IsAudioGrass(m_pParentPed->m_LastMaterialToHaveBeenStandingOn) || g_surfaceInfos.IsAudioLongGrass(m_pParentPed->m_LastMaterialToHaveBeenStandingOn))
        {
            if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GRASS, SND_BANK_SLOT_FOOTSTEPS_PLAYER))
            {
                switch (AESoundManager.AreSoundsPlayingInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER))
                {
                case AE_SOUND_VIRTUALLY_PLAYING:;
                case AE_SOUND_PHYSICALLY_PLAYING:
                    AESoundManager.CancelSoundsInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER, false);
                    break;
                }
                AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GRASS, SND_BANK_SLOT_FOOTSTEPS_PLAYER);
                if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
                {
                    AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
                    return;
                }
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
                SoundID =
                    CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GENERIC_CONCRETE1, SND_FEET_GENERIC_CONCRETE5);
            }
            else
            {
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_PLAYER;
                SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GRASS_GRASS1, SND_FEET_GRASS_GRASS5);
            }
        }
        else if (g_surfaceInfos.IsAudioSand(m_pParentPed->m_LastMaterialToHaveBeenStandingOn))
        {
            if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_SAND, SND_BANK_SLOT_FOOTSTEPS_PLAYER))
            {
                switch (AESoundManager.AreSoundsPlayingInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER))
                {
                case AE_SOUND_VIRTUALLY_PLAYING:;
                case AE_SOUND_PHYSICALLY_PLAYING:
                    AESoundManager.CancelSoundsInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER, false);
                    break;
                }
                AEAudioHardware.LoadSoundBank(SND_BANK_FEET_SAND, SND_BANK_SLOT_FOOTSTEPS_PLAYER);
                if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
                {
                    AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
                    return;
                }
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
                SoundID =
                    CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GENERIC_CONCRETE1, SND_FEET_GENERIC_CONCRETE5);
            }
            else
            {
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_PLAYER;
                SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_FEET_SAND_SAND1, SND_FEET_SAND_SAND4);
            }
        }
        else if (g_surfaceInfos.IsAudioGravel(m_pParentPed->m_LastMaterialToHaveBeenStandingOn))
        {
            if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GRAVEL, SND_BANK_SLOT_FOOTSTEPS_PLAYER))
            {
                switch (AESoundManager.AreSoundsPlayingInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER))
                {
                case AE_SOUND_VIRTUALLY_PLAYING:;
                case AE_SOUND_PHYSICALLY_PLAYING:
                    AESoundManager.CancelSoundsInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER, false);
                    break;
                }
                AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GRAVEL, SND_BANK_SLOT_FOOTSTEPS_PLAYER);
                if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
                {
                    AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
                    return;
                }
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
                SoundID =
                    CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GENERIC_CONCRETE1, SND_FEET_GENERIC_CONCRETE5);
            }
            else
            {
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_PLAYER;
                SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GRAVEL_GRAVEL1, SND_FEET_GRAVEL_GRAVEL5);
            }
        }
        else if (g_surfaceInfos.IsAudioWood(m_pParentPed->m_LastMaterialToHaveBeenStandingOn))
        {
            if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_WOOD, SND_BANK_SLOT_FOOTSTEPS_PLAYER))
            {
                switch (AESoundManager.AreSoundsPlayingInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER))
                {
                case AE_SOUND_VIRTUALLY_PLAYING:;
                case AE_SOUND_PHYSICALLY_PLAYING:
                    AESoundManager.CancelSoundsInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER, false);
                    break;
                }
                AEAudioHardware.LoadSoundBank(SND_BANK_FEET_WOOD, SND_BANK_SLOT_FOOTSTEPS_PLAYER);
                if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
                {
                    AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
                    return;
                }
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
                SoundID =
                    CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GENERIC_CONCRETE1, SND_FEET_GENERIC_CONCRETE5);
            }
            else
            {
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_PLAYER;
                SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_FEET_WOOD_WOOD1, SND_FEET_WOOD_WOOD5);
            }
        }
        else if (g_surfaceInfos.IsAudioTile(m_pParentPed->m_LastMaterialToHaveBeenStandingOn))
        {
            if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_TILE, SND_BANK_SLOT_FOOTSTEPS_PLAYER))
            {
                switch (AESoundManager.AreSoundsPlayingInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER))
                {
                case AE_SOUND_VIRTUALLY_PLAYING:;
                case AE_SOUND_PHYSICALLY_PLAYING:
                    AESoundManager.CancelSoundsInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER, false);
                    break;
                }
                AEAudioHardware.LoadSoundBank(SND_BANK_FEET_TILE, SND_BANK_SLOT_FOOTSTEPS_PLAYER);
                if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
                {
                    AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
                    return;
                }
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
                SoundID =
                    CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GENERIC_CONCRETE1, SND_FEET_GENERIC_CONCRETE5);
            }
            else
            {
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_PLAYER;
                SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_FEET_TILE_TILE1, SND_FEET_TILE_TILE5);
            }
        }
        else if (g_surfaceInfos.IsAudioMetal(m_pParentPed->m_LastMaterialToHaveBeenStandingOn))
        {
            if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_METAL, SND_BANK_SLOT_FOOTSTEPS_PLAYER))
            {
                switch (AESoundManager.AreSoundsPlayingInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER))
                {
                case AE_SOUND_VIRTUALLY_PLAYING:;
                case AE_SOUND_PHYSICALLY_PLAYING:
                    AESoundManager.CancelSoundsInBankSlot(SND_BANK_SLOT_FOOTSTEPS_PLAYER, false);
                    break;
                }
                AEAudioHardware.LoadSoundBank(SND_BANK_FEET_METAL, SND_BANK_SLOT_FOOTSTEPS_PLAYER);
                if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
                {
                    AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
                    return;
                }
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
                SoundID =
                    CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GENERIC_CONCRETE1, SND_FEET_GENERIC_CONCRETE5);
            }
            else
            {
                BankSlotID = SND_BANK_SLOT_FOOTSTEPS_PLAYER;
                SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_FEET_METAL_METAL1, SND_FEET_METAL_METAL5);
            }
        }
        else
        {
            if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
            {
                AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
                return;
            }
            BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
            SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GENERIC_CONCRETE1, SND_FEET_GENERIC_CONCRETE5);
        }
    }
    else
    {
        if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
        {
            AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
            return;
        }
        fEventVolume -= 3.0f;
        BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
        SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_FEET_GENERIC_CONCRETE1, SND_FEET_GENERIC_CONCRETE5);
    }

    ScratchSound.Initialise(BankSlotID, SoundID, this, m_pParentPed->GetPosition(), fEventVolume, 1.0f,
                            fRelativeFrequency, 1.0f, 0,
                            SOUND_START_PERCENTAGE | SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY, 0.0588f, PlayPercentage);
    ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
    AESoundManager.RequestNewSound(&ScratchSound);
}

void CAEPedAudioEntity::HandleSkateEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fRelativeFrequency)
{
    short SoundID;
    float fEventVolume;

    if (m_pParentPed->m_nPedFlags.bIsInTheAir)
        return;

    fEventVolume = m_pAudioEventVolumes[AudioEvent] + fVolumeOffsetdB;

    fEventVolume += CAEAudioUtility::GetRandomNumberInRange(-3, 3);

    if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
    {
        AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
        return;
    }

    if (AudioEvent == AUDIO_EVENT_PED_SKATE_LEFT)
        SoundID = SND_FEET_GENERIC_SKATE1;
    else
        SoundID = SND_FEET_GENERIC_SKATE2;

    ScratchSound.Initialise(SND_BANK_SLOT_FOOTSTEPS_GENERIC, SoundID, this, m_pParentPed->GetPosition(), fEventVolume,
                            1.0f, fRelativeFrequency, 1.0f, 0, SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY, 0.0588f, 0);
    ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
    AESoundManager.RequestNewSound(&ScratchSound);
}

void CAEPedAudioEntity::HandleLandingEvent(tAudioEvent AudioEvent)
{
    short BankSlotID, SoundID;
    Int16 PlayPercentage = 0;
    float fEventVolume;

    if (m_pParentPed->m_nPedFlags.bIsInTheAir)
        return;

    fEventVolume = m_pAudioEventVolumes[AudioEvent];

    if (g_surfaceInfos.IsAudioWater(m_pParentPed->m_LastMaterialToHaveBeenStandingOn))
    {
        if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_SWIMMING, SND_BANK_SLOT_SWIMMING))
        {
            AEAudioHardware.LoadSoundBank(SND_BANK_GENRL_SWIMMING, SND_BANK_SLOT_SWIMMING);
            return;
        }
        BankSlotID = SND_BANK_SLOT_SWIMMING;
        SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_SWIMMING_SWIM1, SND_GENRL_SWIMMING_SWIM5);
        PlayPercentage = 50;
        fEventVolume = MAX(fEventVolume, 0.0f);
    }
    else
    {
        if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
        {
            AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
            return;
        }
        BankSlotID = SND_BANK_SLOT_FOOTSTEPS_GENERIC;
        if (AudioEvent == AUDIO_EVENT_PED_LAND_ON_FEET_AFTER_FALL)
            SoundID = SND_FEET_GENERIC_LAND_AFTER_FALL;
        else
            SoundID = SND_FEET_GENERIC_COLLAPSE_AFTER_FALL;
    }

    ScratchSound.Initialise(BankSlotID, SoundID, this, m_pParentPed->GetPosition(), fEventVolume, 1.0f, 1.0f, 1.0f, 0,
                            160, 0.0588f, PlayPercentage);
    ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
    AESoundManager.RequestNewSound(&ScratchSound);
}

void CAEPedAudioEntity::HandlePedSwing(tAudioEvent AudioEvent, tAudioEvent SecondaryAudioEvent, UInt32 PlayDelayMs)
{
    short SwingSoundID = -1;
    float fEventVolume, fSwingVolumeOffset = 0.0f, fSwingFrequencyScaling = 1.0f;
    CWeapon *pWeapon = m_pParentPed->GetWeapon();

    if (!pWeapon)
        return;

    if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_WEAPONS, SND_BANK_SLOT_WEAPON_GEN))
    {
        if (!AudioEngine.IsLoadingTuneActive())
            AEAudioHardware.LoadSoundBank(SND_BANK_GENRL_WEAPONS, SND_BANK_SLOT_WEAPON_GEN);
        return;
    }

    fEventVolume = m_pAudioEventVolumes[AudioEvent];

    switch (pWeapon->m_eWeaponType)
    {
    case WEAPONTYPE_GOLFCLUB:
    case WEAPONTYPE_CANE:
        SwingSoundID = SND_GENRL_WEAPONS_CANE_SWISH;
        break;
    case WEAPONTYPE_BASEBALLBAT:
    case WEAPONTYPE_SHOVEL:
        SwingSoundID = SND_GENRL_WEAPONS_WEAPON_SWIPE;
        fSwingFrequencyScaling = 0.67f;
        break;
    case WEAPONTYPE_NIGHTSTICK:
    case WEAPONTYPE_POOL_CUE:
        SwingSoundID = SND_GENRL_WEAPONS_WEAPON_SWIPE;
        fSwingFrequencyScaling = 0.84f;
        break;
    case WEAPONTYPE_KNIFE:
    case WEAPONTYPE_KATANA:
        fSwingVolumeOffset = -3.0f;
        SwingSoundID = SND_GENRL_WEAPONS_WEAPON_SWIPE_METAL;
        break;
    case WEAPONTYPE_DILDO1:
    case WEAPONTYPE_DILDO2:
    case WEAPONTYPE_VIBE1:
    case WEAPONTYPE_VIBE2:
        fSwingVolumeOffset = -6.0f;
        SwingSoundID = SND_GENRL_WEAPONS_WEAPON_SWIPE;
        fSwingFrequencyScaling = 0.84f;
        break;
    case WEAPONTYPE_UNARMED:
    case WEAPONTYPE_BRASSKNUCKLE:
    case WEAPONTYPE_CHAINSAW:
    case WEAPONTYPE_FLOWERS:
    case WEAPONTYPE_GRENADE:
    case WEAPONTYPE_TEARGAS:
    case WEAPONTYPE_MOLOTOV:
    case WEAPONTYPE_PISTOL:
    case WEAPONTYPE_PISTOL_SILENCED:
    case WEAPONTYPE_DESERT_EAGLE:
    case WEAPONTYPE_SHOTGUN:
    case WEAPONTYPE_SAWNOFF_SHOTGUN:
    case WEAPONTYPE_SPAS12_SHOTGUN:
    case WEAPONTYPE_MICRO_UZI:
    case WEAPONTYPE_MP5:
    case WEAPONTYPE_AK47:
    case WEAPONTYPE_M4:
    case WEAPONTYPE_TEC9:
    case WEAPONTYPE_COUNTRYRIFLE:
    case WEAPONTYPE_SNIPERRIFLE:
    case WEAPONTYPE_FLAMETHROWER:
    case WEAPONTYPE_MINIGUN:
    case WEAPONTYPE_REMOTE_SATCHEL_CHARGE:
    case WEAPONTYPE_DETONATOR:
    case WEAPONTYPE_SPRAYCAN:
    case WEAPONTYPE_EXTINGUISHER:
    case WEAPONTYPE_CAMERA:
    case WEAPONTYPE_NIGHTVISION:
    case WEAPONTYPE_INFRARED:
        fSwingVolumeOffset = -6.0f;
        SwingSoundID = SND_GENRL_WEAPONS_WEAPON_SWIPE_FIST;
        fSwingFrequencyScaling = 0.84f;
        break;
    }

    switch (SecondaryAudioEvent)
    {
    case AUDIO_EVENT_PED_HIT_GROUND_KICK:
    case AUDIO_EVENT_PED_HIT_HIGH_UNARMED:
    case AUDIO_EVENT_PED_HIT_LOW_UNARMED:
        SwingSoundID = SND_GENRL_WEAPONS_WEAPON_SWIPE_FIST;
        fSwingVolumeOffset = -6.0f;
        fSwingFrequencyScaling = 0.84f;
        break;
    case AUDIO_EVENT_PED_HIT_MARTIAL_PUNCH:
    case AUDIO_EVENT_PED_HIT_MARTIAL_KICK:
        SwingSoundID = SND_GENRL_WEAPONS_WEAPON_SWIPE_FIST;
        fSwingVolumeOffset = -2.0f;
        fSwingFrequencyScaling = 0.84f;
        break;
    }

    if (SwingSoundID >= 0)
    {
        ScratchSound.Initialise(SND_BANK_SLOT_WEAPON_GEN, SwingSoundID, this, m_pParentPed->GetPosition(),
                                fEventVolume + fSwingVolumeOffset, 1.0f, fSwingFrequencyScaling, 1.0f, 0,
                                SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY, 0.04f, 0);
        ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
        // A delayed sound starts silent (frequency 0); UpdateParameters starts it at the time in its client variable
        if (PlayDelayMs > 0)
        {
            ScratchSound.SetFrequencyVariance(0.0f);
            ScratchSound.SetRelativeFrequency(0.0f);
            ScratchSound.SetClientVariable(CTimer::GetTimeInMilliseconds() + PlayDelayMs);
            ScratchSound.SetAudioEvent(AudioEvent);
            ScratchSound.SetIndividualEnvironment(SOUND_REQUEST_UPDATES, TRUE);
        }
        AESoundManager.RequestNewSound(&ScratchSound);
    }
}

void CAEPedAudioEntity::HandlePedHit(tAudioEvent AudioEvent, CPhysical *pTargetPhysical, UInt8 TargetSurfaceType,
                                     float fVolumeOffsetdB, UInt32 PlayDelayMs)
{
    short AttackingSoundID, AttackedSoundID, AttackedBankSlotID = SND_BANK_SLOT_WEAPON_GEN;
    float fEventVolume, fAttackingVolumeOffset = 0.0f, fAttackedVolumeOffset = -3.0f;
    float fFrequencyVariance = 0.0588f;
    CWeapon *pWeapon = m_pParentPed->GetWeapon();

    if (!pWeapon)
        return;

    if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_WEAPONS, SND_BANK_SLOT_WEAPON_GEN))
    {
        if (!AudioEngine.IsLoadingTuneActive())
            AEAudioHardware.LoadSoundBank(SND_BANK_GENRL_WEAPONS, SND_BANK_SLOT_WEAPON_GEN);
        return;
    }

    fEventVolume = m_pAudioEventVolumes[AudioEvent] + fVolumeOffsetdB;

    // PC's differs from Android's in its order: the case blocks come in this order, unarmed shares its block with the
    // goggles, and the offsets (or bank slot) are set before the sound that goes with them. AttackedSoundID isn't set
    // to -1 up front either: each path that plays no hit sets it (the -1 isn't in a register until the paths below,
    // while the register that ends up holding it is busy with ENTITY_TYPE_PED's 3, which the chainsaw's bank slot reuses).
    switch (pWeapon->m_eWeaponType)
    {
    case WEAPONTYPE_UNARMED:
    case WEAPONTYPE_NIGHTVISION:
    case WEAPONTYPE_INFRARED:
        AttackingSoundID = SND_GENRL_WEAPONS_KNUCKLE;
        break;
    case WEAPONTYPE_BRASSKNUCKLE:
    case WEAPONTYPE_GRENADE:
    case WEAPONTYPE_TEARGAS:
    case WEAPONTYPE_MOLOTOV:
    case WEAPONTYPE_PISTOL:
    case WEAPONTYPE_PISTOL_SILENCED:
    case WEAPONTYPE_DESERT_EAGLE:
    case WEAPONTYPE_SHOTGUN:
    case WEAPONTYPE_SAWNOFF_SHOTGUN:
    case WEAPONTYPE_SPAS12_SHOTGUN:
    case WEAPONTYPE_MICRO_UZI:
    case WEAPONTYPE_MP5:
    case WEAPONTYPE_AK47:
    case WEAPONTYPE_M4:
    case WEAPONTYPE_TEC9:
    case WEAPONTYPE_COUNTRYRIFLE:
    case WEAPONTYPE_SNIPERRIFLE:
    case WEAPONTYPE_FLAMETHROWER:
    case WEAPONTYPE_MINIGUN:
    case WEAPONTYPE_REMOTE_SATCHEL_CHARGE:
    case WEAPONTYPE_DETONATOR:
    case WEAPONTYPE_SPRAYCAN:
    case WEAPONTYPE_EXTINGUISHER:
    case WEAPONTYPE_CAMERA:
        AttackingSoundID = SND_GENRL_WEAPONS_BRASS_KNUCKLES;
        break;
    case WEAPONTYPE_GOLFCLUB:
        AttackingSoundID = SND_GENRL_WEAPONS_CLUB_STRIKE;
        break;
    case WEAPONTYPE_NIGHTSTICK:
        AttackingSoundID = SND_GENRL_WEAPONS_BAT_STRIKE;
        break;
    case WEAPONTYPE_POOL_CUE:
        AttackingSoundID = SND_GENRL_WEAPONS_POOLCUE;
        break;
    case WEAPONTYPE_KNIFE:
        AttackingSoundID = SND_GENRL_WEAPONS_KNIFE;
        fFrequencyVariance = 0.03f;
        break;
    case WEAPONTYPE_BASEBALLBAT:
        AttackingSoundID = SND_GENRL_WEAPONS_BASEBALL_BAT;
        break;
    case WEAPONTYPE_SHOVEL:
        AttackingSoundID = SND_GENRL_WEAPONS_SHOVEL;
        break;
    case WEAPONTYPE_KATANA:
        AttackingSoundID = SND_GENRL_WEAPONS_KATANA_SWORD;
        break;
    case WEAPONTYPE_CANE:
        AttackingSoundID = SND_GENRL_WEAPONS_CANE_STRIKE;
        break;
    case WEAPONTYPE_DILDO1:
    case WEAPONTYPE_DILDO2:
    case WEAPONTYPE_VIBE1:
    case WEAPONTYPE_VIBE2:
        AttackingSoundID = SND_GENRL_WEAPONS_DILDO;
        break;
    case WEAPONTYPE_FLOWERS:
        AttackingSoundID = SND_GENRL_WEAPONS_FLOWER_STRIKE;
        fFrequencyVariance = 0.07f;
        break;
    default:
        AttackingSoundID = -1;
        break;
    }

    if (pTargetPhysical && pTargetPhysical->GetIsTypePed())
    {
        switch (AudioEvent)
        {
        case AUDIO_EVENT_PED_HIT_HIGH:
            switch (pWeapon->m_eWeaponType)
            {
            case WEAPONTYPE_KNIFE:
            case WEAPONTYPE_KATANA:
                AttackingSoundID = -1;
                AttackedSoundID = SND_GENRL_WEAPONS_STAB;
                fAttackedVolumeOffset = -9.0f;
                break;
            case WEAPONTYPE_CHAINSAW:
                AttackingSoundID = -1;
                if (AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_BULLET_HITS, SND_BANK_SLOT_BULLET_HITS))
                {
                    AttackedBankSlotID = SND_BANK_SLOT_BULLET_HITS;
                    AttackedSoundID = CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_BULLET_HITS_BULPED1L,
                                                                              SND_GENRL_BULLET_HITS_BULPED3L);
                }
                else
                    AttackedSoundID = -1;
                break;
            case WEAPONTYPE_FLOWERS:
                AttackedSoundID = -1;
                break;
            case WEAPONTYPE_BASEBALLBAT:
                fAttackingVolumeOffset = -10.0f;
                AttackedSoundID =
                    CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BOX_FACE1, SND_GENRL_WEAPONS_BOX_FACE4);
                break;
            case WEAPONTYPE_BRASSKNUCKLE:
                fAttackingVolumeOffset = 1.0f;
                AttackedSoundID =
                    CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BOX_FACE1, SND_GENRL_WEAPONS_BOX_FACE4);
                break;
            default:
                fAttackingVolumeOffset = -15.0f;
                AttackedSoundID =
                    CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BOX_FACE1, SND_GENRL_WEAPONS_BOX_FACE4);
                break;
            }
            break;
        case AUDIO_EVENT_PED_HIT_LOW:
            switch (pWeapon->m_eWeaponType)
            {
            case WEAPONTYPE_KNIFE:
            case WEAPONTYPE_KATANA:
                AttackingSoundID = -1;
                AttackedSoundID = SND_GENRL_WEAPONS_STAB;
                fAttackedVolumeOffset = -9.0f;
                break;
            case WEAPONTYPE_CHAINSAW:
                AttackingSoundID = -1;
                if (AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_BULLET_HITS, SND_BANK_SLOT_BULLET_HITS))
                {
                    AttackedBankSlotID = SND_BANK_SLOT_BULLET_HITS;
                    AttackedSoundID = CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_BULLET_HITS_BULPED1L,
                                                                              SND_GENRL_BULLET_HITS_BULPED3L);
                }
                else
                    AttackedSoundID = -1;
                break;
            case WEAPONTYPE_FLOWERS:
                AttackedSoundID = -1;
                break;
            case WEAPONTYPE_BASEBALLBAT:
                fAttackingVolumeOffset = -10.0f;
                AttackedSoundID = CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BODY_PUNCH1,
                                                                          SND_GENRL_WEAPONS_BODY_PUNCH4);
                break;
            case WEAPONTYPE_BRASSKNUCKLE:
                fAttackingVolumeOffset = 1.0f;
                AttackedSoundID = CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BODY_PUNCH1,
                                                                          SND_GENRL_WEAPONS_BODY_PUNCH4);
                break;
            default:
                fAttackingVolumeOffset = -15.0f;
                AttackedSoundID = CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BODY_PUNCH1,
                                                                          SND_GENRL_WEAPONS_BODY_PUNCH4);
                break;
            }
            break;
        case AUDIO_EVENT_PED_HIT_GROUND:
            switch (pWeapon->m_eWeaponType)
            {
            case WEAPONTYPE_KNIFE:
            case WEAPONTYPE_KATANA:
                AttackingSoundID = -1;
                AttackedSoundID = SND_GENRL_WEAPONS_STAB;
                fAttackedVolumeOffset = -9.0f;
                break;
            case WEAPONTYPE_CHAINSAW:
                AttackingSoundID = -1;
                if (AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_BULLET_HITS, SND_BANK_SLOT_BULLET_HITS))
                {
                    AttackedBankSlotID = SND_BANK_SLOT_BULLET_HITS;
                    AttackedSoundID = CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_BULLET_HITS_BULPED1L,
                                                                              SND_GENRL_BULLET_HITS_BULPED3L);
                }
                else
                    AttackedSoundID = -1;
                break;
            case WEAPONTYPE_FLOWERS:
                AttackedSoundID = -1;
                break;
            case WEAPONTYPE_BASEBALLBAT:
                fAttackingVolumeOffset = -10.0f;
                AttackedSoundID = SND_GENRL_WEAPONS_STOMP1;
                fAttackedVolumeOffset = -6.0f;
                break;
            default:
                fAttackingVolumeOffset = -15.0f;
                AttackedSoundID = SND_GENRL_WEAPONS_STOMP1;
                fAttackedVolumeOffset = -6.0f;
                break;
            }
            break;
        case AUDIO_EVENT_PED_HIT_GROUND_KICK:
            AttackingSoundID = -1;
            AttackedSoundID = SND_GENRL_WEAPONS_STOMP1;
            fAttackedVolumeOffset = -6.0f;
            break;
        case AUDIO_EVENT_PED_HIT_HIGH_UNARMED:
        case AUDIO_EVENT_PED_HIT_MARTIAL_PUNCH:
            AttackingSoundID = SND_GENRL_WEAPONS_KNUCKLE;
            AttackedSoundID =
                CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BOX_FACE1, SND_GENRL_WEAPONS_BOX_FACE4);
            break;
        case AUDIO_EVENT_PED_HIT_LOW_UNARMED:
            AttackingSoundID = SND_GENRL_WEAPONS_KNUCKLE;
            AttackedSoundID =
                CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BODY_PUNCH1, SND_GENRL_WEAPONS_BODY_PUNCH4);
            break;
        case AUDIO_EVENT_PED_HIT_MARTIAL_KICK:
            AttackingSoundID = -1;
            AttackedSoundID = CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_MARTIAL_STRIKE1,
                                                                      SND_GENRL_WEAPONS_MARTIAL_STRIKE4);
            break;
        default:
            AttackedSoundID = -1;
            break;
        }
    }
    else
    {
        AttackedSoundID = -1;
        switch (AudioEvent)
        {
        case AUDIO_EVENT_PED_HIT_HIGH:
        case AUDIO_EVENT_PED_HIT_LOW:
        case AUDIO_EVENT_PED_HIT_GROUND:
            fAttackingVolumeOffset = CAECollisionAudioEntity::GetSurfaceHardnessVolumeOffset(TargetSurfaceType);
            AudioEngine.ReportCollision(m_pParentPed, pTargetPhysical, SURFACE_TYPE_PED, TargetSurfaceType,
                                        m_pParentPed->GetPosition(), NULL, 1.0f, 1.0f, true, false);
            break;
        case AUDIO_EVENT_PED_HIT_GROUND_KICK:
        case AUDIO_EVENT_PED_HIT_MARTIAL_KICK:
            AudioEngine.ReportCollision(m_pParentPed, pTargetPhysical, SURFACE_TYPE_PED, TargetSurfaceType,
                                        m_pParentPed->GetPosition(), NULL, 1.0f, 1.0f, true, false);
            return;
        case AUDIO_EVENT_PED_HIT_HIGH_UNARMED:
        case AUDIO_EVENT_PED_HIT_LOW_UNARMED:
        case AUDIO_EVENT_PED_HIT_MARTIAL_PUNCH:
            AttackingSoundID = SND_GENRL_WEAPONS_KNUCKLE;
            fAttackingVolumeOffset = CAECollisionAudioEntity::GetSurfaceHardnessVolumeOffset(TargetSurfaceType);
            AudioEngine.ReportCollision(m_pParentPed, pTargetPhysical, SURFACE_TYPE_PED, TargetSurfaceType,
                                        m_pParentPed->GetPosition(), NULL, 1.0f, 1.0f, true, false);
            break;
        }
    }

    if (AttackingSoundID >= 0)
    {
        ScratchSound.Initialise(SND_BANK_SLOT_WEAPON_GEN, AttackingSoundID, this, m_pParentPed->GetPosition(),
                                fEventVolume + fAttackingVolumeOffset, 1.0f, 1.0f, 1.0f, 0,
                                SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY, fFrequencyVariance, 0);
        ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
        // A delayed sound starts silent (frequency 0); UpdateParameters starts it at the time in its client variable
        if (PlayDelayMs > 0)
        {
            ScratchSound.SetFrequencyVariance(0.0f);
            ScratchSound.SetRelativeFrequency(0.0f);
            ScratchSound.SetClientVariable(CTimer::GetTimeInMilliseconds() + PlayDelayMs);
            ScratchSound.SetAudioEvent(AudioEvent);
            ScratchSound.SetIndividualEnvironment(SOUND_REQUEST_UPDATES, TRUE);
        }
        AESoundManager.RequestNewSound(&ScratchSound);
    }

    if (AttackedSoundID >= 0)
    {
        ScratchSound.Initialise(AttackedBankSlotID, AttackedSoundID, this, m_pParentPed->GetPosition(),
                                fEventVolume + fAttackedVolumeOffset, 1.0f, 1.0f, 1.0f, 0,
                                SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY, 0.0588f, 0);
        ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
        // A delayed sound starts silent (frequency 0); UpdateParameters starts it at the time in its client variable
        if (PlayDelayMs > 0)
        {
            ScratchSound.SetFrequencyVariance(0.0f);
            ScratchSound.SetRelativeFrequency(0.0f);
            ScratchSound.SetClientVariable(CTimer::GetTimeInMilliseconds() + PlayDelayMs);
            ScratchSound.SetAudioEvent(AudioEvent);
            ScratchSound.SetIndividualEnvironment(SOUND_REQUEST_UPDATES, TRUE);
        }
        AESoundManager.RequestNewSound(&ScratchSound);
    }
}

void CAEPedAudioEntity::HandlePedJacked(tAudioEvent AudioEvent)
{
    short AttackedSoundID, AttackingSoundID;
    float fEventVolume;
    UInt32 LandTimeMs, HitTimeMs;

    if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_WEAPONS, SND_BANK_SLOT_WEAPON_GEN))
    {
        if (!AudioEngine.IsLoadingTuneActive())
            AEAudioHardware.LoadSoundBank(SND_BANK_GENRL_WEAPONS, SND_BANK_SLOT_WEAPON_GEN);
        return;
    }

    fEventVolume = m_pAudioEventVolumes[AudioEvent];
    AttackedSoundID = -1;
    AttackingSoundID = -1;
    LandTimeMs = HitTimeMs = CTimer::GetTimeInMilliseconds();

    // Each event's blows and the victim's fall are timed to its animation: every sound below starts silent (frequency
    // 0) and UpdateParameters starts it once its client variable's time comes

    switch (AudioEvent)
    {
    case AUDIO_EVENT_PED_JACKED_CAR_PUNCH:
        AttackingSoundID = SND_GENRL_WEAPONS_KNUCKLE;
        AttackedSoundID =
            CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BOX_FACE1, SND_GENRL_WEAPONS_BOX_FACE4);
        HitTimeMs += 500;
        LandTimeMs += 2133;
        break;
    case AUDIO_EVENT_PED_JACKED_CAR_HEAD_BANG:
        AttackingSoundID = SND_GENRL_WEAPONS_DILDO;
        AttackedSoundID =
            CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BODY_PUNCH1, SND_GENRL_WEAPONS_BODY_PUNCH4);
        HitTimeMs += 933;
        LandTimeMs += 2633;
        break;
    case AUDIO_EVENT_PED_JACKED_CAR_KICK:
        AttackedSoundID =
            CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BOX_FACE1, SND_GENRL_WEAPONS_BOX_FACE4);
        HitTimeMs += 900;
        LandTimeMs += 2800;
        break;
    case AUDIO_EVENT_PED_JACKED_BIKE:
        AttackingSoundID = SND_GENRL_WEAPONS_KNUCKLE;
        AttackedSoundID =
            CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BOX_FACE1, SND_GENRL_WEAPONS_BOX_FACE4);
        HitTimeMs += 33;
        LandTimeMs += 366;
        break;
    case AUDIO_EVENT_PED_JACKED_DOZER:
        AttackedSoundID =
            CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_WEAPONS_BODY_PUNCH1, SND_GENRL_WEAPONS_BODY_PUNCH4);
        HitTimeMs += 266;
        LandTimeMs += 833;
        break;
    }

    if (AttackingSoundID >= 0)
    {
        ScratchSound.Initialise(SND_BANK_SLOT_WEAPON_GEN, AttackingSoundID, this, m_pParentPed->GetPosition(),
                                fEventVolume, 2.0f, 0.0f, 1.0f, 0,
                                SOUND_REQUEST_UPDATES | SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY, 0.0f, 0);
        ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
        ScratchSound.SetAudioEvent(AudioEvent);
        ScratchSound.SetClientVariable(HitTimeMs);
        AESoundManager.RequestNewSound(&ScratchSound);
    }

    if (AttackedSoundID >= 0)
    {
        ScratchSound.Initialise(SND_BANK_SLOT_WEAPON_GEN, AttackedSoundID, this, m_pParentPed->GetPosition(),
                                fEventVolume, 2.0f, 0.0f, 1.0f, 0,
                                SOUND_REQUEST_UPDATES | SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY, 0.0f, 0);
        ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
        ScratchSound.SetAudioEvent(AudioEvent);
        ScratchSound.SetClientVariable(HitTimeMs);
        AESoundManager.RequestNewSound(&ScratchSound);
    }

    if (AEAudioHardware.IsSoundBankLoaded(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC))
    {
        ScratchSound.Initialise(SND_BANK_SLOT_FOOTSTEPS_GENERIC, SND_FEET_GENERIC_COLLAPSE_AFTER_FALL, this,
                                m_pParentPed->GetPosition(), fEventVolume, 2.0f, 0.0f, 1.0f, 0,
                                SOUND_REQUEST_UPDATES | SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY, 0.0f, 0);
        ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
        ScratchSound.SetAudioEvent(AudioEvent);
        ScratchSound.SetClientVariable(LandTimeMs);
        AESoundManager.RequestNewSound(&ScratchSound);
    }
    else
        AEAudioHardware.LoadSoundBank(SND_BANK_FEET_GENERIC, SND_BANK_SLOT_FOOTSTEPS_GENERIC);
}


void CAEPedAudioEntity::HandleSwimSplash(tAudioEvent AudioEvent)
{
    short SoundID;
    float fEventVolume;

    if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_SWIMMING, SND_BANK_SLOT_SWIMMING))
    {
        AEAudioHardware.LoadSoundBank(SND_BANK_GENRL_SWIMMING, SND_BANK_SLOT_SWIMMING);
        return;
    }

    fEventVolume = m_pAudioEventVolumes[AudioEvent];

    SoundID = m_nLastSwimSplashSoundID + 1;
    if (SoundID > SND_GENRL_SWIMMING_SWIM5)
        SoundID = SND_GENRL_SWIMMING_SWIM1;
    m_nLastSwimSplashSoundID = SoundID;

    ScratchSound.Initialise(SND_BANK_SLOT_SWIMMING, SoundID, this, m_pParentPed->GetPosition(), fEventVolume, 1.0f,
                            1.0f, 1.0f, 0, 0, 0.0f, 0);
    ScratchSound.SetFrequencyVariance(0.0588f);
    ScratchSound.SetIndividualEnvironment(SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY, TRUE);
    ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
    AESoundManager.RequestNewSound(&ScratchSound);
}

void CAEPedAudioEntity::HandleSwimWake(tAudioEvent AudioEvent)
{
    float fEventVolume;

    if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical(AudioEvent, this, m_pParentPed))
    {
        if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_COLLISIONS, SND_BANK_SLOT_COLLISIONS))
        {
            if (!AudioEngine.IsLoadingTuneActive())
                AEAudioHardware.LoadSoundBank(SND_BANK_GENRL_COLLISIONS, SND_BANK_SLOT_COLLISIONS);
            return;
        }

        fEventVolume = m_pAudioEventVolumes[AudioEvent] + -20.0f;

        ScratchSound.Initialise(SND_BANK_SLOT_COLLISIONS, SND_GENRL_COLLISIONS_WATER_LOOP, this,
                                m_pParentPed->GetPosition(), fEventVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        ScratchSound.SetRelativeFrequency(0.75f);
        ScratchSound.SetEnvironment(SOUND_REQUEST_UPDATES | SOUND_LIFESPAN_TIED_TO_PHYSICAL_ENTITY);
        ScratchSound.SetAudioEvent(AudioEvent);
        ScratchSound.RegisterWithPhysicalEntity(m_pParentPed);
        AESoundManager.RequestNewSound(&ScratchSound);
    }

    m_nLastSwimWakeTriggerTimeMs = CTimer::GetTimeInMilliseconds();
}

void CAEPedAudioEntity::TurnOnJetPack()
{
    if (!m_pParentPed)
        return;

    if (m_bJetPackOn)
        return;

    if (m_pJetPackGasSound)
        return;

    if (m_pJetPackThrustSound)
        return;

    if (m_pJetPackRoarSound)
        return;

    m_bJetPackOn = true;

    m_fCurrentJetPackGasVolume = AE_JETPACK_GAS_MIN_VOLUME;
    m_fCurrentJetPackThrustVolume = AE_JETPACK_THRUST_MIN_VOLUME;
    m_fCurrentJetPackRoarVolume = AE_JETPACK_ROAR_MIN_VOLUME;
    m_fCurrentJetPackRoarFrequency = AE_JETPACK_ROAR_MIN_FREQ;

    ScratchSound.Initialise(SND_BANK_SLOT_VEHICLE_GEN, SND_GENRL_VEHICLE_GEN_THRUST, this, m_pParentPed->GetPosition(),
                            -100.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    ScratchSound.SetRelativeFrequency(1.0f);
    ScratchSound.SetEnvironment(SOUND_REQUEST_UPDATES);
    m_pJetPackThrustSound = AESoundManager.RequestNewSound(&ScratchSound);

    ScratchSound.Initialise(SND_BANK_SLOT_WEAPON_GEN, SND_GENRL_WEAPONS_GAS_LOOP, this, m_pParentPed->GetPosition(),
                            -100.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    ScratchSound.SetRelativeFrequency(1.0f);
    ScratchSound.SetEnvironment(SOUND_REQUEST_UPDATES);
    m_pJetPackGasSound = AESoundManager.RequestNewSound(&ScratchSound);

    ScratchSound.Initialise(SND_BANK_SLOT_FRONTEND_GAME, SND_GENRL_FRONTEND_GAME_CITY_NOISE_L, this,
                            m_pParentPed->GetPosition(), -100.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    ScratchSound.SetRelativeFrequency(1.0f);
    ScratchSound.SetEnvironment(SOUND_REQUEST_UPDATES);
    m_pJetPackRoarSound = AESoundManager.RequestNewSound(&ScratchSound);
}

void CAEPedAudioEntity::TurnOffJetPack()
{
    StopJetPackSound();
    m_bJetPackOn = false;
}

void CAEPedAudioEntity::PlayShirtFlap(float fVolume, float fFrequency)
{
    CAESound LocalSound;

    if (!m_ShirtFlapTwinLoopSound.GetCurrentlyInUse())
    {
        m_ShirtFlapTwinLoopSound.Initialise(SND_BANK_SLOT_WEAPON_GEN, SND_GENRL_WEAPONS_PARACHUTE_WIND_LOOP_A,
                                            SND_GENRL_WEAPONS_PARACHUTE_WIND_LOOP_B, this, 200, 1000, -1, -1);
        m_ShirtFlapTwinLoopSound.PlayTwinLoopSound(m_pParentPed->GetPosition(), fVolume, fFrequency, 2.0f, 1.0f, 0);
    }
    else
        m_ShirtFlapTwinLoopSound.UpdateTwinLoopSound(m_pParentPed->GetPosition(), fVolume, fFrequency);
}


void CAEPedAudioEntity::AddAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fRelativeFrequency,
                                      CPhysical *pTargetPhysical, UInt8 TargetSurfaceType,
                                      tAudioEvent SecondaryAudioEvent, UInt32 PlayDelayMs)
{
    float fEventVolume;
    CAESound LocalSound;
    Int16 SoundID;

    if (!m_bInitialised)
        return;

    if (!m_pParentPed)
        return;

    switch (AudioEvent)
    {
    case AUDIO_EVENT_PED_FOOTSTEP_LEFT:
    case AUDIO_EVENT_PED_FOOTSTEP_RIGHT:
        HandleFootstepEvent(AudioEvent, fVolumeOffsetdB, fRelativeFrequency, TargetSurfaceType);
        break;
    case AUDIO_EVENT_PED_SKATE_LEFT:
    case AUDIO_EVENT_PED_SKATE_RIGHT:
        HandleSkateEvent(AudioEvent, fVolumeOffsetdB, fRelativeFrequency);
        break;
    case AUDIO_EVENT_PED_LAND_ON_FEET_AFTER_FALL:
    case AUDIO_EVENT_PED_COLLAPSE_AFTER_FALL:
        HandleLandingEvent(AudioEvent);
        break;
    case AUDIO_EVENT_PED_SWING:
        HandlePedSwing(AudioEvent, SecondaryAudioEvent, PlayDelayMs);
        break;
    case AUDIO_EVENT_PED_HIT_HIGH:
    case AUDIO_EVENT_PED_HIT_LOW:
    case AUDIO_EVENT_PED_HIT_GROUND:
    case AUDIO_EVENT_PED_HIT_GROUND_KICK:
    case AUDIO_EVENT_PED_HIT_HIGH_UNARMED:
    case AUDIO_EVENT_PED_HIT_LOW_UNARMED:
    case AUDIO_EVENT_PED_HIT_MARTIAL_PUNCH:
    case AUDIO_EVENT_PED_HIT_MARTIAL_KICK:
        HandlePedHit(AudioEvent, pTargetPhysical, TargetSurfaceType, fVolumeOffsetdB, PlayDelayMs);
        break;
    case AUDIO_EVENT_PED_JACKED_CAR_PUNCH:
    case AUDIO_EVENT_PED_JACKED_CAR_HEAD_BANG:
    case AUDIO_EVENT_PED_JACKED_CAR_KICK:
    case AUDIO_EVENT_PED_JACKED_BIKE:
    case AUDIO_EVENT_PED_JACKED_DOZER:
        HandlePedJacked(AudioEvent);
        break;
    case AUDIO_EVENT_PED_SWIM_STROKE_SPLASH:
    case AUDIO_EVENT_PED_SWIM_DIVE_SPLASH:
        HandleSwimSplash(AudioEvent);
        break;
    case AUDIO_EVENT_PED_SWIM_WAKE:
        HandleSwimWake(AudioEvent);
        break;
    case AUDIO_EVENT_PED_CRUNCH:
        fEventVolume = m_pAudioEventVolumes[AUDIO_EVENT_PED_CRUNCH] + fVolumeOffsetdB;
        if (AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_COLLISIONS, SND_BANK_SLOT_COLLISIONS))
        {
            if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(AUDIO_EVENT_PED_CRUNCH, this))
            {
                LocalSound.Initialise(SND_BANK_SLOT_COLLISIONS, SND_GENRL_COLLISIONS_COLCARPED, this,
                                      pTargetPhysical->GetPosition(),
                                      fEventVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                LocalSound.SetRelativeFrequency(fRelativeFrequency);
                LocalSound.SetFrequencyVariance(0.060000002f);
                LocalSound.SetRollOffFactor(1.5f);
                LocalSound.SetAudioEvent(AUDIO_EVENT_PED_CRUNCH);
                AESoundManager.RequestNewSound(&LocalSound);

                if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(AUDIO_EVENT_PED_KNOCK_DOWN, this))
                {
                    SoundID = CAEAudioUtility::GetRandomNumberInRange(SND_GENRL_COLLISIONS_GORE_SPLAT1,
                                                                      SND_GENRL_COLLISIONS_GORE_SPLAT3);
                    LocalSound.Initialise(SND_BANK_SLOT_COLLISIONS, SoundID, this,
                                          pTargetPhysical->GetPosition(),
                                          fEventVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                    LocalSound.SetRelativeFrequency(fRelativeFrequency);
                    LocalSound.SetFrequencyVariance(0.060000002f);
                    LocalSound.SetRollOffFactor(1.5f);
                    LocalSound.SetAudioEvent(AUDIO_EVENT_PED_KNOCK_DOWN);
                    AESoundManager.RequestNewSound(&LocalSound);
                }
            }
        }
        break;
    }
}

#ifdef NONMATCHING
// (tagacc, 2026-11-15) No exact form found, even invented: best is still 3 bytes. The bike's `/ 1.0f` (or `* 1.0f`,
// `/ 1`, `/ 1.0`) is what takes the threading of the later clamps' first jnp away: `fRatio = fForwardSpeed;` or
// `- 0.0f` alone keep it (35 bytes, all in the bike clamp), and so does no bike clamp at all. 1-8 valued-local probes
// change nothing. The later clamps respelled: `0.0f > (1.0f < x ? 1.0f : x) ? 0.0f : (x > 1.0f ? 1.0f : x)` threads
// the first jnp as the original does but retests value first (18 bytes), and `1.0 < x` in the retest 21. MIN/MAX and
// both tests spelled `1.0f < x` thread both edges (335), and `1.0f < x ? 1.0f : (0.0f > x ? ...)` is 417.
// (steamdr, 2026-11-15) Steam's VC10 copy is 4edce0 (by hand: the only close Steam function). Its bike clamp starts
// `fldz; fsub st(1), st(0)`: the original subtracts 0 from the speed before clamping, as the walking path's `(fRatio -
// unk_8ae69c) / unk_b613cc` does with its tuning values. `fRatio = (fForwardSpeed - 0.0f) / 1.0f;` gives Steam's whole
// bike clamp in VC10 (529 bytes off elsewhere, from 683; 163 masked instructions from 179) and cl 13 0 masked
// instructions (from 5), 3 bytes: the three later clamps' first `jnp` now goes to the second test where the original's
// goes straight to the store of 1.0. `- 0.0f` alone is 5 masked (35 bytes); `* 1.0f` or `/ (1.0f - 0.0f)` are the same
// as `/ 1.0f`, which VC10 folds, so the divisor rests on cl 13 only. MAX(0.0f, MIN(1.0f, x)) for the other clamps
// brings VC10 to 131 but cl 13 to 15 masked.
// (copyprop, 2026-11-15) C2's copy propagation (symptom 1057): a use reached only by `fRatio = fForwardSpeed` reads
// fForwardSpeed unless something between them may write either. There's no call between the copy and the clamp, so
// making either escape changes nothing (`if (0)` passing &fRatio or &fForwardSpeed: the compares still use st(1), 857 and
// 746 bytes). The original needs a second definition of fRatio that reaches the clamp, or a live redefinition of
// fForwardSpeed before it.
// (x87ks, 2026-11-15) Computed with the #2481 verdict on the hooked log: no x87 weight or verdict gives the original.
// fForwardSpeed (prio 2) is kept with no check at all (nothing kept is live across it), and every fRatio web is
// "x87 memory weight=0" in ours as in the original (constant stores with mov imm, compares from memory). What differs
// is the IL the allocator is handed: the clamp's two compares (op 93) read fForwardSpeed's range, not fRatio's, so its
// last read is the second compare (`fst; fcomp st(1)`). The original keeps the same range but its last read is the
// fRatio store (`fstp`), so its compares read fRatio. A refused fForwardSpeed would be stored at its def (the
// Magnitude/ABS, ahead of the BMX test), not at the clamp, so the original didn't spill it either. Requirement: the
// copy `fRatio = fForwardSpeed` must not be propagated into the clamp (the optimizer's copy propagation, before C2's
// x87 stage), with fForwardSpeed still a kept range that dies at the store.
// (w8g, 2026-11-14) Not an inline (Y6f's inverse): CMaths::Clamp(fForwardSpeed, 0.0f, 1.0f), Clamp on fRatio after
// `fRatio = fForwardSpeed;`, CMaths::Min(1.0f, CMaths::Max(0.0f, x)) and Max(0.0f, Min(1.0f, x)), on fForwardSpeed or
// on fRatio, are all 26 masked instructions (5 here); MIN(1.0f, MAX(0.0f, fForwardSpeed)) is 12. libGTASA's DWARF lists
// no inlined call in the vehicle block but Magnitude's (line 462), and the clamp's row is one column (480:13), so the
// original's bike clamp is a macro, as the other four are.
// (solo48, 2026-11-14) The bike clamp is a single `fRatio = M(` at 480:13 (three tabs), like the other four. But its
// code is another shape: it tests the upper bound once (threaded), where the other four test it twice. So it isn't
// their spelling on fForwardSpeed directly (11 instructions, the upper bound tested twice). The rest of the
// difference is cl copy-propagating fForwardSpeed into the compares, where the original stores it and compares from
// memory.
// (gcols, 2026-11-14) The clamps ARE a macro: libGTASA's rows put each of them at a single column, the right-hand
// side's first (skydive 513:20 and parachute 519:22 at three tabs, the air clamp 533:12 at two, the bike's MIN
// 480:13), where an expression written out gets one column per operator under r15c (W3) - so the hand-written
// ternaries below stand for a macro of the original's that isn't known yet (not PC's MIN/MAX, which thread, see below).
// Mobile also clamps after the `if (pAnim)` (513 follows 510's test) where PC clamps inside it.
// (solo16, 2026-11-14) The original's DWARF has bOnBike's location list going from 0 to 1 at the start of the
// vehicle block's code (399ba0), so it is set true there (`bOnBike = true;`, then `if (bOnBike) { ... }`): compiles
// the same 35 bytes. Mobile's clamp is MIN alone (480:13), so its line table doesn't show PC's lower bound.
// (s24, 2026-11-13) Sequence diff: 7 instructions, all the bike clamp. S4's macro-vs-function lever (a macro names its
// argument twice): Android's `MIN(fForwardSpeed, 1.0f)` then MAX(0, fRatio) either way round, CMaths::Min with the
// MAX macro and the reverse, MAX of CMaths::Min in one line: 16-34 instructions; the clamp as `if (1.0f < fRatio) ...
// else if (0.0f > fRatio) ...`: 12. Not changed.
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: x87. `x87 node _fForwardSpeed prio=2 ->
// stack`: cl copy-propagates fForwardSpeed into the bike clamp (`fst fRatio; ... fcomp st(1)`); the original pops it at
// the fRatio store (`fstp`) and compares from memory, so in the original nothing after the store read fForwardSpeed:
// the clamp's operand must not be a copy cl can replace by the speed Lead: missed-techniques #8/#9 (a value the
// original pops at the store is a store to the member/local in each arm). [5/35]
// (x87a, 2026-11-12) Not a swapped operand pair (#2054): the difference is fRatio's store and compare from memory, and
// a compare's operands are never turned round. Not tried.
// Also tried (tiny3, 2026-11-12): `fRatio = fForwardSpeed;` in both arms of the BMX test (cl hoists the store and still
// compares against st(1)), the bike clamp as ifs either way round or as Android's MAX(MIN(x, 1), 0), and
// CMaths::Max/Min/Clamp forms (all four mixes) for the bike clamp, the other four clamps or all five: 5 at best.
// The original pops fForwardSpeed when it stores fRatio and compares from memory; cl keeps it in st(0).
// Also tried (gp3b, 2026-11-12, statement-level batch variants, ~180 compiled): every generator in helpers/gp3b/gen.py
// (break/return, else wrap/unwrap, arm flips, sinks/hoists, tail merges, `T x; x = e;`, adjacent swaps, brackets round
// every call of each callee) and 1-8 valued-locals probes: nothing moves the bike clamp; fRatio from fForwardSpeed in
// every order, fRatio as the speed itself, fForwardSpeed at function level (with or without `= 0.0f`), the clamp on
// fForwardSpeed, MIN then MAX in two statements, `0.0f < x`: all 5 to 27 instructions.
// 35 bytes differ (7 instructions), all in the bike's clamp, which keeps the speed in st(0) and compares against it
// where the original stores it to fRatio first and compares from memory (tried Android's dead fForwardSpeed = 0.0f and
// bOnBike, the clamp in one expression, in two statements, as ifs, through another local, brackets).
// The other four clamps are written out by hand: the original compares the constant with the value (`fld 1.0;
// fcomp x`, test ah, 5 / jnp) and tests the upper bound a second time on the way out, the shape of
// `MAX(0.0f, MIN(1.0f, x))` when cl can't thread its two MIN expansions; the macro itself threads them (or, with
// the value first, compares the wrong way round). Spelling the first expansion `!(1.0f < x) ? x : 1.0f` and the second
// `1.0f < x ? 1.0f : x` gives the original's code (2026-11-11 p2e; `1.0f >= x` instead gives test ah, 1 / jne). This
// is surely not the original's text: probably a macro or inline not known yet.
// Everything else matches: PC's tuning values are loads from .data, its bike clamp has a lower bound, the skydive and
// parachute clamps are inside their `if`s, and the 20 dB slope after 0.5 is a divide by the startup range
// (unk_b613cc).
// Also tried (p3a, 2026-11-12): the bike clamp in the other clamps' spelling (both arms' forms), as ifs either way
// round, fRatio = fForwardSpeed before the BMX test or before the > 0 test: no better.
void CAEPedAudioEntity::Service()
{
    float fRatio = 0.0f;
    float fLogRatio = 0.0f;
    float fShirtFlapVolume = -100.0f;
    float fShirtFlapFrequency = 1.0f;
    Bool8 bAllowAirNoise = true;
    Bool8 bIsParachuting = false;
    float fShirtFlapMaxVol;
    float fSkydiveRatio = 0.0f;
    float fParaDecelRatio = 0.0f;

    if (!m_pParentPed->IsPlayer())
        return;

    if ((m_pParentPed->m_pAttachToEntity && m_pParentPed->m_pAttachToEntity->GetIsTypeVehicle()) ||
        m_pParentPed->m_nPedFlags.bInVehicle)
        bAllowAirNoise = false;

    if (m_pParentPed->GetPedState() == PED_DRIVING && m_pParentPed->m_pMyVehicle &&
        (m_pParentPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE ||
         (m_pParentPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR &&
          m_pParentPed->m_pMyVehicle->IsOpenTopCar())))
    {
        float fForwardSpeed = m_pParentPed->m_pMyVehicle->m_vecMoveSpeed.Magnitude();
        fForwardSpeed = ABS(fForwardSpeed);

        if (fForwardSpeed > 0.0f)
        {
            if (m_pParentPed->m_pMyVehicle->m_VehicleAudioEntity.m_VehicleAudioSetting.VehicleAudioType == AE_BMX)
                fShirtFlapMaxVol = unk_8ae654;
            else
                fShirtFlapMaxVol = unk_8ae650;

            fRatio = (fForwardSpeed - 0.0f) / 1.0f;
            fRatio = MAX(0.0f, MIN(1.0f, fRatio));
            fLogRatio = CAEAudioUtility::AudioLog10(fRatio);

            fShirtFlapVolume = fShirtFlapMaxVol + fLogRatio * 20.0f;
            fShirtFlapFrequency = unk_b613bc * fRatio + unk_8ae658;
        }
    }

    if (m_pParentPed->GetPedIntelligence())
        bIsParachuting = m_pParentPed->GetPedIntelligence()->GetUsingParachute();

    if (bAllowAirNoise)
    {
        fRatio = m_pParentPed->m_vecMoveSpeed.Magnitude() / unk_8ae6a4;
        if (!bIsParachuting)
        {
            fShirtFlapMaxVol = unk_8ae660;
            if (fRatio < unk_8ae69c)
                fRatio = 0.0f;
            else
            {
                fRatio = (fRatio - unk_8ae69c) / unk_b613cc;
                fRatio = 0.0f > (!(1.0f < fRatio) ? fRatio : 1.0f) ? 0.0f : (1.0f < fRatio ? 1.0f : fRatio);
            }
        }
        else
        {
            fShirtFlapMaxVol = unk_8ae664;

            CAnimBlendAssociation *pAnim =
                RpAnimBlendClumpGetAssociation((RpClump *)m_pParentPed->m_pRwObject, "FALL_SkyDive_accel");
            if (pAnim)
            {
                fSkydiveRatio = pAnim->GetBlendAmount();
                fSkydiveRatio = 0.0f > (!(1.0f < fSkydiveRatio) ? fSkydiveRatio : 1.0f) ? 0.0f : (1.0f < fSkydiveRatio ? 1.0f : fSkydiveRatio);
            }

            pAnim = RpAnimBlendClumpGetAssociation((RpClump *)m_pParentPed->m_pRwObject, "Para_decel");
            if (pAnim)
            {
                fParaDecelRatio = pAnim->GetBlendAmount();
                fParaDecelRatio = 0.0f > (!(1.0f < fParaDecelRatio) ? fParaDecelRatio : 1.0f) ? 0.0f : (1.0f < fParaDecelRatio ? 1.0f : fParaDecelRatio);
            }

            fRatio = 0.0f > (!(1.0f < fRatio) ? fRatio : 1.0f) ? 0.0f : (1.0f < fRatio ? 1.0f : fRatio);
        }

        fLogRatio = CAEAudioUtility::AudioLog10(fRatio);

        fShirtFlapVolume = fShirtFlapMaxVol + fLogRatio * 20.0f;
        fShirtFlapFrequency = unk_b613c0 * fRatio + unk_8ae668;
    }

    fShirtFlapFrequency *= unk_8ae644 * fSkydiveRatio + 1.0f;
    fShirtFlapVolume += unk_8ae648 * fSkydiveRatio;
    fShirtFlapVolume += unk_8ae64c * fParaDecelRatio;

    if (fShirtFlapVolume > m_fCurrentShirtFlapVolume)
        m_fCurrentShirtFlapVolume = MIN(m_fCurrentShirtFlapVolume + unk_8ae670, fShirtFlapVolume);
    else if (fShirtFlapVolume <= m_fCurrentShirtFlapVolume)
        m_fCurrentShirtFlapVolume = MAX(m_fCurrentShirtFlapVolume - unk_8ae674, fShirtFlapVolume);

    if (fShirtFlapVolume < unk_8ae6a0 && m_fCurrentShirtFlapVolume < unk_8ae6a0)
        m_fCurrentShirtFlapVolume = fShirtFlapVolume;

    if (m_fCurrentShirtFlapVolume <= -100.0f)
        m_ShirtFlapTwinLoopSound.StopSoundAndForget();
    else
        PlayShirtFlap(m_fCurrentShirtFlapVolume, fShirtFlapFrequency);
}
#endif
