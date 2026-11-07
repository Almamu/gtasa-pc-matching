// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Control/autopilot.h"
#include "DamageMgr.h"
#include "../Core/Physical.h"
#include "../Weapons/WeaponInfo.h"

class CColModel;
class CPed;
class CRideAnimData;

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

struct tHandlingData;

enum eVehicleType
{
    VEHICLE_TYPE_NONE = -1,
    VEHICLE_TYPE_CAR,
    VEHICLE_TYPE_MONSTERTRUCK,
    VEHICLE_TYPE_QUADBIKE,
    VEHICLE_TYPE_HELI,
    VEHICLE_TYPE_PLANE,
    VEHICLE_TYPE_BOAT,
    VEHICLE_TYPE_TRAIN,
    VEHICLE_TYPE_NOT_USED,
    VEHICLE_TYPE_FAKE_PLANE,
    VEHICLE_TYPE_BIKE,
    VEHICLE_TYPE_BMX,
    VEHICLE_TYPE_TRAILER,
};

class CVehicle : public CPhysical
{
public:
    static bool ms_forceVehicleLightsOff;
    static void Shutdown();
    uint8 _pad138[0x24c];  // 0x138: not declared yet
    tHandlingData *pHandling;  // 0x384
    uint8 _pad388[0x8];  // 0x388: not declared yet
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
    uint8 _pad430[0x30];  // 0x430: not declared yet
    CPed *pDriver;  // 0x460
    uint8 _pad464[0x40];  // 0x464: not declared yet
protected:
    UInt8 VehicleCreatedBy;  // 0x4a4
public:
    Int16 ExtendedRemovalRange;  // 0x4a6
    uint8 _pad4a8[0x28];  // 0x4a8: not declared yet
    UInt32 DontUseSmallerRemovalRange;  // 0x4d0
    uint8 _pad4d4[0xbc];  // 0x4d4: not declared yet
    int32 m_baseVehicleType;  // 0x590
    int32 m_vehicleType;  // 0x594
    uint8 _pad598[0x8];  // 0x598: not declared yet

    // what CVehicle adds to the vtable, in the order of _ZTV8CVehicle
    virtual void ProcessControlCollisionCheck(bool bDoMovement);  // vtable 23
    virtual void ProcessControlInputs(uint8 CtrlNum);  // vtable 24
    virtual void GetComponentWorldPosition(int32 component, CVector &posn);  // vtable 25
    virtual bool IsComponentPresent(int32 component) const;  // vtable 26
    virtual void OpenDoor(CPed *pPed, int32 index, eDoors DoorID, float timeRatio, bool bPlaySoundSample);  // vtable 27
    virtual void ProcessOpenDoor(CPed *pPed, uint32 nDoor, uint32 nAnimGroupId, uint32 nAnimId,
                                 float fCurrTime);  // vtable 28
    virtual float GetDooorAngleOpenRatio(eDoors doorId) const;  // vtable 30
    virtual float GetDooorAngleOpenRatio(uint32 iDoorID) const;  // vtable 29
    virtual bool IsDoorReady(eDoors DoorID) const;  // vtable 32
    virtual bool IsDoorReady(uint32 iDoorID) const;  // vtable 31
    virtual bool IsDoorFullyOpen(eDoors DoorID) const;  // vtable 34
    virtual bool IsDoorFullyOpen(uint32 iDoorID) const;  // vtable 33
    virtual bool IsDoorClosed(eDoors DoorID) const;  // vtable 36
    virtual bool IsDoorClosed(uint32 DoorID) const;  // vtable 35
    virtual bool IsDoorMissing(eDoors DoorID) const;  // vtable 38
    virtual bool IsDoorMissing(uint32 iDoorID) const;  // vtable 37
    virtual bool IsOpenTopCar() const;  // vtable 39
    virtual void RemoveRefsToVehicle(CEntity *pEntity);  // vtable 40
    virtual void BlowUpCar(CEntity *pCulprit, Bool8 bInACutscene);  // vtable 41
    virtual void BlowUpCarCutSceneNoExtras(bool bDontShakeCam, bool bDontSpawnStuff, bool bNoExplosion,
                                           bool bMakeSound);  // vtable 42
    virtual bool SetUpWheelColModel(CColModel *pColModel);  // vtable 43
    virtual bool BurstTyre(uint8 nWheelPieceType, bool bApplyForce);  // vtable 44
    virtual bool IsRoomForPedToLeaveCar(uint32 nDoor, CVector *pvecCarJackOffset);  // vtable 45
    virtual void ProcessDrivingAnims(CPed *pPed, bool8 playRadioAnim);  // vtable 46
    virtual CRideAnimData *GetRideAnimData();  // vtable 47
    virtual void SetupSuspensionLines();  // vtable 48
    virtual CVector AddMovingCollisionSpeed(CVector &vecOffset);  // vtable 49
    virtual void Fix();  // vtable 50
    virtual void SetupDamageAfterLoad();  // vtable 51
    virtual void DoBurstAndSoftGroundRatios();  // vtable 52
    virtual float GetHeightAboveRoad() const;  // vtable 53
    virtual void PlayCarHorn();  // vtable 54
    virtual int GetNumContactWheels();  // vtable 55
    virtual void VehicleDamage(float fWeaponHitImpulse, uint16 nWeaponHitPieceType, CEntity *pDamageEntity,
                               CVector *pVecDamagePos, CVector *pVecDamageNormal, eWeaponType weaponType);  // vtable 56
    virtual bool CanPedStepOutCar(bool bIgnoreSpeedCheck) const;  // vtable 57
    virtual bool CanPedJumpOutCar(CPed *pPed) const;  // vtable 58
    virtual bool GetTowHitchPos(CVector &vecResult, bool bGenericPosOk, CVehicle *pVeh);  // vtable 59
    virtual bool GetTowBarPos(CVector &vecResult, bool bGenericPosOk, CVehicle *pVeh);  // vtable 60
    virtual bool SetTowLink(CVehicle *pTractor, bool bWarpPosition);  // vtable 61
    virtual bool BreakTowLink();  // vtable 62
    virtual float FindWheelWidth(bool bRear);  // vtable 63
    virtual bool Save();  // vtable 64
    virtual bool Load();  // vtable 65

    int32 GetBaseVehicleType() const { return m_baseVehicleType; }
    int32 GetVehicleType() const { return m_vehicleType; }
    bool GetIsLawEnforcer() const { return m_nVehicleFlags.bIsLawEnforcer; }
    Bool8 IsLawEnforcementVehicle() const;
    void ChangeLawEnforcerState(Bool8 NewState);
    bool CanBeDeleted() const;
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
    // Android's PickRandomPassenger, which the label here calls this
    CPed *GetRandomPassenger();
};
