// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CVehicle;

class CCarCtrl
{
public:
    static Int32 MaxNumberOfCarsInUse;
    static Int32 NumLawEnforcerCars;
    static int32 NumAmbulancesOnDuty;
    static int32 NumFireTrucksOnDuty;
    static float CarDensityMultiplier;
    static int32 NumRandomCars;
    static int32 NumMissionCars;
    static int32 NumParkedCars;
    static int32 NumPermanentVehicles;
    static UInt32 LastTimeAmbulanceCreated;
    static UInt32 LastTimeFireTruckCreated;
    static UInt32 LastTimeLawEnforcerCreated;
    static float TimeNextMadDriverChaseCreated;
    static UInt8 CountDownToCarsAtStart;
    static bool bCarsGeneratedAroundCamera;
    static bool bAllowEmergencyServicesToBeCreated;
    static void Init();
    static void ReInit();
    static void JoinCarWithRoadSystem(CVehicle *pVehicle);
    static void SwitchVehicleToRealPhysics(CVehicle *pVeh);
    static void UpdateCarCount(CVehicle *pVehicle, UInt8 bRemove);
    static void InitSequence(Int32 Size);
    static Int32 FindSequenceElement(Int32 Index);
    static int32 ChooseCarModelToLoad(int32 CarGroup);
    static void RemoveFromInterestingVehicleList(CVehicle *pVeh);
    static int32 ChooseBoatModel();
    static int32 ChoosePoliceCarModel(Bool bNoBikes);
    static int32 ChooseGangCarModel(int32 gang);
    static void RegisterVehicleOfInterest(CVehicle *pVeh);
    static UInt8 IsThisVehicleInteresting(CVehicle *pVeh);
    static void ClearInterestingVehicleList();
    static void PruneVehiclesOfInterest();
    static UInt8 IsThisVehicleOnRadar(CVehicle *pVeh, int32 *pColourCode);
    static bool ThisRoadObjectCouldMove(UInt32 ModelIndex);
    static bool MapCouldMoveInThisArea(float TestX, float TestY);
    static bool BoatWithTallMast(UInt32 MI);
    static float FindSpeedMultiplierWithSpeedFromNodes(Int8 SpeedFromNodes);
};
