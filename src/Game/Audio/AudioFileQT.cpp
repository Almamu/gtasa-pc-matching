// PC only: the QuickTime decoder, for the user's tracks that Windows Media and the others can't read, through
// QuickTime for Windows (QTML) and a sound converter on the movie's first sound track. Android doesn't have it. Written
// from the asm.
#include <stddef.h>
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"
// the original's file works out Camera.h's MIN_HORIZONTAL_ACCEL at startup (84cb50, #383): its 0.005 at 85f36c comes
// right before CAudioFileQT's vtable, and its store, b61d74, right after g_quickTimeLoaded
#include "../Core/Camera.h"

// QuickTime 6's, as far as the decoder goes: QTML's functions are C ones
typedef short OSErr;
typedef unsigned long OSType;
typedef long TimeValue;
typedef unsigned long UnsignedFixed;
typedef unsigned char Boolean;
typedef char *Ptr;
typedef char **Handle;
typedef struct MovieType **Movie;
typedef struct TrackType **Track;
typedef struct MediaType **Media;
typedef struct OpaqueSoundConverter *SoundConverter;

enum
{
    noErr = 0,
    siUnknownInfoType = -231,
    invalidTrack = -2009,
    invalidMedia = -2008,
    variableCompression = -2
};

#pragma pack(push, 2)
struct FSSpec
{
    short vRefNum;
    long parID;
    unsigned char name[256];
};

struct FInfo
{
    OSType fdType;
    OSType fdCreator;
    unsigned short fdFlags;
    struct
    {
        short v;
        short h;
    } fdLocation;
    short fdFldr;
};

struct SoundDescription
{
    long descSize;
    OSType dataFormat;
    long resvd1;
    short resvd2;
    short dataRefIndex;
    short version;
    short revlevel;
    long vendor;
    short numChannels;
    short sampleSize;
    short compressionID;
    short packetSize;
    UnsignedFixed sampleRate;
};
#pragma pack(pop)

typedef SoundDescription **SoundDescriptionHandle;

struct SoundComponentData
{
    long flags;
    OSType format;
    short numChannels;
    short sampleSize;
    UnsignedFixed sampleRate;
    long sampleCount;
    unsigned char *buffer;
    long reserved;
};

struct ExtendedSoundComponentData
{
    SoundComponentData desc;
    long recordSize;
    long extendedFlags;
    long bufferSize;
    long frameCount;
    long *frameSizesArray;
    long commonFrameSize;
    void *extensionsPtr;
    long extensionsSize;
    unsigned long bufferFlags;
    unsigned long bufferFlagsMask;
};

typedef Boolean (*SoundConverterFillBufferDataUPP)(SoundComponentData **outData, void *inRefCon);

extern "C" OSErr InitializeQTML(long flag);
extern "C" void TerminateQTML();
extern "C" OSErr EnterMovies();
extern "C" void ExitMovies();
extern "C" OSErr GetMoviesError();
extern "C" OSErr MemError();
extern "C" Handle NewHandle(long byteCount);
extern "C" void DisposeHandle(Handle h);
extern "C" long GetHandleSize(Handle h);
extern "C" void HLock(Handle h);
extern "C" void HUnlock(Handle h);
extern "C" void MoveHHi(Handle h);
extern "C" Ptr NewPtr(long byteCount);
extern "C" void DisposePtr(Ptr p);
extern "C" void BlockMoveData(const void *srcPtr, void *destPtr, long byteCount);
extern "C" OSErr NativePathNameToFSSpec(char *inName, FSSpec *outFile, long flags);
extern "C" OSErr FSpGetFInfo(const FSSpec *spec, FInfo *fndrInfo);
extern "C" OSErr OpenMovieFile(const FSSpec *fileSpec, short *resRefNum, signed char permission);
extern "C" OSErr CloseMovieFile(short resRefNum);
extern "C" OSErr NewMovieFromFile(Movie *theMovie, short resRefNum, short *resId, unsigned char *resName,
                                  short newMovieFlags, Boolean *dataRefWasChanged);
