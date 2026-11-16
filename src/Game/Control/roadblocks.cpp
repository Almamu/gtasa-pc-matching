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

    CCarPathLink *pLink1 = ThePaths.FindLinkPointer(Link1);
    CCarPathLink *pLink2 = ThePaths.FindLinkPointer(Link2);

    Width = MAX(pLink1->LanesTo + pLink1->LanesFro, pLink2->LanesTo + pLink2->LanesFro) * 5.0f + 5.0f;

    CVector VecAlongRoad(pLink2->GetCoorsX() - pLink1->GetCoorsX(), pLink2->GetCoorsY() - pLink1->GetCoorsY(), 0.0f);
    VecAlongRoadBlock.x = VecAlongRoad.y;
    VecAlongRoadBlock.y = -VecAlongRoad.x;
    VecAlongRoadBlock.z = 0.0f;
    VecAlongRoadBlock.Normalise();

    return true;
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

// (fresh, 2026-11-15) TowardPlayerUnit is now stored x then y, the original's text: libGTASA's line table has it (see
// solo40 below) and Steam agrees - on current main VC10 is 19 masked instructions off Steam's 466360 with it against
// 25 with y first (helpers/steamw/seq2.py over `dual.py --nonmatching --diff`). cl 13 goes 36 -> 40 masked (the
// DotProduct's sum, z x y in the original); with both witnesses on x first, that sum's order has another cause.
// (solo68, 2026-11-14) Under CVector's form A: cl 13 36 masked instructions off, VC10 30 normalised (57 bytes), and
// those are the TowardPlayerUnit store order (Steam stores x first, as the line table has it) and the fadd operand
// orders below. Android's x-then-y order takes VC10 to 24 (48 bytes: only the four `+= OurMat.GetTranslate()` sums and
// the barriers' Point1 + ... sum, where both compilers load the second operand first and the originals the first) but
// cl 13 to 40 (the DotProduct's sum), so the y store stays first. The `+=` pairs are OurMat's translation, numbered
// late ($1192-$1194) as a member reached only through GetTranslate(), against BoxMinTrans ($897, $1164, $1166); the
// first sort, while it's still `[$T+0]` read through the reference, has the box first as the original. The free
// operators moved ahead of the compound ones, as the DWARF's lines have them (112-121 before 129), change neither
// compiler's bytes; Android's `bGangRoadBlock || ModelIndex == 433` (the line table's column) is 42 and 28, and its
// PedsPositionForRoadBlock as one `= DotProduct(...) >= 0.0f` 44 and 41, as the asm tests ModelIndex first and branches.
// (solo37, 2026-11-14) VC10 against Steam's 466360: `Width = Diff.Magnitude()` makes VC10 round the squared length
// through memory twice before the sqrt call, where Steam does it once; that one extra slot renumbers Diff's and later
// slots, 175 normalised instructions off. It's Vector.h's `CMaths::Sqrt((MagnitudeSqr()))`: VC10 gives the extra
// rounding for the bracketed argument and not for `CMaths::Sqrt(MagnitudeSqr())` or `CMaths::Sqrt(DotProduct(*this,
// *this))`, which cl 13 can't tell apart from the bracketed one (docs/symptoms 2026-11-12-1640). With Magnitude as
// the DotProduct form (out of class, after DotProduct) this is 31 off, all of them the fadd operand orders below, and
// FindNextNodeWandering (451b70) stays dual; but that declaration flips matched functions (546 bytes), so the header
// keeps its form. cl 13 drops the dead Width either way (296 bytes, 35 normalised instructions).
// (opx, 2026-11-13) cl 13 296 bytes off (was 614), all of it from the boxes on: TowardPlayerUnit's y is stored before
// its x (the asm shows no order: cl schedules both forms' stores the same), which numbers y $28 and x $31, so the test's
// DotProduct sums z, x, y as the original. With Android's order its x and y terms tied on rank (62d0 each: 733*32 +
// 2*28*32 + 48 against 727*32 + 2*31*32 + 48) and kept the y term first. Left: the four `+= OurMat.GetTranslate()` sums
// load the translation first because its members ($1192-$1194) outrank the boxes' (x $897/$907, y and z in a later pass,
// $1164-$1170), and the cars' z adjustment (`z = z - BoundBoxMin.x + 0.3f` takes cl 13 to 231 bytes but VC10 away from
// Steam, see below). VC10 is unchanged by the store order.
// (solo40, 2026-11-14) That y-before-x order isn't the original's text: libGTASA's line table has
// `TowardPlayerUnit.x = DiffUnit.y;` on roadblocks.cpp:607 and `.y = -DiffUnit.x;` on 608, each with the same columns
// as ours (tools/line-diff.py reports our y store as orig 608, `moved`), then `.z = 0.0f;` on 609: Android's order. So
// the store order here only stands in for whatever gives the DotProduct's z, x, y sum; the original's cause is elsewhere.
// Draft. Both frames are right (0x10c with cl 13, 0x108 with VC10, Steam's 466360, certain) once the barriers' matrix
// is written member by member, as the cars' is (Android assigns CVector temporaries to its forward and up rows, which
// cl 13 and VC10 both give 0x18 and 4 more bytes of frame for, and VC10 copies through integer registers outside the
// loop). With the AutoPilot lanes stored OldLane first (`NewLane = OldLane = 0`, the compact exe's store order: the
// right-hand one is stored first, as with CruiseSpeed and ActualSpeed) and bNeverUseSmallerRemovalRange set after the
// AutoPilot fields, as Android has it, VC10 is 48 bytes off Steam, all the operand order of an fadd: z of
// BoxMinTrans/BoxMaxTrans += GetTranslate() and the barriers' Point1 + AlongLine * DiffUnit + 5.0f * TowardPlayerUnit.
// cl 13 is 549 to 646 bytes off, 87 to 97 instructions: the dot product with TowardPlayerUnit, every += of
// GetTranslate() (the compact exe loads the box first) and the cars' z adjustment. There the two compilers disagree:
// cl 13 gives the compact exe's `fld z; fsub min; fadd 0.3` only for `z = z - BoundBoxMin.x + 0.3f`, which takes VC10
// from Steam's `fld min; fsubr 0.3; fadd z` (Android's `z += 0.3f - BoundBoxMin.x`), so Android's stays.
// From Android's source, the original's order is ModelIndex == 433 before bGangRoadBlock, AlongLine += at the top of
// each placing branch so that both end in RotateZ, the random rotations in float ((... & 255) - 128.0f), SetTotalDamage
// before the blow-up, bStartFire cleared before the gang test, and if/else for NumPedsForRoadBlock and
// PedsPositionForRoadBlock.
// Draft, but outside #ifdef NONMATCHING: cl only emits the inline copy of CMatrix::SetTranslateOnly (460c50) for this
// function, so the matching build compiles it. Its asm is still what's linked (2026-11-11-1551).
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
                RandomRot = ((CGeneral::GetRandomNumber() & 255) - 128.0f) * 0.004f;
            }
            else
            {
                RandomRot = ((CGeneral::GetRandomNumber() & 255) - 128.0f) * 0.002f;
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
                RandomRot = ((CGeneral::GetRandomNumber() & 255) - 128.0f) * 0.006f;
            }
            else
            {
                RandomRot = ((CGeneral::GetRandomNumber() & 255) - 128.0f) * 0.003f;
            }

            OurMat.RotateZ(RandomRot);
        }

        OurMat.SetTranslateOnly(Point1 + AlongLine * DiffUnit);

        if (bPlaceOnSide)
        {
            OurMat.GetTranslate().z += 0.3f - BoundBoxMin.x;
        }
        else
        {
            OurMat.GetTranslate().z += 0.3f - BoundBoxMin.z;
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

            RandomRot = ((CGeneral::GetRandomNumber() & 255) - 128.0f) * 0.003f;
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
// (asm12, 2026-11-16) SecuROM patched one instruction here, `mov eax, [0A43580h]` at 462aa6 (a `jmp` to its stub in the
// cracked exe, config/rewritten.csv 462aa6-462aab), and this draft already gives our base's restored bytes for it; a
// patched function is cl's everywhere else (#2526), so all of the differences left are the source's (no --equivalent).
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
