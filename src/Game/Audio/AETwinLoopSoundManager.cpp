#include "AETwinLoopSoundManager.h"
#include "AEAudioUtility.h"
#include "AESoundManager.h"
#include "../Core/Timer.h"

// CAESound's environment flags, as AESoundManager.cpp declares them (unconfirmed names; Android's AESoundManager.h has
// them too): only the two used here
enum
{
    SOUND_REQUEST_UPDATES = 0x4,
    SOUND_START_PERCENTAGE = 0x20,
};

void CAETwinLoopSoundEntity::Initialise(Int16 BankSlotID, Int16 FirstSoundID, Int16 SecondSoundID,
                                        CAEAudioEntity *pAudioEntity, UInt16 MinSwapTime, UInt16 MaxSwapTime,
                                        Int16 StartPercentFirst, Int16 StartPercentSecond)
{
    m_BankSlotID = BankSlotID;
    m_FirstSoundID = FirstSoundID;
    m_SecondSoundID = SecondSoundID;
    m_pAudioEntity = pAudioEntity;

    m_MinSwapTime = MinSwapTime;
    m_MaxSwapTime = MaxSwapTime;
    m_bPlayingFirst = true;

    m_nFirstLength = -1;
    m_nSecondLength = -1;
    m_pFirstSoundPtr = NULL;
    m_pSecondSoundPtr = NULL;

    m_StartPercentFirst = StartPercentFirst;
    m_StartPercentSecond = StartPercentSecond;

    m_bCurrentlyInUse = true;
}

void CAETwinLoopSoundEntity::StopSound()
{
    if (m_pFirstSoundPtr)
        m_pFirstSoundPtr->StopSound();

    if (m_pSecondSoundPtr)
        m_pSecondSoundPtr->StopSound();
}

void CAETwinLoopSoundEntity::StopSoundAndForget()
{
    if (m_pFirstSoundPtr)
    {
        m_pFirstSoundPtr->StopSoundAndForget();
        m_pFirstSoundPtr = NULL;
    }

    if (m_pSecondSoundPtr)
    {
        m_pSecondSoundPtr->StopSoundAndForget();
        m_pSecondSoundPtr = NULL;
    }

    m_bCurrentlyInUse = false;
}

void CAETwinLoopSoundEntity::UpdateTwinLoopSound(CVector Position, float Volume, float RelativeFrequency)
{
    if (m_pFirstSoundPtr)
    {
        m_pFirstSoundPtr->SetPosition(Position);
        if (m_bPlayingFirst)
            m_pFirstSoundPtr->SetEmittedVolume(Volume);
        m_pFirstSoundPtr->SetRelativeFrequency(RelativeFrequency);
    }

    if (m_pSecondSoundPtr)
    {
        m_pSecondSoundPtr->SetPosition(Position);
        if (!m_bPlayingFirst)
            m_pSecondSoundPtr->SetEmittedVolume(Volume);
        m_pSecondSoundPtr->SetRelativeFrequency(RelativeFrequency);
    }
}

void CAETwinLoopSoundEntity::SetEmittedVolume(float ev)
{
    if (m_pFirstSoundPtr)
    {
        if (m_bPlayingFirst)
            m_pFirstSoundPtr->SetEmittedVolume(ev);
    }

    if (m_pSecondSoundPtr)
    {
        if (!m_bPlayingFirst)
            m_pSecondSoundPtr->SetEmittedVolume(ev);
    }
}

float CAETwinLoopSoundEntity::GetEmittedVolume()
{
    if (m_pFirstSoundPtr && m_bPlayingFirst)
        return m_pFirstSoundPtr->GetEmittedVolume();

    if (m_pSecondSoundPtr && !m_bPlayingFirst)
        return m_pSecondSoundPtr->GetEmittedVolume();

    return -100.0f;
}

Bool8 CAETwinLoopSoundEntity::IsTwinLoopPlaying()
{
    return m_pFirstSoundPtr || m_pSecondSoundPtr;
}

CAETwinLoopSoundEntity::CAETwinLoopSoundEntity(Int16 BankSlotID, Int16 FirstSoundID, Int16 SecondSoundID,
                                               CAEAudioEntity *pAudioEntity, UInt16 MinSwapTime, UInt16 MaxSwapTime,
                                               Int16 StartPercentFirst, Int16 StartPercentSecond)
{
    m_BankSlotID = BankSlotID;
    m_FirstSoundID = FirstSoundID;
    m_SecondSoundID = SecondSoundID;
    m_pAudioEntity = pAudioEntity;

    m_MinSwapTime = MinSwapTime;
    m_MaxSwapTime = MaxSwapTime;
    m_bPlayingFirst = true;

    m_nFirstLength = -1;
    m_nSecondLength = -1;
    m_pFirstSoundPtr = NULL;
    m_pSecondSoundPtr = NULL;

    m_StartPercentFirst = StartPercentFirst;
    m_StartPercentSecond = StartPercentSecond;

    m_bCurrentlyInUse = true;
}

