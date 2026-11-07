// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"
#include "player.h"
#include "../Maths/Vector.h"

class CColPoint;
class CEntity;
class CStoredCollPoly;

class CWorld
{
public:
    static CPlayerInfo Players[2];
    static uint8 PlayerInFocus;
    static bool8 bProcessCutsceneOnly;
    static bool GetIsLineOfSightClear(const CVector &vecStart, const CVector &vecEnd, bool bCheckBuildings,
                                      bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects, bool bCheckDummies,
                                      bool bSeeThroughCheck, bool bIgnoreSomeObjectsForCamera);
    static bool ProcessLineOfSight(const CVector &vecStart, const CVector &vecEnd, CColPoint &colPoint,
                                   CEntity *&refEntityPtr, bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds,
                                   bool bCheckObjects, bool bCheckDummies, bool bSeeThroughStuff,
                                   bool bIgnoreSomeObjectsForCamera, bool bShootThroughStuff);
    static bool ProcessVerticalLine(const CVector &vecStart, float zEnd, CColPoint &colPoint, CEntity *&refEntityPtr,
                                    bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects,
                                    bool bCheckDummies, bool bSeeThroughCheck, CStoredCollPoly *pStoredPoly);
    static void Remove(CEntity *pEntity);
    static void SetCarsOnFire(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit);
    static void SetWorldOnFire(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit);
    static int SprayPaintWorld(CVector &vecPos, CVector &vecHitNormal, float fRadius, bool bFadeUp);
    static void ClearExcitingStuffFromArea(const CVector &Centre, float Radius, Bool8 bRemoveProjectiles);
};
