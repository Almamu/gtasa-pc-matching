#include "AECutsceneTrackManager.h"
#include "AEAudioHardware.h"
#include "AEStreamingChannel.h"
#include "../Core/Timer.h"

// from the DWARF (AECutsceneTrackManager.cpp:24): the cutscene track's one channel
enum eCutsceneStreams
{
    CUTSCENE_STREAM,
};

// PC's fifth entry is 177, where Android's is 178
Int16 gBeatTrackLookup[14] = {180, 175, 178, 179, 177, 175, 175, 175, 175, 176, 184, 183, 182, 181};

void CAECutsceneTrackManager::PlayPreloadedCutsceneTrack()
{
    m_bStartCutscenePlayback = true;
    m_bManuallyPauseTrack = false;
}

void CAECutsceneTrackManager::StopCutsceneTrack()
{
    // FAKEMATCH (#532): Android has a switch here, which cl compiles to a range check, where the original compares each
    // status in turn
    if (m_nCutsceneStatus == CUTSCENE_STARTING || m_nCutsceneStatus == CUTSCENE_WAITING_TO_PLAY ||
        m_nCutsceneStatus == CUTSCENE_READY_TO_PLAY || m_nCutsceneStatus == CUTSCENE_PLAYING)
        m_nCutsceneStatus = CUTSCENE_STOPPING;

    m_bStartCutscenePlayback = false;
    m_bManuallyPauseTrack = false;
}

Bool8 CAECutsceneTrackManager::IsCutsceneTrackActive()
{
    return m_nCutsceneStatus != CUTSCENE_STOPPED;
}

Int8 CAECutsceneTrackManager::GetCutsceneTrackStatus()
{
    Int8 TrackStatus;

    switch (m_nCutsceneStatus)
    {
    case CUTSCENE_STARTING:
    case CUTSCENE_WAITING_TO_PLAY:
        TrackStatus = CUTSCENE_TRACK_LOADING;
        break;
    case CUTSCENE_READY_TO_PLAY:
        TrackStatus = CUTSCENE_TRACK_LOADED;
        break;
    case CUTSCENE_PLAYING:
        TrackStatus = CUTSCENE_TRACK_PLAYING;
        break;
    case CUTSCENE_STOPPING:
    case CUTSCENE_STOPPING_SILENCED:
    case CUTSCENE_STOPPING_CHANNELS_STOPPED:
    case CUTSCENE_WAITING_TO_STOP:
        TrackStatus = CUTSCENE_TRACK_STOPPING;
        break;
    default:
        TrackStatus = CUTSCENE_TRACK_STOPPED;
        break;
    }

    return TrackStatus;
}

void CAECutsceneTrackManager::PauseTrack(Bool8 On)
{
    m_bManuallyPauseTrack = On;
}

void CAECutsceneTrackManager::StartTrackPlayback()
{
    AEAudioHardware.DisableBassEq();
    AEAudioHardware.SetChannelFlags(m_nHardwareClientHandle, CUTSCENE_STREAM, 0x27);
    AEAudioHardware.SetChannelVolume(m_nHardwareClientHandle, CUTSCENE_STREAM, -3.0f, false);
    AEAudioHardware.StartTrackPlayback();
}

void CAECutsceneTrackManager::CheckForPause()
{
    float fFrequencyScalingFactor;

    if (CTimer::m_UserPause || CTimer::m_CodePause || m_bManuallyPauseTrack)
        fFrequencyScalingFactor = 0.0f;
    else
        fFrequencyScalingFactor = 1.0f;

    AEAudioHardware.SetChannelFrequencyScalingFactor(m_nHardwareClientHandle, CUTSCENE_STREAM, fFrequencyScalingFactor);
}

