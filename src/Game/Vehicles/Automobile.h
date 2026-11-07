// Partial: declarations are added as decompiled units need them.
#pragma once

#include "DamageMgr.h"
#include "Vehicle.h"
#include "door.h"

// 0x988 bytes: what CRemote::GivePlayerRemoteControlledCar's new CAutomobile asks for
class CAutomobile : public CVehicle
{
public:
    struct CAutomobileFlags
    {
        UInt8 bTaxiLight : 1;
        UInt8 bShouldNotChangeColour : 1;
        UInt8 bWaterTight : 1;
        UInt8 bDoesNotGetDamagedUpsideDown : 1;
        UInt8 bCanBeVisiblyDamaged : 1;
        UInt8 bTankExplodesCars : 1;
        UInt8 bIsBoggedDownInSand : 1;
        UInt8 bIsMonsterTruck : 1;
    };

    CDamageManager Damage;  // 0x5a0
    CDoor Door[MAX_DOORS];  // 0x5b8
    uint8 _pad648[0x220];  // 0x648: not declared yet
    CAutomobileFlags m_nAutomobileFlags;  // 0x868
    uint8 _pad869[0xf7];  // 0x869: not declared yet
    UInt8 nNoOfContactWheels;  // 0x960
    uint8 _pad961[0x27];  // 0x961: not declared yet

    CAutomobile(int, UInt8, UInt8);
    void FixTyre(eWheels tyre);
    void FixDoor(int32 index, eDoors iDoor);
    void FixPanel(int32 index, ePanels iPanel);
    void SetDoorDamage(eDoors DoorID, bool bDontSpawnStuff);
    void SetBumperDamage(ePanels PanelID, bool bDontSpawnStuff);
    void SetPanelDamage(ePanels PanelID, bool bDontSpawnStuff);
};
