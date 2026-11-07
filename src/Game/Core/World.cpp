#include "World.h"
#include <stdio.h>
#include "Entity.h"
#include "Physical.h"
#include "Timer.h"
#include "../Maths/Maths.h"
#include "../Buildings/IplStore.h"
#include "../Collision/ColLine.h"
#include "../Collision/ColPoint.h"
#include "../Collision/Collision.h"
#include "../Control/garages.h"
#include "../Objects/Object.h"
#include "../Objects/ObjectData.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Vehicle.h"

bool8 CWorld::bDoingCarCollisions;
bool8 CWorld::bNoMoreCollisionTorque;
bool8 CWorld::bIncludeDeadPeds;
bool8 CWorld::bIncludeCarTyres;
bool8 CWorld::bIncludeBikers;
bool8 CWorld::bForceProcessControl;
bool8 CWorld::bProcessCutsceneOnly;
bool8 CWorld::bSecondShift;
CEntity *CWorld::pIgnoreEntity;
float CWorld::fWeaponSpreadRate;
uint32 CWorld::ms_iProcessLineNumCrossings;
uint16 CWorld::ms_nCurrentScanCode;

int FilledColPointIndex;

extern uint8 gCurCamColVars;

void CWorld::ResetLineTestOptions()
{
    bIncludeDeadPeds = false;
    bIncludeCarTyres = false;
    bIncludeBikers = false;
    pIgnoreEntity = NULL;
    fWeaponSpreadRate = 0.0f;
}

void CWorld::Initialise()
{
    bDoingCarCollisions = false;
    bNoMoreCollisionTorque = false;
    bIncludeDeadPeds = false;
    bIncludeCarTyres = false;
    bIncludeBikers = false;
    bForceProcessControl = false;
    bProcessCutsceneOnly = false;
    bSecondShift = false;
    pIgnoreEntity = NULL;
    fWeaponSpreadRate = 0.0f;
    CIplStore::Initialise();
}

void CWorld::Add(CEntity *pEntity)
{
    pEntity->UpdateRwMatrix();
    pEntity->UpdateRwFrame();

    pEntity->Add();

    if (!pEntity->GetIsTypeBuilding() && !pEntity->GetIsTypeDummy() && !pEntity->GetIsStatic())
        ((CPhysical *)pEntity)->AddToMovingList();
}

void CWorld::Remove(CEntity *pEntity)
{
    pEntity->Remove();

    if (pEntity->GetIsPhysical())
        ((CPhysical *)pEntity)->RemoveFromMovingList();
}

bool CWorld::ProcessVerticalLineSectorList(CPtrList &list, const CColLine &Line, CColPoint &colPoint,
                                           float &fCollisionRatio, CEntity *&refEntityPtr, bool bSeeThroughStuff,
                                           CStoredCollPoly *pStoredPoly)
{
    float fRatio = fCollisionRatio;

    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        CEntity *pEntity9 = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity9->GetScanCode() != GetCurrentScanCode() && pEntity9->GetUsesCollision() &&
            pEntity9 != pIgnoreEntity)
        {
            pEntity9->SetScanCode(GetCurrentScanCode());

            if (CCollision::ProcessVerticalLine(Line, pEntity9->GetMatrix(), pEntity9->GetColModel(), colPoint, fRatio,
                                                bSeeThroughStuff, false, pStoredPoly))
            {
                refEntityPtr = pEntity9;
                ms_iProcessLineNumCrossings += CCollision::ms_iProcessLineNumCrossings;
            }
        }
    }

    if (fRatio < fCollisionRatio)
    {
        fCollisionRatio = fRatio;
        return true;
    }

    return false;
}

