// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CMessages
{
public:
    static void ClearAllMessagesDisplayedByGame(bool8 bIgnoreMissionTitle);
    static UInt16 GetGxtStringLength(char *pString);
    static void InsertPlayerControlKeysInString(char *pString);
    static void AddMessage(GxtChar *pText, UInt32 Duration, UInt16 Colour, bool bAddToPrevBriefs);
    // PC's strings are char * (the label's Pc), where Android's are GxtChar *
    static void InsertNumberInString(char *pOriginalString, Int32 NumberToInsert, Int32 NumberToInsert2,
                                     Int32 NumberToInsert3, Int32 NumberToInsert4, Int32 NumberToInsert5,
                                     Int32 NumberToInsert6, char *pNewString);
};
