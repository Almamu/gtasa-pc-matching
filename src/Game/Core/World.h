// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Maths/Vector.h"

class CColPoint;
class CEntity;
class CStoredCollPoly;

class CWorld
{
public:
    static bool ProcessVerticalLine(const CVector &vecStart, float zEnd, CColPoint &colPoint, CEntity *&refEntityPtr,
                                    bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects,
                                    bool bCheckDummies, bool bSeeThroughCheck, CStoredCollPoly *pStoredPoly);
};
