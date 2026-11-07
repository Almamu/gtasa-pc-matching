// Partial: declarations are added as decompiled units need them.
#pragma once

#include "DamageMgr.h"
#include "Vehicle.h"
#include "door.h"
#include "../Renderer/HierarchyIds.h"

class CFire;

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
    RwFrame *m_aCarNodes[MAX_CAR_NODES];  // 0x648
    uint8 _pad6ac[0x1bc];  // 0x6ac: not declared yet
    CAutomobileFlags m_nAutomobileFlags;  // 0x868
    uint8 _pad869[0xe3];  // 0x869: not declared yet
    float GunOrientation;  // 0x94c
    float GunElevation;  // 0x950
    uint8 _pad954[0xc];  // 0x954: not declared yet
    UInt8 nNoOfContactWheels;  // 0x960
    uint8 _pad961[0x27];  // 0x961: not declared yet

    CAutomobile(int, UInt8, UInt8);
    void SetDoorDamage(eDoors DoorID, bool bDontSpawnStuff);
    void SetBumperDamage(ePanels PanelID, bool bDontSpawnStuff);
    void SetPanelDamage(ePanels PanelID, bool bDontSpawnStuff);
    void FireTruckControl(CFire *pFire);
};
