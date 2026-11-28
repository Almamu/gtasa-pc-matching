#include "AEAudioChannel.h"
#include "AEAudioHardware.h"
#include "AEAudioUtility.h"
#include "AESmoothFadeThread.h"
#include "../Maths/Vector.h"
#include <stdlib.h>

// from this binary: Android's channel is written for OpenAL, and this one for DirectSound, so little of it could be kept

int g_numSoundChannelsUsed;

// The EAX 4.0 SDK's GUIDs (85eedc-85f03c), which its eax.h defines and <initguid.h> makes (selectany), as dsound.h's
// in conversations.cpp: cl writes them last defined first, ahead of this file's vtable. This file is the first in link
// order of the two that read them (AEAudioHardwarePC.cpp sets EAXPROPERTYID_EAX40_Context's property 2 to
// EAXPROPERTYID_EAX40_FXSlot0). There's no EAX SDK under deps/ and Android has no EAX, so the header's run is written
// out here, in its order, with the original's values (maintainer's ruling on hand-written GUIDs, GUID_NULL's #4224).
// real names unknown: the EAX 4.0 SDK's names for these GUIDs (eax.h), not from libGTASA (were unk_85ef9c for
// EAXPROPERTYID_EAX40_Source, unk_85efdc for EAXPROPERTYID_EAX40_FXSlot0, EAX_GUIDS for EAXPROPERTYID_EAX40_Context,
// CLSID_EAXDirectSound8 and CLSID_EAXDirectSound; the other 17 unnamed)
#include <initguid.h>
DEFINE_GUID(CLSID_EAXDirectSound, 0x4ff53b81, 0x1ce0, 0x11d3, 0xaa, 0xb8, 0x00, 0xa0, 0xc9, 0x59, 0x49, 0xd5);
DEFINE_GUID(CLSID_EAXDirectSound8, 0xca503b60, 0xb176, 0x11d4, 0xa0, 0x94, 0xd0, 0xc0, 0xbf, 0x3a, 0x56, 0x0c);
DEFINE_GUID(EAX_NULL_GUID, 0x00000000, 0x0000, 0x0000, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
DEFINE_GUID(EAX_PrimaryFXSlotID, 0xf317866d, 0x924c, 0x450c, 0x86, 0x1b, 0xe6, 0xda, 0xa2, 0x5e, 0x7c, 0x20);
DEFINE_GUID(EAXPROPERTYID_EAX40_Context, 0x1d4870ad, 0x0def, 0x43c0, 0xa4, 0x0c, 0x52, 0x36, 0x32, 0x29, 0x63, 0x42);
DEFINE_GUID(EAXPROPERTYID_EAX40_FXSlot0, 0xc4d79f1e, 0xf1ac, 0x436b, 0xa8, 0x1d, 0xa7, 0x38, 0xe7, 0x04, 0x54, 0x69);
DEFINE_GUID(EAXPROPERTYID_EAX40_FXSlot1, 0x08c00e96, 0x74be, 0x4491, 0x93, 0xaa, 0xe8, 0xad, 0x35, 0xa4, 0x91, 0x17);
DEFINE_GUID(EAXPROPERTYID_EAX40_FXSlot2, 0x1d433b88, 0xf0f6, 0x4637, 0x91, 0x9f, 0x60, 0xe7, 0xe0, 0x6b, 0x5e, 0xdd);
DEFINE_GUID(EAXPROPERTYID_EAX40_FXSlot3, 0xefff08ea, 0xc7d8, 0x44ab, 0x93, 0xad, 0x6d, 0xbd, 0x5f, 0x91, 0x00, 0x64);
DEFINE_GUID(EAXPROPERTYID_EAX40_Source, 0x1b86b823, 0x22df, 0x4eae, 0x8b, 0x3c, 0x12, 0x78, 0xce, 0x54, 0x42, 0x27);
DEFINE_GUID(EAX_REVERB_EFFECT, 0x0cf95c8f, 0xa3cc, 0x4849, 0xb0, 0xb6, 0x83, 0x2e, 0xcc, 0x18, 0x22, 0xdf);
DEFINE_GUID(EAX_AGCCOMPRESSOR_EFFECT, 0xbfb7a01e, 0x7825, 0x4039, 0x92, 0x7f, 0x03, 0xaa, 0xbd, 0xa0, 0xc5, 0x60);
DEFINE_GUID(EAX_AUTOWAH_EFFECT, 0xec3130c0, 0xac7a, 0x11d2, 0x88, 0xdd, 0x00, 0xa0, 0x24, 0xd1, 0x3c, 0xe1);
DEFINE_GUID(EAX_CHORUS_EFFECT, 0xde6d6fe0, 0xac79, 0x11d2, 0x88, 0xdd, 0x00, 0xa0, 0x24, 0xd1, 0x3c, 0xe1);
DEFINE_GUID(EAX_DISTORTION_EFFECT, 0x975a4ce0, 0xac7e, 0x11d2, 0x88, 0xdd, 0x00, 0xa0, 0x24, 0xd1, 0x3c, 0xe1);
DEFINE_GUID(EAX_ECHO_EFFECT, 0x0e9f1bc0, 0xac82, 0x11d2, 0x88, 0xdd, 0x00, 0xa0, 0x24, 0xd1, 0x3c, 0xe1);
DEFINE_GUID(EAX_EQUALIZER_EFFECT, 0x65f94ce0, 0x9793, 0x11d3, 0x93, 0x9d, 0x00, 0xc0, 0xf0, 0x2d, 0xd6, 0xf0);
DEFINE_GUID(EAX_FLANGER_EFFECT, 0xa70007c0, 0x07d2, 0x11d3, 0x9b, 0x1e, 0x00, 0xa0, 0x24, 0xd1, 0x3c, 0xe1);
DEFINE_GUID(EAX_FREQUENCYSHIFTER_EFFECT, 0xdc3e1880, 0x9212, 0x11d3, 0x93, 0x9d, 0x00, 0xc0, 0xf0, 0x2d, 0xd6, 0xf0);
DEFINE_GUID(EAX_VOCALMORPHER_EFFECT, 0xe41cf10c, 0x3383, 0x11d2, 0x88, 0xdd, 0x00, 0xa0, 0x24, 0xd1, 0x3c, 0xe1);
DEFINE_GUID(EAX_PITCHSHIFTER_EFFECT, 0xe7905100, 0xafb2, 0x11d2, 0x88, 0xdd, 0x00, 0xa0, 0x24, 0xd1, 0x3c, 0xe1);
DEFINE_GUID(EAX_RINGMODULATOR_EFFECT, 0x0b89fe60, 0xafb5, 0x11d2, 0x88, 0xdd, 0x00, 0xa0, 0x24, 0xd1, 0x3c, 0xe1);

// the values SetReverbAndDepth sets as FXSlot0's property 2 (the original's .data, 48 of them: 0 to 22 and 2, then 1
// to 23 and 3)
// real name unknown: named from its use in CAEAudioChannel::SetReverbAndDepth (was unk_8ac198)
Int32 aReverbEnvironments[48] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 2,
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 3,
};