void CAECutsceneTrackManager::Service(int TrackPlayTime)
{
    // Android has OldPlayTime as an unused local. PC keeps the last play time in a static that starts at -1
    static int OldPlayTime = -1;

    OldPlayTime = m_ActiveSettings.PlayTime;
    m_ActiveSettings.PlayTime = TrackPlayTime;
    m_ActiveSettings.TrackLengthMs = AEAudioHardware.GetTrackLengthMs();
    m_ActiveSettings.PlayingTrackID = AEAudioHardware.GetPlayingTrackID();

    switch (m_nCutsceneStatus)
    {
    case CUTSCENE_STARTING:
        AEAudioHardware.PlayTrack(m_RequestedSettings.TrackID, -1, m_RequestedSettings.PlayTime,
                                  m_RequestedSettings.TrackFlags, false, false);
        m_nCutsceneStatus = CUTSCENE_WAITING_TO_PLAY;
        break;
    case CUTSCENE_WAITING_TO_PLAY:
        if (m_ActiveSettings.PlayTime == STREAM_STATUS_READY)
            m_nCutsceneStatus = CUTSCENE_READY_TO_PLAY;
        break;
    case CUTSCENE_READY_TO_PLAY:
        if (m_bStartCutscenePlayback)
        {
            StartTrackPlayback();
            m_nCutsceneStatus = CUTSCENE_PLAYING;
            m_bStartCutscenePlayback = false;
        }
        break;
    case CUTSCENE_STOPPING:
        AEAudioHardware.StopTrack();
        m_nCutsceneStatus = CUTSCENE_WAITING_TO_STOP;
        break;
    case CUTSCENE_STOPPING_SILENCED:
        AEAudioHardware.StopSound(m_nHardwareClientHandle, CUTSCENE_STREAM);
        m_nCutsceneStatus = CUTSCENE_STOPPING_CHANNELS_STOPPED;
        break;
    case CUTSCENE_STOPPING_CHANNELS_STOPPED:
        AEAudioHardware.StopTrack();
        m_nCutsceneStatus = CUTSCENE_WAITING_TO_STOP;
        break;
    case CUTSCENE_WAITING_TO_STOP:
        // FAKEMATCH (#532): Android has a switch here, which cl compiles to compares in value order, where the
        // original tests STOPPED, READY and then PAUSED
        if (m_ActiveSettings.PlayTime == STREAM_STATUS_STOPPED)
            m_nCutsceneStatus = CUTSCENE_STOPPED;
        // the stream is still prepared or paused, so the stop hasn't taken yet: send it again
        else if (m_ActiveSettings.PlayTime == STREAM_STATUS_READY || m_ActiveSettings.PlayTime == STREAM_STATUS_PAUSED)
            AEAudioHardware.StopTrack();
        break;
    case CUTSCENE_PLAYING:
        CheckForPause();
        // FAKEMATCH (#532): Android has a switch here, which cl compiles to compares in value order, where the
        // original tests STOPPED, READY and then PAUSED
        if (m_ActiveSettings.PlayTime == STREAM_STATUS_STOPPED)
            m_nCutsceneStatus = CUTSCENE_STOPPED;
        break;
    }
}

void CAECutsceneTrackManager::PreloadCutsceneTrack(Int16 TrackID, Bool8 bWaitForPreload)
{
    m_RequestedSettings.PlayTime = 0;
    m_RequestedSettings.TrackID = TrackID;
    m_nCutsceneStatus = CUTSCENE_STARTING;

    // PC doesn't call SetPostLoadingTimer, StopTrack, Service or OS_ThreadSleep here, where Android does
    if (bWaitForPreload)
    {
        while (m_nCutsceneStatus != CUTSCENE_READY_TO_PLAY)
        {
            Service(AEAudioHardware.GetTrackPlayTime());
            AEAudioHardware.Service();
        }
    }
}

void CAECutsceneTrackManager::PreloadBeatTrack(Int16 TrackID, Bool8 bWaitForPreload)
{
    PreloadCutsceneTrack(gBeatTrackLookup[TrackID], bWaitForPreload);
}
