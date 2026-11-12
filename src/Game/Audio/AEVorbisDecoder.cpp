// PC only: the Ogg Vorbis decoder, for the radio's streams and the user's tracks, through vorbisfile. Android has
// CAEMP3Decoder in its place. Written from the asm.
#include <stddef.h>
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"

// vorbisfile's, as the PC links it (the asm's labels are its names)
typedef __int64 ogg_int64_t;

struct ov_callbacks
{
    size_t (*read_func)(void *ptr, size_t size, size_t nmemb, void *datasource);
    int (*seek_func)(void *datasource, ogg_int64_t offset, int whence);
    int (*close_func)(void *datasource);
    long (*tell_func)(void *datasource);
};

struct vorbis_info
{
    int version;
    int channels;
    long rate;
};

// 0x2d0 bytes
struct OggVorbis_File
{
    char _pad[0x2d0];
};

extern "C" int ov_clear(OggVorbis_File *vf);
extern "C" int ov_open_callbacks(void *datasource, OggVorbis_File *vf, char *initial, long ibytes,
                                 ov_callbacks callbacks);
extern "C" vorbis_info *ov_info(OggVorbis_File *vf, int link);
extern "C" long ov_read(OggVorbis_File *vf, char *buffer, int length, int bigendianp, int word, int sgned,
                        int *bitstream);
extern "C" double ov_time_total(OggVorbis_File *vf, int i);
extern "C" double ov_time_tell(OggVorbis_File *vf);
extern "C" int ov_time_seek(OggVorbis_File *vf, double s);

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

CAEVorbisDecoder::~CAEVorbisDecoder()
{
    if (m_pOggFile)
    {
        ov_clear(m_pOggFile);
        delete m_pOggFile;
    }
}

int CAEVorbisDecoder::GetStreamID()
{
    return m_pDataStream->GetID();
}

long CAEVorbisDecoder::FillBuffer(void *pBuffer, unsigned long size)
{
    int bitstream = -1;
    unsigned long total = 0;

    while (total < size)
    {
        long read = ov_read(m_pOggFile, (char *)pBuffer + total, size - total, 0, 2, 1, &bitstream);

        if (read <= 0)
            break;
        total += read;
    }
    return total;
}

#ifdef NONMATCHING
// (gp3c batch, ~550 variants) the open's block nested/else/early-return (`return bResult` or `return false`) x the
// short stream's end (false or bResult stored, false/bResult/m_bInitialised returned, `return m_bInitialised = false`)
// x the success end (return true, bResult = true, return m_bInitialised) x the length test as written, `!= false`, `==
// true`, and turned round (`!m_bCheckLength || len >= 7000` first): none better than this; every constant return drops
// ebx. Generators (sink/hoist/tail/else/flip/swap/probe): nothing
// 10 bytes off: the original repeats the end for a stream that's too short, with its own xor al, al, where cl jumps to
// the one that returns bResult. It has three ends: `xor al, al` for the short stream, `mov al, 1` before the pops for
// success, and `mov al, bl` for a failed open, with a zero in ebx that also serves the two NULL pushes, the
// m_bCheckLength test and the m_bInitialised store. `return false` and `return true` inside the open's test (#1656's
// shared-return forms), with or without `bResult = true` on the way, give those three ends but drop ebx (0x7c bytes,
// constants pushed): cl may only give 0 a register past some count of uses
// (nearmiss3: `return bResult` for the failed open with constant returns elsewhere, `m_bInitialised = bResult`, nested
// length tests and an early `return bResult` all lost ebx or the third end)
// (p2f) The short stream's own end with bResult still kept in ebx: `{ m_bInitialised = false; return false; }` with
// `bResult = true` after it or in an else turns the success store into mov bl, 1 (80 bytes); with `return true` instead
// bResult is a constant and ebx goes (104); `m_bCheckLength == true` 13
bool CAEVorbisDecoder::Initialise()
{
    bool bResult = false;

    m_pOggFile = new OggVorbis_File;
    if (ov_open_callbacks(m_pDataStream, m_pOggFile, NULL, 0, m_Callbacks) == 0)
    {
        m_pInfo = ov_info(m_pOggFile, -1);
        m_bInitialised = true;
        if (m_bCheckLength && GetStreamLengthMs() < 7000)
            m_bInitialised = false;
        else
            bResult = true;
    }
    return bResult;
}
#endif

long CAEVorbisDecoder::GetSampleRate()
{
    if (m_bInitialised)
        return m_pInfo->rate;
    return -1;
}

size_t vorbisReadCB(void *ptr, size_t size, size_t nmemb, void *datasource)
{
    if (!datasource)
        return 0;
    return ((CAEDataStream *)datasource)->FillBuffer(ptr, size * nmemb) / size;
}

int vorbisSeekCB(void *datasource, ogg_int64_t offset, int whence)
{
    if (!datasource)
        return -1;
    return ((CAEDataStream *)datasource)->Seek((long)offset, whence);
}

#pragma warning(disable : 4715)
// the original returns nothing after the close: its result is what Close leaves in eax
int vorbisCloseCB(void *datasource)
{
    if (!datasource)
        return -1;
    ((CAEDataStream *)datasource)->Close();
}

long vorbisTellCB(void *datasource)
{
    if (!datasource)
        return -1;
    return ((CAEDataStream *)datasource)->GetCurrentPosition();
}

long CAEVorbisDecoder::GetStreamLengthMs()
{
    if (!m_bInitialised)
        return -1;
    return ov_time_total(m_pOggFile, -1) * 1000.0;
}

long CAEVorbisDecoder::GetStreamPlayTimeMs()
{
    if (!m_bInitialised)
        return -1;
    return ov_time_tell(m_pOggFile) * 1000.0;
}

void CAEVorbisDecoder::SetCursor(unsigned long ms)
{
    if (m_bInitialised)
        ov_time_seek(m_pOggFile, ms / 1000.0f);
}

CAEVorbisDecoder::CAEVorbisDecoder(CAEDataStream *dataStream, bool bStream)
    : CAEStreamingDecoder(dataStream), m_bInitialised(false), m_bCheckLength(bStream), m_pDataStream(dataStream),
      m_pInfo(NULL)
{
    m_pOggFile = NULL;
    m_Callbacks.read_func = vorbisReadCB;
    m_Callbacks.close_func = vorbisCloseCB;
    m_Callbacks.seek_func = vorbisSeekCB;
    m_Callbacks.tell_func = vorbisTellCB;
}