CAEAudioChannel::CAEAudioChannel(IDirectSound *pDirectSound, UInt16 channelID, UInt32 frequency, UInt16 bitsPerSample)
{
    m_dwFlags = 0;
    m_dwBufferStatus = 0;
    m_pDirectSound = pDirectSound;
    m_channelID = channelID;
    m_WaveFormat.wBitsPerSample = bitsPerSample;
    m_frequency = frequency;
    m_WaveFormat.cbSize = 0;
    m_WaveFormat.nBlockAlign = 2;
    m_WaveFormat.nChannels = 1;
    m_WaveFormat.nSamplesPerSec = frequency;
    m_originalFrequency = frequency;
    m_WaveFormat.wFormatTag = WAVE_FORMAT_PCM;
    m_WaveFormat.nAvgBytesPerSec = (bitsPerSample >> 3) * frequency;
    m_fVol = -100.0f;

    m_pDirectSoundBuffer = NULL;
    m_pDirectSound3DBuffer = NULL;

    m_bPaused = false;
    m_bLooping = false;
    m_bShouldStop = false;
}

CAEAudioChannel::~CAEAudioChannel()
{
    if (m_pDirectSoundBuffer)
        g_numSoundChannelsUsed--;

    if (m_pDirectSoundBuffer)
        m_pDirectSoundBuffer->Release();
    m_pDirectSoundBuffer = NULL;

    if (m_pDirectSound3DBuffer)
        m_pDirectSound3DBuffer->Release();
    m_pDirectSound3DBuffer = NULL;
}