extern "C" void DisposeMovie(Movie theMovie);
extern "C" Track GetMovieIndTrackType(Movie theMovie, long index, OSType trackType, long flags);
extern "C" Media GetTrackMedia(Track theTrack);
extern "C" TimeValue GetMediaDuration(Media theMedia);
extern "C" void GetMediaSampleDescription(Media theMedia, long index, SoundDescriptionHandle descH);
extern "C" OSErr GetMediaSample(Media theMedia, Handle dataOut, long maxSizeToGrow, long *size, TimeValue time,
                                TimeValue *sampleTime, TimeValue *durationPerSample, Handle sampleDescriptionH,
                                long *sampleDescriptionIndex, long maxNumberOfSamples, long *numberOfSamples,
                                short *sampleFlags);
extern "C" OSErr GetSoundDescriptionExtension(SoundDescriptionHandle desc, Handle *extension, OSType idType);
extern "C" OSErr SoundConverterOpen(const SoundComponentData *inputFormat, const SoundComponentData *outputFormat,
                                    SoundConverter *sc);
extern "C" OSErr SoundConverterClose(SoundConverter sc);
extern "C" OSErr SoundConverterSetInfo(SoundConverter sc, OSType selector, void *infoPtr);
extern "C" OSErr SoundConverterBeginConversion(SoundConverter sc);
extern "C" OSErr SoundConverterFillBuffer(SoundConverter sc, SoundConverterFillBufferDataUPP fillBufferDataUPP,
                                          void *fillBufferDataRefCon, void *outputBuffer,
                                          unsigned long outputBufferByteSize, unsigned long *bytesWritten,
                                          unsigned long *framesWritten, unsigned long *outputFlags);

// what the sound converter's callback reads the sound track with, as in QuickTime's samples
struct tQTFillBufferData
{
    ExtendedSoundComponentData compData;  // 0x00
    Handle hSource;  // 0x44
    Media sourceMedia;  // 0x48
    TimeValue getMediaAtThisTime;  // 0x4c
    TimeValue sourceDuration;  // 0x50
    unsigned long maxBufferSize;  // 0x54
    Boolean isThereMoreSource;  // 0x58
    Boolean isSourceVBR;  // 0x59
};

// what the sound track's description gives, where the decoder reads it
struct tQTSoundInfo
{
    long _pad0;
    long numChannels;  // 0x04
    UnsignedFixed sampleRate;  // 0x08
    unsigned char _padC[0x28 - 0xc];
    OSType format;  // 0x28
    unsigned char _pad2C[0x38 - 0x2c];
    short compressionID;  // 0x38
    unsigned char _pad3A[0x3e - 0x3a];
    short sampleSize;  // 0x3e
    long _pad40;
};

bool g_quickTimeLoaded;

// 0xc4 bytes
class CAudioFileQT : public CAEStreamingDecoder
{
    char *m_pPath;  // 0x08
    bool m_bInitialised;  // 0x0c
    Movie m_Movie;  // 0x10
    Media m_Media;  // 0x14
    SoundConverter m_SoundConverter;  // 0x18
    SoundComponentData m_InputFormat;  // 0x1c
    SoundComponentData m_OutputFormat;  // 0x38
    tQTFillBufferData m_FillData;  // 0x54
    SoundConverterFillBufferDataUPP m_FillBufferUPP;  // 0xb0
    int m_nTrackID;  // 0xb4
    long m_nLengthMs;  // 0xb8
    long m_nSampleRate;  // 0xbc
    float m_fSamplesPerMs;  // 0xc0

public:
    CAudioFileQT(char *pPath, int TrackID);
    virtual bool Initialise();
    virtual long FillBuffer(void *, unsigned long);
    virtual long GetStreamLengthMs();
    virtual long GetStreamPlayTimeMs();
    virtual void SetCursor(unsigned long);
    virtual long GetSampleRate();
    virtual ~CAudioFileQT();
    virtual int GetStreamID();
};

CAudioFileQT::CAudioFileQT(char *pPath, int TrackID) : CAEStreamingDecoder(NULL)
{
    m_pPath = pPath;
    m_bInitialised = false;
    m_Movie = NULL;
    m_Media = NULL;
    m_nTrackID = TrackID;
}

int CAudioFileQT::GetStreamID()
{
    return m_nTrackID;
}

CAudioFileQT::~CAudioFileQT()
{
    if (m_pPath)
        delete m_pPath;
    if (m_bInitialised)
    {
        DisposeMovie(m_Movie);
        DisposeHandle(m_FillData.hSource);
        SoundConverterClose(m_SoundConverter);
    }
}

