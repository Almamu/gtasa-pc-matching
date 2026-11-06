// The cranes are stubbed out here, as on Android: every function is empty or returns false.
#include "cranes.h"

void CCranes::InitCranes()
{
}

bool CCranes::IsThisCarPickedUp(float CoorX, float CoorY, CVehicle *pVehicle)
{
    return false;
}

void CCranes::UpdateCranes()
{
}

bool CCranes::IsThisCarBeingCarriedByAnyCrane(CVehicle *pVehicle)
{
    return false;
}

bool CCranes::IsThisCarBeingTargettedByAnyCrane(CVehicle *pVehicle)
{
    return false;
}

void CCranes::Save(UInt8 *BufferPointer, UInt32 *BufferSize)
{
}

void CranesLoad(UInt8 *BufferPointer, UInt32 BufferSize)
{
}
