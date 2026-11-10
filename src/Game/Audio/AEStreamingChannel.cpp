#include "AEStreamingChannel.h"
#include "AEStreamingDecoder.h"
#include "AEAudioUtility.h"
#include "AESmoothFadeThread.h"

// Android's is written for OpenAL: PC's is DirectSound's, so these are reversed from this binary, with Android's names.

// Android's, with PC's DirectSound and no numBuffered
CAEStreamingChannel::CAEStreamingChannel(IDirectSound *pDirectSound, UInt16 channelID)
    : CAEAudioChannel(pDirectSound, channelID, 48000, 16),
      m_bLoopTrack(false),
      m_pReadBuffer(NULL),
      m_pNextStream(NULL),
      m_pCurrentStream(NULL),
      m_bNeedSwitch(false),
      m_trackStatus(STREAM_STATUS_STOPPED),
      m_bInitialised(false),
      m_bSilenced(false),
      m_bNeedToFinish(false),
      m_bEQEnabled(false),
      m_lStreamTime(0),
      m_lastSlot(0),
      m_fEQScaleFactor(1.0f),
      m_lStoppingFrameCount(0),
      m_lastWrittenSlot(0)
{
}

void CAEStreamingChannel::SynchPlayback()
{
}

// the other way round from GetActiveTrackID: the original returns -1 in line
long CAEStreamingChannel::GetLength()
{
    if (!m_pCurrentStream)
        return -1;
    return m_pCurrentStream->GetStreamLengthMs();
}

// PC's: within a second of the last update, the play time moves on by the clock rather than being read again
long CAEStreamingChannel::GetPlayTime()
{
    if (m_trackStatus == STREAM_STATUS_STARTING || m_trackStatus == STREAM_STATUS_PLAYING)
    {
        if (CAEAudioUtility::GetCurrentTimeInMilliseconds() - m_timeLastUpdate < 1000)
            return m_lPlayTime + (long)(CAEAudioUtility::GetCurrentTimeInMilliseconds() - m_timeLastUpdate);
        return UpdatePlayTime();
    }
    return m_trackStatus;
}

int CAEStreamingChannel::GetActiveTrackID()
{
    if (m_pCurrentStream)
        return m_pCurrentStream->GetStreamID();
    return -1;
}

int CAEStreamingChannel::GetPlayingTrackID()
{
    if (m_pCurrentStream && (m_trackStatus == STREAM_STATUS_PLAYING || m_trackStatus == STREAM_STATUS_STARVED ||
                             m_trackStatus == STREAM_STATUS_STARTING || m_trackStatus == STREAM_STATUS_STOPPING))
        return m_pCurrentStream->GetStreamID();
    return -1;
}

void CAEStreamingChannel::Stop(bool bUpdateState)
{
    if (!AESmoothFadeThread.RequestFade(m_pDirectSoundBuffer, -100.0f, 35, true))
        m_pDirectSoundBuffer->Stop();

    if (bUpdateState)
    {
        m_trackStatus = STREAM_STATUS_STOPPING;
        m_lStoppingFrameCount = 0;
    }
}

// PC's has no test for STREAM_STATUS_PAUSED
Bool8 CAEStreamingChannel::IsSoundPlaying()
{
    if (m_trackStatus == STREAM_STATUS_PLAYING || m_trackStatus == STREAM_STATUS_STARVED ||
        m_trackStatus == STREAM_STATUS_STOPPING || m_trackStatus == STREAM_STATUS_STARTING)
        return true;
    return false;
}

void CAEStreamingChannel::Stop()
{
    Stop(true);
}
