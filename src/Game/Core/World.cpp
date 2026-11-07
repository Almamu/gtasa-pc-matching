#include "World.h"
#include <stdio.h>
#include "Debug.h"
#include "Dummy.h"
#include "Entity.h"
#include "Fire.h"
#include "Physical.h"
#include "ModelIndices.h"
#include "Pools.h"
#include "player.h"
#include "Timer.h"
#include "Wanted.h"
#include "../Maths/Maths.h"
#include "../Maths/matrix.h"
#include "../ModelInfo/AtomicModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Animation/CutsceneMgr.h"
#include "../Buildings/IplStore.h"
#include "../Collision/ColBox.h"
#include "../Collision/ColLine.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColPoint.h"
#include "../Collision/ColSphere.h"
#include "../Collision/Collision.h"
#include "../Event/Events.h"
#include "../Control/carctrl.h"
#include "../Control/garages.h"
#include "../Control/pickups.h"
#include "../Control/tag.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Objects/ObjectData.h"
#include "../Peds/copped.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/population.h"
#include "../Task/TaskAttack.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Renderer/Shadows.h"
#include "../Weapons/explosion.h"
#include "../Weapons/ProjectileInfo.h"
#include "../Weapons/Weapon.h"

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
CSector CWorld::ms_aSectors[14400];

int FilledColPointIndex;

extern uint8 gCurCamColVars;

inline float CEntity::GetBoundRadius() const
{
    return CModelInfo::GetModelInfo(m_nModelIndex)->GetColModel().GetBoundRadius();
}

void CWorld::CheckBlockListIntegrity()
{
}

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

void CWorld::ShutDown()
{
    CPtrNode *pNode;
    CPtrNode *pNextNode;

    CIplStore::Shutdown();

    for (int32 i = 0; i < 900; i++)
    {
        pNode = ms_aLodPtrLists[i].GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }
    }

    for (int32 i = 0; i < 256; i++)
    {
        CRepeatSector &sector = ms_aRepeatSectors[i];

        pNode = sector.GetOverlapVehiclePtrList().GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }

        pNode = sector.GetOverlapPedPtrList().GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }

        pNode = sector.GetOverlapObjectPtrList().GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }
    }

    for (int32 i = 0; i < 14400; i++)
    {
        CSector &sector = ms_aSectors[i];

        pNode = sector.GetOverlapBuildingPtrList().GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }

        pNode = sector.GetOverlapDummyPtrList().GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }

        sector.GetOverlapBuildingPtrList().Flush();
        sector.GetOverlapDummyPtrList().Flush();
    }

    for (int32 i = 0; i < 14400; i++)
    {
        CSector &sector = ms_aSectors[i];

        if (sector.GetOverlapBuildingPtrList().GetHeadPtr())
        {
            sprintf(gString, "Building overlap list %d,%d not empty\n", i % 120, i / 120);
            sector.GetOverlapBuildingPtrList().Flush();
        }
        if (sector.GetOverlapDummyPtrList().GetHeadPtr())
        {
            sprintf(gString, "Dummy overlap list %d,%d not empty\n", i % 120, i / 120);
            sector.GetOverlapDummyPtrList().Flush();
        }
    }

    for (int32 i = 0; i < 256; i++)
    {
        CRepeatSector &sector = ms_aRepeatSectors[i];

        if (sector.GetOverlapVehiclePtrList().GetHeadPtr())
        {
            // original bug: these three use the sector grid's 120 for the 16x16 repeat sectors
            sprintf(gString, "Vehicle overlap list %d,%d not empty\n", i % 120, i / 120);
            sector.GetOverlapVehiclePtrList().Flush();
        }
        if (sector.GetOverlapPedPtrList().GetHeadPtr())
        {
            sprintf(gString, "Ped overlap list %d,%d not empty\n", i % 120, i / 120);
            sector.GetOverlapPedPtrList().Flush();
        }
        if (sector.GetOverlapObjectPtrList().GetHeadPtr())
        {
            sprintf(gString, "Object overlap list %d,%d not empty\n", i % 120, i / 120);
            sector.GetOverlapObjectPtrList().Flush();
        }
    }

    ms_listMovingEntityPtrs.Flush();
    ms_listObjectsWithControlCode.Flush();

    for (UInt32 i = 0; i < 2; i++)
        Players[i].PlayerPedData.DeAllocateData();
}

void CWorld::ClearForRestart()
{
    CPtrNode *pNode;
    CPtrNode *pNextNode;

    if (CCutsceneMgr::IsCutsceneLoaded())
        CCutsceneMgr::DeleteCutsceneData();

    CProjectileInfo::RemoveAllProjectiles();

    CObject::DeleteAllTempObjects();
    CObject::DeleteAllMissionObjects();
    CPopulation::ConvertAllObjectsToDummyObjects();

    for (int32 i = 0; i < 256; i++)
    {
        CRepeatSector &sector = ms_aRepeatSectors[i];

        pNode = sector.GetOverlapPedPtrList().GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }

        pNode = sector.GetOverlapVehiclePtrList().GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }
    }

    CPickups::ReInit();

    CPools::CheckPoolsEmpty();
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

// A draft, but compiled in the matching build too: with its body in sight, cl keeps RepositionOneObject's inlined
// FindGroundZFor3DCoord's TestEntity in a dead argument slot as the original does (the asm's copy is the one linked)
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

void CWorld::FindObjectsKindaColliding(const CVector &Coors, float Range, bool Dist2D, Int16 *pNum, Int16 MaxNum,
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
                FindObjectsKindaCollidingSectorList(sector.GetOverlapBuildingPtrList(), Coors, Range, Dist2D, pNum, MaxNum, ppResults);
            if (bCheckVehicles)
                FindObjectsKindaCollidingSectorList(rsector.GetOverlapVehiclePtrList(), Coors, Range, Dist2D, pNum, MaxNum, ppResults);
            if (bCheckPeds)
                FindObjectsKindaCollidingSectorList(rsector.GetOverlapPedPtrList(), Coors, Range, Dist2D, pNum, MaxNum, ppResults);
            if (bCheckObjects)
                FindObjectsKindaCollidingSectorList(rsector.GetOverlapObjectPtrList(), Coors, Range, Dist2D, pNum, MaxNum, ppResults);
            if (bCheckDummies)
                FindObjectsKindaCollidingSectorList(sector.GetOverlapDummyPtrList(), Coors, Range, Dist2D, pNum, MaxNum, ppResults);
        }
    }
}

void CWorld::FindObjectsKindaCollidingSectorList(CPtrList &list, const CVector &Coors, float Range, bool Dist2D,
                                                 Int16 *pNum, Int16 MaxNum, CEntity **ppResults)
{
    float Distance;
    CVector Diff;

    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        CEntity *pEntity11 = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity11->GetScanCode() != GetCurrentScanCode())
        {
            pEntity11->SetScanCode(GetCurrentScanCode());

            Diff = Coors - pEntity11->GetBoundCentre();

            if (Dist2D)
                Distance = Diff.Magnitude2D();
            else
                Distance = Diff.Magnitude();

            if (Distance < pEntity11->GetBoundRadius() + Range)
            {
                if (*pNum < MaxNum)
                {
                    if (ppResults)
                        ppResults[*pNum] = pEntity11;

                    (*pNum)++;
                }
            }
        }
    }
}

void CWorld::FindObjectsIntersectingCube(const CVector &CoorsMin, const CVector &CoorsMax, Int16 *pNum, Int16 MaxNum,
                                         CEntity **ppResults, bool bCheckBuildings, bool bCheckVehicles,
                                         bool bCheckPeds, bool bCheckObjects, bool bCheckDummies)
{
    int32 nLeft = CMaths::Floor(CoorsMin.x / 50.0f + 60.0f);
    int32 nBottom = CMaths::Floor(CoorsMin.y / 50.0f + 60.0f);
    int32 nRight = CMaths::Floor(CoorsMax.x / 50.0f + 60.0f);
    int32 nTop = CMaths::Floor(CoorsMax.y / 50.0f + 60.0f);

    AdvanceCurrentScanCode();

    *pNum = 0;

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CSector &sector = GetSector(x, y);
            CRepeatSector &rsector = GetRepeatSector(x, y);

            if (bCheckBuildings)
                FindObjectsIntersectingCubeSectorList(sector.GetOverlapBuildingPtrList(), CoorsMin, CoorsMax, pNum, MaxNum, ppResults);
            if (bCheckVehicles)
                FindObjectsIntersectingCubeSectorList(rsector.GetOverlapVehiclePtrList(), CoorsMin, CoorsMax, pNum, MaxNum, ppResults);
            if (bCheckPeds)
                FindObjectsIntersectingCubeSectorList(rsector.GetOverlapPedPtrList(), CoorsMin, CoorsMax, pNum, MaxNum, ppResults);
            if (bCheckObjects)
                FindObjectsIntersectingCubeSectorList(rsector.GetOverlapObjectPtrList(), CoorsMin, CoorsMax, pNum, MaxNum, ppResults);
            if (bCheckDummies)
                FindObjectsIntersectingCubeSectorList(sector.GetOverlapDummyPtrList(), CoorsMin, CoorsMax, pNum, MaxNum, ppResults);
        }
    }
}

