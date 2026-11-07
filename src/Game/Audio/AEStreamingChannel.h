// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEAudioChannel.h"
#include "../Core/dma.h"

// a channel's play time when no track is playing. Names from Android's decompilation, not the original's (unconfirmed)
#define STREAM_STATUS_STARTING (-1)
#define STREAM_STATUS_READY (-2)  // a stream is prepared (PrepareStream, SetReady)
#define STREAM_STATUS_PLAYING (-3)
#define STREAM_STATUS_STARVED (-4)
#define STREAM_STATUS_STOPPING (-5)
#define STREAM_STATUS_STOPPED (-6)
#define STREAM_STATUS_PAUSED (-7)  // Pause, a zero frequency scale, a stream switch
#define STREAM_STATUS_NO_TRACK (-8)

class CAEStreamingChannel : public CAEAudioChannel
{
public:
    int GetActiveTrackID();
    int GetPlayingTrackID();
    void SetBassEQ(Int8 bassSetting, float fScalingFactor);
    void Pause();
};
