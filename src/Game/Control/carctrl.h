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
    static bool bCarsGeneratedAroundCamera;
    static void JoinCarWithRoadSystem(CVehicle *pVehicle);
    static void UpdateCarCount(CVehicle *pVehicle, UInt8 bRemove);
    static void SwitchVehicleToRealPhysics(CVehicle *pVeh);
    static void InitSequence(Int32 Size);
    static Int32 FindSequenceElement(Int32 Index);
    static int32 ChooseCarModelToLoad(int32 CarGroup);
    static void RemoveFromInterestingVehicleList(CVehicle *pVeh);
    static UInt8 IsThisVehicleInteresting(CVehicle *pVeh);
};