void CWorld::FindObjectsIntersectingCubeSectorList(CPtrList &list, const CVector &CoorsMin, const CVector &CoorsMax,
                                                   Int16 *pNum, Int16 MaxNum, CEntity **ppResults)
{
    CVector Diff;
    CEntity *pEntity;

    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != GetCurrentScanCode())
        {
            pEntity->SetScanCode(GetCurrentScanCode());

            if (pEntity->GetPosition().x + pEntity->GetBoundRadius() >= CoorsMin.x &&
                pEntity->GetPosition().x - pEntity->GetBoundRadius() <= CoorsMax.x &&
                pEntity->GetPosition().y + pEntity->GetBoundRadius() >= CoorsMin.y &&
                pEntity->GetPosition().y - pEntity->GetBoundRadius() <= CoorsMax.y &&
                pEntity->GetPosition().z + pEntity->GetBoundRadius() >= CoorsMin.z &&
                pEntity->GetPosition().z - pEntity->GetBoundRadius() <= CoorsMax.z)
            {
                if (*pNum < MaxNum)
                {
                    if (ppResults)
                        ppResults[*pNum] = pEntity;

                    (*pNum)++;
                }
            }
        }
    }
}

void CWorld::FindObjectsIntersectingAngledCollisionBox(const CBox &Box, const CMatrix &RotationOfBoxMatrix,
                                                       const CVector &BoxCentre, float MinX, float MinY, float MaxX,
                                                       float MaxY, Int16 *pNum, Int16 MaxNum, CEntity **ppResults,
                                                       bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds,
                                                       bool bCheckObjects, bool bCheckDummies)
{
    int32 nLeft = CMaths::Floor(MinX / 50.0f + 60.0f);
    int32 nBottom = CMaths::Floor(MinY / 50.0f + 60.0f);
    int32 nRight = CMaths::Floor(MaxX / 50.0f + 60.0f);
    int32 nTop = CMaths::Floor(MaxY / 50.0f + 60.0f);

    AdvanceCurrentScanCode();

    *pNum = 0;

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CSector &sector = GetSector(x, y);
            CRepeatSector &rsector = GetRepeatSector(x, y);

            if (bCheckBuildings)
                FindObjectsIntersectingAngledCollisionBoxSectorList(sector.GetOverlapBuildingPtrList(), Box, RotationOfBoxMatrix, BoxCentre, pNum, MaxNum, ppResults);
            if (bCheckVehicles)
                FindObjectsIntersectingAngledCollisionBoxSectorList(rsector.GetOverlapVehiclePtrList(), Box, RotationOfBoxMatrix, BoxCentre, pNum, MaxNum, ppResults);
            if (bCheckPeds)
                FindObjectsIntersectingAngledCollisionBoxSectorList(rsector.GetOverlapPedPtrList(), Box, RotationOfBoxMatrix, BoxCentre, pNum, MaxNum, ppResults);
            if (bCheckObjects)
                FindObjectsIntersectingAngledCollisionBoxSectorList(rsector.GetOverlapObjectPtrList(), Box, RotationOfBoxMatrix, BoxCentre, pNum, MaxNum, ppResults);
            if (bCheckDummies)
                FindObjectsIntersectingAngledCollisionBoxSectorList(sector.GetOverlapDummyPtrList(), Box, RotationOfBoxMatrix, BoxCentre, pNum, MaxNum, ppResults);
        }
    }
}

void CWorld::FindObjectsIntersectingAngledCollisionBoxSectorList(CPtrList &list, const CBox &Box,
                                                                 const CMatrix &RotationOfBoxMatrix,
                                                                 const CVector &BoxCentre, Int16 *pNum, Int16 MaxNum,
                                                                 CEntity **ppResults)
{
    CEntity *pEntity;
    CColSphere Sphere;

    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != GetCurrentScanCode())
        {
            pEntity->SetScanCode(GetCurrentScanCode());

            // The entity's bounding sphere, in the box's axes
            Sphere.m_vecCentre = pEntity->GetPosition();
            Sphere.m_fRadius = pEntity->GetBoundRadius();
            Sphere.m_vecCentre -= BoxCentre;

            Sphere.m_vecCentre = Multiply3x3(Sphere.m_vecCentre, RotationOfBoxMatrix);

            if (CCollision::TestSphereBox(Sphere, Box))
            {
                if (*pNum < MaxNum)
                {
                    if (ppResults)
                        ppResults[*pNum] = pEntity;

                    (*pNum)++;
                }
            }
        }
    }
}

void CWorld::FindMissionEntitiesIntersectingCube(const CVector &CoorsMin, const CVector &CoorsMax, Int16 *pNum,
                                                 Int16 MaxNum, CEntity **ppResults, bool bCheckVehicles,
                                                 bool bCheckPeds, bool bCheckObjects)
{
    int32 nLeft = CMaths::Floor(CoorsMin.x / 50.0f + 60.0f);
    int32 nBottom = CMaths::Floor(CoorsMin.y / 50.0f + 60.0f);
    int32 nRight = CMaths::Floor(CoorsMax.x / 50.0f + 60.0f);
    int32 nTop = CMaths::Floor(CoorsMax.y / 50.0f + 60.0f);

    AdvanceCurrentScanCode();

    *pNum = 0;

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CRepeatSector &rsector = GetRepeatSector(x, y);

            if (bCheckVehicles)
            {
                FindMissionEntitiesIntersectingCubeSectorList(rsector.GetOverlapVehiclePtrList(), CoorsMin, CoorsMax,
                                                              pNum, MaxNum, ppResults, true, false, false);
            }
            if (bCheckPeds)
            {
                FindMissionEntitiesIntersectingCubeSectorList(rsector.GetOverlapPedPtrList(), CoorsMin, CoorsMax, pNum,
                                                              MaxNum, ppResults, false, true, false);
            }
            if (bCheckObjects)
            {
                FindMissionEntitiesIntersectingCubeSectorList(rsector.GetOverlapObjectPtrList(), CoorsMin, CoorsMax,
                                                              pNum, MaxNum, ppResults, false, false, true);
            }
        }
    }
}

#ifdef NONMATCHING
// 11 bytes off, in the first test only: the original loads the bound radius before the position's x
// (`fld [radius]; fadd [pos.x]`), and the other five load the position first, as here. Writing that one test (or all
// six) radius first, or keeping the radius in a local, changes the registers of the whole loop
void CWorld::FindMissionEntitiesIntersectingCubeSectorList(CPtrList &list, const CVector &CoorsMin,
                                                           const CVector &CoorsMax, Int16 *pNum, Int16 MaxNum,
                                                           CEntity **ppResults, bool EntitiesAreVehicles,
                                                           bool EntitiesArePeds, bool EntitiesAreObjects)
{
    CVector Diff;
    CEntity *pEntity;
    Bool8 IsAMissionEntity;

    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != GetCurrentScanCode())
        {
            pEntity->SetScanCode(GetCurrentScanCode());

            IsAMissionEntity = FALSE;
            if (EntitiesAreVehicles)
            {
                if (((CVehicle *)pEntity)->GetVehicleCreatedBy() == MISSION_VEHICLE)
                    IsAMissionEntity = TRUE;
            }
            else if (EntitiesArePeds)
            {
                if (((CPed *)pEntity)->GetCharCreatedBy() == MISSION_CHAR)
                    IsAMissionEntity = TRUE;
            }
            else
            {
                if (((CObject *)pEntity)->ObjectCreatedBy == MISSION_OBJECT ||
                    ((CObject *)pEntity)->ObjectCreatedBy == MISSION_BRAIN_OBJECT)
                    IsAMissionEntity = TRUE;
            }

            if (IsAMissionEntity)
            {
                if (pEntity->GetPosition().x + pEntity->GetBoundRadius() >= CoorsMin.x &&
                    pEntity->GetPosition().x - pEntity->GetBoundRadius() <= CoorsMax.x &&
                    pEntity->GetPosition().y + pEntity->GetBoundRadius() >= CoorsMin.y &&
                    pEntity->GetPosition().y - pEntity->GetBoundRadius() <= CoorsMax.y &&
                    pEntity->GetPosition().z + pEntity->GetBoundRadius() >= CoorsMin.z &&
                    pEntity->GetPosition().z - pEntity->GetBoundRadius() <= CoorsMax.z)
                {
                    if (*pNum < MaxNum)
                    {
                        if (ppResults)
                            ppResults[*pNum] = pEntity;

                        (*pNum)++;
                    }
                }
            }
        }
    }
}

#endif