bool CWorld::ProcessVerticalLineSector_FillGlobeColPoints(CSector &sector, CRepeatSector &rsector, const CColLine &Line,
                                                          CEntity *&refEntityPtr, bool bCheckBuildings,
                                                          bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects,
                                                          bool bCheckDummies, bool bSeeThroughStuff,
                                                          CStoredCollPoly *pStoredPoly)
{
    float fRatio = 1.0f;
    bool result = false;
    bool collided = false;

    if (bCheckBuildings)
    {
        result = ProcessVerticalLineSectorList_FillGlobeColPoints(sector.GetOverlapBuildingPtrList(), Line,
                                                                  refEntityPtr, bSeeThroughStuff, pStoredPoly);
        if (result)
            collided = true;
    }

    if (bCheckVehicles)
    {
        result = ProcessVerticalLineSectorList_FillGlobeColPoints(rsector.GetOverlapVehiclePtrList(), Line,
                                                                  refEntityPtr, bSeeThroughStuff, pStoredPoly);
        if (result)
            collided = true;
    }

    if (bCheckPeds)
    {
        result = ProcessVerticalLineSectorList_FillGlobeColPoints(rsector.GetOverlapPedPtrList(), Line, refEntityPtr,
                                                                  bSeeThroughStuff, pStoredPoly);
        if (result)
            collided = true;
    }

    if (bCheckObjects)
    {
        result = ProcessVerticalLineSectorList_FillGlobeColPoints(rsector.GetOverlapObjectPtrList(), Line, refEntityPtr,
                                                                  bSeeThroughStuff, pStoredPoly);
        if (result)
            collided = true;
    }

    if (bCheckDummies)
    {
        result = ProcessVerticalLineSectorList_FillGlobeColPoints(sector.GetOverlapDummyPtrList(), Line, refEntityPtr,
                                                                  bSeeThroughStuff, pStoredPoly);
        if (result)
            collided = true;
    }

    return collided;
}

bool CWorld::ProcessVerticalLineSector(CSector &sector, CRepeatSector &rsector, const CColLine &Line,
                                       CColPoint &colPoint, CEntity *&refEntityPtr, bool bCheckBuildings,
                                       bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects, bool bCheckDummies,
                                       bool bSeeThroughStuff, CStoredCollPoly *pStoredPoly)
{
    float fRatio = 1.0f;

    if (bCheckBuildings)
    {
        ProcessVerticalLineSectorList(sector.GetOverlapBuildingPtrList(), Line, colPoint, fRatio, refEntityPtr,
                                      bSeeThroughStuff, pStoredPoly);
    }

    if (bCheckVehicles)
    {
        ProcessVerticalLineSectorList(rsector.GetOverlapVehiclePtrList(), Line, colPoint, fRatio, refEntityPtr,
                                      bSeeThroughStuff, pStoredPoly);
    }

    if (bCheckPeds)
    {
        ProcessVerticalLineSectorList(rsector.GetOverlapPedPtrList(), Line, colPoint, fRatio, refEntityPtr,
                                      bSeeThroughStuff, pStoredPoly);
    }

    if (bCheckObjects)
    {
        ProcessVerticalLineSectorList(rsector.GetOverlapObjectPtrList(), Line, colPoint, fRatio, refEntityPtr,
                                      bSeeThroughStuff, pStoredPoly);
    }

    if (bCheckDummies)
    {
        ProcessVerticalLineSectorList(sector.GetOverlapDummyPtrList(), Line, colPoint, fRatio, refEntityPtr,
                                      bSeeThroughStuff, pStoredPoly);
    }

    if (fRatio < 1.0f)
        return true;
    return false;
}

void CWorld::ProcessPedsAfterPreRender()
{
    if (CTimer::bSkipProcessThisFrame)
        return;

    CPtrNode *pNode = ms_listMovingEntityPtrs.GetHeadPtr();
    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetType() == ENTITY_TYPE_PED)
        {
            CPed *pPed = (CPed *)pEntity;
            pPed->GetPedIntelligence()->ProcessAfterPreRender();
        }
    }
}

// For when the scan code wraps (AdvanceCurrentScanCode), so that an old stamp can't pass for the new code
void CWorld::ClearScanCodes()
{
    for (int32 i = 0; i < 14400; i++)
    {
        CSector &sector = ms_aSectors[i];

        CPtrNode *pNode = sector.GetOverlapBuildingPtrList().GetHeadPtr();
        while (pNode)
        {
            ((CEntity *)pNode->GetPtr())->SetScanCode(0);
            pNode = pNode->GetNextPtr();
        }

        pNode = sector.GetOverlapDummyPtrList().GetHeadPtr();
        while (pNode)
        {
            ((CEntity *)pNode->GetPtr())->SetScanCode(0);
            pNode = pNode->GetNextPtr();
        }
    }

    for (int32 i = 0; i < 256; i++)
    {
        CRepeatSector &rsector = ms_aRepeatSectors[i];

        CPtrNode *pNode = rsector.GetOverlapVehiclePtrList().GetHeadPtr();
        while (pNode)
        {
            ((CEntity *)pNode->GetPtr())->SetScanCode(0);
            pNode = pNode->GetNextPtr();
        }

        pNode = rsector.GetOverlapPedPtrList().GetHeadPtr();
        while (pNode)
        {
            ((CEntity *)pNode->GetPtr())->SetScanCode(0);
            pNode = pNode->GetNextPtr();
        }

        pNode = rsector.GetOverlapObjectPtrList().GetHeadPtr();
        while (pNode)
        {
            ((CEntity *)pNode->GetPtr())->SetScanCode(0);
            pNode = pNode->GetNextPtr();
        }
    }
}

