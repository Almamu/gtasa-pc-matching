// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../Weapons/WeaponInfo.h"

class CPickups
{
public:
    static Int32 GenerateNewOne(CVector Coors, UInt32 ModelIndex, UInt8 Type, UInt32 ArgMonetaryValue, UInt32 ArgMoneyPerDay,
                                bool bPingOutOfPlayer, char *pString);
    static Int32 GenerateNewOne_WeaponType(CVector Coors, eWeaponType WeaponType, UInt8 Type, UInt32 Value,
                                           bool bPingOutOfPlayer, char *pString);
    static void RemovePickUpsInArea(float MinX, float MaxX, float MinY, float MaxY, float MinZ, float MaxZ);
    static void RemovePickupObjects();
    static void PassTime(UInt32 Time);
};
