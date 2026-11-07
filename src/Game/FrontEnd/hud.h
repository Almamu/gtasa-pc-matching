// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CSprite2d;

class CHud
{
public:
    static void SetHelpMessage(const char *pString, bool bQuick, bool bPermanent, bool bBrief);
    static void GetRidOfAllHudMessages(bool8 bIgnoreMissionTitle);
    static void SetMessage(char *pMessage);
    static void SetBigMessage(char *pMessage, UInt16 Row);
    static void SetZoneName(char *pName, bool8 bQuick);

    static void Initialise();
    static void ReInitialise();

    static char m_BigMessage[7][128];
    static CSprite2d Sprites[6];
};
