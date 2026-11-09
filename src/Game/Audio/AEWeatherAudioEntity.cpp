#include "AEWeatherAudioEntity.h"
#include "AEAudioHardware.h"
#include "AEAudioUtility.h"
#include "AESoundManager.h"
#include "AETwinLoopSoundManager.h"
#include "../Core/Game.h"
#include "../Maths/Maths.h"
#include "../Renderer/weather.h"
#include "../Renderer/zonecull.h"
// for MIN_HORIZONTAL_ACCEL and handling.cfg's units: the original's file works them out at startup (84d410)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"

float gfThunderFrequencyVariations[3] = {1.15f, 1.0f, 0.85f};

float CAEWeatherAudioEntity::m_sfRainVolume = -100.0f;
Int16 CAEWeatherAudioEntity::m_snLastRainDropSoundID = 2;
CAETwinLoopSoundEntity CAEWeatherAudioEntity::m_sRainSoundL;
CAETwinLoopSoundEntity CAEWeatherAudioEntity::m_sRainSoundR;

void CAEWeatherAudioEntity::StaticReset()
{
    m_sfRainVolume = -100.0f;

    if (m_sRainSoundL.GetCurrentlyInUse())
        m_sRainSoundL.StopSoundAndForget();
    if (m_sRainSoundR.GetCurrentlyInUse())
        m_sRainSoundR.StopSoundAndForget();
}

void CAEWeatherAudioEntity::Service()
{
    Int16 RainDropSoundID;
    float fNewRainVolume, fRainDropVolume;
    CVector vLeft(-1.0f, 0.0f, 0.0f);
    CVector vLeft65(-0.906f, 0.423f, 0.0f);
    CVector vLeft115(-0.906f, -0.423f, 0.0f);
    CVector vRight(1.0f, 0.0f, 0.0f);
    CVector vRight65(0.906f, 0.423f, 0.0f);
    CVector vRight115(0.906f, -0.423f, 0.0f);
    CVector vRainDropPosition;
    CAESound newSound;

    if (CGame::currArea == 0)
    {
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(3, this))
        {
            if (AEAudioHardware.IsSoundBankLoaded(59, 0))
            {
                newSound.Initialise(0, 0, this, vLeft65, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1005, 0.0f, 0);
                newSound.SetAudioEvent(3);
                AESoundManager.RequestNewSound(&newSound);

                newSound.Initialise(0, 0, this, vRight65, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1025, 0.0f, 50);
                newSound.SetAudioEvent(3);
                AESoundManager.RequestNewSound(&newSound);
            }
            else
                AEAudioHardware.LoadSoundBank(59, 0);
        }

        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(4, this))
        {
            if (AEAudioHardware.IsSoundBankLoaded(59, 0))
            {
                newSound.Initialise(0, 29, this, vLeft65, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1005, 0.0f, 0);
                newSound.SetAudioEvent(4);
                AESoundManager.RequestNewSound(&newSound);
            }
            else
                AEAudioHardware.LoadSoundBank(59, 0);
        }

        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(5, this))
        {
            if (AEAudioHardware.IsSoundBankLoaded(59, 0))
            {
                newSound.Initialise(0, 30, this, vRight65, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1025, 0.0f, 50);
                newSound.SetAudioEvent(5);
                AESoundManager.RequestNewSound(&newSound);
            }
            else
                AEAudioHardware.LoadSoundBank(59, 0);
        }
    }

    if (CWeather::Rain <= 0.0f || CCullZones::PlayerNoRain() || CCullZones::CamNoRain() || CGame::currArea)
        fNewRainVolume = -100.0f;
    else
    {
        m_sfRainVolume = m_sfRainVolume > -50.0f ? m_sfRainVolume : -50.0f;
        fNewRainVolume = m_pAudioEventVolumes[143] + CMaths::Log10(CMaths::Max(CWeather::Rain - 0.2f, 0.0f) / 0.8f) * 20.0f;
    }

    if (fNewRainVolume < m_sfRainVolume)
        m_sfRainVolume = m_sfRainVolume - 0.5f > fNewRainVolume ? m_sfRainVolume - 0.5f : fNewRainVolume;
    else if (fNewRainVolume > m_sfRainVolume)
        m_sfRainVolume = m_sfRainVolume + 0.5f < fNewRainVolume ? m_sfRainVolume + 0.5f : fNewRainVolume;

    if (fNewRainVolume == -100.0f && m_sfRainVolume <= -50.0f)
    {
        m_sfRainVolume = -100.0f;

        if (m_sRainSoundL.GetCurrentlyInUse())
            m_sRainSoundL.StopSoundAndForget();
        if (m_sRainSoundR.GetCurrentlyInUse())
            m_sRainSoundR.StopSoundAndForget();
    }
    else
    {
        if (!m_sRainSoundL.GetCurrentlyInUse())
        {
            if (!AEAudioHardware.IsSoundBankLoaded(105, 6))
            {
                AEAudioHardware.LoadSoundBank(105, 6);
                return;
            }

            m_sRainSoundL.Initialise(6, 1, 0, this, 65, 350, 0, 0);
            m_sRainSoundL.PlayTwinLoopSound(vLeft65, m_sfRainVolume, 1.0f, 1.0f, 1.0f, 35);
        }
        else
        {
            m_sRainSoundL.UpdateTwinLoopSound(vLeft65, m_sfRainVolume, 1.0f);

            if (m_sRainSoundL.DoSoundsSwitchThisFrame())
            {
                RainDropSoundID = m_snLastRainDropSoundID + 1;
                if (RainDropSoundID > 11)
                    RainDropSoundID = 2;

                fRainDropVolume = m_sfRainVolume + -15.0f + CAEAudioUtility::GetRandomNumberInRange(-6.0f, 6.0f);

                if (CAEAudioUtility::ResolveProbability(0.5f))
                    vRainDropPosition = vLeft65;
                else
                    vRainDropPosition = vLeft115;

                newSound.Initialise(6, RainDropSoundID, this, vRainDropPosition, fRainDropVolume, 1.0f, 1.0f, 1.0f, 0,
                                    0, 0.0f, 0);
                newSound.SetEnvironment(3);
                AESoundManager.RequestNewSound(&newSound);

                m_snLastRainDropSoundID = RainDropSoundID;
            }
        }

        if (!m_sRainSoundR.GetCurrentlyInUse())
        {
            if (!AEAudioHardware.IsSoundBankLoaded(105, 6))
            {
                AEAudioHardware.LoadSoundBank(105, 6);
                return;
            }

            m_sRainSoundR.Initialise(6, 0, 1, this, 65, 350, 50, 50);
            m_sRainSoundR.PlayTwinLoopSound(vRight65, m_sfRainVolume, 1.0f, 1.0f, 1.0f, 35);
        }
        else
        {
            m_sRainSoundR.UpdateTwinLoopSound(vRight65, m_sfRainVolume, 1.0f);

            if (m_sRainSoundR.DoSoundsSwitchThisFrame())
            {
                RainDropSoundID = m_snLastRainDropSoundID + 1;
                if (RainDropSoundID > 11)
                    RainDropSoundID = 2;

                fRainDropVolume = m_sfRainVolume + -15.0f + CAEAudioUtility::GetRandomNumberInRange(-6.0f, 6.0f);

                if (CAEAudioUtility::ResolveProbability(0.5f))
                    vRainDropPosition = vRight65;
                else
                    vRainDropPosition = vRight115;

                newSound.Initialise(6, RainDropSoundID, this, vRainDropPosition, fRainDropVolume, 1.0f, 1.0f, 1.0f, 0,
                                    0, 0.0f, 0);
                newSound.SetEnvironment(3);
                AESoundManager.RequestNewSound(&newSound);

                m_snLastRainDropSoundID = RainDropSoundID;
            }
        }
    }
}

