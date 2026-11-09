// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include <windows.h>

// PC's slot strings are a byte a character, not GxtChar: ms_SlotSaveDate's rows are 70 bytes apart (imul 46h), and
// the 560 bytes of it and 2080 of ms_SlotFileName hold 8 slots, not Android's 9
char *GetSavedGameDateAndTime(int SlotNumber);

// the work buffer's size: a save is written and read in pieces this big. PC's is 0xc800 (51200), Android's 65000.
// Name ours, as Android's, not the original's (unconfirmed)
#define SAVE_WORK_BUFFER_SIZE 0xc800

class CGenericGameStorage
{
public:
    // PC's has no BLOCK_POSTEFFECTS: ReportError's and the loops' tables stop at BLOCK_USER_3DMARKERS (27)
    enum eBlocks
    {
        BLOCK_SIMPLE_VARIABLES,
        BLOCK_SCRIPTS,
        BLOCK_POOLS,
        BLOCK_GARAGES,
        BLOCK_GAMELOGIC,
        BLOCK_PATHS,
        BLOCK_PICKUPS,
        BLOCK_PHONEINFO,
        BLOCK_RESTART,
        BLOCK_RADAR,
        BLOCK_ZONES,
        BLOCK_GANGS,
        BLOCK_CARGENERATORS,
        BLOCK_PEDGENERATORS,
        BLOCK_AUDIOSCRIPTOBJECT,
        BLOCK_PLAYERINFO,
        BLOCK_STATS,
        BLOCK_SETPIECES,
        BLOCK_STREAMING,
        BLOCK_PEDTYPE,
        BLOCK_TAGS,
        BLOCK_IPLS,
        BLOCK_SHOPPING,
        BLOCK_GANGWARS,
        BLOCK_STUNTJUMPS,
        BLOCK_ENTRYEXIT,
        BLOCK_RADIO,
        BLOCK_USER_3DMARKERS,
        BLOCK_NUMBLOCKS,
    };
    enum eSaveLoadError
    {
        SLERROR_SAVE,
        SLERROR_LOAD,
        SLERROR_SYNC,
    };
    static bool GenericSave(int SlotNum);
    static bool GenericLoad(bool &bWrongVersion);
    // PC's takes only the slot (CMenuManager::ProcessFileActions pushes one argument)
    static bool CheckSlotDataValid(int SlotNumber);
    static void DoGameSpecificStuffAfterSucessLoad();
    static uint32 GetCurrentVersionNumber();
    // PC's callers call it directly (Android's wraps _SaveDataToWorkBuffer in a template that copies the data); the
    // name is the asm's
    static bool SaveDataToWorkBuffer(void *pData, int32 SizeOfData);
    template <typename T>
    static bool LoadDataFromWorkBuffer(T *pData, int32 size)
    {
        return _LoadDataFromWorkBuffer(pData, size);
    }
    static bool CheckDataNotCorrupt(int SlotNumber, char *FileName);
    static char *GetNameOfSavedGame(int SlotNumber);
    // inline (GenericGameStorage.h:140). PC's returns a reference: PCSave.cpp's out-of-line copy (619020) returns
    // &ms_Slots[i], where a copy of Android's would load it
    static int32 &GetSlot(int32 i) { return ms_Slots[i]; }
    // inline (GenericGameStorage.h:203)
    static char *GetSlotFileNamePC(int slotNum) { return ms_SlotFileName[slotNum]; }
    static bool RestoreForStartLoad();
    static void InitNewSettingsAfterLoad();
    static void DoGameSpecificStuffBeforeSave();
    static void MakeValidSaveName(int SlotNumber);
    static void InitRadioStationPositionList();
    static UInt32 GetSavedRadioStationPosition(Int32 i);

private:
    // not in the DWARF (friends never are): these read the private statics
    friend char *GetSavedGameDateAndTime(int SlotNumber);
    friend class C_PcSave;
    static UInt32 ms_CheckSum;
    static char ms_LoadFileName[260];
    static char ms_LoadFileNameWithPath[260];
    static char ms_ValidSaveName[260];
    static char ms_SaveFileNameJustSaved[260];
    static char ms_BlockTagName[6];
    // PC has no EndianBuffer: Android's _ms_WorkBuffer is this, under the asm's name
    static uint8 *ms_WorkBuffer;
    static uint32 ms_WorkBufferPos;
    static uint32 ms_WorkBufferSize;
    static int32 ms_FileHandle;
    static UInt32 ms_FilePos;
    static UInt32 ms_FileSize;
    static bool ms_bFailed;
    static bool ms_bLoading;
    static bool OpenFileForReading(char *FileName, UInt32 SlotNumber);
    static bool OpenFileForWriting();
    static bool CloseFile();
    static bool SaveWorkBuffer(bool bWithChecksum);
    static bool LoadWorkBuffer();
    static void ReportError(CGenericGameStorage::eBlocks block, CGenericGameStorage::eSaveLoadError error);
    static bool _LoadDataFromWorkBuffer(void *pData, int32 SizeOfData);
    static int32 ms_Slots[8];
    static char ms_SlotFileName[8][260];
    static char ms_SlotSaveDate[8][70];
};

// ms_Slots' states (anonymous in the DWARF, GenericGameStorage.h:263)
enum
{
    SLOT_FILLED,
    SLOT_FREE,
    SLOT_CORRUPTED,
    SLOT_DATA_OLD,
};

// PC's is 0x138 bytes (C_PcSave::PopulateSlotInfo reads that much), with a SYSTEMTIME at 0x11e that Android's hasn't
class CSimpleVariablesSaveStructure
{
public:
    uint32 m_VersionNumber;
    char m_MissionName[100];  // a byte a character, as the 26-byte strncmp reads it; the size is Android's, unconfirmed here
    char pad68[0xb6];
    SYSTEMTIME unk11E;
    char pad12E[0xa];
    void Construct();
    void Extract(uint32 &versionNum);
};

class CDate
{
public:
    UInt32 Sec;
    UInt32 Min;
    UInt32 Hour;
    UInt32 Day;
    UInt32 Month;
    UInt32 Year;
    CDate();
    // PC's fields are unsigned bytes (movzx), where Android's ARM char is unsigned anyway
    void PopulateDateFields(const UInt8 &SecPara, const UInt8 &MinPara, const UInt8 &HourPara, const UInt8 &DayPara,
                            const UInt8 &MonthPara, const short YearPara);
    bool operator<(const CDate &RhsDate) const;
    bool operator>(const CDate &RhsDate) const;
    bool operator==(const CDate &RhsDate) const;
};