// Android's place (AEAudioChannel.cpp:36), ahead of IsBufferPlaying: the forward call holds it to the second pass,
// after CAEAudioChannel's scalar deleting destructor, as the original has it (4d7c00, 4d7c60)
void CAEAudioChannel::SetVolume(float fVolume)
{
    if (m_pDirectSoundBuffer)
    {
        if (IsBufferPlaying() && abs((int)(fVolume - m_fVol)) > 60.0f)
        {
            if (fVolume > m_fVol)
            {
                if (!AESmoothFadeThread.RequestFade(m_pDirectSoundBuffer, fVolume, -2, false))
                    AESmoothFadeThread.SetBufferVolume(m_pDirectSoundBuffer, fVolume);
            }
            else
            {
                if (!AESmoothFadeThread.RequestFade(m_pDirectSoundBuffer, fVolume, -1, false))
                    AESmoothFadeThread.SetBufferVolume(m_pDirectSoundBuffer, fVolume);
            }
        }
        else
        {
            AESmoothFadeThread.SetBufferVolume(m_pDirectSoundBuffer, fVolume);
        }

        m_fVol = fVolume;
    }
}

void CAEAudioChannel::SetPosition(CVector *pPosition)
{
    if (m_pDirectSoundBuffer && m_pDirectSound3DBuffer)
        m_pDirectSound3DBuffer->SetPosition(pPosition->x, pPosition->y, pPosition->z, DS3D_DEFERRED);
}

float CAEAudioChannel::GetVolume()
{
    return m_fVol;
}

Bool8 CAEAudioChannel::IsBufferPlaying()
{
    return m_dwBufferStatus & DSBSTATUS_PLAYING;
}

UInt32 CAEAudioChannel::GetCurrentPlaybackPosition()
{
    DWORD dwPosition = 0;

    if (m_pDirectSoundBuffer)
        m_pDirectSoundBuffer->GetCurrentPosition(&dwPosition, NULL);

    return dwPosition;
}

Int16 CAEAudioChannel::ConvertFromBytesToMS(UInt32 dwBytes)
{
    // libGTASA's DWARF: ReturnVal (286), its location list starting at -1; the call's row is 289:14, `ReturnVal = `
    Int32 ReturnVal = -1;

    ReturnVal = CAEAudioUtility::ConvertFromBytesToMS(dwBytes, m_WaveFormat.nSamplesPerSec, m_WaveFormat.nChannels);

    return ReturnVal;
}

Int32 CAEAudioChannel::ConvertFromMsToBytes(UInt32 dwMs)
{
    return CAEAudioUtility::ConvertFromMSToBytes(dwMs, m_WaveFormat.nSamplesPerSec, m_WaveFormat.nChannels);
}