void unloadQuickTime()
{
    ExitMovies();
    TerminateQTML();
}

long CAudioFileQT::FillBuffer(void *pBuffer, unsigned long size)
{
    unsigned long bytesWritten = 0;
    unsigned long framesWritten = 0;
    unsigned long outputFlags = 0;

    if (!m_bInitialised)
        return -1;

    SoundConverterFillBuffer(m_SoundConverter, m_FillBufferUPP, &m_FillData, pBuffer, size, &bytesWritten,
                             &framesWritten, &outputFlags);
    return bytesWritten;
}

long CAudioFileQT::GetSampleRate()
{
    if (m_bInitialised == false)
        return -1;
    else
        return m_nSampleRate;
}

void CAudioFileQT::SetCursor(unsigned long ms)
{
    if (m_bInitialised)
        m_FillData.getMediaAtThisTime = ms * m_fSamplesPerMs;
}

long CAudioFileQT::GetStreamLengthMs()
{
    if (m_bInitialised)
        return m_nLengthMs;
    return -1;
}

long CAudioFileQT::GetStreamPlayTimeMs()
{
    if (m_bInitialised)
        return m_FillData.getMediaAtThisTime / m_fSamplesPerMs;
    return -1;
}

// nothing calls it: loadQuickTime has its own copy
OSErr StartQuickTime()
{
    OSErr err;

    if (!g_quickTimeLoaded)
    {
        err = InitializeQTML(0);
        if (err != noErr)
            return err;
        err = EnterMovies();
        if (err != noErr)
            return err;
    }
    g_quickTimeLoaded = true;
    return noErr;
}

// the movie in the file at the path, and its first sound track's media
OSErr GetMovieMedia(char *pPath, Movie *outMovie, Media *outMedia);

