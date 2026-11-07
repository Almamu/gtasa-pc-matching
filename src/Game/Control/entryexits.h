// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Rect.h"

class CEntryExit
{
public:
    char cTitle[8];
    CRect rect;
    float pz;
    float prot;
    float spawnx;
    float spawny;
    float spawnz;
    float spawnrot;
    uint16 flags;
    uint8 areacode;
    uint8 extracol;
    uint8 openTime;
    uint8 shutTime;
    int8 NumRandomPedsToCreate;
    CEntryExit *pLink;
};

class CEntryExitManager
{
public:
    static bool Save();
    static bool Load();
};
