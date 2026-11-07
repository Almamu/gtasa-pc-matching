// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Control/autopilot.h"
#include "../Core/Physical.h"

// who created the vehicle (anonymous in the DWARF, Vehicle.h:109)
enum
{
    UNUSED_VEHICLE,
    RANDOM_VEHICLE,
    MISSION_VEHICLE,
    PARKED_VEHICLE,
    PERMANENT_VEHICLE,
};

enum eVehicleAppearance
{
    APR_UNKNOWN,
    APR_CAR,
    APR_BIKE,
    APR_HELI,
    APR_BOAT,
    APR_PLANE,
};

class CVehicle : public CPhysical
{
public:
    uint8 _pad138[0x258];  // 0x138: not declared yet
    CAutoPilot AutoPilot;  // 0x390
    struct CVehicleFlags
    {
        UInt8 bIsLawEnforcer : 1;
        UInt8 bIsAmbulanceOnDuty : 1;
        UInt8 bIsFireTruckOnDuty : 1;
        UInt8 bIsLocked : 1;
        UInt8 bEngineOn : 1;
        UInt8 bIsHandbrakeOn : 1;
        UInt8 bLightsOn : 1;
        UInt8 bFreebies : 1;
        UInt8 bIsVan : 1;
        UInt8 bIsBus : 1;
        UInt8 bIsBig : 1;
        UInt8 bLowVehicle : 1;
        UInt8 bComedyControls : 1;
        UInt8 bWarnedPeds : 1;
        UInt8 bCraneMessageDone : 1;
        UInt8 bTakeLessDamage : 1;
        UInt8 bIsDamaged : 1;
        UInt8 bHasBeenOwnedByPlayer : 1;
        UInt8 bFadeOut : 1;
        UInt8 bIsBeingCarJacked : 1;
        UInt8 bCreateRoadBlockPeds : 1;
        UInt8 bCanBeDamaged : 1;
        UInt8 bOccupantsHaveBeenGenerated : 1;
        UInt8 bGunSwitchedOff : 1;
        UInt8 bVehicleColProcessed : 1;
        UInt8 bIsCarParkVehicle : 1;
        UInt8 bHasAlreadyBeenRecorded : 1;
        UInt8 bPartOfConvoy : 1;
        UInt8 bHeliMinimumTilt : 1;
        UInt8 bAudioChangingGear : 1;
        UInt8 bIsDrowning : 1;
        UInt8 bTyresDontBurst : 1;
        UInt8 bCreatedAsPoliceVehicle : 1;
        UInt8 bRestingOnPhysical : 1;
        UInt8 bParking : 1;
        UInt8 bCanPark : 1;
        UInt8 bFireGun : 1;
        UInt8 bDriverLastFrame : 1;
        UInt8 bNeverUseSmallerRemovalRange : 1;
        UInt8 bIsRCVehicle : 1;
        UInt8 bAlwaysSkidMarks : 1;
        UInt8 bEngineBroken : 1;
        UInt8 bVehicleCanBeTargetted : 1;
        UInt8 bPartOfAttackWave : 1;
        UInt8 bWinchCanPickMeUp : 1;
        UInt8 bImpounded : 1;
        UInt8 bVehicleCanBeTargettedByHS : 1;
        UInt8 bSirenOrAlarm : 1;
        UInt8 bHasGangLeaningOn : 1;
        UInt8 bGangMembersForRoadBlock : 1;
        UInt8 bDoesProvideCover : 1;
        UInt8 bMadDriver : 1;
        UInt8 bUpgradedStereo : 1;
        UInt8 bConsideredByPlayer : 1;
        UInt8 bPetrolTankIsWeakPoint : 1;
        UInt8 bDisableParticles : 1;
        UInt8 bHasBeenResprayed : 1;
        UInt8 bUseCarCheats : 1;
        UInt8 bDontSetColourWhenRemapping : 1;
    };
    CVehicleFlags m_nVehicleFlags;  // 0x428: 60 bits, bEngineBroken being bit 1 of 0x42d (CRemote)
    uint8 _pad430[0x74];  // 0x430: not declared yet
protected:
    UInt8 VehicleCreatedBy;  // 0x4a4
public:
    Int16 ExtendedRemovalRange;  // 0x4a6
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    // the test turned round from Android's: CRemote's copies fall through to setting bEngineOn (`jne` to the clear)
    void SetEngineOn(bool bValue)
    {
        if (!m_nVehicleFlags.bEngineBroken)
            m_nVehicleFlags.bEngineOn = bValue;
        else
            m_nVehicleFlags.bEngineOn = false;
    }
    Int32 GetVehicleCreatedBy() const { return VehicleCreatedBy; }
    // PC's takes no DontAdd (CRemote::TakeRemoteControlledCarFromPlayer pushes one argument)
    void SetVehicleCreatedBy(Int32 NewVehicleCreatedBy);
    eVehicleAppearance GetVehicleAppearance() const;
};