void CWorld::FindObjectsInRange(const CVector &Coors, float Range, bool Dist2D, Int16 *pNum, Int16 MaxNum,
                                CEntity **ppResults, bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds,
                                bool bCheckObjects, bool bCheckDummies)
{
    int32 nLeft = CMaths::Floor((Coors.x - Range) / 50.0f + 60.0f);
    int32 nBottom = CMaths::Floor((Coors.y - Range) / 50.0f + 60.0f);
    int32 nRight = CMaths::Floor((Coors.x + Range) / 50.0f + 60.0f);
    int32 nTop = CMaths::Floor((Coors.y + Range) / 50.0f + 60.0f);

    AdvanceCurrentScanCode();

    *pNum = 0;

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CSector &sector = GetSector(x, y);
            CRepeatSector &rsector = GetRepeatSector(x, y);

            if (bCheckBuildings)
            {
                FindObjectsInRangeSectorList(sector.GetOverlapBuildingPtrList(), Coors, Range, Dist2D, pNum, MaxNum,
                                             ppResults);
            }
            if (bCheckVehicles)
            {
                FindObjectsInRangeSectorList(rsector.GetOverlapVehiclePtrList(), Coors, Range, Dist2D, pNum, MaxNum,
                                             ppResults);
            }
            if (bCheckPeds)
            {
                FindObjectsInRangeSectorList(rsector.GetOverlapPedPtrList(), Coors, Range, Dist2D, pNum, MaxNum,
                                             ppResults);
            }
            if (bCheckObjects)
            {
                FindObjectsInRangeSectorList(rsector.GetOverlapObjectPtrList(), Coors, Range, Dist2D, pNum, MaxNum,
                                             ppResults);
            }
            if (bCheckDummies)
            {
                FindObjectsInRangeSectorList(sector.GetOverlapDummyPtrList(), Coors, Range, Dist2D, pNum, MaxNum,
                                             ppResults);
            }
        }
    }
}

void CWorld::FindObjectsInRangeSectorList(CPtrList &list, const CVector &Coors, float Range, bool Dist2D, Int16 *pNum,
                                          Int16 MaxNum, CEntity **ppResults)
{
    float Distance;
    CVector Diff;

    Range = Range * Range;

    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        CEntity *pEntity11 = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity11->GetScanCode() != GetCurrentScanCode())
        {
            pEntity11->SetScanCode(GetCurrentScanCode());

            Diff = Coors - pEntity11->GetPosition();

            // FAKEMATCH (#949): Android has Diff.Magnitude2DSqr(), which with MagnitudeSqr() inlined beside it orders the squares
            // differently on the x87 stack
            if (Dist2D)
                Distance = Diff.x * Diff.x + Diff.y * Diff.y;
            else
                Distance = Diff.MagnitudeSqr();

            if (Distance < Range && *pNum < MaxNum)
            {
                if (ppResults)
                    ppResults[*pNum] = pEntity11;

                (*pNum)++;
            }
        }
    }
}