// Android's place (AEAudioChannel.cpp:103), ahead of SetFrequency, which holds it to the second pass after SetVolume
// (4d7d00)
void CAEAudioChannel::SetFrequencyScalingFactor(float fScalingFactor)
{
    if (fScalingFactor == 0.0f)
    {
        if (m_pDirectSoundBuffer && !m_bPaused && IsBufferPlaying())
        {
            if (!AESmoothFadeThread.RequestFade(m_pDirectSoundBuffer, -100.0f, -1, true))
                m_pDirectSoundBuffer->Stop();
        }

        m_bPaused = true;
    }
    else
    {
        SetFrequency(m_originalFrequency * fScalingFactor);

        if (m_bPaused)
        {
            if (m_pDirectSoundBuffer)
            {
                DWORD dwPosition = 0;
                bool bFadeIn;

                m_pDirectSoundBuffer->GetCurrentPosition(&dwPosition, NULL);

                bFadeIn = dwPosition > 0;
                if (bFadeIn)
                    m_pDirectSoundBuffer->SetVolume(DSBVOLUME_MIN);

                m_pDirectSoundBuffer->Play(0, 0, m_bLooping != 0);

                if (bFadeIn && !AESmoothFadeThread.RequestFade(m_pDirectSoundBuffer, m_fVol, -2, false))
                    m_pDirectSoundBuffer->SetVolume((LONG)(m_fVol * 100.0f));
            }

            m_bPaused = false;
        }
    }
}

Bool8 CAEAudioChannel::Lost()
{
    do
    {
        if (m_pDirectSoundBuffer->Restore() == DSERR_BUFFERLOST)
            Sleep(10);
    } while (m_pDirectSoundBuffer->Restore() == DSERR_BUFFERLOST);

    return true;
}

void CAEAudioChannel::SetFrequency(UInt16 frequency)
{
    if (m_frequency != frequency)
    {
        m_frequency = frequency;

        if (m_pDirectSoundBuffer)
            m_pDirectSoundBuffer->SetFrequency(frequency);
    }
}

void CAEAudioChannel::SetOriginalFrequency(UInt16 frequency)
{
    SetFrequency(frequency);

    m_originalFrequency = frequency;
}

Bool8 CAEAudioChannel::SetReverbAndDepth(Int8 Reverb, Int32 Depth)
{
    Int32 ScaledDepth = Depth * 100;
    Bool8 bResult = false;
    IKsPropertySet *pPropertySet;

    if (m_pDirectSoundBuffer && m_pDirectSound3DBuffer && AEAudioHardware.GetEAXState() == 1)
    {
        pPropertySet = NULL;

        if (m_pDirectSound3DBuffer->QueryInterface(IID_IKsPropertySet, (void **)&pPropertySet) >= 0)
        {
            if (pPropertySet->Set(EAXPROPERTYID_EAX40_FXSlot0, 2, NULL, 0, &aReverbEnvironments[Reverb], 4) >= 0 &&
                pPropertySet->Set(EAXPROPERTYID_EAX40_FXSlot0, 5, NULL, 0, &ScaledDepth, 4) >= 0)
                bResult = true;

            if (pPropertySet)
                pPropertySet->Release();
        }
    }

    return bResult;
}

void CAEAudioChannel::UpdateEnvironmentWithSoundType(Bool8 bSomething)
{
    IKsPropertySet *pPropertySet;
    Int32 Value;

    if (m_pDirectSoundBuffer && m_pDirectSound3DBuffer && AEAudioHardware.GetEAXState() == 1)
    {
        pPropertySet = NULL;

        if (m_pDirectSound3DBuffer->QueryInterface(IID_IKsPropertySet, (void **)&pPropertySet) == 0)
        {
            Value = -10000;
            if (bSomething)
                Value = 0;

            pPropertySet->Set(EAXPROPERTYID_EAX40_Source, 7, NULL, 0, &Value, 4);

            if (pPropertySet)
                pPropertySet->Release();
        }
    }
}

void CAEAudioChannel::UpdateStatus()
{
    m_pDirectSoundBuffer->GetStatus(&m_dwBufferStatus);

    if (m_dwBufferStatus & DSBSTATUS_BUFFERLOST)
        Lost();
}
