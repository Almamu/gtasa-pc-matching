// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "pathfind.h"

#define PATHDIR_UNKNOWN 0  // a node missing, not loaded, or a zero-length link
#define PATHDIR_STRAIGHT 1  // straight on (the links' directions within about 66 degrees)
#define PATHDIR_RIGHT 2
#define PATHDIR_LEFT 4

// A random car's rating (ChooseModel's out-parameter, passed on to its occupants): Android's names, which are its own
#define CARRATING_GANG1 14  // the ten gangs' cars: CARRATING_GANG1 + gang
#define CARRATING_GANG10 23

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
    static CVehicle *GetNewVehicleDependingOnCarModel(Int32 CarModel, UInt8 CreatedBy);
    static bool bCarIsBeingCreated;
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
    static bool ThisVehicleShouldTryNotToTurn(CVehicle *pVehicle);
    static UInt8 FindPathDirection(CNodeAddress OldNode, CNodeAddress CurrentNode, CNodeAddress NewNode,
                                   bool *pSharpTurn);
    static void SwitchBetweenPhysicsAndGhost(CVehicle *pVehicle);
    static float FindGhostRoadHeight(CVehicle *pVehicle);
    static float FindSpeedMultiplier(float Angle, float MaxAngle, float MinAngle, float MinSpeed);
    static bool StopCarIfNodesAreInvalid(CVehicle *pVehicle);
    static float FindPercDependingOnDistToLink(CVehicle *pVehicle, CLinkAddress Link);
    static void FindIntersection2Lines(float Center1X, float Center1Y, float Dir1X, float Dir1Y, float Center2X,
                                       float Center2Y, float Dir2X, float Dir2Y, float *pResultX, float *pResultY);
    static float FindMaxSteerAngle(CVehicle *pVehicle);
    static void SetUpDriverAndPassengersForVehicle(CVehicle *pNewVehicle, Int32 CarRating, Int32 MinPassengers,
                                                   bool bMustBeMale, bool bCriminal, Int32 MaxPassengers);
    static bool IsAnyoneParking();
    static void SetCoordsOfScriptCar(CVehicle *pVehicle, float NewX, float NewY, float NewZ, Bool8 bClearCarOrientation,
                                     Bool8 bAddOffset);
    static bool IsPoliceVehicleInPursuit(Int32 Range);
    static void RemoveDistantCars();
    static void PossiblyRemoveVehicle(CVehicle *pVehicle);
    static void RemoveCarsIfThePoolGetsFull();
    static bool PickNextNodeAccordingStrategy(CVehicle *pVehicle);
    static bool PickNextNodeToChaseCar(CVehicle *pVehicle, float CarX, float CarY, float CarZ, CVehicle *pCarWeChase);
    static bool PickNextNodeToFollowPath(CVehicle *pVehicle);
    static void PickNextNodeRandomly(CVehicle *pVehicle);
    static void JoinCarWithRoadAccordingToMission(CVehicle *pVehicle);
    static UInt8 JoinCarWithRoadSystemGotoCoors(CVehicle *pVehicle, const CVector &TargetCoors, bool bUseClosestLane,
                                                bool bIsBoat);
    static void GenerateRandomCars();
    static void GenerateOneRandomCar();
    static void GenerateEmergencyServicesCar();
};
