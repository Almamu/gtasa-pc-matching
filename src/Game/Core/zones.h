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

// 0x20 bytes: CGangWars::AddKillToProvocation reads ZoneInfoIndex from NavigationZoneArray at that stride
class CZone
{
public:
    UInt64 InfoLabel;
    UInt64 TextLabel;
    Int16 x1;
    Int16 y1;
    Int16 z1;
    Int16 x2;
    Int16 y2;
    Int16 z2;
    UInt16 ZoneInfoIndex;
    UInt8 ZoneType;
    UInt8 Level;
};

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
    static CZone NavigationZoneArray[380];
    static CZoneInfo ZoneInfoArray[380];
    static UInt16 TotalNumberOfZoneInfos;
    static eLevelName GetLevelFromPosition(const CVector *pPoint);
    static CZoneInfo *GetZoneInfo(const CVector *pPoint, CZone **ppZoneReturn);
    static void FillZonesWithGangColours(bool bClear);
};
