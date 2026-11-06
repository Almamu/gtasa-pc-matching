// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

// PC's slot strings are a byte a character, not GxtChar: ms_SlotSaveDate's rows are 70 bytes apart (imul 46h), and
// the 560 bytes of it and 2080 of ms_SlotFileName hold 8 slots, not Android's 9
char *GetSavedGameDateAndTime(int SlotNumber);

class CGenericGameStorage
{
public:
    static bool RestoreForStartLoad();
    static void InitNewSettingsAfterLoad();
    static void DoGameSpecificStuffBeforeSave();
    static void InitRadioStationPositionList();
    static UInt32 GetSavedRadioStationPosition(Int32 i);

private:
    // not in the DWARF (friends never are): these read the private statics
    friend char *GetSavedGameDateAndTime(int SlotNumber);
    static char ms_SlotSaveDate[8][70];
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
