#include "AEMP3BankLoader.h"
#include "../Core/FileMgr.h"
#include "../RwStuff/MemoryMgr.h"
#include "AEDataStream.h"
// not in Android's, but the original's file works out Camera.h's and handlingMgr.h's constants at startup (84c600-84c6a0,
// #383): their 0.005, 3.6 and 50 at 85f178 come right before this file's strings, after AEBankLoader.cpp's
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"

char *getDvdGamePath();

Bool8 CAEMP3BankLoader::IsSoundBankLoaded(UInt16 BankID, Int16 BankSlotID)
{
    if (!m_bInitialised)
        return false;

    return m_pBankSlotData[BankSlotID].Bank == BankID;
}

bool CAEMP3BankLoader::GetSoundBankLoadingStatus(UInt16 BankID, Int16 BankSlotID)
{
    if (!m_bInitialised)
        return false;

    return IsSoundBankLoaded(BankID, BankSlotID);
}

void *CAEMP3BankLoader::GetSoundBuffer(UInt16 SoundID, Int16 BankSlotID, UInt32 *pNumBytes, UInt16 *pFrequency)
{
    if (!m_bInitialised)
        return NULL;

    short Bank = m_pBankSlotData[BankSlotID].Bank;

    if (Bank == -1 ||
        (m_pBankSlotData[BankSlotID].NumSounds != -1 && m_pBankSlotData[BankSlotID].NumSounds <= SoundID) ||
        (m_pBankSlotData[BankSlotID].NumSounds == -1 && field_66c[BankSlotID] != SoundID))
        return NULL;

    if ((SoundID < SFX_BANK_MAX_SOUNDS && m_pBankSlotData[BankSlotID].NumSounds == -1) ||
        SoundID < m_pBankSlotData[BankSlotID].NumSounds - 1)
        *pNumBytes = m_pBankSlotData[BankSlotID].Sounds[(SoundID + 1) % SFX_BANK_MAX_SOUNDS].BankOffset -
                     m_pBankSlotData[BankSlotID].Sounds[SoundID].BankOffset;
    else
        *pNumBytes = m_pBankLookupData[m_pBankSlotData[BankSlotID].Bank].NumBytes -
                     m_pBankSlotData[BankSlotID].Sounds[SoundID].BankOffset;

    *pFrequency = m_pBankSlotData[BankSlotID].Sounds[SoundID].Frequency;

    return m_pBankSlotData[BankSlotID].Sounds[SoundID].BankOffset + m_pBankSlotData[BankSlotID].SRAMAddress + field_1c;
}

int CAEMP3BankLoader::GetLoopOffset(UInt16 SoundID, Int16 BankSlotID)
{
    if (!m_bInitialised)
        return -1;

    return m_pBankSlotData[BankSlotID].Sounds[SoundID].LoopStartOffset;
}

Bool8 CAEMP3BankLoader::IsSoundLoaded(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID)
{
    if (m_bInitialised && m_pBankSlotData[BankSlotID].Bank == BankID && field_66c[BankSlotID] == SoundID)
        return true;

    return false;
}

UInt8 CAEMP3BankLoader::GetSoundLoadingStatus(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID)
{
    if (IsSoundLoaded(BankID, SoundID, BankSlotID))
        return 1;

    return 0;
}

void CAEMP3BankLoader::LoadSoundBank(UInt16 BankID, Int16 BankSlotID)
{
    if (!m_bInitialised)
        return;

    if (BankID > m_nBankCount || BankSlotID < 0 || BankSlotID > m_nBankSlotCount)
        return;

    if (IsSoundBankLoaded(BankID, BankSlotID))
        return;

    for (int i = 0; i < 50; i++)
    {
        if (field_24[i].Bank == BankID && field_24[i].BankSlot == BankSlotID)
            return;
    }

    tBankLookup *pLookup = GetBankLookup(BankID);

    field_24[field_668].Bank = BankID;
    field_24[field_668].BankSlot = BankSlotID;
    field_24[field_668].Sound = -1;
    field_24[field_668].pBankSlot = &m_pBankSlotData[BankSlotID];
    field_24[field_668].PackFile = pLookup->PackFile;
    field_24[field_668].Offset = pLookup->FileOffset;
    field_24[field_668].NumBytes = pLookup->NumBytes;
    field_24[field_668].Status = 1;
    field_666++;
    field_668 = (field_668 + 1) % 50;
}