#ifdef NONMATCHING
// the store of m_pAudioEventVolumes[141]'s temporary goes after the fadd of 0.25 here and before it in the original, and inc
// and cdq go with it. It's one schedule: everything else is the same. The (float) on Log10's argument got closest, of about
// 25 tries at that expression, its order, and locals. The 0.25 is a double in the original
void CAEWeatherAudioEntity::AddAudioEvent(tAudioEvent AudioEvent)
{
    Int8 ThunderFrequencyIndex;
    float fEventVolume;
    CVector vLeft65(-0.906f, 0.423f, 0.0f);
    CVector vRight65(0.906f, 0.423f, 0.0f);
    CAESound LocalSound;

    if (AudioEvent == 141)
    {
        if (CGame::currArea == 0 && !CCullZones::PlayerNoRain() && !CCullZones::CamNoRain())
        {
            if (!AEAudioHardware.IsSoundBankLoaded(52, 4))
                AEAudioHardware.LoadSoundBank(52, 4);
            else
            {
                fEventVolume = m_pAudioEventVolumes[141] +
                               CMaths::Log10((float)(CWeather::LightningDuration * 0.75f / 20.0f + 0.25)) * 20.0f;

                ThunderFrequencyIndex = (m_nLastThunderFrequencyIndex + 1) % 3;
                m_nLastThunderFrequencyIndex = ThunderFrequencyIndex;

                LocalSound.Initialise(4, 4, this, vLeft65, -100.0f, 1.0f,
                                      gfThunderFrequencyVariations[ThunderFrequencyIndex] * 0.4f * 0.8909f, 1.0f, 0, 7,
                                      0.0f, 0);
                LocalSound.SetAudioEvent(1);
                AESoundManager.RequestNewSound(&LocalSound);
                LocalSound.Initialise(4, 4, this, vRight65, -100.0f, 1.0f,
                                      gfThunderFrequencyVariations[ThunderFrequencyIndex] * 0.4f, 1.0f, 0, 7, 0.0f, 0);
                LocalSound.SetAudioEvent(1);
                AESoundManager.RequestNewSound(&LocalSound);

                LocalSound.Initialise(4, 1, this, vLeft65, fEventVolume < 0.0f ? fEventVolume : 0.0f, 1.0f,
                                      gfThunderFrequencyVariations[ThunderFrequencyIndex] * 0.4f * 0.8909f, 1.0f, 0,
                                      0x407, 0.0f, 0);
                LocalSound.SetAudioEvent(2);
                AESoundManager.RequestNewSound(&LocalSound);
                LocalSound.Initialise(4, 1, this, vRight65, fEventVolume < 0.0f ? fEventVolume : 0.0f, 1.0f,
                                      gfThunderFrequencyVariations[ThunderFrequencyIndex] * 0.4f, 1.0f, 0, 0x407, 0.0f,
                                      0);
                LocalSound.SetAudioEvent(2);
                AESoundManager.RequestNewSound(&LocalSound);
            }
        }
    }
}
#endif
