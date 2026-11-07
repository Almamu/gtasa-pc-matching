// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include <windows.h>

// PC's slot strings are a byte a character, not GxtChar: ms_SlotSaveDate's rows are 70 bytes apart (imul 46h), and
// the 560 bytes of it and 2080 of ms_SlotFileName hold 8 slots, not Android's 9
char *GetSavedGameDateAndTime(int SlotNumber);

class CGenericGameStorage
{
public:
    static bool GenericSave(int SlotNum);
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
