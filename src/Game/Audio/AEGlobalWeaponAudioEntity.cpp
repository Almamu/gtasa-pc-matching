#include "AEGlobalWeaponAudioEntity.h"
// for MIN_HORIZONTAL_ACCEL: the original's file works it out at startup, before AudioEngine.h's handlingMgr.h constants (84c540)
#include "../Core/Camera.h"
#include "AEAudioHardware.h"
#include "AEAudioUtility.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "PC/GameAudioEvents.h"
#include "../Core/Physical.h"

float gfRocketFrequencyVariations[3] = {1.08f, 1.0f, 0.92f};

CAESound *pFogHorn;
CAESound *pWaterfall[3];

void CAEGlobalWeaponAudioEntity::UpdateParameters(CAESound *pSound, Int16 PlayTime)
{
    if (PlayTime == -1)
    {
        if (pSound == pFogHorn)
        {
            pFogHorn = NULL;
        }
        else
        {
            for (int i = 0; i < 3; i++)
            {
                if (pSound == pWaterfall[i])
                {
                    pWaterfall[i] = NULL;
                    break;
                }
            }
        }
    }
}

void CAEGlobalWeaponAudioEntity::PickAmbientGunFire(Int32 &GunShots, eWeaponType &Weapon, Int32 &Delay)
{
    switch (CAEAudioUtility::GetRandomNumberInRange(0, 1))
    {
    case 0:
        GunShots = CAEAudioUtility::GetRandomNumberInRange(4, 14);
        Weapon = WEAPONTYPE_AK47;
        Delay = CAEAudioUtility::GetRandomNumberInRange(90, 350);
        break;
    case 1:
        GunShots = CAEAudioUtility::GetRandomNumberInRange(2, 4);
        Weapon = WEAPONTYPE_PISTOL;
        Delay = CAEAudioUtility::GetRandomNumberInRange(500, 1200);
        break;
    }
}

void CAEGlobalWeaponAudioEntity::ProjectileFire(eWeaponType WeaponType, CPhysical *pParentPhysical,
                                                tAudioEvent AudioEvent)
{
    int8 MissileFrequencyIndex;
    float fEventVolume = (float)m_pAudioEventVolumes[AudioEvent];

    // banks 143 (SND_BANK_GENRL_WEAPONS) in slot 5 and 138 (SND_BANK_GENRL_VEHICLE_GEN) in slot 19; sounds 68
    // (SND_GENRL_WEAPONS_ROCKET_LAUNCH) and 26 (SND_GENRL_VEHICLE_GEN_THRUST)
    switch (WeaponType)
    {
    case WEAPONTYPE_ROCKET:
    case WEAPONTYPE_ROCKET_HS:
        MissileFrequencyIndex = (m_nLastMissileFrequencyIndex + 1) % 3;

        m_nLastMissileFrequencyIndex = MissileFrequencyIndex;

        if (!AEAudioHardware.IsSoundBankLoaded(143, 5))
        {
            if (!AudioEngine.IsLoadingTuneActive())
                AEAudioHardware.LoadSoundBank(143, 5);
            return;
        }

        ScratchSound.Initialise(5, 68, this, pParentPhysical->GetPosition(), fEventVolume - 8.0f, 3.0f,
                                gfRocketFrequencyVariations[MissileFrequencyIndex], 1.0f, 0, 0x80, 0.02f, 0);
        ScratchSound.RegisterWithPhysicalEntity(pParentPhysical);
        AESoundManager.RequestNewSound(&ScratchSound);

        if (!AEAudioHardware.IsSoundBankLoaded(138, 19))
        {
            AEAudioHardware.LoadSoundBank(138, 19);
            return;
        }

        ScratchSound.Initialise(19, 26, this, pParentPhysical->GetPosition(), fEventVolume, 3.0f,
                                gfRocketFrequencyVariations[MissileFrequencyIndex] * 1.25f, 1.0f, 0, 0x80, 0.02f, 0);
        ScratchSound.RegisterWithPhysicalEntity(pParentPhysical);
        AESoundManager.RequestNewSound(&ScratchSound);
        break;
    }
}

void CAEGlobalWeaponAudioEntity::AddAudioEvent(tAudioEvent AudioEvent, eWeaponType WeaponType,
                                               CPhysical *pParentPhysical)
{
    if (pParentPhysical)
    {
        switch (AudioEvent)
        {
        case AUDIO_EVENT_WEAPON_FIRE:
        case AUDIO_EVENT_WEAPON_FIRE_PLANE:
            WeaponFire(WeaponType, pParentPhysical, AudioEvent);
            break;
        case AUDIO_EVENT_WEAPON_RELOAD_A:
        case AUDIO_EVENT_WEAPON_RELOAD_B:
            WeaponReload(WeaponType, pParentPhysical, AudioEvent);
            break;
        case AUDIO_EVENT_PROJECTILE_FIRE:
            ProjectileFire(WeaponType, pParentPhysical, AudioEvent);
            break;
        }
    }
}
