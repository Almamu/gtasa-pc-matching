// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CVector;
class CVehicle;

class CCarCtrl
{
public:
    static Int32 MaxNumberOfCarsInUse;
    static Int32 NumLawEnforcerCars;
    static int32 NumAmbulancesOnDuty;
    static int32 NumFireTrucksOnDuty;
    static float CarDensityMultiplier;
    static void JoinCarWithRoadSystem(CVehicle *pVehicle);
    static void UpdateCarCount(CVehicle *pVehicle, UInt8 bRemove);
    static CVehicle *CreateCarForScript(Int32 ModelIndex, CVector vecPosition, Bool8 bAddToMissionCleanup);
    static void SwitchVehicleToRealPhysics(CVehicle *pVeh);
    static void InitSequence(Int32 Size);
    static Int32 FindSequenceElement(Int32 Index);
    static int32 ChooseCarModelToLoad(int32 CarGroup);
};
