#include "roadblocks.h"
#include "pathfind.h"
#include "../Collision/ColPoint.h"
#include "../Core/FileMgr.h"
#include "../Core/Fire.h"
#include "../Core/ModelIndices.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../Core/World.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/DamageMgr.h"
#include "carctrl.h"
#include "../Event/Events.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/CivilianPed.h"
#include "../Peds/copped.h"
#include "../Peds/Gangs.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/pedplacement.h"
#include "../Peds/population.h"
#include "../Peds/PopCycle.h"
#include "../Renderer/Streaming.h"
#include "../RwStuff/VisibilityPlugins.h"
#include "../Task/TaskAttack.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskGoTo.h"
#include "../Weapons/WeaponInfo.h"

CNodeAddress CRoadBlocks::RoadBlockNodes[325];
CScriptRoadBlock CRoadBlocks::aScriptRoadBlocks[16];

// Equivalent: The same instructions, but for the unrolled loop's first test: the original has the long form of je (0f 84) for a target
// that's in reach of the short one, 4 bytes more. A for with a break and an early return for C == 16 give the same je
void CRoadBlocks::RegisterScriptRoadBlock(CVector ArgCoors1, CVector ArgCoors2, bool bGangRoadBlock)
{
    Int32 C = 0;

    while (C < 16 && aScriptRoadBlocks[C].bActive)
    {
        C++;
    }

    if (C < 16)
    {
        aScriptRoadBlocks[C].bActive = true;
        aScriptRoadBlocks[C].bSafeToCreate = true;
        aScriptRoadBlocks[C].Coors1 = ArgCoors1;
        aScriptRoadBlocks[C].Coors2 = ArgCoors2;
        aScriptRoadBlocks[C].bGangRoadBlock = bGangRoadBlock;
    }
}

// Equivalent: the original's loop padding is a 3-byte lea esp, [esp] where cl has 7 bytes, and junk follows its ret
void CRoadBlocks::Init()
{
    Int32 R;

    bGenerateDynamicRoadBlocks = false;

    for (R = 0; R < 325; R++)
    {
        InOrOut[R] = true;
    }

    int32 FileID = CFileMgr::OpenFile("data\\paths\\roadblox.dat", "rb");

    CFileMgr::Read(FileID, (char *)&NumRoadBlocks, 4);
    CFileMgr::Read(FileID, (char *)RoadBlockNodes, 325 * 4);

    CFileMgr::CloseFile(FileID);

    ClearScriptRoadBlocks();
}

void CRoadBlocks::ClearScriptRoadBlocks()
{
    for (Int32 C = 0; C < 16; C++)
    {
        aScriptRoadBlocks[C].bActive = false;
    }
}

bool CRoadBlocks::GetRoadBlockNodeInfo(CNodeAddress Node, float &Width, CVector &VecAlongRoadBlock)
{
    CPathNode *pNode = ThePaths.FindNodePointer(Node);

    CLinkAddress Link1 = ThePaths.pAdjacentLinks[Node.GetRegion()][pNode->IndexAdjacentNodes];
    CLinkAddress Link2 = ThePaths.pAdjacentLinks[Node.GetRegion()][pNode->IndexAdjacentNodes + 1];

    if (!ThePaths.IsRegionLoaded(Link1) || !ThePaths.IsRegionLoaded(Link2))
    {
        return false;
    }
    else
    {
        CCarPathLink *pLink1 = ThePaths.FindLinkPointer(Link1);
        CCarPathLink *pLink2 = ThePaths.FindLinkPointer(Link2);

        Width = MAX(pLink1->LanesTo + pLink1->LanesFro, pLink2->LanesTo + pLink2->LanesFro) * 5.0f + 5.0f;

        CVector VecAlongRoad(pLink2->GetCoorsX() - pLink1->GetCoorsX(), pLink2->GetCoorsY() - pLink1->GetCoorsY(),
                             0.0f);
        VecAlongRoadBlock.x = VecAlongRoad.y;
        VecAlongRoadBlock.y = -VecAlongRoad.x;
        VecAlongRoadBlock.z = 0.0f;
        VecAlongRoadBlock.Normalise();

        return true;
    }
}

bool CRoadBlocks::ClearSpaceForRoadBlockObject(CVector BoxMinTrans, CVector BoxMaxTrans)
{
    Int16 NumObjectsInRange, Obj;
    CEntity *ObjectsInTheWay[2];
    CEntity *pObject;
    bool bCanDelete;

    CWorld::FindObjectsIntersectingCube(BoxMinTrans, BoxMaxTrans, &NumObjectsInRange, 2, ObjectsInTheWay, false, true,
                                        true, true, false);

    if (NumObjectsInRange > 2)
    {
        return false;
    }

    if (NumObjectsInRange > 0)
    {
        for (Obj = 0; Obj < NumObjectsInRange; Obj++)
        {
            pObject = ObjectsInTheWay[Obj];
            bCanDelete = false;

            if (pObject->GetIsTypeVehicle() && ((CVehicle *)pObject)->CanBeDeleted())
            {
                if (((CVehicle *)pObject)->m_nVehicleFlags.bCreateRoadBlockPeds)
                {
                    continue;
                }

                bCanDelete = true;
            }
            else if (pObject->GetIsTypePed() && ((CPed *)pObject)->CanBeDeleted())
            {
                bCanDelete = true;
            }
            else if (pObject->GetIsTypeObject() && ((CObject *)pObject)->ObjectCreatedBy != RANDOM_OBJECT &&
                     ((CObject *)pObject)->CanBeDeleted())
            {
                bCanDelete = true;
            }

            if (!bCanDelete)
            {
                return false;
            }

            CWorld::Remove(pObject);
            delete pObject;
        }
    }

    return true;
}

