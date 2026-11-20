#pragma once

#include "../Core/dma.h"

class CVehicle;

class CCranes
{
public:
    static void InitCranes();
    static void UpdateCranes();
    // libGTASA's DWARF declares this (cranes.h:103); no libGTASA unit defines it: a payment (#3499)
    static void ActivateCrane(float, float, float, float, float, float, float, float, bool, bool, float, float);
    static bool IsThisCarPickedUp(float CoorX, float CoorY, CVehicle *pVehicle);
    static bool IsThisCarBeingCarriedByAnyCrane(CVehicle *pVehicle);
    static bool IsThisCarBeingTargettedByAnyCrane(CVehicle *pVehicle);
    static void Save(UInt8 *BufferPointer, UInt32 *BufferSize);
};

void CranesLoad(UInt8 *BufferPointer, UInt32 BufferSize);