CAETwinLoopSoundEntity::~CAETwinLoopSoundEntity()
{
    if (GetCurrentlyInUse())
        StopSoundAndForget();
}

void CAETwinLoopSoundEntity::SwapSounds()
{
    if (m_pFirstSoundPtr && m_pSecondSoundPtr)
    {
        if (m_bPlayingFirst)
        {
            m_pSecondSoundPtr->SetEmittedVolume(m_pFirstSoundPtr->GetEmittedVolume());
            m_pFirstSoundPtr->SetEmittedVolume(-100.0f);
            m_bPlayingFirst = false;
        }
        else
        {
            m_pFirstSoundPtr->SetEmittedVolume(m_pSecondSoundPtr->GetEmittedVolume());
            m_pSecondSoundPtr->SetEmittedVolume(-100.0f);
            m_bPlayingFirst = true;
        }

        m_SwapTime =
            CTimer::GetCurrentTimeInPauseMode() + CAEAudioUtility::GetRandomNumberInRange(m_MinSwapTime, m_MaxSwapTime);
    }
}

Bool8 CAETwinLoopSoundEntity::DoSoundsSwitchThisFrame()
{
    if (CTimer::GetCurrentTimeInPauseMode() > m_SwapTime)
        return true;
    return false;
}

// Android's if keeps StartPercent in a register: the original's frame and registers come from a conditional expression,
// and the xor eax, eax before each read of the member from testing `!= -1` with the member in the first arm
void CAETwinLoopSoundEntity::PlayTwinLoopSound(CVector Position, float Volume, float RelativeFrequency,
                                               float RollOffFactor, float Doppler, UInt16 Environment)
{
    CAESound Sound;
    Int16 StartPercent;

    if (m_pFirstSoundPtr)
        m_pFirstSoundPtr->StopSoundAndForget();

    if (m_pSecondSoundPtr)
        m_pSecondSoundPtr->StopSoundAndForget();

    // FAKEMATCH (#3324): conditional expressions for Android's `SoundStartPos = m_StartPercentFirst; if (SoundStartPos ==
    // -1) SoundStartPos = CAEAudioUtility::GetRandomNumberInRange(0, 99);` (its original import), here and for the
    // second sound; libGTASA's rows put the test (275) and the call (278) on different lines, where these put them on
    // one. Android's form is 320 bytes off (the note above the function)
    StartPercent = m_StartPercentFirst != -1 ? m_StartPercentFirst : CAEAudioUtility::GetRandomNumberInRange(0, 99);

    Sound.Initialise(m_BankSlotID, m_FirstSoundID, this, Position, Volume, RollOffFactor, RelativeFrequency, Doppler, 0,
                     Environment | SOUND_REQUEST_UPDATES | SOUND_START_PERCENTAGE, 0.0f, 0);
    Sound.SetPlayTime(StartPercent);
    m_pFirstSoundPtr = AESoundManager.RequestNewSound(&Sound);

    StartPercent = m_StartPercentSecond != -1 ? m_StartPercentSecond : CAEAudioUtility::GetRandomNumberInRange(0, 99);

    Sound.Initialise(m_BankSlotID, m_SecondSoundID, this, Position, -100.0f, RollOffFactor, RelativeFrequency, Doppler,
                     0, Environment | SOUND_REQUEST_UPDATES | SOUND_START_PERCENTAGE, 0.0f, 0);
    Sound.SetPlayTime(StartPercent);
    m_pSecondSoundPtr = AESoundManager.RequestNewSound(&Sound);

    m_SwapTime =
        CTimer::GetCurrentTimeInPauseMode() + CAEAudioUtility::GetRandomNumberInRange(m_MinSwapTime, m_MaxSwapTime);
    m_bPlayingFirst = true;
}

void CAETwinLoopSoundEntity::UpdateParameters(CAESound *pSound, Int16 PlayPosition)
{
    if (PlayPosition == -1)
    {
        if (pSound == m_pFirstSoundPtr)
            m_pFirstSoundPtr = NULL;
        if (pSound == m_pSecondSoundPtr)
            m_pSecondSoundPtr = NULL;
    }

    if (pSound == m_pFirstSoundPtr)
    {
        if (DoSoundsSwitchThisFrame())
            SwapSounds();
    }
}