void CWorld::FindObjectsOfTypeInRange(uint32 ModelIndx, const CVector &Coors, float Range, bool Dist2D, Int16 *pNum,
                                      Int16 MaxNum, CEntity **ppResults, bool bCheckBuildings, bool bCheckVehicles,
                                      bool bCheckPeds, bool bCheckObjects, bool bCheckDummies)
{
    int32 nLeft = CMaths::Floor((Coors.x - Range) / 50.0f + 60.0f);
    int32 nBottom = CMaths::Floor((Coors.y - Range) / 50.0f + 60.0f);
    int32 nRight = CMaths::Floor((Coors.x + Range) / 50.0f + 60.0f);
    int32 nTop = CMaths::Floor((Coors.y + Range) / 50.0f + 60.0f);

    AdvanceCurrentScanCode();

    *pNum = 0;

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CSector &sector = GetSector(x, y);
            CRepeatSector &rsector = GetRepeatSector(x, y);

            if (bCheckBuildings)
            {
                FindObjectsOfTypeInRangeSectorList(ModelIndx, sector.GetOverlapBuildingPtrList(), Coors, Range, Dist2D,
                                                   pNum, MaxNum, ppResults);
            }
            if (bCheckVehicles)
            {
                FindObjectsOfTypeInRangeSectorList(ModelIndx, rsector.GetOverlapVehiclePtrList(), Coors, Range, Dist2D,
                                                   pNum, MaxNum, ppResults);
            }
            if (bCheckPeds)
            {
                FindObjectsOfTypeInRangeSectorList(ModelIndx, rsector.GetOverlapPedPtrList(), Coors, Range, Dist2D,
                                                   pNum, MaxNum, ppResults);
            }
            if (bCheckObjects)
            {
                FindObjectsOfTypeInRangeSectorList(ModelIndx, rsector.GetOverlapObjectPtrList(), Coors, Range, Dist2D,
                                                   pNum, MaxNum, ppResults);
            }
            if (bCheckDummies)
            {
                FindObjectsOfTypeInRangeSectorList(ModelIndx, sector.GetOverlapDummyPtrList(), Coors, Range, Dist2D,
                                                   pNum, MaxNum, ppResults);
            }
        }
    }
}

void CWorld::FindLodOfTypeInRange(uint32 ModelIndx, const CVector &Coors, float Range, bool Dist2D, Int16 *pNum,
                                  Int16 MaxNum, CEntity **ppResults)
{
    int32 nLeft = (Coors.x - Range) / 200.0f + 15.0f;
    int32 nBottom = (Coors.y - Range) / 200.0f + 15.0f;
    int32 nRight = (Coors.x + Range) / 200.0f + 15.0f;
    int32 nTop = (Coors.y + Range) / 200.0f + 15.0f;

    AdvanceCurrentScanCode();

    *pNum = 0;

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            FindObjectsOfTypeInRangeSectorList(ModelIndx, GetLodPtrList(x, y), Coors, Range, Dist2D, pNum, MaxNum,
                                               ppResults);
        }
    }
}

void CWorld::FindObjectsOfTypeInRangeSectorList(uint32 ModelIndx, CPtrList &list, const CVector &Coors, float Range,
                                                bool Dist2D, Int16 *pNum, Int16 MaxNum, CEntity **ppResults)
{
    float Distance;
    CVector Diff;

    Range = Range * Range;

    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        CEntity *pEntity11 = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity11->GetScanCode() != GetCurrentScanCode())
        {
            pEntity11->SetScanCode(GetCurrentScanCode());

            if (pEntity11->GetModelIndex() == ModelIndx)
            {
                Diff = Coors - pEntity11->GetPosition();

                // FAKEMATCH (#949): Android has Diff.Magnitude2DSqr(), as above
                if (Dist2D)
                    Distance = Diff.x * Diff.x + Diff.y * Diff.y;
                else
                    Distance = Diff.MagnitudeSqr();

                if (Distance < Range && *pNum < MaxNum)
                {
                    if (ppResults)
                        ppResults[*pNum] = pEntity11;

                    (*pNum)++;
                }
            }
        }
    }
}