void CAEMP3BankLoader::LoadSound(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID)
{
    if (!m_bInitialised)
        return;

    if (SoundID >= SFX_BANK_MAX_SOUNDS || BankID > m_nBankCount || BankSlotID < 0 || BankSlotID > m_nBankSlotCount)
        return;

    if (IsSoundLoaded(BankID, SoundID, BankSlotID))
        return;

    for (int i = 0; i < 50; i++)
    {
        if (field_24[i].Sound == SoundID && field_24[i].Bank == BankID && field_24[i].BankSlot == BankSlotID)
            return;
    }

    tBankLookup *pLookup = GetBankLookup(BankID);

    field_24[field_668].Bank = BankID;
    field_24[field_668].BankSlot = BankSlotID;
    field_24[field_668].Sound = SoundID;
    field_24[field_668].pBankSlot = &m_pBankSlotData[BankSlotID];
    field_24[field_668].PackFile = pLookup->PackFile;
    field_24[field_668].Offset = pLookup->FileOffset;
    field_24[field_668].Status = 1;
    field_666++;
    field_668 = (field_668 + 1) % 50;
}

CAETrackLoader::CAETrackLoader()
    : m_bInitialised(false),
      m_pDvdGamePath(NULL)
{
}

CAETrackLoader::~CAETrackLoader()
{
    if (m_bInitialised)
    {
        CMemoryMgr::Free(m_pTrackLookupTable);
        CMemoryMgr::Free(m_pStreamPackTable);
    }

    if (m_pDvdGamePath)
        delete[] m_pDvdGamePath;
}

