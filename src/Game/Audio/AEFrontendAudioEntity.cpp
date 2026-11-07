#include "AEFrontendAudioEntity.h"
#include "AESoundManager.h"
#include "../Core/Timer.h"
#include "../Maths/Vector.h"

void CAEFrontendAudioEntity::Reset()
{
    m_LastPickupEventFrame = 0;
    m_LastPartMissionCompleteEventFrame = 0;
    m_LastBulletPassEventFrame = 0;
    m_BulletPassCount = 0;
    m_nLastRetuneSoundID = -1;

    AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(47, this);
}

Bool8 CAEFrontendAudioEntity::IsLoadingTuneActive()
{
    return AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(50, this);
}

void CAEFrontendAudioEntity::UpdateParameters(CAESound *pSound, Int16 PlayTime)
{
    float ProportionThrough;
    Int32 CurrentTimeMs;
    CVector BulletPassPosition;

    if (pSound)
    {
        switch (pSound->GetAudioEvent())
        {
        case 27:
            if (PlayTime >= 0 && PlayTime <= 350)
            {
                ProportionThrough = PlayTime / 350.0f;
                BulletPassPosition = CVector(-0.1f, 0.0f, 2.0f * ProportionThrough - 1.0f);
                pSound->SetPosition(BulletPassPosition);
            }
            break;
        case 28:
            if (PlayTime >= 0 && PlayTime <= 350)
            {
                ProportionThrough = PlayTime / 350.0f;
                BulletPassPosition = CVector(-0.1f, 0.0f, 1.0f - 2.0f * ProportionThrough);
                pSound->SetPosition(BulletPassPosition);
            }
            break;
        case 29:
            if (PlayTime >= 0 && PlayTime <= 350)
            {
                ProportionThrough = PlayTime / 350.0f;
                BulletPassPosition = CVector(0.1f, 0.0f, 2.0f * ProportionThrough - 1.0f);
                pSound->SetPosition(BulletPassPosition);
            }
            break;
        case 30:
            if (PlayTime >= 0 && PlayTime <= 350)
            {
                ProportionThrough = PlayTime / 350.0f;
                BulletPassPosition = CVector(0.1f, 0.0f, 1.0f - 2.0f * ProportionThrough);
                pSound->SetPosition(BulletPassPosition);
            }
            break;
        case 16:
            if (PlayTime > 0)
            {
                CurrentTimeMs = CTimer::GetTimeInMilliseconds();
                if (CurrentTimeMs > m_nResprayStartTimeMs + 1900)
                    pSound->StopSoundAndForget();
            }
            break;
        case 33:
            if (PlayTime > 0)
            {
                CurrentTimeMs = CTimer::GetTimeInMilliseconds();
                if (CurrentTimeMs > m_nLastFrontendTimerCountTimeMs + 100)
                    pSound->StopSoundAndForget();
            }
            break;
        }

        if (pSound == m_pWakeupAmplifierSound && PlayTime == -1)
        {
            m_pWakeupAmplifierSound = NULL;
            m_bWakeupAmplifierEventTriggered = false;
        }
    }
}

Bool8 CAEFrontendAudioEntity::IsRadioTuneSoundActive()
{
    if (CTimer::m_UserPause || CTimer::m_CodePause)
        return m_RadioTuneSoundInPause.GetCurrentlyInUse();
    return m_RadioTuneSound.GetCurrentlyInUse();
}
