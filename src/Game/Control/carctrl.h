// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CVehicle;

class CCarCtrl
{
public:
    static Int32 MaxNumberOfCarsInUse;
    static int32 NumAmbulancesOnDuty;
    static int32 NumFireTrucksOnDuty;
    static void JoinCarWithRoadSystem(CVehicle *pVehicle);
    static void SwitchVehicleToRealPhysics(CVehicle *pVeh);
    static void InitSequence(Int32 Size);
    static Int32 FindSequenceElement(Int32 Index);
};