bool CAETrackLoader::LoadStreamPackTable()
{
    DWORD dwSize;
    HANDLE file = CreateFileA("AUDIO\\CONFIG\\STRMPAKS.DAT", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

    if (file == INVALID_HANDLE_VALUE)
        return false;

    dwSize = GetFileSize(file, NULL);

    m_pStreamPackTable = (tStreamPackFile *)CMemoryMgr::Malloc(dwSize, 0);

    ReadFile(file, m_pStreamPackTable, dwSize, &dwSize, NULL);

    CloseHandle(file);

    m_numPacks = dwSize / sizeof(tStreamPackFile);

    return true;
}

bool CAETrackLoader::LoadTrackLookupTable()
{
    DWORD dwRead;
    HANDLE file = CreateFileA("AUDIO\\CONFIG\\TRAKLKUP.DAT", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

    if (file == INVALID_HANDLE_VALUE)
        return false;

    DWORD dwSize = GetFileSize(file, NULL);

    m_pTrackLookupTable = (tTrackLookup *)CMemoryMgr::Malloc(dwSize, 0);

    ReadFile(file, m_pTrackLookupTable, dwSize, &dwRead, NULL);

    m_numTracks = dwSize / sizeof(tTrackLookup);

    CloseHandle(file);

    return true;
}

tTrackHeader *CAETrackLoader::ReadTrackHeader(unsigned int TrackID)
{
    char *fileName;

    if (TrackID > m_numTracks)
        return NULL;

    if (m_pTrackLookupTable[TrackID].PackFile > m_numPacks)
        return NULL;

    int size;

    if (m_bStreamsOnDvd)
        size = lstrlenA(m_pStreamPackTable[m_pTrackLookupTable[TrackID].PackFile].BaseFilename) +
               lstrlenA(m_pDvdGamePath) + 21;
    else
        size = lstrlenA(m_pStreamPackTable[m_pTrackLookupTable[TrackID].PackFile].BaseFilename) + 21;

    fileName = new char[size];

    if (m_bStreamsOnDvd)
    {
        lstrcpyA(fileName, m_pDvdGamePath);
        lstrcatA(fileName, "AUDIO\\STREAMS\\");
    }
    else
        lstrcpyA(fileName, "AUDIO\\STREAMS\\");

    lstrcatA(fileName, m_pStreamPackTable[m_pTrackLookupTable[TrackID].PackFile].BaseFilename);

    tTrackHeader *header = new tTrackHeader;

    CAEDataStream *stream = new CAEDataStream(TrackID, fileName, m_pTrackLookupTable[TrackID].FileOffset,
                                              m_pTrackLookupTable[TrackID].NumBytes, true);

    stream->Initialise();
    stream->FillBuffer(header, sizeof(tTrackHeader));

    if (stream)
        delete stream;

    return header;
}

bool CAETrackLoader::isCurrentAudioStreamAvailable()
{
    char fileName[MAX_PATH];

    m_pDvdGamePath = getDvdGamePath();

    if (m_pDvdGamePath)
    {
        lstrcpyA(fileName, m_pDvdGamePath);
        lstrcatA(fileName, "AUDIO\\STREAMS\\");
        lstrcatA(fileName, m_pStreamPackTable->BaseFilename);

        int32 hFile = CFileMgr::OpenFile(fileName, "r");

        if (hFile > 0)
        {
            m_bStreamsOnDvd = true;
            CFileMgr::CloseFile(hFile);
        }
        else
            m_bStreamsOnDvd = false;
    }
    else
        m_bStreamsOnDvd = false;

    return m_bStreamsOnDvd;
}

bool CAETrackLoader::Initialise()
{
    if (!LoadStreamPackTable())
        return false;

    if (!LoadTrackLookupTable())
        return false;

    m_bStreamsOnDvd = false;

    char *fileName = new char[lstrlenA(m_pStreamPackTable->BaseFilename) + 47];

    lstrcpyA(fileName, "AUDIO\\STREAMS\\");
    lstrcatA(fileName, m_pStreamPackTable->BaseFilename);

    int32 hFile = CFileMgr::OpenFile(fileName, "r");

    bool bFound = false;

    if (hFile > 0)
    {
        m_bStreamsOnDvd = false;
        CFileMgr::CloseFile(hFile);
        bFound = true;
    }
    else
    {
        m_pDvdGamePath = getDvdGamePath();

        if (m_pDvdGamePath)
        {
            lstrcpyA(fileName, m_pDvdGamePath);
            lstrcatA(fileName, "AUDIO\\STREAMS\\");
            lstrcatA(fileName, m_pStreamPackTable->BaseFilename);

            hFile = CFileMgr::OpenFile(fileName, "r");

            if (hFile > 0)
            {
                m_bStreamsOnDvd = true;
                CFileMgr::CloseFile(hFile);
                bFound = true;
            }
        }
    }

    if (bFound)
    {
        delete[] fileName;

        m_bInitialised = true;

        return true;
    }

    delete[] fileName;

    return false;
}

CAEDataStream *CAETrackLoader::GetDataStream(unsigned int TrackID)
{
    char *fileName;

    if (TrackID >= m_numTracks)
        return NULL;

    if (m_pTrackLookupTable[TrackID].PackFile > m_numPacks)
        return NULL;

    unsigned int size;

    if (m_bStreamsOnDvd)
        size = lstrlenA(m_pStreamPackTable[m_pTrackLookupTable[TrackID].PackFile].BaseFilename) +
               lstrlenA(m_pDvdGamePath) + 21;
    else
        size = lstrlenA(m_pStreamPackTable[m_pTrackLookupTable[TrackID].PackFile].BaseFilename) + 21;

    fileName = new char[size];

    if (m_bStreamsOnDvd)
    {
        lstrcpyA(fileName, m_pDvdGamePath);
        lstrcatA(fileName, "AUDIO\\STREAMS\\");
    }
    else
        lstrcpyA(fileName, "AUDIO\\STREAMS\\");

    lstrcatA(fileName, m_pStreamPackTable[m_pTrackLookupTable[TrackID].PackFile].BaseFilename);

    CAEDataStream *stream =
        new CAEDataStream(TrackID, fileName, m_pTrackLookupTable[TrackID].FileOffset + sizeof(tTrackHeader),
                          m_pTrackLookupTable[TrackID].NumBytes, true);

    CFileMgr::SetDir("");

    if (!stream->Initialise())
    {
        if (stream)
            delete stream;

        stream = NULL;
    }

    return stream;
}
