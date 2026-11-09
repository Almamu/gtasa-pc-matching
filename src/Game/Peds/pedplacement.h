// Partial: declarations are added as decompiled units need them.
#pragma once

class CEntity;
class CPed;
class CVector;

class CPedPlacement
{
public:
    static bool FindZCoorForPed(CVector *pCoors);
    static CEntity *IsPositionClearOfCars(const CVector *pCoors);
    static CEntity *IsPositionClearOfCars(const CPed *pPed);
};