#ifdef NONMATCHING
// 64 bytes off, all frame layout: the original's frame is 4 bytes bigger (0x24), keeps pResult and x in it and
// NearestDist in Coors's dead argument slot, where this keeps NearestDist in the frame and pResult in that slot. Tried
// the two locals the other way round, at the top of the function, and declared apart from their values
CEntity *CWorld::FindNearestObjectOfType(Int32 ModelIndex, const CVector &Coors, float Range, bool Dist2D,
                                         bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects,
                                         bool bCheckDummies)
{
    int32 nLeft = CMaths::Floor((Coors.x - Range) / 50.0f + 60.0f);
    int32 nBottom = CMaths::Floor((Coors.y - Range) / 50.0f + 60.0f);
    int32 nRight = CMaths::Floor((Coors.x + Range) / 50.0f + 60.0f);
    int32 nTop = CMaths::Floor((Coors.y + Range) / 50.0f + 60.0f);

    AdvanceCurrentScanCode();

    CEntity *pResult = NULL;
    float NearestDist = Range;

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CSector &sector = GetSector(x, y);
            CRepeatSector &rsector = GetRepeatSector(x, y);

            if (bCheckBuildings)
            {
                FindNearestObjectOfTypeSectorList(ModelIndex, sector.GetOverlapBuildingPtrList(), Coors, Range, Dist2D,
                                                  &pResult, &NearestDist);
            }
            if (bCheckVehicles)
            {
                FindNearestObjectOfTypeSectorList(ModelIndex, rsector.GetOverlapVehiclePtrList(), Coors, Range, Dist2D,
                                                  &pResult, &NearestDist);
            }
            if (bCheckPeds)
            {
                FindNearestObjectOfTypeSectorList(ModelIndex, rsector.GetOverlapPedPtrList(), Coors, Range, Dist2D,
                                                  &pResult, &NearestDist);
            }
            if (bCheckObjects)
            {
                FindNearestObjectOfTypeSectorList(ModelIndex, rsector.GetOverlapObjectPtrList(), Coors, Range, Dist2D,
                                                  &pResult, &NearestDist);
            }
            if (bCheckDummies)
            {
                FindNearestObjectOfTypeSectorList(ModelIndex, sector.GetOverlapDummyPtrList(), Coors, Range, Dist2D,
                                                  &pResult, &NearestDist);
            }
        }
    }

    return pResult;
}
#endif

void CWorld::FindNearestObjectOfTypeSectorList(Int32 ModelIndex, CPtrList &list, const CVector &Coors, float Range,
                                               bool Dist2D, CEntity **ppResult, float *pNearestDist)
{
    float Distance;
    CVector Diff;

    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != GetCurrentScanCode())
        {
            pEntity->SetScanCode(GetCurrentScanCode());

            if (pEntity->GetModelIndex() == ModelIndex || ModelIndex < 0)
            {
                Diff = Coors - pEntity->GetPosition();

                // FAKEMATCH (#949): Android has Diff.Magnitude2D(), which with Magnitude() inlined beside it orders the
                // squares differently on the x87 stack
                if (Dist2D)
                    Distance = CMaths::Sqrt(Diff.x * Diff.x + Diff.y * Diff.y);
                else
                    Distance = Diff.Magnitude();

                if (Distance < *pNearestDist)
                {
                    *pNearestDist = Distance;
                    *ppResult = pEntity;
                }
            }
        }
    }
}

float CWorld::FindGroundZForCoord(float x, float y)
{
    CVector TestCoors;
    CColPoint TestColPoint;
    CEntity *TestEntity;
    bool ReturnValue = false;

    TestCoors.x = x;
    TestCoors.y = y;
    TestCoors.z = 1000.0f;

    ReturnValue = ProcessVerticalLine(TestCoors, -1000.0f, TestColPoint, TestEntity, true, false, false, false, true,
                                      false, NULL);

    if (ReturnValue == false)
        return 20.0f;

    return TestColPoint.GetPosition().z;
}

float CWorld::FindGroundZFor3DCoord(float x, float y, float z, bool *pBool, CEntity **ppEnt)
{
    CVector TestCoors;
    CColPoint TestColPoint;
    CEntity *TestEntity;
    bool ReturnValue = false;

    TestCoors.x = x;
    TestCoors.y = y;
    TestCoors.z = z;

    ReturnValue = ProcessVerticalLine(TestCoors, -1000.0f, TestColPoint, TestEntity, true, false, false, false, false,
                                      false, NULL);

    if (ReturnValue == false)
    {
        if (pBool)
            *pBool = false;
        if (ppEnt)
            *ppEnt = NULL;
        return 0.0f;
    }
    else
    {
        if (pBool)
            *pBool = true;
        if (ppEnt)
            *ppEnt = TestEntity;
        return TestColPoint.GetPosition().z;
    }
}

// Up from the point: the first surface above it. PC prints when there's nowhere to put the answer
float CWorld::FindRoofZFor3DCoord(float x, float y, float z, bool *pBool)
{
    CVector TestCoors;
    CColPoint TestColPoint;
    CEntity *TestEntity;
    bool ReturnValue = false;

    TestCoors.x = x;
    TestCoors.y = y;
    TestCoors.z = z;

    ReturnValue =
        ProcessVerticalLine(TestCoors, 1000.0f, TestColPoint, TestEntity, true, false, false, false, true, false, NULL);

    if (ReturnValue == false)
    {
        if (pBool == NULL)
            printf("THERE IS NO MAP BELOW THE FOLLOWING COORS:%f %f %f. (FindGroundZFor3DCoord)\n", TestCoors.x,
                   TestCoors.y, TestCoors.z);
        else
            *pBool = false;
        return 20.0f;
    }
    else
    {
        if (pBool)
            *pBool = true;
        return TestColPoint.GetPosition().z;
    }
}

// Up from below the world: the lowest surface at x, y
float CWorld::FindLowestZForCoord(float x, float y)
{
    CVector TestCoors;
    CColPoint TestColPoint;
    CEntity *TestEntity;
    bool ReturnValue = false;

    TestCoors.x = x;
    TestCoors.y = y;
    TestCoors.z = -1000.0f;

    ReturnValue =
        ProcessVerticalLine(TestCoors, 1000.0f, TestColPoint, TestEntity, true, false, false, false, true, false, NULL);

    if (ReturnValue == false)
        return 20.0f;

    return TestColPoint.GetPosition().z;
}

void CWorld::TriggerExplosion(const CVector &vecPosition, float fEffectRadius, float fImpulseMagnitude,
                              CEntity *pExplodingEntity, CEntity *pExplosionOwner, bool BlowUpQuick,
                              float DamagePercentage)
{
    int32 nLeft = CMaths::Floor((vecPosition.x - fEffectRadius) / 50.0f + 60.0f);
    int32 nBottom = CMaths::Floor((vecPosition.y - fEffectRadius) / 50.0f + 60.0f);
    int32 nRight = CMaths::Floor((vecPosition.x + fEffectRadius) / 50.0f + 60.0f);
    int32 nTop = CMaths::Floor((vecPosition.y + fEffectRadius) / 50.0f + 60.0f);

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CRepeatSector &rsector = GetRepeatSector(x, y);

            TriggerExplosionSectorList(rsector.GetOverlapVehiclePtrList(), vecPosition, fEffectRadius,
                                       fImpulseMagnitude, pExplodingEntity, pExplosionOwner, BlowUpQuick,
                                       DamagePercentage);
            TriggerExplosionSectorList(rsector.GetOverlapPedPtrList(), vecPosition, fEffectRadius, fImpulseMagnitude,
                                       pExplodingEntity, pExplosionOwner, BlowUpQuick, DamagePercentage);
            TriggerExplosionSectorList(rsector.GetOverlapObjectPtrList(), vecPosition, fEffectRadius, fImpulseMagnitude,
                                       pExplodingEntity, pExplosionOwner, BlowUpQuick, DamagePercentage);
        }
    }
}

void CWorld::RepositionCertainDynamicObjects()
{
    CDummyPool &DummyPool = CPools::GetDummyPool();
    CDummy *pDummy;
    Int32 i = DummyPool.GetSize();
    while (i--)
    {
        pDummy = DummyPool.GetSlot(i);

        if (pDummy)
            RepositionOneObject(pDummy);
    }
}

void CWorld::SetAllCarsCanBeDamaged(bool DmgeFlag)
{
    int32 nPoolSize;
    int32 loop;
    CVehicle *pVehicle;
    CVehiclePool &pVehPool = CPools::GetVehiclePool();

    nPoolSize = pVehPool.GetSize();

    for (loop = 0; loop < nPoolSize; loop++)
    {
        pVehicle = pVehPool.GetSlot(loop);

        if (pVehicle)
            pVehicle->SetCanBeDamaged(DmgeFlag);
    }
}

void CWorld::ExtinguishAllCarFiresInArea(CVector Centre, float Radius)
{
    int32 nPoolSize;
    int32 loop;
    CVehicle *pVehicle;
    CVehiclePool &pVehPool = CPools::GetVehiclePool();
    float DistSqr;

    nPoolSize = pVehPool.GetSize();

    for (loop = 0; loop < nPoolSize; loop++)
    {
        pVehicle = pVehPool.GetSlot(loop);

        if (pVehicle)
        {
            DistSqr = (Centre.x - pVehicle->GetPosition().x) * (Centre.x - pVehicle->GetPosition().x) +
                      (Centre.y - pVehicle->GetPosition().y) * (Centre.y - pVehicle->GetPosition().y) +
                      (Centre.z - pVehicle->GetPosition().z) * (Centre.z - pVehicle->GetPosition().z);

            if (DistSqr < Radius * Radius)
            {
                pVehicle->ExtinguishCarFire();
            }
        }
    }
}

void CWorld::StopAllLawEnforcersInTheirTracks()
{
    CVehiclePool &VehPool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    Int32 i = VehPool.GetSize();
    while (i--)
    {
        pVehicle = VehPool.GetSlot(i);

        if (pVehicle && pVehicle->GetIsLawEnforcer())
            pVehicle->SetMoveSpeed(0.0f, 0.0f, 0.0f);
    }
}

