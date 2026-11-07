// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Game.h"

class CVector;
class CZone;

// 0x11 bytes: CPopCycle::UpdateDealerStrengths walks ZoneInfoArray in that stride
class CZoneInfo
{
public:
    UInt8 aGangStrengths[10];
    UInt8 DealerStrength;
    UInt8 RadarRed;
    UInt8 RadarGreen;
    UInt8 RadarBlue;
    UInt8 RadarAlpha;
    UInt8 ZonePopulationType : 5;
    UInt8 RadarMode : 2;
    UInt8 bNoCops : 1;
    UInt8 ZonePopulationRace : 4;
};

class CTheZones
{
public:
    static CZoneInfo ZoneInfoArray[380];
    static UInt16 TotalNumberOfZoneInfos;
    static eLevelName GetLevelFromPosition(const CVector *pPoint);
    static CZoneInfo *GetZoneInfo(const CVector *pPoint, CZone **ppZoneReturn);
};
