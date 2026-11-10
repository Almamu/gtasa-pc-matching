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
    tTrackHeader *sub_4e0a70(unsigned int TrackID);
    bool isCurrentAudioStreamAvailable();
    bool Initialise();
    CAEDataStream *GetDataStream(unsigned int TrackID);

private:
    bool LoadStreamPackTable();
    bool LoadTrackLookupTable();
};