#ifdef NONMATCHING
// (asm19, 2026-11-16) An inline helper returning the constant (as OSErr, long or int, through a local, or as an OSErr or
// long parameter passed straight back) folds the same way: `mov ax`, 58 bytes.
// (asm4, 2026-11-15) No probe keeps invalidTrack a variable to its return (all `mov ax`, 1 masked): KeepIt round it as
// OSErr, long or through err, a bDebug reader that uses err twice (`err = err + err`), two arms of a real test
// (`if (movie)`) assigning the same constant, and a second def under a known-false `if (track)` inside the `!track` arm
// (err, track's value or noErr): constant propagation folds them all. A volatile local is 12.
// (steamdr, 2026-11-15) Steam's VC10 copy is 4f2c60 (by hand: the only close Steam function). VC10 compiles this text
// to it byte for byte, `mov eax, 0FFFFF827h` included, and every other form recorded below takes VC10 off Steam: the
// nested `if (err == noErr)` blocks (cl 13 9 masked, 66 bytes; VC10 70 bytes), a merged `long` result (cl 13 7, 96;
// VC10 76), `err = invalidTrack;` with the rest in an else and one `return err;` (cl 13 2, 63; VC10 45). So Steam backs
// the early returns and `return invalidTrack;` as written.
// (movzx, 2026-11-15) C2's demanded-bits pass (1072C8AB) widens a 16-bit def to `mov r32, imm32` only when its dest is a
// variable, and constant propagation (10734D48) leaves the constant a variable only when a SECOND def reaches its
// return. invalidTrack is in eax, so that def was one of the eax call results: the original's invalidTrack shared its
// return with the FSpGetFInfo and OpenMovieFile failures, not with NewMovieFromFile's err (esi). Nesting those two
// calls in `if (err == noErr) { ... }` blocks that fall through to one final `return err;`, with `if (!track) err =
// invalidTrack; else { ...; return err; }`, gives the exact `mov eax, 0FFFFF827h; pop esi; add esp; ret` path and the
// rest of the body, but the shared return pulls esi's save to the entry (66 bytes; to just after FSpGetFInfo's test,
// 32 bytes, when only OpenMovieFile's failure shares it). Left: the early returns must share that return yet leave
// after the esi restore (f2598's sw_merge_restores condition). The `goto bail;` form and `if (track) {...}` first are
// no better.
// (fresh2, 2026-11-15) Checked against tonight's exact C2 rules. The invalidTrack path's own `pop esi; add esp; ret` is
// the late layout pass's `copy` of the function-ending block (#2602, loop 2: cost 20 at most, no call), in ours as in
// the original, so block layout isn't the gap. By #2612 the original's `mov eax, 0FFFFF827h` is the return value's copy
// into eax, taken by preference (no turn). So when registers were picked, invalidTrack was still a VARIABLE's value
// reaching its own return op: no fold by the global optimiser or copy propagation, and no second def merged into the
// web (sweep10's reading). By #2568, a constant returned directly costs 0 and is folded into `mov ax, imm16` before
// colouring. None of the forms listed below keeps it a variable on that path alone.
// (sweep10, 2026-11-15) The colour log builds err's ranges per def-use web: the FSpGetFInfo and OpenMovieFile early
// returns are webs of their own in eax, NewMovieFromFile's result and invalidMedia one web in esi (`mov esi,
// 0FFFFF828h`, a register variable's 32-bit def). The original's `mov eax, 0FFFFF827h; pop esi` is therefore a web
// holding invalidTrack coloured eax whose use is the return op (its 16-bit `mov ax, ax` vanishes), not a returned
// constant (`mov ax, imm16`). A separate OSErr result merged from both arms is such a web (the track arm becomes `mov
// eax, C`), but its copy from err is a 32-bit `mov eax, esi` where the original's last path is the return op's own `mov
// ax, si`, and NewMovieFromFile's failure no longer shares it (95-96 bytes, either arm order). So invalidTrack's web
// must reach a return op of its own with no second def, which the optimiser folds into `mov ax, imm` (free2): the
// constant isn't a colouring range either (`constant ... key=-2009 refs=0`: a returned constant costs 0).
// (asm2, 2026-11-15) A dead second def in the track arm (`err = invalidTrack;` then `if (bDebug) err = noErr;` or
// an empty `for (i = 0; i < 0; i++)` loop, then `return err;`) is folded before the return is coloured: still `mov ax`.
// (solo48, 2026-11-14) No DWARF: QuickTime is PC only, so libGTASA has no GetMovieMedia. The label is a placeholder, so
// the short return is ours, but CAudioFileQT::Initialise matches testing `ax` and the last path's `mov ax, si` is a
// 16-bit return. In scratch compiles a short constant reaches `mov eax, imm` only through a register variable (`mov
// esi` when err is merged, symptoms/2026-11-12-1823's local merged from several arms); returned directly, through a
// `static const OSErr`, or with the media test nested under `if (track)` (with either return), it is `mov ax`.
// (free2, 2026-11-13) Also no change: a `long` or initialised OSErr result set only on the missing-track path with
// `return err;` kept inside the else (cl propagates the single constant def), and `(OSErr)(long)invalidTrack`.
// (src9, 2026-11-13) A `long` (or `int`) result merged from both arms (`if (!track) result = invalidTrack; else
// {...; result = err;} return result;`) gives the original's `mov eax, 0xfffff827`, but the other arm then returns
// through `movsx eax, si` and NewMovieFromFile's early return no longer shares the final `mov ax, si` (0xf9 bytes). So
// the constant goes into eax as a 32-bit value when it's assigned to a variable, and as `mov ax` when it's returned
// directly. `return track ? err : invalidTrack;` after the block, `(int)invalidTrack`, the media store tested inside
// the assignment, and the whole function as nested `if (err == noErr)` blocks with one `return err` (59/60 lines off)
// were no closer.
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: code selection, no logged stage: only `mov
// ax` against `mov eax` for invalidTrack; the blocks log copies the return block the same way in both.
// (tiny6, 2026-11-12) Also no change: `long err` for the whole function (8 off), `track == NULL`, and an if/else for
// the media test (19 off).
// Also tried (tiny3, 2026-11-12): what gives `mov eax, 0xfffff827` is a returned variable merged from two arms
// (`if (!track) result = invalidTrack; else {...; result = err;} return result;`), but then the last return becomes
// `mov eax, esi` where the original has `mov ax, si` (8 off). Also no change: `OSErr err = noErr`, Track/Media
// locals declared at the top (Apple's sample style), a positive track test with the error last, `if (!track) err =
// invalidTrack; if (err != noErr) return err;`, and the success path nested under `if (err == noErr)`.
// Also tried (gp3b, 2026-11-12, batch variants): every gen.py generator (else wrap/unwrap, swaps, call brackets, 1-8
// valued-locals probes) and ten more return spellings (`return err = invalidTrack;`, -2009, -2009L, 0xFFFFF827,
// unsigned short/char casts, a block-scope OSErr or int local, `invalidTrack + (long)track`): all `mov ax`. `if
// (!track) err = invalidTrack; else {...} return err;` gives `mov esi, 0xfffff827; mov ax, si` (2 off): cl tail-
// duplicates the shared return but doesn't fold the constant into eax as the original does.
// 3 bytes off: the original returns invalidTrack with mov eax, cl with mov ax. Not a crack rewrite (cmpexe.py: both
// exes have it). Tried (2026-11-11): a cast, `err = invalidTrack; return err;`, a separate local, `track == NULL`, the
// track test turned round with one shared or two returns: still mov ax
// Also tried (p2c, 2026-11-12): a `long` local, `(long)`/`(int)` casts, `-2009L`, `invalidTrack + 0`, a ternary, and
// a shared `bail:` return (`err = invalidTrack; goto bail;`) or if/else forms that return err once: the goto keeps
// esi and returns through `mov ax, si` (63 bytes), the others are worse.
OSErr GetMovieMedia(char *pPath, Movie *outMovie, Media *outMedia)
{
    FSSpec file;
    FInfo info;
    short refNum;
    short resID;
    Movie movie = NULL;
    Boolean wasChanged;
    OSErr err;

    NativePathNameToFSSpec(pPath, &file, 0);
    err = FSpGetFInfo(&file, &info);
    if (err != noErr)
        return err;

    resID = 0;
    err = OpenMovieFile(&file, &refNum, 1);
    if (err != noErr)
        return err;
    err = NewMovieFromFile(&movie, refNum, &resID, NULL, 1, &wasChanged);
    CloseMovieFile(refNum);
    if (err != noErr)
        return err;

    Track track = GetMovieIndTrackType(movie, 1, 'soun', 1);
    if (!track)
        return invalidTrack;

    *outMedia = GetTrackMedia(track);
    if (!*outMedia)
        err = invalidMedia;
    *outMovie = movie;
    return err;
}
#endif