bool CRoadBlocks::GenerateRoadBlockPedsForCar(CVehicle *pVehicle, int nOrientationToCar, ePedType pedType)
{
    CPed *pNewPed;
    float PosMultiplier;
    int i;
    int32 modelId = 0;
    eCopType copType;
    CMatrix matNew;
    bool bCarIsVan = false;

    CVector vecPositionsCar[6] = {CVector(-1.5f, 1.9f, 0.0f), CVector(-1.5f, -2.6f, 0.0f), CVector(1.5f, 1.9f, 0.0f),
                                  CVector(1.5f, -2.6f, 0.0f), CVector(-1.5f, 0.0f, 0.0f),  CVector(1.5f, 0.0f, 0.0f)};

    CVector vecPositionsVan[6] = {CVector(0.0f, 3.2f, 0.0f),   CVector(1.5f, -1.8f, 0.0f), CVector(0.0f, 3.2f, 0.0f),
                                  CVector(-1.5f, -1.8f, 0.0f), CVector(-1.5f, 0.0f, 0.0f), CVector(1.5f, 0.0f, 0.0f)};

    CEntity *pPlayer;
    CVector vecPositionForPed;

    if (FindPlayerVehicle(-1, false))
    {
        pPlayer = FindPlayerVehicle(-1, false);
    }

    if (pedType == PEDTYPE_COP)
    {
        switch (pVehicle->GetModelIndex())
        {
        case 427:
            copType = COPTYPE_SWAT;
            modelId = 285;
            bCarIsVan = true;
            break;

        case 490:
            copType = COPTYPE_FBI;
            modelId = 286;
            bCarIsVan = true;
            break;

        case 433:
            copType = COPTYPE_ARMY;
            modelId = 287;
            bCarIsVan = true;
            break;

        case 599:
            copType = COPTYPE_NORMAL;
            bCarIsVan = true;
            break;

        default:
            copType = COPTYPE_NORMAL;
            bCarIsVan = false;
            break;
        }
    }
    else if (pedType >= PEDTYPE_GANG1 && pedType <= PEDTYPE_GANG10)
    {
        for (i = 0; i < 10; i++)
        {
            if (CPopCycle::m_pCurrZoneInfo->aGangStrengths[i] > 0)
            {
                modelId = CGangs::ChooseGangPedModel(i);

                if (modelId != -1)
                {
                    break;
                }
            }
        }

        if (modelId == -1)
        {
            return false;
        }
    }

    PosMultiplier = pVehicle->GetColModel().GetBoundRadius() /
                    CModelInfo::GetColModel(CStreaming::GetDefaultCopCarModel(false)).GetBoundRadius();

    for (i = 0; i < pVehicle->NumPedsForRoadBlock; i++)
    {
        if (bCarIsVan)
        {
            vecPositionForPed = pVehicle->GetMatrix() * (vecPositionsVan[nOrientationToCar * 2 + i] * PosMultiplier);
        }
        else
        {
            vecPositionForPed = pVehicle->GetMatrix() * (vecPositionsCar[nOrientationToCar * 2 + i] * PosMultiplier);
        }

        if (pedType == PEDTYPE_COP)
        {
            if (copType == COPTYPE_NORMAL || CStreaming::HasModelLoaded(modelId))
            {
                pNewPed = new CCopPed(copType);

                if (copType == COPTYPE_NORMAL)
                {
                    pNewPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
                }
            }
            else
            {
                pNewPed = new CCopPed(COPTYPE_NORMAL);
                pNewPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
            }
        }
        else
        {
            pNewPed = new CCivilianPed(pedType, modelId);
            pNewPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
        }

        CPedPlacement::FindZCoorForPed(&vecPositionForPed);

        pNewPed->SetPosition(vecPositionForPed);
        pNewPed->SetOrientation(0.0f, 0.0f, -PI / 2.0f);

        if (pedType == PEDTYPE_COP)
        {
            ((CCopPed *)pNewPed)->m_bRoadBlockCop = true;
            pNewPed->GetPedIntelligence()->AddTaskPrimary(
                new CTaskComplexWanderCop(PEDMOVE_STILL, CGeneral::GetRandomNumberInRange(0, 8)), false);
        }

        pNewPed->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleStandStill(0, true, false, 8.0f), false);

        pNewPed->m_nPedFlags.bStayInSamePlace = true;
        pNewPed->m_nPedFlags.bNotAllowedToDuck = true;
        pNewPed->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;

        if (!bCarIsVan || nOrientationToCar != 2)
        {
            pNewPed->m_nPedFlags.bCrouchWhenShooting = true;
        }
        else
        {
            pNewPed->m_nPedFlags.bCrouchWhenShooting = false;
        }

        pNewPed->m_pMyVehicle = pVehicle;
        pVehicle->RegisterReference((CEntity **)&pNewPed->m_pMyVehicle);
        pNewPed->m_nPedFlags.bCullExtraFarAway = true;
        CVisibilityPlugins::SetClumpAlpha((RpClump *)pNewPed->GetRwObject(), 0);

        if (pedType != PEDTYPE_COP)
        {
            Int32 RandomInt = CGeneral::GetRandomNumberInRange(0, 100);
            eWeaponType weaponType;

            if (CGangs::Gang[pedType - PEDTYPE_GANG1].ThirdWeapon)
            {
                if (RandomInt < 33)
                {
                    weaponType = CGangs::Gang[pedType - PEDTYPE_GANG1].FirstWeapon;
                }
                else if (RandomInt < 66)
                {
                    weaponType = CGangs::Gang[pedType - PEDTYPE_GANG1].SecondWeapon;
                }
                else
                {
                    weaponType = CGangs::Gang[pedType - PEDTYPE_GANG1].ThirdWeapon;
                }
            }
            else if (CGangs::Gang[pedType - PEDTYPE_GANG1].SecondWeapon)
            {
                if (RandomInt >= 50)
                {
                    weaponType = CGangs::Gang[pedType - PEDTYPE_GANG1].SecondWeapon;
                }
                else
                {
                    weaponType = CGangs::Gang[pedType - PEDTYPE_GANG1].FirstWeapon;
                }
            }
            else
            {
                weaponType = CGangs::Gang[pedType - PEDTYPE_GANG1].FirstWeapon;
            }

            if (weaponType)
            {
                pNewPed->GiveDelayedWeapon(weaponType, 25001);
                pNewPed->SetCurrentWeapon(CWeaponInfo::GetWeaponInfo(weaponType, 1)->m_nWeaponSlot);
            }
        }

        CWorld::Add(pNewPed);

        {
            CTaskComplexKillPedOnFoot *pTaskKill = new CTaskComplexKillPedOnFoot(FindPlayerPed(-1), -1, 0, 0, 0, 1);
            CEventScriptCommand event(TASK_PRIMARY_PRIMARY, pTaskKill, false);
            pNewPed->GetPedIntelligence()->AddEvent(event, false);
        }
    }

    return true;
}