void CWorld::CastShadowSectorList(CPtrList &list, float xmin, float ymin, float xmax, float ymax)
{
    // Nothing's cast here: the walk only stamps the entities
    CPtrNode *pNode = list.GetHeadPtr();

    while (pNode)
    {
        CEntity *pEntity10 = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity10->GetScanCode() != GetCurrentScanCode() && pEntity10->GetUsesCollision())
        {
            pEntity10->SetScanCode(GetCurrentScanCode());
        }
    }
}

void CWorld::ProcessForAnimViewer()
{
    CPtrNode *pNode = ms_listMovingEntityPtrs.GetHeadPtr();
    CEntity *pEntity;

    while (pNode)
    {
        pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (!pEntity->m_nFlags.bRemoveFromWorld)
        {
            pEntity->UpdateAnim();
            pEntity->UpdateRwMatrix();
            pEntity->UpdateRwFrame();
        }
    }
}

void CWorld::RemoveStaticObjects()
{
    CPtrNode *pNode;
    CPtrNode *pNextNode;

    for (int32 i = 0; i < 14400; i++)
    {
        CSector &sector = ms_aSectors[i];

        pNode = sector.GetOverlapBuildingPtrList().GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }

        pNode = sector.GetOverlapDummyPtrList().GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }

        sector.GetOverlapBuildingPtrList().Flush();
        sector.GetOverlapDummyPtrList().Flush();
    }

    for (int32 i = 0; i < 256; i++)
    {
        CRepeatSector &rsector = ms_aRepeatSectors[i];

        pNode = rsector.GetOverlapObjectPtrList().GetHeadPtr();
        while (pNode)
        {
            pNextNode = pNode->GetNextPtr();
            Remove((CEntity *)pNode->GetPtr());
            delete (CEntity *)pNode->GetPtr();
            pNode = pNextNode;
        }
    }
}

#ifdef NONMATCHING
// The comparison is compiled out: only the walk over the pairs is left. The original still stores each position (both
// into one 12-byte slot) and, once per outer entity with a non-empty rest, its model index (zero-extended, into the dead
// `list` argument slot), and never reads them: something that took their addresses was compiled out after the stores
// were placed. Here every copy is dead and goes, leaving 0x2e bytes against 0x80. An empty comparison, a sprintf and
// a squared distance didn't bring them back.
void CWorld::TestForBuildingsOnTopOfEachOther(CPtrList &list)
{
    CPtrNode *pNode = list.GetHeadPtr();
    CPtrNode *pCompare;

    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        CVector posn = pEntity->GetPosition();

        pCompare = pNode->GetNextPtr();
        while (pCompare)
        {
            CEntity *pEntity2 = (CEntity *)pCompare->GetPtr();
            CVector posn2 = pEntity2->GetPosition();

            pCompare = pCompare->GetNextPtr();
        }

        pNode = pNode->GetNextPtr();
    }
}
#endif

void CWorld::TestForUnusedModels(CPtrList &list, int32 *modelCounts)
{
    CPtrNode *pNode = list.GetHeadPtr();

    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();

        if (pEntity->GetScanCode() != GetCurrentScanCode())
        {
            pEntity->SetScanCode(GetCurrentScanCode());
            modelCounts[pEntity->GetModelIndex()]++;
        }

        pNode = pNode->GetNextPtr();
    }
}

void CWorld::RemoveEntityInsteadOfProcessingIt(CEntity *pEntityToRemove)
{
    // the other way round from Android: the original falls through to the non-ped case
    if (pEntityToRemove->GetType() != ENTITY_TYPE_PED)
    {
        Remove(pEntityToRemove);
        delete pEntityToRemove;
    }
    else
    {
        if (FindPlayerPed(-1) == pEntityToRemove)
            Remove(pEntityToRemove);
        else
            CPopulation::RemovePed((CPed *)pEntityToRemove);
    }
}

void CWorld::CallOffChaseForAreaSectorListVehicles(CPtrList &list, float MinX, float MinY, float MaxX, float MaxY,
                                                   float BiggerMinX, float BiggerMinY, float BiggerMaxX,
                                                   float BiggerMaxY)
{
    CPtrNode *pNode = list.GetHeadPtr();
    CVehicle *pVehicle;
    bool bTouching = false;
    Int32 ColSphere;
    CColModel *pColModel;
    CCollisionData *pColData;
    CVector Center;

    while (pNode)
    {
        pVehicle = (CVehicle *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pVehicle->GetScanCode() != GetCurrentScanCode())
        {
            pVehicle->SetScanCode(GetCurrentScanCode());

            if (pVehicle != FindPlayerVehicle(-1, false))
            {
                if (pVehicle->GetPosition().x > BiggerMinX && pVehicle->GetPosition().x < BiggerMaxX &&
                    pVehicle->GetPosition().y > BiggerMinY && pVehicle->GetPosition().y < BiggerMaxY)
                {
                    if (pVehicle->GetIsLawEnforcer())
                    {
                        if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_RAMPLAYER_FARAWAY ||
                            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_RAMPLAYER_CLOSE ||
                            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY ||
                            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_BLOCKPLAYER_CLOSE ||
                            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_DO_DRIVEBY_FARAWAY ||
                            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_DO_DRIVEBY_CLOSE)
                        {
                            // The cop waits for two seconds and, if touching the area, can't move further into it
                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
                            pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2000;

                            bTouching = false;

                            pColModel = &pVehicle->GetColModel();
                            pColData = pColModel->GetCollisionData();

                            for (ColSphere = 0; ColSphere < pColData->GetNoOfSpheres(); ColSphere++)
                            {
                                Center = pVehicle->GetMatrix() * pColData->GetSphere(ColSphere).m_vecCentre;
                                if (Center.x + pColData->GetSphere(ColSphere).m_fRadius > MinX &&
                                    Center.x - pColData->GetSphere(ColSphere).m_fRadius < MaxX &&
                                    Center.y + pColData->GetSphere(ColSphere).m_fRadius > MinY &&
                                    Center.y - pColData->GetSphere(ColSphere).m_fRadius < MaxY)
                                    bTouching = true;
                            }

                            if (bTouching)
                            {
                                if (pVehicle->GetPosition().x > (MinX + MaxX) * 0.5f)
                                    pVehicle->m_vecMoveSpeed.x = MAX(0.0f, pVehicle->m_vecMoveSpeed.x);
                                else
                                    pVehicle->m_vecMoveSpeed.x = MIN(0.0f, pVehicle->m_vecMoveSpeed.x);

                                if (pVehicle->GetPosition().y > (MinY + MaxY) * 0.5f)
                                    pVehicle->m_vecMoveSpeed.y = MAX(0.0f, pVehicle->m_vecMoveSpeed.y);
                                else
                                    pVehicle->m_vecMoveSpeed.y = MIN(0.0f, pVehicle->m_vecMoveSpeed.y);
                            }
                        }
                    }
                }
            }
        }
    }
}

void CWorld::CallOffChaseForAreaSectorListPeds(CPtrList &list, float MinX, float MinY, float MaxX, float MaxY,
                                               float BiggerMinX, float BiggerMinY, float BiggerMaxX, float BiggerMaxY)
{
    CPtrNode *pNode = list.GetHeadPtr();
    CPed *pPed;

    while (pNode)
    {
        pPed = (CPed *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pPed->GetScanCode() != GetCurrentScanCode())
        {
            pPed->SetScanCode(GetCurrentScanCode());

            CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
            CPed *pLeader = pPedGroup ? pPedGroup->GetGroupMembership()->GetLeader() : NULL;

            if (pPed != FindPlayerPed(-1) && pLeader != FindPlayerPed(-1))
            {
                if (pPed->GetPosition().x > MinX && pPed->GetPosition().x < MaxX && pPed->GetPosition().y > MinY &&
                    pPed->GetPosition().y < MaxY)
                {
                    // Those after the player or the player's vehicle stand still
                    CTaskComplexKillPedOnFoot *pTaskKill =
                        (CTaskComplexKillPedOnFoot *)pPed->GetPedIntelligence()->FindTaskActiveByType(
                            CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT);
                    CPed *pObjectivePed = pTaskKill ? pTaskKill->GetTargetPed() : NULL;

                    CTaskComplexDestroyCar *pTaskDestroy =
                        (CTaskComplexDestroyCar *)pPed->GetPedIntelligence()->FindTaskActiveByType(
                            CTaskTypes::TASK_COMPLEX_DESTROY_CAR);
                    CVehicle *pObjectiveVehicle = pTaskDestroy ? pTaskDestroy->GetTargetVehicle() : NULL;

                    if (pObjectivePed == FindPlayerPed(-1) ||
                        (pObjectiveVehicle && pObjectiveVehicle == FindPlayerVehicle(-1, false)))
                    {
                        if (pPed->IsAlive())
                        {
                            if (pPed->GetPedType() == PEDTYPE_COP)
                                FindPlayerWanted(-1)->RemovePursuitCop((CCopPed *)pPed);

                            {
                                CTaskSimpleStandStill *pTaskStandStill =
                                    new CTaskSimpleStandStill(0, true, false, 8.0f);
                                CEventScriptCommand event(TASK_PRIMARY_PRIMARY, pTaskStandStill, false);
                                pPed->GetPedIntelligence()->AddEvent(event, false);
                            }
                        }
                    }
                }
            }
        }
    }
}

void CWorld::HandleCollisionZoneChange(eLevelName OldZone, eLevelName NewZone)
{
}