#ifdef NONMATCHING
// 33 bytes off, all x87 scheduling: the original puts other work between each of its two `fcomp [fZero]` and their
// `fnstsw ax` (the prologue's `xor bl, bl` and stores, and `mov eax, Sign` before the second), where this keeps them
// together. Tried a ternary or if/else for Sign, `!(dz < 0)`, and the locals in other orders
bool CWorld::ProcessVerticalLineSectorList_FillGlobeColPoints(CPtrList &list, const CColLine &Line,
                                                              CEntity *&refEntityPtr, bool bSeeThroughStuff,
                                                              CStoredCollPoly *pStoredPoly)
{
    float fCollisionRatio = 1.0f;
    CColPoint colPoint;
    CPtrNode *pNode = list.GetHeadPtr();
    CColLine LocalLine = Line;
    bool KeepUsingThisEntity = false;
    CEntity *pEntity9 = NULL;
    int Sign = -1;

    if (LocalLine.m_vecEnd.z - LocalLine.m_vecStart.z >= 0.0f)
        Sign = 1;

    while (pNode || KeepUsingThisEntity == true)
    {
        if (!KeepUsingThisEntity)
        {
            pEntity9 = (CEntity *)pNode->GetPtr();
            pNode = pNode->GetNextPtr();

            LocalLine = Line;
        }

        KeepUsingThisEntity = false;
        if (pEntity9->GetScanCode() != GetCurrentScanCode() && pEntity9->GetUsesCollision())
        {
            pEntity9->SetScanCode(GetCurrentScanCode());

            fCollisionRatio = 1.0f;
            if (CCollision::ProcessVerticalLine(LocalLine, pEntity9->GetMatrix(), pEntity9->GetColModel(), colPoint,
                                                fCollisionRatio, bSeeThroughStuff, false, NULL))
            {
                if (FilledColPointIndex < 32)
                {
                    LocalLine.m_vecStart = colPoint.GetPosition();
                    if (Sign == 1)
                    {
                        if (LocalLine.m_vecEnd.z - LocalLine.m_vecStart.z > 0.0f)
                        {
                            pEntity9->SetScanCode(GetCurrentScanCode() - 1);
                            KeepUsingThisEntity = true;
                            gaTempSphereColPoints[FilledColPointIndex] = colPoint;
                            FilledColPointIndex++;
                        }
                        else
                            KeepUsingThisEntity = false;
                    }
                    else
                    {
                        if (LocalLine.m_vecEnd.z - LocalLine.m_vecStart.z < 0.0f)
                        {
                            pEntity9->SetScanCode(GetCurrentScanCode() - 1);
                            KeepUsingThisEntity = true;
                            gaTempSphereColPoints[FilledColPointIndex] = colPoint;
                            FilledColPointIndex++;
                        }
                        else
                            KeepUsingThisEntity = false;
                    }

                    LocalLine.m_vecStart.z += Sign * 0.1f;
                }
            }
        }
    }

    if (FilledColPointIndex > 0)
        return true;
    return false;
}
#endif

#ifdef NONMATCHING
// The original's scan-code test is `nop` and the 8-byte `cmp word ptr [ms_nCurrentScanCode], -1` (66 83 3D ... FF),
// where cl emits the 9-byte `66 81 3D ... FF FF` that every other copy has: rewritten bytes, which nothing in the source
// gives (docs/decompiling.md, `some-of-the-original-isnt-what-cl-emits`)
bool CWorld::ProcessVerticalLine(const CVector &vecStart, float zEnd, CColPoint &colPoint, CEntity *&refEntityPtr,
                                 bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects,
                                 bool bCheckDummies, bool bSeeThroughStuff, CStoredCollPoly *pStoredPoly)
{
    AdvanceCurrentScanCode();

    ms_iProcessLineNumCrossings = 0;

    int32 nStartX = CMaths::Floor(vecStart.x / 50.0f + 60.0f);
    int32 nStartY = CMaths::Floor(vecStart.y / 50.0f + 60.0f);

    bool ret = ProcessVerticalLineSector(GetSector(nStartX, nStartY), GetRepeatSector(nStartX, nStartY),
                                         CColLine(vecStart, CVector(vecStart.x, vecStart.y, zEnd)), colPoint,
                                         refEntityPtr, bCheckBuildings, bCheckVehicles, bCheckPeds, bCheckObjects,
                                         bCheckDummies, bSeeThroughStuff, pStoredPoly);

    return ret;
}
#endif

bool CWorld::ProcessVerticalLine_FillGlobeColPoints(const CVector &vecStart, float zEnd, CEntity *&refEntityPtr,
                                                    bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds,
                                                    bool bCheckObjects, bool bCheckDummies, bool bSeeThroughStuff,
                                                    CStoredCollPoly *pStoredPoly)
{
    AdvanceCurrentScanCode();

    int32 nStartX = CMaths::Floor(vecStart.x / 50.0f + 60.0f);
    int32 nStartY = CMaths::Floor(vecStart.y / 50.0f + 60.0f);
    FilledColPointIndex = 0;

    return ProcessVerticalLineSector_FillGlobeColPoints(GetSector(nStartX, nStartY), GetRepeatSector(nStartX, nStartY),
                                                        CColLine(vecStart, CVector(vecStart.x, vecStart.y, zEnd)),
                                                        refEntityPtr, bCheckBuildings, bCheckVehicles, bCheckPeds,
                                                        bCheckObjects, bCheckDummies, bSeeThroughStuff, pStoredPoly);
}

