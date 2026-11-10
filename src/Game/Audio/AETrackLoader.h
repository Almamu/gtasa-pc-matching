// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CAEDataStream;

// 0x1c bytes (CAEStreamThread::Initialise's new). Android's build has CAEMP3TrackLoader in its place
class CAETrackLoader
{
    uint8 _pad0[0x1c];  // not declared yet
public:
    CAETrackLoader();
    ~CAETrackLoader();
    bool Initialise();
    CAEDataStream *GetDataStream(unsigned int TrackID);
};