void CWorld::DoZoneTestForChaser(CPhysical *pPhysical)
{
}

void CWorld::CallOffChaseForArea(float MinX, float MinY, float MaxX, float MaxY)
{
    float BiggerMinX, BiggerMinY, BiggerMaxX, BiggerMaxY;

    BiggerMinX = MinX - 10.0f;
    BiggerMaxX = MaxX + 10.0f;
    BiggerMinY = MinY - 10.0f;
    BiggerMaxY = MaxY + 10.0f;

    int32 nLeft = CMaths::Floor(BiggerMinX / 50.0f + 60.0f);
    int32 nBottom = CMaths::Floor(BiggerMinY / 50.0f + 60.0f);
    int32 nRight = CMaths::Floor(BiggerMaxX / 50.0f + 60.0f);
    int32 nTop = CMaths::Floor(BiggerMaxY / 50.0f + 60.0f);

    AdvanceCurrentScanCode();

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CRepeatSector &rsector = GetRepeatSector(x, y);

            CallOffChaseForAreaSectorListVehicles(rsector.GetOverlapVehiclePtrList(), MinX, MinY, MaxX, MaxY,
                                                  BiggerMinX, BiggerMinY, BiggerMaxX, BiggerMaxY);
            CallOffChaseForAreaSectorListPeds(rsector.GetOverlapPedPtrList(), MinX, MinY, MaxX, MaxY, BiggerMinX,
                                              BiggerMinY, BiggerMaxX, BiggerMaxY);
        }
    }
}

void CWorld::CastShadow(float xmin, float ymin, float xmax, float ymax)
{
    int32 nLeft = MAX((int32)CMaths::Floor(xmin / 50.0f + 60.0f), 0);
    int32 nBottom = MAX((int32)CMaths::Floor(ymin / 50.0f + 60.0f), 0);
    int32 nRight = MIN((int32)CMaths::Floor(xmax / 50.0f + 60.0f), 120);
    int32 nTop = MIN((int32)CMaths::Floor(ymax / 50.0f + 60.0f), 120);

    AdvanceCurrentScanCode();

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CSector &sector = GetSector(x, y);

            CastShadowSectorList(sector.GetOverlapBuildingPtrList(), xmin, ymin, xmax, ymax);
        }
    }
}

void CWorld::ProcessAttachedEntities()
{
    CVehiclePool &VehPool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    int32 i = VehPool.GetSize();
    while (i--)
    {
        pVehicle = VehPool.GetSlot(i);

        if (pVehicle && pVehicle->m_pAttachToEntity)
        {
            pVehicle->m_pNOCollisionVehicle = pVehicle->m_pAttachToEntity;
            pVehicle->PositionAttachedEntity();
            pVehicle->UpdateRwMatrix();
            pVehicle->UpdateRwFrame();
        }
    }

    CObjectPool &ObjPool = CPools::GetObjectPool();
    CObject *pObject;
    i = ObjPool.GetSize();
    while (i--)
    {
        pObject = ObjPool.GetSlot(i);

        if (pObject && pObject->m_pAttachToEntity)
        {
            // Out of the world while it moves, to land in the lists of the sectors it ends up in
            Remove(pObject);

            pObject->PositionAttachedEntity();
            pObject->UpdateRwMatrix();
            pObject->UpdateRwFrame();

            Add(pObject);
        }
    }
}

void CWorld::RemoveReferencesToDeletedObject(CEntity *pToBeDeletedEntity)
{
    CPedPool &PedPool = CPools::GetPedPool();
    CPed *pPed;
    int32 i = PedPool.GetSize();
    while (i--)
    {
        pPed = PedPool.GetSlot(i);

        if (pPed && pPed != pToBeDeletedEntity)
        {
            pPed->RemoveRefsToEntity(pToBeDeletedEntity);

            if (pPed->m_pGroundPhysical == pToBeDeletedEntity)
                pPed->m_pGroundPhysical = NULL;
        }
    }

    CVehiclePool &VehPool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    i = VehPool.GetSize();
    while (i--)
    {
        pVehicle = VehPool.GetSlot(i);

        if (pVehicle && pVehicle != pToBeDeletedEntity)
        {
            pVehicle->RemoveRefsToEntity(pToBeDeletedEntity);
            pVehicle->RemoveRefsToVehicle(pToBeDeletedEntity);
        }
    }

    CObjectPool &ObjPool = CPools::GetObjectPool();
    CObject *pObject;
    i = ObjPool.GetSize();
    while (i--)
    {
        pObject = ObjPool.GetSlot(i);

        if (pObject && pObject != pToBeDeletedEntity)
        {
            pObject->RemoveRefsToEntity(pToBeDeletedEntity);
        }
    }
}

void CWorld::SetPedsOnFire(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit)
{
    CPedPool &pool = CPools::GetPedPool();
    CPed *pPed;
    int32 i = pool.GetSize();
    while (i--)
    {
        pPed = pool.GetSlot(i);

        if (pPed && pPed->GetPedState() != PED_DEAD && !pPed->m_nPedFlags.bInVehicle && !pPed->m_pFire &&
            !pPed->m_nPhysicalFlags.bNotDamagedByFlames)
        {
            if (ABS(pPed->GetPosition().z - CenterZ) < 5.0f)
            {
                float RadiusMultiplier = 1.0f;
                if (pPed == pCulprit)
                    RadiusMultiplier = 0.5f;

                if (ABS(pPed->GetPosition().x - CenterX) < Radius * RadiusMultiplier &&
                    ABS(pPed->GetPosition().y - CenterY) < Radius * RadiusMultiplier)
                {
                    if (!pPed->m_nPhysicalFlags.bOnlyDamagedByPlayer || !pCulprit ||
                        (pCulprit->GetIsTypePed() && ((CPed *)pCulprit)->IsPlayer()))
                    {
                        gFireManager.StartFire(pPed, pCulprit, 0.8f, true, 7000, 2);
                    }
                }
            }
        }
    }
}

void CWorld::SetPedsChoking(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit)
{
    CPedPool &pool = CPools::GetPedPool();
    CPed *pPed;
    int32 i = pool.GetSize();
    while (i--)
    {
        pPed = pool.GetSlot(i);

        if (pPed && pPed->GetPedState() != PED_DEAD && !pPed->m_nPedFlags.bInVehicle && !pPed->m_pFire &&
            !pPed->m_nPhysicalFlags.bNotDamagedByFlames && pPed->GetCharCreatedBy() != MISSION_CHAR)
        {
            if (ABS(pPed->GetPosition().z - CenterZ) < 5.0f && ABS(pPed->GetPosition().x - CenterX) < Radius &&
                ABS(pPed->GetPosition().y - CenterY) < Radius)
            {
                int32 dir = pPed->GetLocalDirection(CVector2D(pPed->GetPosition() - CVector(CenterX, CenterY, CenterZ)));
                CWeapon::GenerateDamageEvent(pPed, pCulprit, WEAPONTYPE_TEARGAS, 1, PED_SPHERE_CHEST, dir);
            }
        }
    }
}

void CWorld::SetCarsOnFire(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit)
{
    CVehiclePool &pool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    int32 i = pool.GetSize();
    while (i--)
    {
        pVehicle = pool.GetSlot(i);

        if (pVehicle && pVehicle->GetStatus() != STATUS_WRECKED && !pVehicle->m_pFire &&
            !pVehicle->m_nPhysicalFlags.bNotDamagedByFlames)
        {
            if (ABS(pVehicle->GetPosition().z - CenterZ) < 5.0f && ABS(pVehicle->GetPosition().x - CenterX) < Radius &&
                ABS(pVehicle->GetPosition().y - CenterY) < Radius)
            {
                gFireManager.StartFire(pVehicle, pCulprit, 0.8f, true, 7000, 100);
            }
        }
    }
}

void CWorld::SetWorldOnFire(float CenterX, float CenterY, float CenterZ, float Radius, CEntity *pCulprit)
{
    CVector pos(CenterX, CenterY, CenterZ);

    CEntity *colEntity = TestSphereAgainstWorld(pos, Radius, NULL, true, false, false, true, false, false);

    if (colEntity)
    {
        if (gFireManager.GetNumFiresInRange(&pos, 2.0f) == 0)
        {
            gFireManager.StartFire(pos, 0.8f, true, NULL, 7000, 100, true);
        }
    }
}

// What SprayPaintWorld adds to a tag's alpha each time (Android has the 8 inline): in .data just before SnookerTableMax
int16 unk_8cdef0 = 8;

// Paints the tags in reach, handing back the last one's facing in vecHitNormal: 0 if there was none, 1 if one was
// painted, 2 if one finished this frame.
int CWorld::SprayPaintWorld(CVector &vecPos, CVector &vecHitNormal, float fRadius, bool bFadeUp)
{
    CEntity *ppResults[16];
    int16 nOldAlpha, nAlpha;
    int16 nNum, i;
    bool bHitSomething = false, bFinishedTaggingThisFrame = false;

    FindObjectsInRange(vecPos, fRadius, false, &nNum, 15, ppResults, true, false, false, false, false);

    for (i = 0; i < nNum; i++)
    {
        if (CTagManager::IsTag(ppResults[i]))
        {
            // set first, as the original stores it straight after IsTag (Android sets it after SetAlpha)
            bHitSomething = true;

            vecHitNormal = ppResults[i]->GetMatrix().GetForward();

            nOldAlpha = CTagManager::GetAlpha(ppResults[i]);
            // original bug: nAlpha is never set when bFadeUp is false (ShotInfo.cpp, the only caller here, passes true)
            if (bFadeUp)
                nAlpha = MIN(255, nOldAlpha + unk_8cdef0);

            if (nOldAlpha < 255 && nAlpha == 255)
                bFinishedTaggingThisFrame = true;

            CTagManager::SetAlpha(ppResults[i], nAlpha);
        }
    }

    if (bFinishedTaggingThisFrame)
        return 2;
    if (bHitSomething)
        return 1;
    return 0;
}

