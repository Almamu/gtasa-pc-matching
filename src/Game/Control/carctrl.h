// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CVehicle;

class CCarCtrl
{
public:
    static Int32 MaxNumberOfCarsInUse;
    static float CarDensityMultiplier;
    static void JoinCarWithRoadSystem(CVehicle *pVehicle);
    static void InitSequence(Int32 Size);
    static Int32 FindSequenceElement(Int32 Index);
};