// Matched with the parts tagged FAKEMATCH (#2751): a dead flag block for the C1 numbers of OurMat's translation and
// TowardPlayerUnit's y, and the four car arms' RandomRot right-hand sides in brackets for the scheduler's nodes (the
// barrier's has libGTASA's columns, see there). The cars' z
// adjustment is PC's `(z - min) + 0.3f`, as the compact exe computes it (Android and Steam's VC10 build add
// `0.3f - min`). Other forms read off the asm, before it matched: ModelIndex == 433 before bGangRoadBlock, AlongLine +=
// at the top of each placing branch so that both end in RotateZ, the random rotations in float ((... & 255) - 128.0f),
// SetTotalDamage before the blow-up, bStartFire cleared before the gang test, if/else for NumPedsForRoadBlock and
// PedsPositionForRoadBlock, the barriers' matrix written member by member (frame 0x10c), and the AutoPilot lanes
// stored OldLane first. cl only emits the inline copy of CMatrix::SetTranslateOnly (460c50) for this function.
void CRoadBlocks::CreateRoadBlockBetween2Points(CVector Point1, CVector Point2, Bool bGangRoadBlock)
{
    float Width, Gap, CarLength, CarWidth, AlongLine, RandomRot, BarrierLength, BarrierWidth;
    CVector DiffUnit, TowardPlayerUnit, Diff, Center;
    Int32 Num, NumCars, NumObjects;
    CMatrix OurMat;
    UInt32 ModelIndex;
    CAutomobile *pNewCar;
    CObject *pNewObj;
    bool bGroundFound;
    bool aCarsFacingPlayer[5];
    CVector BoundBoxMin, BoundBoxMax, BoxMinTrans, BoxMaxTrans;

    Diff = Point2 - Point1;
    {
        // FAKEMATCH (#2751): read for the members' C1 numbers only (folded away, no code): OurMat's translation ahead of
        // the boxes for the four `+= GetTranslate()` sums, and TowardPlayerUnit's y ahead of its x for the DotProduct
        bool bDebug = false;
        if (bDebug)
            Width = TowardPlayerUnit.y + TowardPlayerUnit.x + OurMat.tx + OurMat.ty + OurMat.tz;
    }

    Width = Diff.Magnitude();
    Center = (Point1 + Point2) * 0.5f;
    DiffUnit = Diff;
    DiffUnit.Normalise();

    TowardPlayerUnit.x = DiffUnit.y;
    TowardPlayerUnit.y = -DiffUnit.x;
    TowardPlayerUnit.z = 0.0f;
    TowardPlayerUnit.Normalise();

    if (DotProduct(FindPlayerCoors(-1) - Center, TowardPlayerUnit) < 0.0f)
    {
        TowardPlayerUnit *= -1.0f;
    }

    if (bGangRoadBlock)
    {
        ModelIndex = CPopulation::PickRiotRoadBlockCar();

        if (ModelIndex == -1)
        {
            return;
        }
    }
    else
    {
        if (FindPlayerWanted(-1)->AreArmyRequired())
        {
            ModelIndex = 433;
        }
        else if (FindPlayerWanted(-1)->AreFbiRequired())
        {
            ModelIndex = 490;
        }
        else if (FindPlayerWanted(-1)->AreSwatRequired())
        {
            ModelIndex = 427;
        }
        else
        {
            ModelIndex = CStreaming::GetDefaultCopCarModel(false);
        }

        if (!CStreaming::HasModelLoaded(ModelIndex))
        {
            ModelIndex = CStreaming::GetDefaultCopCarModel(false);
        }

        if (ModelIndex == 523)
        {
            return;
        }
    }

    BoundBoxMin = CModelInfo::GetColModel(ModelIndex).GetBoundBoxMin();
    BoundBoxMax = CModelInfo::GetColModel(ModelIndex).GetBoundBoxMax();

    CarWidth = BoundBoxMax.x - BoundBoxMin.x + 2.0f;
    CarLength = BoundBoxMax.y - BoundBoxMin.y + 0.2f;

    if (bGangRoadBlock)
    {
        CarLength += 0.5f;
    }

    NumCars = 0;
    Gap = Width;

    for (Num = 0; Num < 5; Num++)
    {
        if (ModelIndex == 433 || bGangRoadBlock)
        {
            aCarsFacingPlayer[Num] = false;
        }
        else
        {
            aCarsFacingPlayer[Num] = CGeneral::GetRandomNumber() & 1;
        }

        if (aCarsFacingPlayer[Num])
        {
            if (Gap >= CarWidth)
            {
                Gap -= CarWidth;
                NumCars++;
                if (NumCars == 5)
                    break;
            }
            else
            {
                break;
            }
        }
        else
        {
            if (Gap >= CarLength)
            {
                Gap -= CarLength;
                NumCars++;
                if (NumCars == 5)
                    break;
            }
            else
            {
                break;
            }
        }
    }

    Gap /= NumCars + 1;
    AlongLine = Gap;

    for (Num = 0; Num < NumCars; Num++)
    {
        bool bPlaceOnSide = false;

        if (aCarsFacingPlayer[Num])
        {
            AlongLine += CarWidth * 0.5f;

            OurMat.xy = TowardPlayerUnit.x;
            OurMat.yy = TowardPlayerUnit.y;
            OurMat.zy = TowardPlayerUnit.z;
            OurMat.xx = TowardPlayerUnit.y;
            OurMat.yx = -TowardPlayerUnit.x;
            OurMat.zx = 0.0f;
            OurMat.xz = 0.0f;
            OurMat.yz = 0.0f;
            OurMat.zz = 1.0f;

            if (bGangRoadBlock)
            {
                // FAKEMATCH (#2751): the brackets' scheduler node orders the shared RotateZ tail's loads
                RandomRot = (((CGeneral::GetRandomNumber() & 255) - 128.0f) * 0.004f);
            }
            else
            {
                // FAKEMATCH (#2751): the brackets' scheduler node orders the shared RotateZ tail's loads
                RandomRot = (((CGeneral::GetRandomNumber() & 255) - 128.0f) * 0.002f);
            }

            OurMat.RotateZ(RandomRot);
        }
        else
        {
            AlongLine += CarLength * 0.5f;

            if (bGangRoadBlock)
            {
                bPlaceOnSide = (CGeneral::GetRandomNumber() & 255) < 64;
            }

            OurMat.xy = DiffUnit.x;
            OurMat.yy = DiffUnit.y;
            OurMat.zy = DiffUnit.z;

            if (bPlaceOnSide)
            {
                OurMat.xx = 0.0f;
                OurMat.yx = 0.0f;
                OurMat.zx = 1.0f;
                OurMat.xz = -DiffUnit.y;
                OurMat.yz = DiffUnit.x;
                OurMat.zz = 0.0f;
            }
            else
            {
                OurMat.xx = DiffUnit.y;
                OurMat.yx = -DiffUnit.x;
                OurMat.zx = 0.0f;
                OurMat.xz = 0.0f;
                OurMat.yz = 0.0f;
                OurMat.zz = 1.0f;
            }

            if (CGeneral::GetRandomNumber() & 1)
            {
                if (bPlaceOnSide)
                {
                    OurMat.RotateY(PI);
                }
                else
                {
                    OurMat.RotateZ(PI);
                }
            }

            if (bGangRoadBlock)
            {
                // FAKEMATCH (#2751): the brackets' scheduler node orders the shared RotateZ tail's loads
                RandomRot = (((CGeneral::GetRandomNumber() & 255) - 128.0f) * 0.006f);
            }
            else
            {
                // FAKEMATCH (#2751): the brackets' scheduler node orders the shared RotateZ tail's loads
                RandomRot = (((CGeneral::GetRandomNumber() & 255) - 128.0f) * 0.003f);
            }

            OurMat.RotateZ(RandomRot);
        }

        OurMat.SetTranslateOnly(Point1 + AlongLine * DiffUnit);

        if (bPlaceOnSide)
        {
            OurMat.GetTranslate().z = OurMat.GetTranslate().z - BoundBoxMin.x + 0.3f;
        }
        else
        {
            OurMat.GetTranslate().z = OurMat.GetTranslate().z - BoundBoxMin.z + 0.3f;
        }

        AlongLine += CarLength * 0.5f + Gap;

        BoxMinTrans = Multiply3x3(BoundBoxMin, OurMat);
        BoxMinTrans += OurMat.GetTranslate();
        BoxMaxTrans = Multiply3x3(BoundBoxMax, OurMat);
        BoxMaxTrans += OurMat.GetTranslate();

        if (ClearSpaceForRoadBlockObject(BoxMinTrans, BoxMaxTrans))
        {
            if (bGangRoadBlock && (bPlaceOnSide || (CGeneral::GetRandomNumber() & 255) < 64))
            {
                pNewObj = new CObject(MI_ROADBLOCKFUCKEDCAR1, true);
                pNewObj->GetMatrix() = OurMat;
                pNewObj->SetPosition(OurMat.GetTranslate());
                pNewObj->SetIsStatic(false);

                CObject::nNoTempObjects++;
                pNewObj->ObjectCreatedBy = TEMP_OBJECT;
                pNewObj->m_nEndOfLifeTime = CTimer::GetTimeInMilliseconds() + 600000;

                CWorld::Add(pNewObj);

                gFireManager.StartFire(pNewObj, NULL, 2.8f, true, 60000, 2);

                if (pNewObj->m_pFire)
                {
                    pNewObj->m_pFire->m_RemovalDist = 92;
                }
            }
            else
            {
                bool bStartFire;

                pNewCar = new CAutomobile(ModelIndex, RANDOM_VEHICLE, true);
                pNewCar->SetStatus(STATUS_ABANDONED);

                OurMat.GetTranslate().z += pNewCar->GetHeightAboveRoad() - 0.6f;

                pNewCar->GetMatrix() = OurMat;
                pNewCar->PlaceOnRoadProperly();

                pNewCar->SetIsStatic(false);
                pNewCar->UpdateRwMatrix();

                pNewCar->m_eDoorLockState = CARLOCK_UNLOCKED;

                CCarCtrl::JoinCarWithRoadSystem(pNewCar);

                pNewCar->m_nVehicleFlags.bEngineOn = false;
                pNewCar->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                pNewCar->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
                pNewCar->AutoPilot.NewLane = pNewCar->AutoPilot.OldLane = 0;
                pNewCar->AutoPilot.CruiseSpeed = pNewCar->AutoPilot.ActualSpeed = 0;
                pNewCar->m_nVehicleFlags.bNeverUseSmallerRemovalRange = true;
                pNewCar->m_nVehicleFlags.bIsLocked = false;

                bStartFire = false;

                if (bGangRoadBlock)
                {
                    if (CGeneral::GetRandomNumberInRange(0, 4) == 0)
                    {
                        pNewCar->SetTotalDamage(true);
                    }
                    else
                    {
                        pNewCar->BlowUpCarCutSceneNoExtras(true, true, true, true);
                        pNewCar->m_nTimeOfDeath += 1000000;
                        bStartFire = true;
                    }
                }
                else
                {
                    if (pNewCar->UsesSiren())
                    {
                        if (CGeneral::GetRandomNumber() & 1)
                        {
                            pNewCar->m_nVehicleFlags.bSirenOrAlarm = true;
                        }
                    }
                }

                if (pNewCar->GetMatrix().GetUp().z > 0.94f)
                {
                    CVisibilityPlugins::SetClumpAlpha((RpClump *)pNewCar->GetRwObject(), 0);
                    CWorld::Add(pNewCar);

                    pNewCar->m_nVehicleFlags.bCreateRoadBlockPeds = true;
                    pNewCar->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 7000;
                    if (NumCars > 3)
                    {
                        pNewCar->NumPedsForRoadBlock = 1;
                    }
                    else
                    {
                        pNewCar->NumPedsForRoadBlock = 2;
                    }

                    // where GenerateRoadBlockPedsForCar puts the peds (its nOrientationToCar): 0 on the car's left,
                    // 1 on its right, 2 at its sides when it faces the player
                    if (aCarsFacingPlayer[Num])
                    {
                        pNewCar->PedsPositionForRoadBlock = 2;

                        int32 PanelId = CDamageManager::GetCarNodeIndexFromDoor(FRONT_LEFT_DOOR);

                        if (pNewCar->m_aCarNodes[PanelId])
                        {
                            pNewCar->OpenDoor(NULL, PanelId, FRONT_LEFT_DOOR, 1.0f, true);
                        }

                        if (pNewCar->NumPedsForRoadBlock > 1)
                        {
                            PanelId = CDamageManager::GetCarNodeIndexFromDoor(FRONT_RIGHT_DOOR);

                            if (pNewCar->m_aCarNodes[PanelId])
                            {
                                pNewCar->OpenDoor(NULL, PanelId, FRONT_RIGHT_DOOR, 1.0f, true);
                            }
                        }
                    }
                    else
                    {
                        // the side away from the player, behind the car
                        if (DotProduct(pNewCar->GetMatrix().GetRight(), pNewCar->GetPosition() - FindPlayerCoors(-1)) <
                            0.0f)
                        {
                            pNewCar->PedsPositionForRoadBlock = 0;
                        }
                        else
                        {
                            pNewCar->PedsPositionForRoadBlock = 1;
                        }
                    }

                    if (bStartFire)
                    {
                        gFireManager.StartFire(pNewCar, NULL, 2.8f, true, 60000, 2);

                        if (pNewCar->m_pFire)
                        {
                            pNewCar->m_pFire->m_RemovalDist = 92;
                        }
                    }
                }
                else
                {
                    delete pNewCar;
                }
            }
        }
    }

    if (!bGangRoadBlock)
    {
        int32 MI = MI_ROADWORKBARRIER1;

        BoundBoxMin = CModelInfo::GetColModel(MI).GetBoundBoxMin();
        BoundBoxMax = CModelInfo::GetColModel(MI).GetBoundBoxMax();

        BarrierLength = BoundBoxMax.x - BoundBoxMin.x + 0.5f;
        NumObjects = Width / BarrierLength;
        NumObjects = MIN(8, NumObjects);

        Gap = Width - BarrierLength * NumObjects;
        Gap /= NumObjects + 1;

        CObject::DeleteAllTempObjectsInArea(Center, Width * 0.5f);

        for (Num = 0; Num < NumObjects; Num++)
        {
            AlongLine = Gap * (Num + 1) + BarrierLength * (Num + 0.5f);

            OurMat.SetUnity();
            OurMat.SetTranslate(0.0f, 0.0f, 0.0f);
            OurMat.xy = DiffUnit.y;
            OurMat.yy = -DiffUnit.x;
            OurMat.zy = 0.0f;
            OurMat.xx = DiffUnit.x;
            OurMat.yx = DiffUnit.y;
            OurMat.zx = DiffUnit.z;
            OurMat.xz = 0.0f;
            OurMat.yz = 0.0f;
            OurMat.zz = 1.0f;

            // libGTASA's columns (942: the multiply at 23, the subtraction at 65) are this text's, at the file's spacing:
            // the constant first, where Android has it last, and 42 characters from the `*` to the `-`, three more
            // than `0.003f * ((CGeneral::GetRandomNumber() & 255) - 128.0f)` has. Of the bracket placements that use
            // those three, this one alone matches; the brackets' scheduler node moves the block's region cut.
            RandomRot = 0.003f * ((((CGeneral::GetRandomNumber()) & 255) - 128.0f));
            OurMat.RotateZ(RandomRot);

            OurMat.SetTranslateOnly(Point1 + AlongLine * DiffUnit + 5.0f * TowardPlayerUnit);

            OurMat.GetTranslate().x += (CGeneral::GetRandomNumber() & 15) * 0.05f;
            OurMat.GetTranslate().y += (CGeneral::GetRandomNumber() & 15) * 0.05f;

            OurMat.GetTranslate().z = CWorld::FindGroundZFor3DCoord(
                OurMat.GetTranslate().x, OurMat.GetTranslate().y, OurMat.GetTranslate().z + 2.0f, &bGroundFound, NULL);

            if (bGroundFound)
            {
                OurMat.GetTranslate().z -= BoundBoxMin.z;

                BoxMinTrans = Multiply3x3(BoundBoxMin, OurMat);
                BoxMinTrans += OurMat.GetTranslate();
                BoxMaxTrans = Multiply3x3(BoundBoxMax, OurMat);
                BoxMaxTrans += OurMat.GetTranslate();

                if (ClearSpaceForRoadBlockObject(BoxMinTrans, BoxMaxTrans))
                {
                    pNewObj = new CObject(MI, true);
                    pNewObj->GetMatrix() = OurMat;
                    pNewObj->SetPosition(OurMat.GetTranslate());

                    CObject::nNoTempObjects++;
                    pNewObj->ObjectCreatedBy = TEMP_OBJECT;
                    pNewObj->m_nEndOfLifeTime = CTimer::GetTimeInMilliseconds() + 600000;

                    CWorld::Add(pNewObj);
                }
            }
        }
    }
}

