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
    static CEntity *pIgnoreEntity;
    static void FindObjectsIntersectingCube(const CVector &CoorsMin, const CVector &CoorsMax, Int16 *pNum, Int16 MaxNum,
                                            CEntity **ppResults, bool bCheckBuildings, bool bCheckVehicles,
                                            bool bCheckPeds, bool bCheckObjects, bool bCheckDummies);
    static void FindObjectsInRange(const CVector &Coors, float Range, bool Dist2D, Int16 *pNum, Int16 MaxNum,
                                   CEntity **ppResults, bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds,
                                   bool bCheckObjects, bool bCheckDummies);
    static CPlayerInfo Players[2];
    static uint8 PlayerInFocus;
    static bool8 bProcessCutsceneOnly;
    static bool ProcessLineOfSight(const CVector &vecStart, const CVector &vecEnd, CColPoint &colPoint,
                                   CEntity *&refEntityPtr, bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds,
                                   bool bCheckObjects, bool bCheckDummies, bool bSeeThroughStuff,
                                   bool bIgnoreSomeObjectsForCamera, bool bShootThroughStuff);
    static bool8 bDoingCarCollisions;
    static void ClearForRestart();
    static void Process();
    static void ShutDown();
    static bool ProcessVerticalLine(const CVector &vecStart, float zEnd, CColPoint &colPoint, CEntity *&refEntityPtr,
                                    bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects,
                                    bool bCheckDummies, bool bSeeThroughCheck, CStoredCollPoly *pStoredPoly);
    static void FindObjectsKindaColliding(const CVector &Centre, float Radius, bool bCheck2DOnly, int16 *pNumObjects,
                                          int16 MaxObjects, CEntity **ppObjects, bool bBuildings, bool bVehicles,
                                          bool bPeds, bool bObjects, bool bDummies);
    static void ProcessPedsAfterPreRender();
    static void Remove(CEntity *pEntity);
    static void SetCarsOnFire(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit);
    static void SetWorldOnFire(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit);
    static void SetPedsChoking(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit);
    static int SprayPaintWorld(CVector &vecPos, CVector &vecHitNormal, float fRadius, bool bFadeUp);
    static void Add(CEntity *pEntity);
    static float FindGroundZForCoord(float x, float y);
    static float FindGroundZFor3DCoord(float x, float y, float z, bool *pBool, CEntity **ppEnt);
    static uint32 ms_iProcessLineNumCrossings;
    static CEntity *TestSphereAgainstWorld(CVector centre, float radius, CEntity *pIgnore, bool bBuildings,
                                           bool bVehicles, bool bPeds, bool bObjects, bool bDummies,
                                           bool bSeeThroughStuff);
    static bool GetIsLineOfSightClear(const CVector &vecStart, const CVector &vecEnd, bool bCheckBuildings,
                                      bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects, bool bCheckDummies,
                                      bool bSeeThroughCheck, bool bIgnoreSomeObjectsForCamera);
    static void ClearExcitingStuffFromArea(const CVector &Centre, float Radius, Bool8 bRemoveProjectiles);
};
