// Partial: declarations are added as decompiled units need them.
#pragma once

// the audio hardware's virtual channels, one for each of CAESoundManager's virtual sounds (MAX_VIRTUAL_SOUNDS,
// AESoundManager.h, which this header doesn't include). Real name unknown: Android has the literal
#define AE_NUM_VIRTUAL_CHANNELS 300  // real name unknown

typedef struct
{
    short BankSlotIDs[AE_NUM_VIRTUAL_CHANNELS];
    short SoundIDs[AE_NUM_VIRTUAL_CHANNELS];
} tVirtualChannelSettings;

typedef struct
{
    int Time;
    int Type;
} tBeatInfoBeat;

typedef struct
{
    tBeatInfoBeat BeatWindow[20];
    int bBeatInfoPresent;
    int BeatTypeThisFrame;
    int BeatNumber;
} tBeatInfo;
