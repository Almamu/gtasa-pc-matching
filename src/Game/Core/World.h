// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"
#include "player.h"
#include "Sector.h"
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
    static CSector ms_aSectors[14400];
    static CRepeatSector ms_aRepeatSectors[256];
    static uint16 ms_nCurrentScanCode;
    static CSector &GetSector(int32 x, int32 y)
    {
        x = x > 0 ? x : 0;
        x = x < 119 ? x : 119;
        y = y > 0 ? y : 0;
        y = y < 119 ? y : 119;
        return ms_aSectors[x + y * 120];
    }
    static CRepeatSector &GetRepeatSector(int32 x, int32 y)
    {
        x = x & 15;
        y = y & 15;
        return ms_aRepeatSectors[x + y * 16];
    }
    // the increment first, as every copy in this binary has it (cmp 0xffff; jae to the clear)
    static void AdvanceCurrentScanCode()
    {
        if (ms_nCurrentScanCode < 0xffff)
            ms_nCurrentScanCode++;
        else
        {
            ClearScanCodes();
            ms_nCurrentScanCode = 1;
        }
    }
    static uint16 GetCurrentScanCode() { return ms_nCurrentScanCode; }
    static void ClearScanCodes();
    static float FindGroundZFor3DCoord(float x, float y, float z, bool *pBool, CEntity **ppEnt);
    static bool ProcessVerticalLine(const CVector &vecStart, float zEnd, CColPoint &colPoint, CEntity *&refEntityPtr,
                                    bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects,
                                    bool bCheckDummies, bool bSeeThroughCheck, CStoredCollPoly *pStoredPoly);
    static void Remove(CEntity *pEntity);
    static void SetCarsOnFire(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit);
    static void SetWorldOnFire(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit);
    static int SprayPaintWorld(CVector &vecPos, CVector &vecHitNormal, float fRadius, bool bFadeUp);
    static void ClearExcitingStuffFromArea(const CVector &Centre, float Radius, Bool8 bRemoveProjectiles);
};
