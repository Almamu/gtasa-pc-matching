#include "AEWaterCannonAudioEntity.h"
#include "PC/SoundBankSlots.h"
#include "PC/SoundBanks.h"
#include "PC/Sounds.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "../Renderer/watercannon.h"
// The original works out Camera.h's MIN_HORIZONTAL_ACCEL at startup (84d330, #383): its initialiser sits between
// AEVehicleAudioEntity.cpp's and AEWeaponAudioEntity.cpp's, its 0.005 at 862de4 between AEWMADecoder.cpp's .rdata and
// CAEWaveDecoder's vtable, and its store, b6badc, between their .bss. That fits this file or AEWaveDecoder.cpp; in
// libGTASA's DWARF this file's headers are AEDoorAudioEntity.cpp's (which has the same lone initialiser) and the other
// entities', while AEWaveDecoder.cpp's are the decoders', none of which has one.
#include "../Core/Camera.h"

// The sounds' settings: Android has them as constants, and this build as data
extern "C" float unk_8cc278 = 6.0f, unk_8cc27c = 1.78f, unk_8cc280 = 2.0f;
extern "C" float unk_8cc284 = -9.0f, unk_8cc288 = 0.5f, unk_8cc28c = 2.0f;
extern "C" float unk_8cc290 = -3.0f, unk_8cc294 = 1.0f, unk_8cc298 = 2.0f;

void CAEWaterCannonAudioEntity::Initialise(CWaterCannon *pWaterCannon)
{
    m_pGameEntity = (CEntity *)pWaterCannon;

    ClearSplashInfo();

    m_bInitialised = true;
}

void CAEWaterCannonAudioEntity::Terminate()
{
    for (Int16 i = 0; i < AE_WATER_CANNON_MAX; i++)
        UpdateGenericWaterCannonSound(false, i, -1, -1, 1.0f, -100.0f, m_vSplashPosition, 1.0f);
}

void CAEWaterCannonAudioEntity::UpdateParameters(CAESound *pSound, Int16 PlayTime)
{
    if (PlayTime == -1)
    {
        for (Int16 i = 0; i < AE_WATER_CANNON_MAX; i++)
        {
            if (m_WaterCannonSounds[i].SoundPtr == pSound)
                m_WaterCannonSounds[i].SoundPtr = NULL;
        }
    }
}

void CAEWaterCannonAudioEntity::Service()
{
    CWaterCannon *pWaterCannon = (CWaterCannon *)m_pGameEntity;
    Bool8 bSquirt = false;

    if (!m_bInitialised)
        return;

    if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_FRONTEND_GAME, SND_BANK_SLOT_FRONTEND_GAME))
        return;
    if (!AEAudioHardware.IsSoundBankLoaded(SND_BANK_GENRL_COLLISIONS, SND_BANK_SLOT_COLLISIONS))
        return;

    if (pWaterCannon->aPointsUsed[pWaterCannon->PointClosestToOrigin] && pWaterCannon->ID)
        bSquirt = true;

    UpdateGenericWaterCannonSound(bSquirt, AE_WATER_CANNON_SQUIRT_1, SND_BANK_SLOT_FRONTEND_GAME,
                                  SND_GENRL_FRONTEND_GAME_CITY_NOISE_L, unk_8cc27c, unk_8cc278,
                                  pWaterCannon->aPoints[pWaterCannon->PointClosestToOrigin], unk_8cc280);
    UpdateGenericWaterCannonSound(bSquirt, AE_WATER_CANNON_SQUIRT_2, SND_BANK_SLOT_COLLISIONS,
                                  SND_GENRL_COLLISIONS_WATER_LOOP, unk_8cc288, unk_8cc284,
                                  pWaterCannon->aPoints[pWaterCannon->PointClosestToOrigin], unk_8cc28c);
    UpdateGenericWaterCannonSound(m_bCurrentlySplashing, AE_WATER_CANNON_SPLASH_1, SND_BANK_SLOT_COLLISIONS,
                                  SND_GENRL_COLLISIONS_WATER_LOOP, unk_8cc294, unk_8cc290, m_vSplashPosition, unk_8cc298);
    UpdateGenericWaterCannonSound(m_bCurrentlySplashing, AE_WATER_CANNON_SPLASH_2, SND_BANK_SLOT_COLLISIONS,
                                  SND_GENRL_COLLISIONS_WATER_LOOP, unk_8cc294 * 0.5f, unk_8cc290 - 6.0f,
                                  m_vSplashPosition, unk_8cc298);
}

void CAEWaterCannonAudioEntity::ClearSplashInfo()
{
    m_bCurrentlySplashing = false;
    m_vSplashPosition = CVector(0.0f, 0.0f, 0.0f);
    m_fSplashStrength = 0.0f;
}

void CAEWaterCannonAudioEntity::SetSplashInfo(CVector vPosition, float fStrength)
{
    m_bCurrentlySplashing = true;
    m_vSplashPosition = vPosition;
    m_fSplashStrength = fStrength;
}

void CAEWaterCannonAudioEntity::UpdateGenericWaterCannonSound(Bool8 bPlaying, Int16 SoundType, Int16 SlotID,
                                                              Int16 SoundID, float fFrequency, float fVolume,
                                                              CVector vPosition, float fRollOff)
{
    if (bPlaying)
    {
        if (m_WaterCannonSounds[SoundType].SoundPtr == NULL)
        {
            ScratchSound.Initialise(SlotID, SoundID, this, vPosition, fVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            ScratchSound.SetRollOffFactor(fRollOff);
            ScratchSound.SetEmittedVolume(fVolume);
            ScratchSound.SetRelativeFrequency(fFrequency);
            ScratchSound.SetEnvironment(4);
            m_WaterCannonSounds[SoundType].SoundPtr = AESoundManager.RequestNewSound(&ScratchSound);
        }
        else
        {
            m_WaterCannonSounds[SoundType].SoundPtr->SetEmittedVolume(fVolume);
            m_WaterCannonSounds[SoundType].SoundPtr->SetRelativeFrequency(fFrequency);
            m_WaterCannonSounds[SoundType].SoundPtr->SetPosition(vPosition);
        }
    }
    else
    {
        if (m_WaterCannonSounds[SoundType].SoundPtr)
            m_WaterCannonSounds[SoundType].SoundPtr->StopSound();
    }
}