#ifdef NONMATCHING
// Two instructions apart, in building the node's position for Teleport: the original stores the copied x into the
// argument after `fstp` of y to its temporary, this has it before. Tried: a CVector local for the node's coordinates,
// a z += 2 on it, a CPathNode pointer local, and per-axis getters, which are all further off. RemoveFallenCars has the
// same difference at the same place.
void CWorld::RemoveFallenPeds()
{
    CPedPool &pool = CPools::GetPedPool();
    CPed *pPed;
    int32 i = pool.GetSize();
    while (i--)
    {
        pPed = pool.GetSlot(i);

        if (pPed)
        {
            // Fell through the world: random peds go, the others are put back
            if (pPed->GetPosition().z < -100.0f)
            {
                if (pPed->GetCharCreatedBy() == RANDOM_CHAR && !pPed->IsPlayer())
                {
                    CPopulation::RemovePed(pPed);
                }
                else
                {
                    CNodeAddress NearestNode = ThePaths.FindNodeClosestToCoors(pPed->GetPosition(), 1, 999999.9f, false,
                                                                               false, false, false, false);
                    if (NearestNode.IsEmpty())
                    {
                        pPed->GetMatrix().tz = -95.0f;
                        pPed->SetMoveSpeed(0.0f, 0.0f, 0.0f);
                    }
                    else
                    {
                        pPed->Teleport(CVector(ThePaths.FindNodePointer(NearestNode)->GetCoors().x,
                                               ThePaths.FindNodePointer(NearestNode)->GetCoors().y,
                                               ThePaths.FindNodePointer(NearestNode)->GetCoors().z + 2.0f),
                                       false);
                        pPed->SetMoveSpeed(0.0f, 0.0f, 0.0f);
                    }
                }
            }
        }
    }
}

// As RemoveFallenPeds: the same two instructions around building the node's position for Teleport
void CWorld::RemoveFallenCars()
{
    CVehiclePool &pool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    int32 i = pool.GetSize();
    while (i--)
    {
        pVehicle = pool.GetSlot(i);

        if (pVehicle)
        {
            // Fell through the world: the cars that matter are put back, random and parked ones go
            if (pVehicle->GetPosition().z < -100.0f)
            {
                if ((pVehicle->GetVehicleCreatedBy() == MISSION_VEHICLE &&
                     !pVehicle->m_nPhysicalFlags.bRenderScorched) ||
                    pVehicle == FindPlayerVehicle(-1, false) || (pVehicle->pDriver && pVehicle->pDriver->IsPlayer()))
                {
                    CNodeAddress NearestNode = ThePaths.FindNodeClosestToCoors(pVehicle->GetPosition(), 0, 999999.9f,
                                                                               false, false, false, false, false);
                    if (NearestNode.IsEmpty())
                    {
                        pVehicle->Teleport(CVector(pVehicle->GetPosition().x, pVehicle->GetPosition().y, 0.0f), true);
                    }
                    else
                    {
                        pVehicle->Teleport(CVector(ThePaths.FindNodePointer(NearestNode)->GetCoors().x,
                                                   ThePaths.FindNodePointer(NearestNode)->GetCoors().y,
                                                   ThePaths.FindNodePointer(NearestNode)->GetCoors().z + 3.0f),
                                           true);
                    }
                    pVehicle->SetMoveSpeed(0.0f, 0.0f, 0.0f);
                }
                else if (pVehicle->GetVehicleCreatedBy() == RANDOM_VEHICLE ||
                         pVehicle->GetVehicleCreatedBy() == PARKED_VEHICLE)
                {
                    Remove(pVehicle);
                    delete pVehicle;
                }
            }
        }
    }
}
#endif

void CWorld::UseDetonator(CEntity *pUser)
{
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    CVehicle *pVeh;
    Int32 i = VehiclePool.GetSize();
    while (i--)
    {
        pVeh = VehiclePool.GetSlot(i);

        if (pVeh)
        {
            if (pVeh->BombOnBoard == 3 /* remote */ && pVeh->pBombOwner == pUser)
            {
                pVeh->BombOnBoard = 0;
                pVeh->DelayedExplosion = 500;
                // the owner where Android has pUser: the same entity, and the original reads it back from the car
                pVeh->pDelayedExplosionInflictor = pVeh->pBombOwner;
                if (pVeh->pDelayedExplosionInflictor)
                    pVeh->pDelayedExplosionInflictor->RegisterReference(&pVeh->pDelayedExplosionInflictor);
            }
        }
    }

    CProjectileInfo::RemoveDetonatorProjectiles();
}

CEntity *CWorld::TestSphereAgainstWorld(CVector Coors, float Radius, CEntity *pException, bool bCheckBuildings,
                                        bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects, bool bCheckDummies,
                                        bool bCamIgnoreCertainObjects)
{
    CEntity *pColEnt = NULL;
    int32 nLeft = CMaths::Floor((Coors.x - Radius) / 50.0f + 60.0f);
    int32 nBottom = CMaths::Floor((Coors.y - Radius) / 50.0f + 60.0f);
    int32 nRight = CMaths::Floor((Coors.x + Radius) / 50.0f + 60.0f);
    int32 nTop = CMaths::Floor((Coors.y + Radius) / 50.0f + 60.0f);

    AdvanceCurrentScanCode();

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CSector &sector = GetSector(x, y);
            CRepeatSector &rsector = GetRepeatSector(x, y);

            if (bCheckBuildings)
            {
                pColEnt =
                    TestSphereAgainstSectorList(sector.GetOverlapBuildingPtrList(), Coors, Radius, pException, false);
                if (pColEnt)
                    return pColEnt;
            }
            if (bCheckVehicles)
            {
                pColEnt =
                    TestSphereAgainstSectorList(rsector.GetOverlapVehiclePtrList(), Coors, Radius, pException, false);
                if (pColEnt)
                    return pColEnt;
            }
            if (bCheckPeds)
            {
                pColEnt = TestSphereAgainstSectorList(rsector.GetOverlapPedPtrList(), Coors, Radius, pException, false);
                if (pColEnt)
                    return pColEnt;
            }
            if (bCheckObjects)
            {
                pColEnt = TestSphereAgainstSectorList(rsector.GetOverlapObjectPtrList(), Coors, Radius, pException,
                                                      bCamIgnoreCertainObjects);
                if (pColEnt)
                    return pColEnt;
            }
            if (bCheckDummies)
            {
                pColEnt =
                    TestSphereAgainstSectorList(sector.GetOverlapDummyPtrList(), Coors, Radius, pException, false);
                if (pColEnt)
                    return pColEnt;
            }
        }
    }

    return pColEnt;
}

#ifdef NONMATCHING
// Frame layout only: the original has OurColData at esp+0x64 and OurMat at 0x94, this has them the other way round, so
// every reference to either is a disp32 where the original has a disp8 (or the reverse), 0x21 bytes in all. The code
// is otherwise the same instruction for instruction. Changing the declaration order moves nothing.
CEntity *CWorld::TestSphereAgainstSectorList(CPtrList &list, CVector Coors, float Radius, CEntity *pException,
                                             bool bCamIgnoreCertainObjects)
{
    float Distance;
    CVector Diff;
    int32 NumCols;
    CMatrix OurMat;
    CColModel OurColModel;
    CCollisionData OurColData;
    CColSphere OurColSphere;

    // The sphere as a col model of one sphere at Coors, for ProcessColModels
    OurColModel.GetBoundSphere().m_vecCentre.x = 0.0f;
    OurColModel.GetBoundSphere().m_vecCentre.y = 0.0f;
    OurColModel.GetBoundSphere().m_vecCentre.z = 0.0f;
    OurColModel.GetBoundSphere().m_fRadius = Radius;

    OurColModel.m_pColData = &OurColData;

    OurColModel.GetBoundBox().m_vecMin.x = -Radius;
    OurColModel.GetBoundBox().m_vecMin.y = -Radius;
    OurColModel.GetBoundBox().m_vecMin.z = -Radius;
    OurColModel.GetBoundBox().m_vecMax.x = Radius;
    OurColModel.GetBoundBox().m_vecMax.y = Radius;
    OurColModel.GetBoundBox().m_vecMax.z = Radius;

    OurColSphere.m_vecCentre = CVector(0.0f, 0.0f, 0.0f);
    OurColSphere.m_fRadius = Radius;

    OurColData.m_nNoOfSpheres = 1;
    OurColData.m_pSphereArray = &OurColSphere;

    OurMat.SetTranslate(Coors);

    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != GetCurrentScanCode())
        {
            pEntity->SetScanCode(GetCurrentScanCode());

            if (pEntity != pException && pEntity->GetUsesCollision() &&
                !(bCamIgnoreCertainObjects && CameraToIgnoreThisObject(pEntity)))
            {
                Diff = Coors - pEntity->GetBoundCentre();
                Distance = Diff.Magnitude();

                if (Distance < pEntity->GetBoundRadius() + Radius)
                {
                    NumCols =
                        CCollision::ProcessColModels(OurMat, OurColModel, pEntity->GetMatrix(), pEntity->GetColModel(),
                                                     gaTempSphereColPoints, NULL, NULL, false);
                    if (NumCols)
                    {
                        OurColModel.m_pColData = NULL;
                        return pEntity;
                    }

                    // PC only: never true, as one member can't be both
                    if (pEntity->GetIsTypeVehicle() &&
                        ((CVehicle *)pEntity)->GetBaseVehicleType() == VEHICLE_TYPE_CAR &&
                        ((CVehicle *)pEntity)->GetBaseVehicleType() == VEHICLE_TYPE_PLANE &&
                        Radius + pEntity->GetColModel().GetBoundBox().m_vecMax.x > Distance)
                    {
                        OurColModel.m_pColData = NULL;
                        return pEntity;
                    }
                }
            }
        }
    }

    OurColModel.m_pColData = NULL;
    return NULL;
}
#endif