// the sound track's format, and its decompression atom if it has one
OSErr GetSoundDescription(Media media, Ptr *outAtom, tQTSoundInfo *outInfo)
{
    Handle extension;
    OSErr err;

    SoundDescriptionHandle desc = (SoundDescriptionHandle)NewHandle(0);
    GetMediaSampleDescription(media, 1, desc);
    err = GetMoviesError();
    if (err == noErr)
    {
        extension = NewHandle(0);
        if (GetSoundDescriptionExtension(desc, &extension, 'wave') == noErr)
        {
            long size = GetHandleSize(extension);
            HLock(extension);
            *outAtom = NewPtr(size);
            err = MemError();
            BlockMoveData(*extension, *outAtom, size);
            HUnlock(extension);
        }
        else
            err = noErr;

        outInfo->format = (*desc)->dataFormat;
        outInfo->numChannels = (*desc)->numChannels;
        outInfo->sampleSize = (*desc)->sampleSize;
        outInfo->sampleRate = (*desc)->sampleRate;
        outInfo->compressionID = (*desc)->compressionID;
    }

    if (extension)
        DisposeHandle(extension);
    if (desc)
        DisposeHandle((Handle)desc);
    return err;
}

// the sound converter's callback: the next samples of the sound track
Boolean FillBufferDataProc(SoundComponentData **outData, void *inRefCon)
{
    tQTFillBufferData *pFillData = (tQTFillBufferData *)inRefCon;

    if (pFillData->getMediaAtThisTime >= pFillData->sourceDuration)
    {
        pFillData->isThereMoreSource = false;
        pFillData->compData.desc.buffer = NULL;
        pFillData->compData.desc.sampleCount = 0;
        pFillData->compData.bufferSize = 0;
        pFillData->compData.commonFrameSize = 0;
    }

    if (pFillData->isThereMoreSource)
    {
        long sourceBytesReturned;
        long numberOfSamples;
        TimeValue sourceReturnedTime;
        TimeValue durationPerSample;

        OSErr err = GetMediaSample(pFillData->sourceMedia, pFillData->hSource, pFillData->maxBufferSize,
                                   &sourceBytesReturned, pFillData->getMediaAtThisTime, &sourceReturnedTime,
                                   &durationPerSample, NULL, NULL, 0, &numberOfSamples, NULL);
        if (err != noErr || sourceBytesReturned == 0)
        {
            pFillData->isThereMoreSource = false;
            pFillData->compData.desc.buffer = NULL;
            pFillData->compData.desc.sampleCount = 0;
            pFillData->compData.bufferSize = 0;
            pFillData->compData.commonFrameSize = 0;
        }

        pFillData->getMediaAtThisTime = sourceReturnedTime + durationPerSample * numberOfSamples;
        pFillData->compData.desc.sampleCount = durationPerSample * numberOfSamples;
        pFillData->compData.bufferSize = sourceBytesReturned;
        if (pFillData->isSourceVBR)
            pFillData->compData.commonFrameSize = sourceBytesReturned / numberOfSamples;
    }

    *outData = &pFillData->compData.desc;
    return pFillData->isThereMoreSource;
}

