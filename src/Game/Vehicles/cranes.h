#pragma once

#include "../Core/dma.h"

class CVehicle;

class CCranes
{
public:
    static void InitCranes();
    static void UpdateCranes();
    static bool IsThisCarPickedUp(float CoorX, float CoorY, CVehicle *pVehicle);
    static bool IsThisCarBeingCarriedByAnyCrane(CVehicle *pVehicle);
    static bool IsThisCarBeingTargettedByAnyCrane(CVehicle *pVehicle);
    static void Save(UInt8 *BufferPointer, UInt32 *BufferSize);
};

void CranesLoad(UInt8 *BufferPointer, UInt32 BufferSize);
