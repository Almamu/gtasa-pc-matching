// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CVector;
class CVehicle;

class CCarAI
{
public:
    static void UpdateCarAI(CVehicle *pVehicle);
    static void MakeWayForCarWithSiren(CVehicle *pVehicleWithSiren);
    static float GetCarToParkAtCoors(CVehicle *pVehicle, CVector *pTargetCoors);
    static void TellCarToFollowOtherCar(CVehicle *pOurVehicle, CVehicle *pTargetVehicle, float FollowDistance);
    static void AddPoliceCarOccupants(CVehicle *pVehicle, bool bAlwaysCreatePassenger);
    static Int8 FindPoliceCarMissionForWantedLevel();
    static Int8 FindPoliceBikeMissionForWantedLevel();
    static Int8 FindPoliceBoatMissionForWantedLevel();
    static Int32 FindPoliceCarSpeedForWantedLevel(CVehicle *pVehicle);
    static void CarHasReasonToStop(CVehicle *pVehicle);
    static void AddAmbulanceOccupants(CVehicle *pVehicle);
    static void AddFiretruckOccupants(CVehicle *pVehicle);
    static float GetCarToGoToCoors(CVehicle *pVehicle, CVector *pTargetCoors, const int iDrivingStyle,
                                   const bool bSetCruiseSpeed);
    static float GetCarToGoToCoorsStraightLine(CVehicle *pVehicle, CVector *pTargetCoors, const int iDrivingStyle,
                                               const bool bSetCruiseSpeed);
    static float GetCarToGoToCoorsAccurate(CVehicle *pVehicle, CVector *pTargetCoors, const int iDrivingStyle,
                                           const bool bSetCruiseSpeed);
    static float GetCarToGoToCoorsRacing(CVehicle *pVehicle, CVector *pTargetCoors, const int iDrivingStyle,
                                         const bool bSetCruiseSpeed);
    static void TellOccupantsToLeaveCar(CVehicle *pVehicle);
};