bool loadQuickTime()
{
    return StartQuickTime() == noErr;
}

bool CAudioFileQT::Initialise()
{
    tQTSoundInfo info;
    Ptr pAtom = NULL;

    if (GetMovieMedia(m_pPath, &m_Movie, &m_Media) != noErr)
        return false;
    if (GetSoundDescription(m_Media, &pAtom, &info) != noErr)
        return false;

    m_InputFormat.flags = 0;
    m_InputFormat.format = info.format;
    m_InputFormat.numChannels = info.numChannels;
    m_InputFormat.sampleSize = info.sampleSize;
    m_InputFormat.sampleRate = info.sampleRate;
    m_InputFormat.sampleCount = 0;
    m_InputFormat.buffer = NULL;
    m_InputFormat.reserved = 0;

    m_OutputFormat.flags = 0;
    m_OutputFormat.format = 'NONE';
    m_OutputFormat.numChannels = 2;
    m_OutputFormat.sampleSize = 16;
    m_OutputFormat.sampleRate = 44100 << 16;
    m_OutputFormat.sampleCount = 0;
    m_OutputFormat.buffer = NULL;
    m_OutputFormat.reserved = 0;

    m_FillData.isSourceVBR = info.compressionID == variableCompression;

    if (SoundConverterOpen(&m_InputFormat, &m_OutputFormat, &m_SoundConverter) != noErr)
        return false;

    SoundConverterSetInfo(m_SoundConverter, 'cvbr', (void *)true);
    OSErr err = SoundConverterSetInfo(m_SoundConverter, 'wave', pAtom);
    if (pAtom)
        DisposePtr(pAtom);
    if (err != siUnknownInfoType && err != noErr)
        return false;

    if (SoundConverterBeginConversion(m_SoundConverter) != noErr)
        return false;

    m_FillData.sourceMedia = m_Media;
    m_FillData.getMediaAtThisTime = 0;
    m_FillData.sourceDuration = GetMediaDuration(m_Media);
    m_FillData.isThereMoreSource = true;
    m_FillData.maxBufferSize = 0x10000;
    m_FillData.hSource = NewHandle(m_FillData.maxBufferSize);
    if (MemError() != noErr)
        return false;
    MoveHHi(m_FillData.hSource);
    HLock(m_FillData.hSource);

    m_FillData.compData.desc = m_InputFormat;
    m_FillData.compData.desc.buffer = (unsigned char *)*m_FillData.hSource;
    m_FillData.compData.desc.flags = 0x4000;  // kExtendedSoundData
    m_FillData.compData.recordSize = sizeof(ExtendedSoundComponentData);
    // kExtendedSoundSampleCountNotValid | kExtendedSoundBufferSizeValid, and kExtendedSoundCommonFrameSizeValid
    m_FillData.compData.extendedFlags = 3;
    if (m_FillData.isSourceVBR)
        m_FillData.compData.extendedFlags |= 8;
    m_FillData.compData.bufferSize = 0;

    m_FillBufferUPP = FillBufferDataProc;
    m_nSampleRate = 44100;
    m_fSamplesPerMs = 44.1f;
    m_nLengthMs = m_FillData.sourceDuration * (1.0f / 44.1f);

    m_bInitialised = true;
    if (GetStreamLengthMs() < 7000)
        m_bInitialised = false;
    return m_bInitialised;
}
