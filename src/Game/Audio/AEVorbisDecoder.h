// PC only: the Ogg Vorbis decoder (AEVorbisDecoder.cpp), for the radio's streams and the user's tracks. Android has
// CAEMP3Decoder in its place.
#pragma once

#include <stddef.h>
#include "AEStreamingDecoder.h"

class CAEDataStream;

// vorbisfile's, as the PC links it (the asm's labels are its names)
typedef __int64 ogg_int64_t;

struct ov_callbacks
{
    size_t (*read_func)(void *ptr, size_t size, size_t nmemb, void *datasource);
    int (*seek_func)(void *datasource, ogg_int64_t offset, int whence);
    int (*close_func)(void *datasource);
    long (*tell_func)(void *datasource);
};

struct vorbis_info;
struct OggVorbis_File;

// 0x28 bytes
class CAEVorbisDecoder : public CAEStreamingDecoder
{
    ov_callbacks m_Callbacks;  // 0x08
    OggVorbis_File *m_pOggFile;  // 0x18
    bool m_bInitialised;  // 0x1c
    bool m_bCheckLength;  // 0x1d: a stream shorter than 7 seconds doesn't initialise
    CAEDataStream *m_pDataStream;  // 0x20
    vorbis_info *m_pInfo;  // 0x24

public:
    CAEVorbisDecoder(CAEDataStream *dataStream, bool bStream);
    virtual bool Initialise();
    virtual long FillBuffer(void *, unsigned long);
    virtual long GetStreamLengthMs();
    virtual long GetStreamPlayTimeMs();
    virtual void SetCursor(unsigned long);
    virtual long GetSampleRate();
    virtual ~CAEVorbisDecoder();
    virtual int GetStreamID();
};
