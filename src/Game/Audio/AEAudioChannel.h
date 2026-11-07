// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CAEAudioChannel
{
public:
    virtual ~CAEAudioChannel();  // vtable 0
    virtual void Service() = 0;  // vtable 1
    virtual Bool8 IsSoundPlaying() = 0;  // vtable 2
    virtual long int GetPlayTime() = 0;  // vtable 3
    virtual long int GetLength() = 0;  // vtable 4
    virtual void Play(Int16, Int8, float) = 0;  // vtable 5
    virtual void SynchPlayback() = 0;  // vtable 6
    virtual void Stop() = 0;  // vtable 7
    Bool8 IsBufferPlaying();
};