bool CWorld::GetIsLineOfSightSectorClear(CSector &sector, CRepeatSector &rsector, const CColLine &line,
                                         bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects,
                                         bool bCheckDummies, bool bSeeThroughStuff, bool bIgnoreSomeObjectsForCamera)
{
    if (bCheckBuildings)
    {
        if (!GetIsLineOfSightSectorListClear(sector.GetOverlapBuildingPtrList(), line, bSeeThroughStuff, false))
            return false;
    }

    if (bCheckVehicles)
    {
        if (!GetIsLineOfSightSectorListClear(rsector.GetOverlapVehiclePtrList(), line, bSeeThroughStuff, false))
            return false;
    }

    if (bCheckPeds)
    {
        if (!GetIsLineOfSightSectorListClear(rsector.GetOverlapPedPtrList(), line, bSeeThroughStuff, false))
            return false;
    }

    if (bCheckObjects)
    {
        if (!GetIsLineOfSightSectorListClear(rsector.GetOverlapObjectPtrList(), line, bSeeThroughStuff,
                                             bIgnoreSomeObjectsForCamera))
            return false;
    }

    if (bCheckDummies)
    {
        if (!GetIsLineOfSightSectorListClear(sector.GetOverlapDummyPtrList(), line, bSeeThroughStuff, false))
            return false;
    }

    return true;
}

bool CWorld::GetIsLineOfSightSectorListClear(CPtrList &list, const CColLine &line, bool bSeeThroughStuff,
                                             bool bIgnoreSomeObjectsForCamera)
{
    CPtrNode *pNode = list.GetHeadPtr();

    while (pNode)
    {
        CEntity *pEntity7 = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity7->GetScanCode() != GetCurrentScanCode() && pEntity7->GetUsesCollision())
        {
            pEntity7->SetScanCode(GetCurrentScanCode());

            if (pEntity7 != pIgnoreEntity)
            {
                if (!(bIgnoreSomeObjectsForCamera && CameraToIgnoreThisObject(pEntity7)))
                {
                    if (CCollision::TestLineOfSight(line, pEntity7->GetMatrix(), pEntity7->GetColModel(),
                                                    bSeeThroughStuff, false))
                        return false;
                }
            }
        }
    }

    return true;
}

bool CWorld::CameraToIgnoreThisObject(CEntity *pObject)
{
    if (CGarages::IsModelIndexADoor(pObject->GetModelIndex()))
        return false;

    uint8 flagCollide = ((CObject *)pObject)->m_pObjectInfo->m_CamAvoidThis;

    bool bPedMode = gCurCamColVars < 10;  // CAM_COL_VARS_FOLLOW_CAR_NEAR_RANGE, Camera.h's enum

    switch (flagCollide)
    {
    case CAMERA_DISALLOW_COLLISION:
        return true;
    case CAMERA_ALLOW_COLLISION_PED_ONLY:
        return !bPedMode;
    case CAMERA_ALLOW_COLLISION:
        return false;
    case CAMERA_ALLOW_COLLISION_VEHICLE_ONLY:
        return bPedMode;
    }
    return true;
}

Int32 CWorld::FindPlayerSlotWithPedPointer(void *pPlayersPed)
{
    Int32 C;

    for (C = 0; C < 2; C++)
    {
        if (Players[C].pPed == pPlayersPed)
            return C;
    }
    return -1;
}

Int32 CWorld::FindPlayerSlotWithRemoteVehiclePointer(void *pRemote)
{
    Int32 C;

    for (C = 0; C < 2; C++)
    {
        if (Players[C].pRemoteVehicle == pRemote)
            return C;
    }
    return -1;
}

Int32 CWorld::FindPlayerSlotWithVehiclePointer(CEntity *pVehicle)
{
    Int32 C;

    for (C = 0; C < 2; C++)
    {
        if (Players[C].pPed && Players[C].pPed->m_pMyVehicle == pVehicle)
            return C;
    }
    return 0;  // the first player, not the other two's -1
}
