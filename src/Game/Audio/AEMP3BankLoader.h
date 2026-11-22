#pragma once

#include "AEBankLoader.h"
#include "IOPAudioRPC.h"
#include "../Core/dma.h"

class CAEDataStream;

typedef struct
{
    char BaseFilename[9];
    unsigned int FileLSN;
} tStreamPackFile;

typedef struct
{
    unsigned char PackFile;
    unsigned int FileOffset;
    unsigned int NumBytes;
} tTrackLookup;

typedef struct
{
    unsigned int NumBytes;
    unsigned short Frequency;
    short Headroom;
} tStream;

struct tTrackHeader
{
    tBeatInfoBeat BeatInfoList[1000];
    tStream Streams[8];
    short NumStreams;
};

// This build keeps its banks in one block of memory and has no virtual functions, so this is Android's name for what
// shares CAEBankLoader's members.
class CAEMP3BankLoader : public CAEBankLoader
{
public:
    CAEMP3BankLoader();  // 4dfb10: m_bInitialised and field_66a, as Android's CAEBankLoader's sets the first
    // declared as Android's is (virtual there, and this build has no vtable), and like the constructor not defined here:
    // the original has one destructor, 4dfb20, in AEPCBankLoader.cpp's run, which CAEAudioHardware::Terminate calls.
    // Implicit, it was an inline copy of AEAudioHardwarePC.cpp's (#3751)
    ~CAEMP3BankLoader();
    Bool8 IsSoundBankLoaded(UInt16 BankID, Int16 BankSlotID);
    bool GetSoundBankLoadingStatus(UInt16 BankID, Int16 BankSlotID);
    void *GetSoundBuffer(UInt16 SoundID, Int16 BankSlotID, UInt32 *pNumBytes, UInt16 *pFrequency);
    int GetLoopOffset(UInt16 SoundID, Int16 BankSlotID);
    Bool8 IsSoundLoaded(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID);
    UInt8 GetSoundLoadingStatus(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID);
    void LoadSoundBank(UInt16 BankID, Int16 BankSlotID);
    void LoadSound(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID);
};

// Android's CAEMP3TrackLoader, without its ZIP files and with what lets the game play its streams from the disc
class CAETrackLoader
{
    bool m_bInitialised;
    unsigned int m_numTracks;
    unsigned int m_numPacks;
    tTrackLookup *m_pTrackLookupTable;
    tStreamPackFile *m_pStreamPackTable;
    bool m_bStreamsOnDvd;
    char *m_pDvdGamePath;

    friend class CAEAudioHardware;

public:
    CAETrackLoader();
    ~CAETrackLoader();
    // real name unknown: named from what it does: reads a track's tTrackHeader from its stream pack (was sub_4e0a70)
    tTrackHeader *ReadTrackHeader(unsigned int TrackID);
    bool isCurrentAudioStreamAvailable();
    bool Initialise();
    CAEDataStream *GetDataStream(unsigned int TrackID);
    // the copies at 4d8380 and 4d8390, which CAEAudioHardware's IsStreamingFromDVD and GetDVDDriveLetter call; PC
    // only, and nothing names them, so the names follow #3299's rule and need no tag (#2977)
    // real name unknown: named after CAEAudioHardware::IsStreamingFromDVD, which returns it (was sub_4D8380)
    bool IsStreamingFromDVD() { return m_bStreamsOnDvd; }
    // real name unknown: named after CAEAudioHardware::GetDVDDriveLetter, which returns it (was sub_4D8390)
    char GetDVDDriveLetter() { return m_pDvdGamePath[0]; }

private:
    bool LoadStreamPackTable();
    bool LoadTrackLookupTable();
};