// (solo37, 2026-11-14) VC10 against Steam's 467280 (certain): besides the moved chain below (VC10 doesn't pull it
// either) and two fadd operand orders, the script road block's distance test was the only difference. Steam stores the
// magnitude and compares it as `fld 90.0f; fcomp [local]; test ah, 41h`, which VC10 gives only from a float local
// (Distance), and rounds the squared length through memory once before the sqrt call where VC10 does it twice, which is
// Vector.h's Magnitude (see CreateRoadBlockBetween2Points). cl 13 is unchanged by the local (1127 bytes, 154
// normalised instructions).
// Draft: the same code, laid out differently. The original puts the code after the node loop (bGenerateDynamicRoadBlocks
// = false and the script road blocks) straight after the pNode->Width branch, and the paired-node search and one
// InOrOut = false block, which all five failed distance tests jump to, after it; cl keeps them in source order. VC10 lays
// Steam's 467280 (certain) out the same way as the compact exe, so it's the source's. Both compilers test the two
// GetRoadBlockNodeInfo results with `test al, al` (Android's `== true` gives `cmp al, 1` and cost cl 13 250 more
// instructions) and compare ListNode with ListNode2 that way round (du5). The branches inverted (again without
// `== true`: 350 instructions worse on cl 13), or the Width branch ending in continue, didn't change the layout
// (free4, 2026-11-13) With relocated operands normalised it's 159 instructions, all of them the one move: every other
// block, the five distance tests' shared InOrOut = false block and the paired search's latch included, is the
// original's, in its order. The moved chain (the else arm's store falling into the script road block) ends in its own
// `jmp` to the destructors in the original, where ours falls into them, so the layout pass pulled or moved it up after
// the Width arm's `jmp` to the loop test. Same bytes with: the outer test written the other way round (`if (!... ||
// !...) bGenerateDynamicRoadBlocks = false; else {...}`), the loop as `for (...;; ListNode++) { if (ListNode >= MIN(...))
// break; ...}`, and `pNode->Width != 0`. The blocks log shows our loop test L37086@877 falling into a separate jump
// block (L39683@877) ahead of the else arm, which ends the block the first loop pulls to the top; the original's pull
// must have ended after the chain instead.
// (pull, 2026-11-15) Read against the late layout pass's rule (docs/symptoms/2026-11-15-0711-*): the pass only
// brings up the target of an unconditional `jmp` (pull: jmp L, or jcc L1 + jmp L2), never a jcc's target. Right
// before the pass (tuple dump at C2 10756f31) the moved chain's head, `bGenerateDynamicRoadBlocks = false`
// (L50145), and the script road block after it (L50146) are reached only by jccs (the outer test, the loop's exit
// test) and sit last, after the loop's increment, so nothing can pull them, and the pass's one pull here is the
// paired search's `if` (L50125@995). In the original the chain sits right after the Width arm and the paired search
// comes after the chain, so at that point the original had an unconditional jump to the chain's head behind the
// Width arm's code, or the paired search's range went down behind the chain's `jmp` to the end; neither shows in
// ours' list. Not solved.
// (simsched, 2026-11-14) Not the scheduler: rank-drafts counts it as order only, but what moves is a chain of whole
// blocks with their jumps, and a jcc or jmp ends a scheduler region (#2528), so no priority or region cut can move it.
// (asm2, 2026-11-15) The outer test as gotos (an early `goto` past the loop, the else arm under a label after it, with
// or without a `goto` over it): no change (74 masked).
// (x3, 2026-11-16) The pre-layout dump (#2792's NOLAYOUT logging compile) of this text: the Width arm `jmp`s to the
// increment, then the paired search, the three InOrOut = false stubs falling into the increment (`jmp` to the loop
// test), then the chain (`bGenerateDynamicRoadBlocks = false` falling into the script road block, which ends in its
// `jmp` to the destructors). The original's order is exactly what one pull would make of that: the chain-to-script run
// brought up behind the Width arm and the paired search through the increment left behind it. REQUIREMENT: before the
// late pass, the block laid right after the Width arm has to end in an unconditional `jmp` to the chain's head (nothing
// falls into that head here, as the increment ends in its `jmp`); nothing in this text jumps to the chain except the
// outer test's two `je`s; nesting the two outer tests (an else arm each), an else-if chain of the two failures, or a
// `goto` from the else arm to the script road block leave it as it is (1127 bytes). The location lists add nothing to
// try (Node/Node2/pNode/pNode2 have none; the vectors and Width2 are out-parameters).
// (asm12, 2026-11-16) SecuROM patched one instruction here, `mov eax, [0A43580h]` at 462aa6 (a `jmp` to its stub in the
// cracked exe, config/rewritten.csv 462aa6-462aab), and this draft already gives our base's restored bytes for it; a
// patched function is cl's everywhere else (#2526), so all of the differences left are the source's (no --equivalent).
// (chunk54, 2026-11-17) Still 74 masked (0x952 bytes against 0x960). Same bytes with: the outer test's result in a
// bool local tested once (no threading shows), the three distance tests as `if (!(...)) { InOrOut[ListNode] = false;
// continue; }` with the rest flattened, the IsRegionLoaded test wrapping the body instead of `continue`, and the loop
// as a `while` with `ListNode++` at the end. The final order also shows the Width arm's tail is a `copy` of the
// increment (the second loop), so the jump that pulled the chain can't have been the Width arm's own (a pull deletes
// its jump): it must have been a block holding only a `jmp` to the chain's head, between the Width arm and the paired
// search. Nothing in this text makes one.
// (rb1, 2026-11-16) The CFGs are the same: built from the absolute branch targets, the original's 49 blocks and ours
// pair one to one with every edge and condition the same, so the difference is only block order. The 14 bytes are the
// original's 7 bytes of padding after its 0x959 bytes of code, plus 11 for three branches the original encodes near
// and ours short (the script's distance `jp`, its `je` on bSafeToCreate and the create block's `jmp`, which are far
// from their targets once the paired search lies between), less 4 for the paired loop's alignment pad (7 bytes in
// ours, 3 in the original). In C2 the pull (10761e35 -> 1076259c, then 10762672) moves what lies between the jump J
// and its own label L (no jump forwarding) to just after E, the first unconditional `jmp` from L. It refuses unless
// J's next item is a label other than L, L lies further down, and the last real instruction before L is
// unconditional. So the chain lands exactly where J was. The Width arm's own `jmp` survives (it's copied later), so J
// has to be a separate instruction straight after it with only labels between: a jump-only block. The order at `order
// regs` is the reverse postorder taken at the start of the optimiser (10735cd3 from 1076880f), and the outer test's
// `je` to the else arm is the first jump the depth-first walk follows, so the chain is always laid last there.
// Nothing reached only from the outer test can come between the Width arm and the paired search, so J would have to
// be made after that, or reached from the Width arm. A replica with the same branch structure lays out as ours. Its
// order didn't change with one predecessor of the else arm, with no else store, with the Width test inverted, or with
// the Width arm leaving through a label of its own. Only a jump from the Width arm's end to the else arm (`je ELSE;
// jmp incr`, invented, a different CFG) gave the original's order (`invert`, then the pull). On this text, a
// bottom-tested loop with a first-iteration guard keeps two loop tests (a different CFG). The five distance tests as
// one condition ending in the shared `InOrOut[ListNode] = false` leave the pre-layout order and the bytes (0x952) as
// they are. libGTASA has no inlined subroutine at the script block (lines 304-318 are the function's own).
// (rb2, 2026-11-17) A block the Width arm reaches only at ordering time can't become that jump either. The optimiser
// folds a repeated test (int or float, operands swapped too) and a float compare of a constant stored on the same path
// before the ordering, so only a value merged from two paths survives it: `Pick` set to 1.0f or 0.0f by the Width test,
// then `if (Pick > 0.5f) {Width arm} else if (Pick < -0.5f) goto X; else {paired}`. `retarget known` threads both paths
// AFTER the reverse postorder, so whatever only `goto X` reached keeps its place: a replica's init loop reached that way
// was laid out after the main loop's increment. But the loop pass moves every such block that leaves the loop to the end
// of the loop's span (just before the increment), and the jump optimiser deletes it once threading has left it dead
// (it is still in `order regs`, gone before the late pass). A live copy of the else arm reached that way lands before
// the increment too, never between the Width arm and the paired search.
// (rb3, 2026-11-17) Today's levers from other drafts, none of which moves the chain: the script road block written
// out in both outer arms (#3012's copies merged after colouring; with or without a `return` closing either copy) is
// cross-jumped, but the later copy (the else arm's, laid last) becomes a `jmp` up into the loop exit's copy, so the
// pull's "L further down" condition fails and the order stays (145 masked, 0x998 bytes). Constant-first compares
// (#2983) on the Width test, the outer test, bActive and InOrOut[ListNode] give the same bytes (`NumRoadBlocks ==
// ListNode2` is 75). The Width test as a `switch` (case 0 and default, either order) lowers to the same code; the
// outer test as a `switch` on the && materialises the bool (`mov eax, 1` / `dec eax`), a different CFG (79).
// (dec12, 2026-11-17) libGTASA's rows (armeabi-v7a, lines.py --cols) for where the outer else's store sits: the three
// `InOrOut[ListNode] = false` are 287:26, 292:25 and 297:24 (five lines apart, one column less per nesting level, as in
// Android's text), and `Int32 ScriptRoadBlock = ...` is 304:26 (CTimer at column 26: indent 1, nothing in front). So
// 298-303 hold the three closing braces and at most three more lines, one fewer than a braced 4-line `else { ... }`
// needs: the store is either a brace-less `else` there or the inverted test's first arm at the top, where 164-168 (five
// lines between the outer test at 163 and `if (!bGenerateDynamicRoadBlocks)` at 169) fit `{`, the store, `}`, `else`,
// `{` exactly. The store itself has line 0. Both forms give these bytes (the inverted one is already in the tried list),
// so the rows don't reach the layout. Also the same bytes: the outer test's result in a bool local tested again by
// `if (!bDynamic) bGenerateDynamicRoadBlocks = false;` after the block, and the inverted test's arm ending in `goto` to
// a label at the script road block.
// (sp2, 2026-11-17) The pull leaves J's label in front of the code it brings up, so J's predecessors become the
// store's. With the CFG the same, J can only be reached from the outer test's two `je`s: it has to be the else arm's
// own entry (a jump-only or edge block on that edge) lying between the Width arm and the paired search when the late
// pass runs. A J off the Width arm would leave that edge in the final CFG, and a dead one is deleted before then. Of
// the passes known, only the loop pass moves a block reached only from the outer test, and only to just after a loop
// it lies inside. Also tried: the outer test as `do { if (!A || !B) { store; break; } ... } while (0)` (455 masked,
// 0xacd bytes).
// (sp3, 2026-11-17) The else arm written inside the loop, between the Width arm and the paired search (`else if (0) {
// ELSEARM: store; goto SCRIPT; }`, the outer test `goto`ing to it), gives these bytes, so the text's order never
// reaches the reverse postorder. A dead `goto` to the store after a `continue` ending the Width arm (an unreachable J)
// is dropped before the layout (same bytes). Also the same: the outer test in an inline helper with two early
// `return false`s, ScriptRoadBlock or Reservation declared at the top, ListNode's start set before the true store. `do {
// if (!A || !B) break; ...; goto SCRIPT; } while (0); store; SCRIPT:` is 91 masked (0x929 bytes), the chain still last.
// (dec13, 2026-11-17) The Width test inverted on this text (`if (pNode->Width == 0) {paired} else {Width arm}`), which only
// a replica had tried (rb1): 315 masked, as cl lays the paired search first and the Width arm after it.
// (hd2, 2026-11-17) When the cross-jumper runs: in C2's driver 10756ee4 the jump optimiser (1075632d(1), cross-jumps in
// its second round) runs at 10756f03, after `order regs`, and the late pass at 10756f30 right after it. A copy whose
// 1075632d call gets eax = 0 (no cross-jumps) and no late pass lists exactly the `order regs` blocks: the store at 0x800
// after the increment's `jmp`, the script road block falling out of it. The cross-jumper deletes and retargets but moves
// no block (only the `tail` of 107885f4 moves a kept copy, to just before a label that follows a jump, so it falls into
// that label), and on this text it only touches the three InOrOut = false stubs, the paired search's tests and the
// loop's 989 line, never the Width arm. So a remnant after the Width arm needs a block there at `order regs` already;
// the cross-jump can't place one. Also: the remnant isn't even needed: a store copy itself laid after the Width arm,
// ending in `jmp` to the script road block, would get the script block pulled behind it (same final order and CFG), but
// it has the same placement problem. The store in both failing arms (`if (!A) store; else if (!B) store; else {...}`)
// lays the first copy right after the first test (the walk takes a jcc's target first, so a fall-through arm is laid
// first); the `tail` merge leaves it a `jmp`, which the jump optimiser's `skip` folds into the test before the late
// pass, so a remnant only lives where an unconditional `jmp` comes before it, as after the Width arm. That form gives
// these bytes (48 of 49 blocks paired, as now); with a `Pick` flag threaded to a `goto` to the second copy at the Width
// arm's end, the `goto`'s test folds before the ordering and the copy stays after the increment. libGTASA again: no
// line in two places at the Width arm or after it (225, 226, 228, then the paired loop at 237:12; the Width arm and
// the fallback share their last call in clang's code, not in the rows), no inlined subroutine of the function's own,
// and Android's text has only the forms already listed (`== true`, `ListNode2 != ListNode`, the script block's
// distance inline).
// (hd3, 2026-11-17) A structural search instead of forms by hand: a generator writes this function from 15 knobs (the
// outer test in 17 spellings, the init statements' order, the loop as for/while/for(;;)-break/goto/do-while(0) body,
// nesting against `continue` and if/else inversion at seven of the tests, the Width test in six forms, the paired
// search's exit, the script block in seven, temp bools, and three invented gotos off the Width arm), each variant
// compiled with the stock and the NOLAYOUT C2: 2074 distinct texts (every one-knob change, the full outer x Width x
// loop grid, then a beam), none failing to compile. 381 kept the original's CFG and bodies, and all gave the draft's
// pre-layout order (111 with the script block's test inverted reorder only that block's own pieces). The
// order at `order regs` is a function of the CFG and the jcc senses alone, and the front end normalises every one of
// these spellings to the same of both. No variant put a block reached from the outer tests after the Width arm; the
// 35 with a jump-only block there kept the invented `if (!bGenerateDynamicRoadBlocks) goto` test, so another CFG.
// (hd7, 2026-11-17) Not the 2005 build's compiler or flags. The compact and 1.0 exes have no Rich header (it was
// stripped: the stub is zero up to e_lfanew 0x80, linker 7.0). The Rich headers inside the 1.0 exe are SecuROM's DLLs.
// On the real text, no cl 13 flag (/Og, /Ox, /O1, /Os, /Ot, /Oy-, /Ob0-2, no /GX, /G3-/G7, /GB, /Op, no /J, no /Gy,
// /Oa, /Ow, /GS, /GR, /Zi, /Ge, /QIfist, /MD, /ML, /Gf, /GA, /Oi-, /arch:SSE, /Gm, 41 variants) puts the else store
// anywhere but after the paired search. Nor did #pragma optimize/inline_depth/auto_inline, the function first in the
// unit, or eight more spellings of the outer test (`!= false`, `!!`, ternaries, a comma, `!= 0 && != NULL`, `else if
// (1)`, the store after the block from a bool). VC6's C2 13.00.9044 won't run behind cl 13's C1XX. VC10 decides it:
// on this text (dual.py --nonmatching) its CFG pairs with Steam's 467280 edge for edge with the same jcc senses, and
// the only difference is the same chain, which Steam has after the node loop's latch and before the paired search,
// as the compact exe does, and VC10 lays it last, as cl 13 does. Two compilers agree on both texts, so the original's
// source differs. hd3/hd5's generator through VC10 (63 one-knob variants and 1138 random 1-4-knob ones) always put the
// store 6 or 7 blocks from the end, and so did the paired search moved behind the script road block by `goto`. So
// VC10 doesn't follow the text order either.
// (hd5, 2026-11-17) What runs after `order regs` (107bb222 from 1075a093 on: 107590a8, 1070c094, the jump optimiser
// 1075632d(0), the peepholes 10758484, 10756f7a, then 10756ee4: 1075632d(1) with cross-jumps, the late pass) changes a
// jump's label only through 10707aa3, whose callers patch-c2 logs: skip, flags, thread, over, same, swap and invert only
// shorten a path (the new label was reachable from the jump already) or fold a one-instruction diamond (over), dead code
// goes, and only a merge (sunk, tail, hoisted) or twin moves a label into another copy. So a block the outer tests reach
// at the late pass was reachable from them at the reverse postorder, where their `je` is walked first and all of it is
// laid last; the only way round is a store copy on the Width arm's path kept by a merge, whose live edge from the arm
// nothing then removes. Tried with hd3's evaluator, same order or another CFG each: the outer test's bool (or a value
// merged from both arms, or a local copied from a constant) tested again at the Width arm's end with a `goto` to the
// store or with a store copy and a `goto` to the script block, either before or after the arm; a `switch` on that bool;
// the arm in a `do { } while (--Once > 0)` run once; the loop bound tested again at its end; a shared test at the body's
// end that the else arm `goto`s into (bodies differ). A grid of these with the loop, paired-search and Width forms too.
// (hd9, 2026-11-17) EH: the DWARF has every local at function scope (150-159; only Reservation and Center in blocks), and
// _eh_frames_4629e0 has two unwind entries, the two CMatrix destructors (constructed at the top, destroyed at the end).
// CColPoint has no destructor, so TestColPoint in the line-of-sight block gives these bytes. The matrices moved into the
// then-arm or the Width arm, or a third one in the else arm, change the bodies and keep the store last. Between the
// reverse postorder and `order regs` the loop pass (1070ce76) runs three times: right after the ordering, again inside
// 107355ee after its threading and constant folding (`X = 0; if (X)` folds there), and in 1071c3bd. Each run moves a
// block that leaves the loop out of the loop's span (docs/symptoms/2026-11-17-2125-*). An invented flag
// (`else { Probe = 0; if (Probe == 0) { ELSEARM: store } else goto INTOTHEN; }` with `INTOTHEN:` at the then-arm's top,
// and `if (Probe) goto ELSEARM;` ending the Width arm) laid the store right after the Width arm at the reverse postorder,
// but the first loop pass moved it after the loop. `if (Probe) goto LATCH;` after the store kept it there until the
// tests folded in 107355ee, whose own run moved it out again. A `goto` into the loop kept it to the end, with the loop's
// code changed (15 of 49 paired). So the original's chain had a way back into the loop at 1071c3bd's run, or reached its
// place after `order regs`.
// (hd12, 2026-11-17) The `Width == 0` branch (paired search and fallback) in an inline helper, 83 variants (inline or
// __forceinline, free or member, before or after, five fallback forms, locals its own or passed): plain `inline` isn't
// inlined (cl 13 or VC10); with __forceinline the store stays last at every stage (VC10 too) and the bodies change
// (GetCoors inlined inside the helper, the MIN test's jl flipped to jge): 226 masked at best. `#pragma inline_depth(1)`
// keeps GetCoors out but stops IsRegionLoaded, FindNodePointer, DotProduct, Abs and CVector's constructor inlining.
// (hd11, 2026-11-17) The loop pass's membership (docs/symptoms/2026-11-17-2202-*): a block is in a loop only if it
// reaches the latch (H's highest-numbered predecessor) going backwards without passing the preheader. Dominance isn't
// checked, and an irreducible loop uses the number range instead. `107408e1` moves every non-member run in the span to
// after the latch, and never moves anything in. The original's script road block (462d9f-462eb7, the create block's
// only exit the destructors) lies in the node loop's span, so it was never a member at any run. As the loop's exit
// target it is laid after the latch at the reverse postorder too. `1071c796`'s edge blocks go right before their
// target (`10778a1c`). So the chain's place is made after `order regs` (rb1's J and the late pull or move), and an
// edge removed late can only matter for J itself: J needs a way to the latch at `1071c3bd`'s run, gone after `order
// regs` (of the late rules only `flags` and `over` drop an edge to a block that stays).
// (hd13, 2026-11-18) Steam's 467280 under VC10 as the search target. VC10's order here is a reverse postorder that
// follows each jcc's target first, then a pass that pulls each block's fall-through successor up behind it
// (docs/symptoms/2026-11-18-*). That model gives VC10's order on this text block for block, and also on the one form
// that moved the chain (`if (!A) ; else if (!B) ; else goto DYN;`, chain laid after the second test, which flips that
// test's sense). It gives Steam's order only if the walk enters the then part before the store at both outer tests
// while the then part stays their fall-through, or if the store or the script road block's hot path (Steam's 21-25)
// has an edge into the then part or the node loop at the ordering that is gone afterwards. An edge from the loop into
// the chain doesn't help: the outer test's `je` reaches the store first anyway. VC10 normalises everything tried
// before that walk: about 220 variants on this text (outer tests in 8 x 8 goto/empty-statement/nested forms with the
// store after or before by goto, 14 value-context forms, the store in both failing arms, flags tested again, the store
// or the script first in the text, the script written into the loop's exit with `return`, the script duplicated, the
// paired search after the script by goto, the script or the dynamic part in a __forceinline helper with early
// `return`s, the else path sent through the loop test with a bound that fails, try/catch) and 38 toy units. Every one
// with this CFG laid the chain last or after the second test, never after the latch. Text order, branch spelling and
// arm contents (stores, calls, loops, null tests) don't change which successor the walk takes first. So none reached
// cl 13. The common requirement in both compilers (cl 13's J reaching the latch, hd11) is an edge from the chain into
// the loop that dies after the ordering. No natural statement gives it.
// (hd14, 2026-11-17) The two late rules that could kill such an edge (docs/symptoms/2026-11-17-2352-*): `thread` sends
// a jump past code at its target that repeats the code before the jump, and `flags` (1075679e) sends a jcc whose
// target starts with a bare jcc to wherever the condition codes say (tables 10852640 and 108525c0, no check of which
// compare set the flags). `over` (10753a67) only folds a one-instruction diamond. A dead re-test after the outer test
// dies late only through both, so it must repeat the outer test's own instruction at the jump's target, and survive the
// earlier folds first. It doesn't: `retarget known` in 107355ee, or a pass up to 1071c3bd, folds every re-test of a
// register, a merged bool or a plain member (toys, and `else if (bActive) goto LATCH;` at the script block, which held
// the store in the loop until 107355ee and was gone at 1071c3bd). After the store, a re-test of the vehicle pointer goes
// as well, and a member re-read after the store (which may alias it) stays to the end (toy). Only invented forms got
// through, and none gave a match:
// - `if (((volatile CWanted *)pW)->m_nChanceOnRoadBlock) goto LATCH;` heading the else arm, with hd9's two `Probe`
//   jumps for the ordering: it compiles to the outer test's `cmp word ptr [eax+28], si` and lies right after the Width
//   arm through all three loop passes and `order regs`. Then `thread` and `flags` resolve the `je` to the store itself
//   (an inversion after `order regs` makes the re-test `je STORE; jmp LATCH`, or it is that way already), and the block
//   dies whole. No `jmp` to the store is left after the Width arm, so nothing is pulled and the chain stays last.
// - The store kept in the loop through the script block instead (`else if (volatile bActive) goto LATCH;`, with the
//   `Probe` jumps): the store stays after the Width arm to the end, and the late pass pulls the script block up behind
//   it. That is the original's order (one block out, hd3's ev.py) for the first time on the real text. But the
//   volatile re-read (`cmp byte ptr [ecx], 0`) isn't the first test's code (`mov dl, ...; test dl, dl`), so it stays.
//   The store path also gains a `mov ebp, ListNode` fixup (15 of 49 blocks paired). Both script tests volatile:
//   the same, never threaded.
// VC10 keeps every one of these re-tests, so its CFG changes (15 or fewer of Steam's blocks paired). What it would take:
// a test of the outer condition that cl 13's folds don't track and whose code repeats the outer test's instruction, so
// a bitfield or volatile. Nothing in the source reads either here.
// (hd18, 2026-11-18) The edge put straight into C2's IL (docs/symptoms/2026-11-18-0108-*): a do-nothing probe's goto
// retargeted to a chosen label at a chosen pass and deleted at a later one, in a scratch C2. 17 targets were tried: the
// loop test, the latch, the body's top, each arm and join, and the paired search. Alive when 107355ee runs (in the source,
// before the optimiser's flow graph, before the reverse postorder or before 107355ee), an edge into the node loop
// changes the loop's code: the bound isn't hoisted, the test flips, 8-15 of 49 blocks pair. Added after 107355ee, the
// bodies and registers stay intact even through register allocation, and the order stays the draft's. So no edge from
// the else path into the loop, alive over one interval, gives the original's layout.
// (hd21, 2026-11-18) The loop pass's flag 4 needs a try (docs/symptoms/2026-11-18-0201-*). The function's +84h bit
// 40000h comes only from `try`/`catch`, the symbol's +20h bit 1000h only from SEH, and the block +0A8h only from
// try-region ops. This function has none of them: maxState 2, no try blocks, an ESP frame. Forced on at the first two
// loop passes, flag 4 unoptimises every loop (12 of 49 pair). The late pass, by contrast, gives the original's layout.
// One `jmp STORE` was put right after the Width arm's `jmp INC` (the arm's `mov ebp, ListNode` kept) just before
// 10761e35, through a probe in a hooked C2. The chain is then pulled behind it and the increment copied: all 49 blocks
// come out in order, 0x959 bytes, with 6 bytes off when relocations are masked. Those 6 are an ebx/ebp swap in the
// Width arm, which the probe's early edge causes; this text gets them right. So this text is the original's apart from
// that one jump. It must exist at the late pass and not before register allocation, so it comes from `order regs` or
// the cross-jumping jump optimiser.
// (hd24, 2026-11-18) What makes that jump (docs/symptoms/2026-11-18-0230-*). The tuple lists were dumped at four points
// from register allocation to the late pass, on this text, three variants and 13 toys. Only two things made a new jump:
// register allocation's edge blocks (stacked right before their target, with a `jmp` there in each one not next to it)
// and the tail call. Neither jump optimiser run made one here. Cross-jumping only gives old jumps new targets, and a
// remnant still reached by a `jcc` or a table lives to the late pass. hd21's J put in before `1075632d(1)` is deleted as
// dead code (0x952, the draft's order). So J was a cross-jump remnant: a second copy of the else store (`store; jmp
// SCRIPT`) that an outer test reaches, lying right after the Width arm at `order regs`, merged into the store before the
// script road block. That needs the same placement no form here gives: a store per outer test lays each copy right
// after its test.
// (hd29, 2026-11-18) The outer test negated, `!m_nChanceOnRoadBlock || !FindPlayerVehicle(-1, false)`, with the store
// in its arm and the dynamic part after it, gives this text's bytes exactly (74 lines, 0x952) in eight shapes: an
// if/else; the arm ending in `goto` to a label at the script road block; the arm a bare `goto` to the store in an
// `if (0)` block after the loop, or after the dynamic part with a `goto` over it; the store as the unbraced then-arm;
// the dynamic part ending in a `goto` to the script label; and `!(a && b)`. None leaves a store copy after the Width
// arm: the output is the same byte for byte.
// (hd31, 2026-11-18) Code compiled out on PC. libGTASA's rows leave lines with no code between statements that do:
// 177-185 (nine lines after the InOrOut reset, before Batch at 186:11), 204-207 (inside the Distance test, before
// `if (!InOrOut[ListNode])` at 208:12), 211-216 (after `InOrOut[ListNode] = true` at 210:27, before the random test at
// 217:13) and 233-236 (the Width == 0 arm's top, before its loop at 237:12). Their columns put every statement at
// Android's nesting (one tab a level). Neither bGenerateDynamicRoadBlocks store has a line: the true one is `0:25`
// in the loop's preheader, and the false one, on both outer tests' `beq`, is in a line-0 run that clang lays right
// before the Width == 0 arm. Seven code-free constructs were put at five places: the four gaps and the Width arm's
// end. They were an empty static inline, one taking pNode, one taking `pNode->GetCoors()`, `if (0) HdExt(1);`,
// `if (0) bGenerateDynamicRoadBlocks = false;`, an inline with an empty `if` on bGenerateDynamicRoadBlocks, and
// `do { } while (0);`. All 35 give this text's bytes exactly (74 masked, the same with stack and registers). A real
// call at the Width arm's end moves the count (79), so each form was compiled. Whatever such a statement leaves is gone
// before the reverse postorder, so it can't be hd24's store copy after the Width arm.
#ifdef NONMATCHING
void CRoadBlocks::GenerateRoadBlocks()
{
    Int32 Batch;
    float Width, DiffX, DiffY, Width2, Distance;
    CMatrix OurMat, OurMat2;
    Int16 NumCarsGenerated;
    Int32 ListNode, ListNode2;
    CNodeAddress Node, Node2;
    CVector VecAlongRoadBlock, VecAlongRoadBlock2, v1, v2;
    CPathNode *pNode, *pNode2;
    CColPoint TestColPoint;
    CEntity *pEntity;

    if (FindPlayerWanted(-1)->m_nChanceOnRoadBlock && FindPlayerVehicle(-1, false))
    {
        if (!bGenerateDynamicRoadBlocks)
        {
            for (ListNode = 0; ListNode < 325; ListNode++)
            {
                InOrOut[ListNode] = true;
            }
        }

        // a sixteenth of the list each frame
        Batch = CTimer::m_FrameCounter & 15;

        bGenerateDynamicRoadBlocks = true;

        for (ListNode = Batch * 325 / 16;
             ListNode < MIN(NumRoadBlocks, (Batch + 1) * 325 / 16); ListNode++)
        {
            Node = RoadBlockNodes[ListNode];

            if (!ThePaths.IsRegionLoaded(Node))
            {
                continue;
            }

            pNode = ThePaths.FindNodePointer(Node);

            DiffX = FindPlayerCoors(-1).x - pNode->GetCoors().x;

            if (DiffX > -90.0f && DiffX < 90.0f)
            {
                DiffY = FindPlayerCoors(-1).y - pNode->GetCoors().y;

                if (DiffY > -90.0f && DiffY < 90.0f)
                {
                    Distance = CMaths::Sqrt(DiffX * DiffX + DiffY * DiffY);

                    if (Distance < 90.0f)
                    {
                        if (!InOrOut[ListNode])
                        {
                            InOrOut[ListNode] = true;

                            if ((CGeneral::GetRandomNumber() & 127) < FindPlayerWanted(-1)->m_nChanceOnRoadBlock)
                            {
                                if (GetRoadBlockNodeInfo(Node, Width, VecAlongRoadBlock))
                                {
                                    if (pNode->Width)
                                    {
                                        float Reservation = pNode->Width / 16.0f;

                                        CreateRoadBlockBetween2Points(
                                            pNode->GetCoors() + (Reservation + Width * 0.5f) * VecAlongRoadBlock,
                                            pNode->GetCoors() + Reservation * VecAlongRoadBlock, false);
                                        CreateRoadBlockBetween2Points(
                                            pNode->GetCoors() - Reservation * VecAlongRoadBlock,
                                            pNode->GetCoors() - (Reservation + Width * 0.5f) * VecAlongRoadBlock,
                                            false);
                                    }
                                    else
                                    {
                                        for (ListNode2 = 0; ListNode2 < NumRoadBlocks; ListNode2++)
                                        {
                                            Node2 = RoadBlockNodes[ListNode2];

                                            if (ListNode != ListNode2 && !InOrOut[ListNode2] &&
                                                ThePaths.IsRegionLoaded(Node2))
                                            {
                                                pNode2 = ThePaths.FindNodePointer(Node2);

                                                DiffX = pNode->GetCoors().x - pNode2->GetCoors().x;

                                                if (DiffX > -30.0f && DiffX < 30.0f)
                                                {
                                                    DiffY = pNode->GetCoors().y - pNode2->GetCoors().y;

                                                    if (DiffY > -30.0f && DiffY < 30.0f)
                                                    {
                                                        if (GetRoadBlockNodeInfo(Node2, Width2, VecAlongRoadBlock2) &&
                                                            Width == Width2 &&
                                                            CMaths::Abs(DotProduct(VecAlongRoadBlock,
                                                                                   VecAlongRoadBlock2)) > 0.7f)
                                                        {
                                                            v1 = pNode->GetCoors() + CVector(0.0f, 0.0f, 1.0f);
                                                            v2 = pNode2->GetCoors() + CVector(0.0f, 0.0f, 1.0f);

                                                            if (!CWorld::ProcessLineOfSight(
                                                                    v1, v2, TestColPoint, pEntity, true, false, false,
                                                                    false, false, false, false, false))
                                                            {
                                                                VecAlongRoadBlock =
                                                                    pNode2->GetCoors() - pNode->GetCoors();
                                                                VecAlongRoadBlock.Normalise();

                                                                CreateRoadBlockBetween2Points(
                                                                    pNode2->GetCoors() +
                                                                        (Width * 0.5f) * VecAlongRoadBlock,
                                                                    pNode->GetCoors() -
                                                                        (Width * 0.5f) * VecAlongRoadBlock,
                                                                    false);

                                                                InOrOut[ListNode2] = true;

                                                                break;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }

                                        if (ListNode2 == NumRoadBlocks)
                                        {
                                            CreateRoadBlockBetween2Points(
                                                pNode->GetCoors() + (Width * 0.5f) * VecAlongRoadBlock,
                                                pNode->GetCoors() - (Width * 0.5f) * VecAlongRoadBlock, false);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    else
                    {
                        InOrOut[ListNode] = false;
                    }
                }
                else
                {
                    InOrOut[ListNode] = false;
                }
            }
            else
            {
                InOrOut[ListNode] = false;
            }
        }
    }
    else
    {
        bGenerateDynamicRoadBlocks = false;
    }

    // one script road block each frame
    Int32 ScriptRoadBlock = CTimer::m_FrameCounter & (16 - 1);

    if (aScriptRoadBlocks[ScriptRoadBlock].bActive)
    {
        // the DWARF's Center (307, no location) assigned on a line of its own (308: Coors2 at column 92), then Distance
        // with FindPlayerCoors at 310:24 and the compare at 312:7, `if (Distance < 90.0f)` two tabs in
        CVector Center;

        Center = (aScriptRoadBlocks[ScriptRoadBlock].Coors1 + aScriptRoadBlocks[ScriptRoadBlock].Coors2) * 0.5f;

        Distance = (Center - FindPlayerCoors(-1)).Magnitude();

        if (Distance < 90.0f)
        {
            if (aScriptRoadBlocks[ScriptRoadBlock].bSafeToCreate)
            {
                CreateRoadBlockBetween2Points(aScriptRoadBlocks[ScriptRoadBlock].Coors1,
                                              aScriptRoadBlocks[ScriptRoadBlock].Coors2,
                                              aScriptRoadBlocks[ScriptRoadBlock].bGangRoadBlock);

                aScriptRoadBlocks[ScriptRoadBlock].bSafeToCreate = false;
            }
        }
        else
        {
            aScriptRoadBlocks[ScriptRoadBlock].bSafeToCreate = true;
        }
    }
}
#endif
