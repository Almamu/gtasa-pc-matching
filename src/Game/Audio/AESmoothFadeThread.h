// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

struct IDirectSoundBuffer;

class CAESmoothFadeThread
{
public:
    // this binary takes a DirectSound buffer, where Android's takes an OALSource
    bool RequestFade(IDirectSoundBuffer *pBuffer, float finishVolume, Int16 duration, bool shouldStop);
    void SetBufferVolume(IDirectSoundBuffer *pBuffer, float volume);
};

extern CAESmoothFadeThread AESmoothFadeThread;
