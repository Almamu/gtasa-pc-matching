// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CEntity;
class CVector;
class CVehicle;

class CCarAI
{
public:
    // UpdateCarAI (a draft, compiled in the matching build) is all that uses these
    // only the UpdateCarAI draft uses these
    static const float ms_fAchievePointRadius;
    static const float ms_fAccurateAchievePointRadius;
    static float FindSwitchDistanceClose(CVehicle *pVehicle);
    static void MellowOutChaseSpeedBoat(CVehicle *pVehicle);  // 41cb70
    static float FindSwitchDistanceFar(CVehicle *pVehicle);  // 41bf70
    static bool EntitiesGoHeadOn(CEntity *pEnt1, CEntity *pEnt2);  // 41cd00
    static void BackToCruisingIfNoWantedLevel(CVehicle *pVehicle);  // 41bfa0
    static void MellowOutChaseSpeed(CVehicle *pVehicle);  // 41d3d0
    static void UpdateCarAI(CVehicle *pVehicle);
    static void MakeWayForCarWithSiren(CVehicle *pVehicleWithSiren);
    static float GetCarToParkAtCoors(CVehicle *pVehicle, CVector *pTargetCoors);
    static void TellCarToRamOtherCar(CVehicle *pOurVehicle, CVehicle *pTargetVehicle);
    static void TellCarToBlockOtherCar(CVehicle *pOurVehicle, CVehicle *pTargetVehicle);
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
