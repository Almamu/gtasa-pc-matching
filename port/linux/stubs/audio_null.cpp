// The audio device until phase 3: CAEAudioHardware (AEAudioHardwarePC.cpp's DirectSound and EAX) as a device with no
// channels, and CUserTracksStuff (AEUserRadioTrackManager.cpp's user tracks, Windows' shell and decoders) with no
// tracks. Phase 3 puts Android's OpenAL layer (OALManagement) behind the same class with PC's numbers
// (docs/linux-port.md#audio).
//
// Banks and sounds report themselves loaded, so the audio engine's loaders don't wait for them; nothing plays, and the
// stream thread is never started (no track plays).
#include "Audio/AEAudioHardware.h"
#include "Audio/AEUserRadioTrackManager.h"
#include "Audio/AEStreamingChannel.h"

#include <string.h>

CAEAudioHardware AEAudioHardware;

CAEAudioHardware::CAEAudioHardware() {}

// PC's software mixing gives 48 channels (AEAudioHardwarePC.cpp); none of them sounds here, but the audio engine's
// clients take theirs (AllocateChannels, which is generic code) and so initialise as on PC
Bool8 CAEAudioHardware::Initialise()
{
    m_nNumAudioChannels = 48;
    m_nAvailableChannels = 48;
    memset(m_ClientChannelAllocationList, 0, sizeof(m_ClientChannelAllocationList));
    m_pStreamingChannel = NULL;
    m_bInitialised = true;
    return true;
}
void CAEAudioHardware::Service() {}
void CAEAudioHardware::Terminate() {}
UInt16 CAEAudioHardware::GetNumAvailableChannels() { return m_nAvailableChannels; }
void CAEAudioHardware::SetMusicMasterScalingFactor(float) {}
void CAEAudioHardware::SetEffectsMasterScalingFactor(float) {}
void CAEAudioHardware::SetMusicFaderScalingFactor(float) {}
void CAEAudioHardware::SetEffectsFaderScalingFactor(float) {}
void CAEAudioHardware::SetStreamFaderScalingFactor(float) {}
void CAEAudioHardware::SetNonStreamFaderScalingFactor(float) {}
float CAEAudioHardware::GetEffectsFaderScalingFactor() { return 1.0f; }
float CAEAudioHardware::GetEffectsMasterScalingFactor() { return 1.0f; }
float CAEAudioHardware::GetMusicMasterScalingFactor() { return 1.0f; }
void CAEAudioHardware::DisableEffectsLoading() {}
void CAEAudioHardware::EnableEffectsLoading() {}
void CAEAudioHardware::GetChannelPlayTimes(Int16, Int16 *pPlayTimes)
{
    // a client's channels are idle: -1, as a stopped channel reports
    if (pPlayTimes)
        *pPlayTimes = -1;
}
void CAEAudioHardware::GetBeatInfo(tBeatInfo *pComplexBeatInfo)
{
    memset(pComplexBeatInfo, 0, sizeof(*pComplexBeatInfo));
}
void CAEAudioHardware::PauseAllSounds() {}
void CAEAudioHardware::ResumeAllSounds() {}
float CAEAudioHardware::GetSoundHeadroom(UInt16, Int16) { return 0.0f; }
void CAEAudioHardware::GetVirtualChannelSoundLengths(Int16 *) {}
void CAEAudioHardware::GetVirtualChannelSoundLoopStartTimes(Int16 *) {}
long int CAEAudioHardware::GetTrackPlayTime() { return -1; }
long int CAEAudioHardware::GetTrackLengthMs() { return 0; }
int CAEAudioHardware::GetActiveTrackID() { return -1; }
int CAEAudioHardware::GetPlayingTrackID() { return -1; }
void CAEAudioHardware::LoadSoundBank(UInt16, Int16) {}
Bool8 CAEAudioHardware::IsSoundBankLoaded(UInt16, Int16) { return true; }
UInt8 CAEAudioHardware::GetSoundBankLoadingStatus(UInt16, Int16) { return 1; }
void CAEAudioHardware::LoadSound(UInt16, UInt16, Int16) {}
Bool8 CAEAudioHardware::IsSoundLoaded(UInt16, UInt16, Int16) { return true; }
UInt8 CAEAudioHardware::GetSoundLoadingStatus(UInt16, UInt16, Int16) { return 1; }
void CAEAudioHardware::PlaySound(Int16, UInt16, UInt16, UInt16, Int16, Int16, float) {}
void CAEAudioHardware::StopSound(Int16, UInt16) {}
void CAEAudioHardware::SetChannelVolume(Int16, UInt16, float, Bool8) {}
void CAEAudioHardware::SetChannelPosition(Int16, UInt16, CVector *, Bool8) {}
void CAEAudioHardware::SetChannelFrequencyScalingFactor(Int16, UInt16, float) {}
void CAEAudioHardware::RequestVirtualChannelSoundInfo(UInt16, UInt16, UInt16) {}
void CAEAudioHardware::PlayTrack(unsigned int, int, unsigned int, char, bool, bool) {}
void CAEAudioHardware::StopTrack() {}
void CAEAudioHardware::StartTrackPlayback() {}
void CAEAudioHardware::SetBassSetting(Int8, float) {}
void CAEAudioHardware::SetChannelFlags(Int16, UInt16, Int16) {}
void CAEAudioHardware::DisableBassEq() {}
void CAEAudioHardware::EnableBassEq() {}

CUserTracksStuff userTracksStuff;

CUserTracksStuff::CUserTracksStuff()
{
    m_pTrackInfo = NULL;
    m_bTracksLoaded = false;
    m_bInitialised = false;
    m_nNumTracks = 0;
    memset(m_bDecoderAvailable, 0, sizeof(m_bDecoderAvailable));
    m_ThreadID = 0;
    m_hThread = NULL;
    m_nScanState = 0;
}

CUserTracksStuff::~CUserTracksStuff() {}

void CUserTracksStuff::SetScanState(Int32 state) { m_nScanState = state; }
void CUserTracksStuff::Func4f2fb0() {}
Int32 CUserTracksStuff::GetNextTrackID() { return -1; }
Int8 CUserTracksStuff::GetPlayMode() { return 0; }
void CUserTracksStuff::SetLastTrackID(Int32) {}
bool CUserTracksStuff::InitializeUtrax() { return false; }
CAEStreamingDecoder *CUserTracksStuff::CreateDecoder(Int32) { return NULL; }
void CUserTracksStuff::CancelScan() {}
// the scan ends at once, finding nothing (3: failed, as with no "User Tracks" folder)
bool CUserTracksStuff::startUtraxThread()
{
    m_nScanState = 3;
    return true;
}

// The stream thread's channel (AEStreamingChannel.cpp, AEAudioChannel.cpp): the null device makes none and never
// starts the thread, so these are only for its calls to link
Bool8 CAEAudioChannel::IsBufferPlaying() { return false; }
long CAEStreamingChannel::UpdatePlayTime() { return -1; }
int CAEStreamingChannel::GetActiveTrackID() { return -1; }
int CAEStreamingChannel::GetPlayingTrackID() { return -1; }
void CAEStreamingChannel::Pause() {}
int CAEStreamingChannel::PrepareStream(CAEStreamingDecoder *, Int8, bool) { return 0; }
int CAEStreamingChannel::SetNextStream(CAEStreamingDecoder *) { return 0; }
void CAEStreamingChannel::SetReady() {}
