// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include <stddef.h>

// PC's text is a byte a character: the labels of the functions here take char * (Pc) where Android's take GxtChar *
class CKeyEntry
{
public:
    char *pData;
    UInt32 TextHashKey;
};

class CKeyArray
{
public:
    CKeyEntry *pBuffer;
    UInt32 Count;

    CKeyArray()
    {
        pBuffer = NULL;
        Count = 0;
    }
    ~CKeyArray() { Unload(); }
    bool8 Load(const UInt32 Bytes, s_native FileId, UInt32 *pNumCharsRead, bool8 LoadFromMemoryCard);
    void Unload();
    void Update(char *pDataBuffer);
    char *Search(const Char *pSearchKey, Bool8 *bFoundTheText);
    CKeyEntry *BinarySearch(const UInt32 hash_key, CKeyEntry *pBuffer, Int16 StartIndex, Int16 EndIndex);
};

class CData
{
public:
    char *pBuffer;
    Int32 Count;

    CData()
    {
        pBuffer = NULL;
        Count = 0;
    }
    ~CData() { Unload(); }
    bool8 Load(const UInt32 Bytes, s_native FileId, UInt32 *pNumCharsRead, bool8 LoadFromMemoryCard);
    void Unload();
};

struct MissionTextOffset
{
    char KeyStem[8];
    UInt32 Offset;
};

struct ChunkHeader
{
    char Type[4];
    UInt32 Size;
};

class CMissionTextOffsets
{
public:
    MissionTextOffset OffsetEntries[200];
    UInt16 NumberOfEntries;

    CMissionTextOffsets() { NumberOfEntries = 0; }
    void Load(const UInt32 Bytes, s_native FileId, UInt32 *pNumCharsRead, int32 ActualFileSize);
};

class CText
{
    CKeyArray KeyArray;
    CData Data;
    CKeyArray MissionTextKeyArray;
    CData MissionTextData;
    UInt8 LanguageCode;
    Bool8 bUsesMultipleTextChunks;
    Bool8 bTextIsLoaded;
    Bool8 bMissionTextIsLoaded;
    Char LoadedMissionTextName[8];
    Char LoadedCDErrorText[255];
    CMissionTextOffsets MissionTextOffsets;

    char GetUpperCase(const char C);
    // libGTASA's DWARF declares ChunkLoad, ReloadMissionText and IsJapanese (text.h:137, 148, 153), as Android's text.h
    // does, and no unit of libGTASA defines them; they pay for the count-fragile units' header moves (#3499)
    void ChunkLoad(Char *, UInt32);

public:
    CText();
    ~CText();
    void GetNameOfLoadedMissionText(char *pStringToFill);
    bool8 ReadChunkHeader(ChunkHeader *pHead, s_native FileId, UInt32 *pNumCharsRead, bool8 LoadFromMemoryCard);
    void Load(bool8 bKeepMissionText);
    void LoadMissionPackText();
    void ReloadMissionText(Int16);
    void LoadMissionText(char *pMissionTextStem);
    void Unload(bool8 bKeepMissionText);
    char *Get(const char *Ident);
    Bool8 IsJapanese();
    bool8 IsBasicTextLoaded() { return bTextIsLoaded; }
    char *GetLoadedCDErrorText() { return LoadedCDErrorText; }
};

// defined in text.cpp
extern CText TheText;
extern "C" char GxtErrorString[25];
char *GxtCharToAscii(char *pInString, UInt8 amount_to_shift);
extern "C" char gGxtString[550];
extern "C" char gGxtString2[550];
char *GxtCharToAsciiForSaveLoad(char *pInString);
void TextCopy(char *pOutStr, const char *pInStr);