static UInt32 MIs[110];

void CWorld::PrintCarChanges()
{
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    CVehicle *pVeh;
    Int32 i = VehiclePool.GetSize();
    UInt32 MINow;
    while (i--)
    {
        pVeh = VehiclePool.GetSlot(i);

        if (pVeh && pVeh->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
            MINow = pVeh->GetModelIndex();
        else
            MINow = 0;

        if (MINow != MIs[i])
        {
            printf("Car ModelIndex (slot:%d) has changed from %d into %d\n", i, MIs[i], MINow);
            MIs[i] = MINow;
        }
    }
}

// Empty in Android; here it walks every sector's lists
void CWorld::TestForBuildingsOnTopOfEachOther()
{
    for (int32 y = 0; y < 120; y++)
    {
        for (int32 x = 0; x < 120; x++)
        {
            CSector &sector = GetSector(x, y);
            TestForBuildingsOnTopOfEachOther(sector.GetOverlapBuildingPtrList());
            TestForBuildingsOnTopOfEachOther(sector.GetOverlapDummyPtrList());
        }
    }
}

// A debug check: nothing reads the counts
void CWorld::TestForUnusedModels()
{
    int32 modelCounts[20000];

    for (int32 i = 0; i < 20000; i++)
        modelCounts[i] = 0;

    AdvanceCurrentScanCode();

    for (int32 y = 0; y < 120; y++)
    {
        for (int32 x = 0; x < 120; x++)
        {
            CSector &sector = GetSector(x, y);
            TestForUnusedModels(sector.GetOverlapBuildingPtrList(), modelCounts);
            TestForUnusedModels(sector.GetOverlapDummyPtrList(), modelCounts);
        }
    }
}

void CWorld::ClearCarsFromArea(float MinX, float MinY, float MinZ, float MaxX, float MaxY, float MaxZ)
{
    int32 nPoolSize;
    int32 loop;
    CVector vecPos;
    CVehicle *pVehicle;
    CVehiclePool &pVehPool = CPools::GetVehiclePool();

    nPoolSize = pVehPool.GetSize();

    for (loop = 0; loop < nPoolSize; loop++)
    {
        pVehicle = pVehPool.GetSlot(loop);

        if (pVehicle)
        {
            // A boat the player's standing on stays
            if (pVehicle != FindPlayerPed(-1)->m_pEntityStandingOn ||
                pVehicle->GetBaseVehicleType() != VEHICLE_TYPE_BOAT)
            {
                vecPos = pVehicle->GetPosition();

                if (vecPos.x >= MinX && vecPos.x <= MaxX && vecPos.y >= MinY && vecPos.y <= MaxY && vecPos.z >= MinZ &&
                    vecPos.z <= MaxZ)
                {
                    if (!pVehicle->m_nVehicleFlags.bIsLocked && pVehicle->CanBeDeleted())
                    {
                        if (pVehicle->pDriver)
                        {
                            CPopulation::RemovePed(pVehicle->pDriver);
                            if (pVehicle->pDriver)
                                pVehicle->pDriver->CleanUpOldReference((CEntity **)&pVehicle->pDriver);
                            pVehicle->pDriver = NULL;
                        }

                        for (int i = 0; i < pVehicle->m_nMaxPassengers; i++)
                        {
                            if (pVehicle->pPassengers[i])
                            {
                                CPed *pTempPed = pVehicle->pPassengers[i];
                                pVehicle->RemovePassenger(pTempPed);
                                CPopulation::RemovePed(pTempPed);
                            }
                        }

                        if (CCarCtrl::IsThisVehicleInteresting(pVehicle))
                            CGarages::StoreCarInNearestImpoundingGarage(pVehicle);

                        CCarCtrl::RemoveFromInterestingVehicleList(pVehicle);

                        Remove(pVehicle);
                        delete pVehicle;
                    }
                }
            }
        }
    }
}

void CWorld::ClearPedsFromArea(float MinX, float MinY, float MinZ, float MaxX, float MaxY, float MaxZ)
{
    int32 nPoolSize;
    int32 loop;
    CVector vecPos;
    CPed *pPed;
    CPedPool &pPedPool = CPools::GetPedPool();

    nPoolSize = pPedPool.GetSize();

    for (loop = 0; loop < nPoolSize; loop++)
    {
        pPed = pPedPool.GetSlot(loop);

        if (pPed)
        {
            if (!pPed->IsPlayer() && pPed->CanBeDeleted())
            {
                vecPos = pPed->GetPosition();

                if (vecPos.x >= MinX && vecPos.x <= MaxX && vecPos.y >= MinY && vecPos.y <= MaxY && vecPos.z >= MinZ &&
                    vecPos.z <= MaxZ)
                {
                    CPopulation::RemovePed(pPed);
                }
            }
        }
    }
}

CVehicle *CWorld::FindUnsuspectingTargetCar(CVector Coors, CVector AimTowardsCoors)
{
    CVehicle *pCar = NULL;
    float ClosestDist = 9999.9f;

    CVehiclePool &VehPool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    int32 i = VehPool.GetSize();
    while (i--)
    {
        pVehicle = VehPool.GetSlot(i);

        if (pVehicle && pVehicle->GetVehicleType() == VEHICLE_TYPE_CAR &&
            pVehicle->GetVehicleCreatedBy() == RANDOM_VEHICLE &&
            (pVehicle->GetStatus() == STATUS_SIMPLE || pVehicle->GetStatus() == STATUS_PHYSICS))
        {
            float Dist = (Coors - pVehicle->GetPosition()).Magnitude2D();

            if (Dist < ClosestDist)
            {
                float DotPr = DotProduct(AimTowardsCoors - pVehicle->GetPosition(), pVehicle->GetMatrix().GetForward());

                if (DotPr > 0.0f)
                {
                    ClosestDist = Dist;
                    pCar = pVehicle;
                }
            }
        }
    }

    return pCar;
}

// The nearest random civilian or gang member facing AimTowardsCoors, not wandering
CPed *CWorld::FindUnsuspectingTargetPed(CVector Coors, CVector AimTowardsCoors)
{
    CPed *pClosestPed = NULL;
    float ClosestDist = 9999.9f;

    CPedPool &PedPool = CPools::GetPedPool();
    CPed *pPed;
    int32 i = PedPool.GetSize();
    while (i--)
    {
        pPed = PedPool.GetSlot(i);

        if (pPed && pPed->GetCharCreatedBy() == RANDOM_CHAR && pPed->IsAlive())
        {
            Int32 PedType = pPed->GetPedType();

            if ((PedType >= PEDTYPE_GANG1 && PedType <= PEDTYPE_GANG10) || PedType == PEDTYPE_CIVMALE)
            {
                CTask *pTaskActive = pPed->GetPedIntelligence()->GetTaskActive();

                if (!pTaskActive || pTaskActive->GetTaskType() != CTaskTypes::TASK_COMPLEX_WANDER)
                {
                    float Dist = (Coors - pPed->GetPosition()).Magnitude2D();

                    if (Dist < ClosestDist)
                    {
                        float DotPr = DotProduct(AimTowardsCoors - pPed->GetPosition(), pPed->GetMatrix().GetForward());

                        if (DotPr > 0.0f)
                        {
                            ClosestDist = Dist;
                            pClosestPed = pPed;
                        }
                    }
                }
            }
        }
    }

    return pClosestPed;
}

void CWorld::ClearExcitingStuffFromArea(const CVector &Centre, float Radius, Bool8 bRemoveProjectiles)
{
    int32 nPoolSize;
    int32 loop;
    float DistSqr;
    CVector vecPos;
    CPed *pPed;
    CPedPool &pPedPool = CPools::GetPedPool();
    CVehicle *pVehicle;
    CVehiclePool &pVehPool = CPools::GetVehiclePool();

    nPoolSize = pPedPool.GetSize();
    for (loop = 0; loop < nPoolSize; loop++)
    {
        pPed = pPedPool.GetSlot(loop);

        if (pPed)
        {
            if (!pPed->IsPlayer() && pPed->CanBeDeleted())
            {
                vecPos = pPed->GetPosition();
                DistSqr = (vecPos.x - Centre.x) * (vecPos.x - Centre.x) + (vecPos.y - Centre.y) * (vecPos.y - Centre.y);

                if (DistSqr < Radius * Radius)
                {
                    CPedGroup *pPlayerGroup = CPedGroups::GetPedsGroup(FindPlayerPed(-1));
                    if (!pPlayerGroup || !pPlayerGroup->GetGroupMembership()->IsFollower(pPed))
                        CPopulation::RemovePed(pPed);
                }
            }
        }
    }

    nPoolSize = pVehPool.GetSize();
    for (loop = 0; loop < nPoolSize; loop++)
    {
        pVehicle = pVehPool.GetSlot(loop);

        if (pVehicle)
        {
            bool bIsInPlayerGroup = false;
            CPedGroup *pPlayerGroup = CPedGroups::GetPedsGroup(FindPlayerPed(-1));
            int i;
            for (i = 0; i < pVehicle->m_nMaxPassengers; i++)
            {
                CPed *pPassenger = pVehicle->pPassengers[i];
                if (pPassenger && pPlayerGroup && pPlayerGroup->GetGroupMembership()->IsFollower(pPassenger))
                {
                    bIsInPlayerGroup = true;
                    break;
                }
            }

            // Stays: a car with the player's followers in it, or a boat the player's standing on
            if (!bIsInPlayerGroup)
            {
                if (pVehicle != FindPlayerPed(-1)->m_pEntityStandingOn ||
                    pVehicle->GetBaseVehicleType() != VEHICLE_TYPE_BOAT)
                {
                    vecPos = pVehicle->GetPosition();
                    DistSqr =
                        (vecPos.x - Centre.x) * (vecPos.x - Centre.x) + (vecPos.y - Centre.y) * (vecPos.y - Centre.y);

                    if (DistSqr < Radius * Radius)
                    {
                        if (!pVehicle->m_nVehicleFlags.bIsLocked && pVehicle->CanBeDeleted())
                        {
                            if (!CGarages::IsPointWithinHideOutGarage(pVehicle->GetPosition()))
                            {
                                if (pVehicle->pDriver)
                                {
                                    CPopulation::RemovePed(pVehicle->pDriver);
                                    if (pVehicle->pDriver)
                                        pVehicle->pDriver->CleanUpOldReference((CEntity **)&pVehicle->pDriver);
                                    pVehicle->pDriver = NULL;
                                }

                                for (int i = 0; i < pVehicle->m_nMaxPassengers; i++)
                                {
                                    if (pVehicle->pPassengers[i])
                                    {
                                        CPed *pTempPed = pVehicle->pPassengers[i];
                                        pVehicle->RemovePassenger(pTempPed);
                                        CPopulation::RemovePed(pTempPed);
                                    }
                                }

                                if (CCarCtrl::IsThisVehicleInteresting(pVehicle))
                                    CGarages::StoreCarInNearestImpoundingGarage(pVehicle);

                                CCarCtrl::RemoveFromInterestingVehicleList(pVehicle);

                                Remove(pVehicle);
                                delete pVehicle;
                            }
                        }
                    }
                }
            }
        }
    }

    CObject::DeleteAllTempObjectsInArea(Centre, Radius);

    gFireManager.ExtinguishPoint(Centre, Radius);

    ExtinguishAllCarFiresInArea(Centre, Radius);

    CExplosion::RemoveAllExplosionsInArea(Centre, Radius);

    if (bRemoveProjectiles)
    {
        CProjectileInfo::RemoveAllProjectiles();
        CShadows::TidyUpShadows();
    }

    CPickups::RemoveUnnecessaryPickups(Centre, Radius);
}

void CWorld::RepositionOneObject(CEntity *pEntity)
{
    if (pEntity->GetModelIndex() == MI_PARKINGMETER || pEntity->GetModelIndex() == MI_PHONEBOOTH1 ||
        pEntity->GetModelIndex() == miWastebin || pEntity->GetModelIndex() == miBin1 ||
        pEntity->GetModelIndex() == miPostbox1 || pEntity->GetModelIndex() == miNewsstand1 ||
        pEntity->GetModelIndex() == miTrafficcone || pEntity->GetModelIndex() == miDump1 ||
        pEntity->GetModelIndex() == MI_ROADWORKBARRIER1 || pEntity->GetModelIndex() == MI_ROADBLOCKFUCKEDCAR1 ||
        pEntity->GetModelIndex() == MI_ROADBLOCKFUCKEDCAR2 || pEntity->GetModelIndex() == miBussign1 ||
        pEntity->GetModelIndex() == miNoparkingsign || pEntity->GetModelIndex() == miPhonesign ||
        pEntity->GetModelIndex() == miFireHydrant || pEntity->GetModelIndex() == miBollardlight ||
        pEntity->GetModelIndex() == miParktable1 || pEntity->GetModelIndex() == miParkingmeterG ||
        pEntity->GetModelIndex() == miTelgrphpole02 || pEntity->GetModelIndex() == MI_PARKBENCH ||
        pEntity->GetModelIndex() == miRoadworkbarrier ||
        ((CAtomicModelInfo *)CModelInfo::GetModelInfo(pEntity->GetModelIndex()))->GetIsAnyTree())
    {
        float ObjectHeight = CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMax.z -
                             CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMin.z;
        ObjectHeight = MAX(2.0f, ObjectHeight);

        pEntity->GetMatrix().tz = FindGroundZFor3DCoord(pEntity->GetMatrix().tx, pEntity->GetMatrix().ty,
                                                        pEntity->GetMatrix().tz + ObjectHeight, NULL, NULL) -
                                  CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMin.z;
        pEntity->UpdateRwMatrix();
        pEntity->UpdateRwFrame();
    }
    else if (pEntity->GetModelIndex() == miLamppost1 || pEntity->GetModelIndex() == miLamppost2 ||
             pEntity->GetModelIndex() == miLamppost3 || pEntity->GetModelIndex() == MI_TRAFFICLIGHTS_MIAMI ||
             pEntity->GetModelIndex() == MI_TRAFFICLIGHTS_VEGAS ||
             pEntity->GetModelIndex() == MI_TRAFFICLIGHTS_TWOVERTICAL ||
             pEntity->GetModelIndex() == MI_TRAFFICLIGHTS_3 || pEntity->GetModelIndex() == MI_TRAFFICLIGHTS_4 ||
             pEntity->GetModelIndex() == MI_TRAFFICLIGHTS_5 || pEntity->GetModelIndex() == miMlamppost ||
             pEntity->GetModelIndex() == miStreetlamp1 || pEntity->GetModelIndex() == miStreetlamp2)
    {
        float ObjectHeight = CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMax.z -
                             CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMin.z;
        ObjectHeight = MAX(2.0f, ObjectHeight);

        CVector vecBestPos = pEntity->GetPosition();
        CColModel *pColModel = &CModelInfo::GetColModel(pEntity->GetModelIndex());
        CCollisionData *pColData = pColModel->GetCollisionData();
        if (pColData)
        {
            if (pColData->m_nNoOfBoxes == 1)
            {
                vecBestPos.x = (pColData->m_pBoxArray[0].m_vecMin.x + pColData->m_pBoxArray[0].m_vecMax.x) * 0.5f;
                vecBestPos.y = (pColData->m_pBoxArray[0].m_vecMin.y + pColData->m_pBoxArray[0].m_vecMax.y) * 0.5f;
                vecBestPos.z = pColData->m_pBoxArray[0].m_vecMin.z;
                vecBestPos = pEntity->GetMatrix() * vecBestPos;
            }
            else if (pColData->m_nNoOfSpheres > 0)
            {
                vecBestPos.z = 1000.0f;
                for (int32 n = 0; n < pColData->m_nNoOfSpheres; n++)
                {
                    if (pColData->m_pSphereArray[n].m_vecCentre.z < vecBestPos.z)
                        vecBestPos = pColData->m_pSphereArray[n].m_vecCentre;
                }

                if (vecBestPos.z < 1000.0f)
                    vecBestPos = pEntity->GetMatrix() * vecBestPos;
            }

            pEntity->GetMatrix().tz =
                FindGroundZFor3DCoord(vecBestPos.x, vecBestPos.y, pEntity->GetMatrix().tz + ObjectHeight, NULL, NULL) -
                CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMin.z;
            pEntity->UpdateRwMatrix();
            pEntity->UpdateRwFrame();
        }
    }

    if (pEntity->GetModelIndex() == MI_BUOY)
    {
        // What picked the level isn't in this build: the ground test's results go unused and the level ends up a
        // constant (the initial values, assignments and block are the DWARF's: its location lists, cCol's scope)
        bool bOnGround = false;
        float fWaterLevel = 0.0f;
        float fGroundLevel = -100.0f;

        fGroundLevel = FindGroundZFor3DCoord(pEntity->GetMatrix().tx, pEntity->GetMatrix().ty,
                                             pEntity->GetMatrix().tz + 2.0f, &bOnGround, NULL);

        fWaterLevel = 6.0f;

        {
            CColModel &cCol = CModelInfo::GetColModel(pEntity->GetModelIndex());

            pEntity->GetMatrix().tz = fWaterLevel - 0.5f * (cCol.GetBoundBoxMax().z - cCol.GetBoundBoxMin().z) +
                                      0.2f * (cCol.GetBoundBoxMax().z - cCol.GetBoundBoxMin().z);
        }
    }
}
