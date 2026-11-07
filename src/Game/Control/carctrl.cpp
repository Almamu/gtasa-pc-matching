#include "carctrl.h"
#include "gamelogic.h"
#include "gangwars.h"
#include "roadblocks.h"
#include "../Animation/AnimManager.h"
#include "../Animation/CutsceneMgr.h"
#include "../Collision/ColStore.h"
#include "../Core/Camera.h"
#include "../Core/Game.h"
#include "../Core/General.h"
#include "../Core/ModelIndices.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/population.h"
#include "../Renderer/Streaming.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Bmx.h"
#include "../Vehicles/Boat.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/MonsterTruck.h"
#include "../Vehicles/Planes.h"
#include "../Vehicles/QuadBike.h"
#include "../Vehicles/Trailer.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/cargen.h"
#include "../Vehicles/cranes.h"
#include "../Vehicles/train.h"

float CCarCtrl::CarDensityMultiplier = 1.0f;
int32 CCarCtrl::NumRandomCars;
Int32 CCarCtrl::NumLawEnforcerCars;
int32 CCarCtrl::NumMissionCars;
int32 CCarCtrl::NumParkedCars;
int32 CCarCtrl::NumPermanentVehicles;
int32 CCarCtrl::NumAmbulancesOnDuty;
int32 CCarCtrl::NumFireTrucksOnDuty;
UInt32 CCarCtrl::LastTimeAmbulanceCreated;
UInt32 CCarCtrl::LastTimeFireTruckCreated;
UInt32 CCarCtrl::LastTimeLawEnforcerCreated;
float CCarCtrl::TimeNextMadDriverChaseCreated;
UInt8 CCarCtrl::CountDownToCarsAtStart;
bool CCarCtrl::bCarsGeneratedAroundCamera;
bool CCarCtrl::bAllowEmergencyServicesToBeCreated = true;

CVehicle *apCarsToKeep[2];
UInt32 aCarsToKeepTime[2];

Int32 SequenceElements;
Int32 SequenceRandomOffset;
bool bSequenceOtherWay;

void CCarCtrl::Init()
{
    Int32 C;

    CarDensityMultiplier = 1.0f;
    NumLawEnforcerCars = NumRandomCars = 0;
    NumMissionCars = 0;
    NumParkedCars = 0;
    NumPermanentVehicles = 0;
    NumAmbulancesOnDuty = 0;
    NumFireTrucksOnDuty = 0;
    LastTimeAmbulanceCreated = 0;
    LastTimeFireTruckCreated = 0;
    TimeNextMadDriverChaseCreated = CGeneral::GetRandomNumberInRange(600.0f, 1200.0f);
    bAllowEmergencyServicesToBeCreated = true;
    bCarsGeneratedAroundCamera = false;

    CountDownToCarsAtStart = 2;

    for (C = 0; C < 2; C++)
    {
        apCarsToKeep[C] = NULL;
    }

    for (C = 0; C < 11; C++)
    {
        CPopulation::m_LoadedGangCars[C].Clear();
    }
    CPopulation::m_AppropriateLoadedCars.Clear();
    CPopulation::m_InAppropriateLoadedCars.Clear();
    CPopulation::m_LoadedBoats.Clear();
}

void CCarCtrl::ReInit()
{
    Int32 C;

    CarDensityMultiplier = 1.0f;
    NumLawEnforcerCars = NumRandomCars = 0;
    NumMissionCars = 0;
    NumParkedCars = 0;
    NumPermanentVehicles = 0;
    NumAmbulancesOnDuty = 0;
    NumFireTrucksOnDuty = 0;
    LastTimeLawEnforcerCreated = 0;

    bAllowEmergencyServicesToBeCreated = true;

    CountDownToCarsAtStart = 2;

    for (C = 0; C < 2; C++)
    {
        apCarsToKeep[C] = NULL;
    }

    for (C = 0; C < 11; C++)
    {
        CPopulation::m_LoadedGangCars[C].Clear();
    }
    CPopulation::m_AppropriateLoadedCars.Clear();
    CPopulation::m_InAppropriateLoadedCars.Clear();
    CPopulation::m_LoadedBoats.Clear();
}

CVehicle *CCarCtrl::GetNewVehicleDependingOnCarModel(Int32 CarModel, UInt8 CreatedBy)
{
    CVehicle *pNewVehicle;

    switch (((CVehicleModelInfo *)CModelInfo::GetModelInfo(CarModel))->GetVehicleClass())
    {
    case VEHICLE_TYPE_BOAT:
        pNewVehicle = new CBoat(CarModel, CreatedBy);
        break;
    case VEHICLE_TYPE_TRAIN:
        pNewVehicle = new CTrain(CarModel, CreatedBy);
        break;
    case VEHICLE_TYPE_BIKE:
        pNewVehicle = new CBike(CarModel, CreatedBy);
        ((CBike *)pNewVehicle)->m_nBikeFlags.bOnSideStand = true;
        break;
    case VEHICLE_TYPE_BMX:
        pNewVehicle = new CBmx(CarModel, CreatedBy);
        ((CBike *)pNewVehicle)->m_nBikeFlags.bOnSideStand = true;
        break;
    case VEHICLE_TYPE_MONSTERTRUCK:
        pNewVehicle = new CMonsterTruck(CarModel, CreatedBy);
        break;
    case VEHICLE_TYPE_QUADBIKE:
        pNewVehicle = new CQuadBike(CarModel, CreatedBy);
        break;
    case VEHICLE_TYPE_HELI:
        pNewVehicle = new CHeli(CarModel, CreatedBy);
        break;
    case VEHICLE_TYPE_PLANE:
        pNewVehicle = new CPlane(CarModel, CreatedBy);
        break;
    case VEHICLE_TYPE_TRAILER:
        pNewVehicle = new CTrailer(CarModel, CreatedBy);
        break;
    default:
        pNewVehicle = new CAutomobile(CarModel, CreatedBy, true);
        break;
    }
    return pNewVehicle;
}

void CCarCtrl::InitSequence(Int32 NumElements)
{
    SequenceElements = NumElements;

    SequenceRandomOffset = CGeneral::GetRandomNumber() % SequenceElements;

    // FAKEMATCH (#TODO-SEQ): only the byte cast gives the original's `shr al, 4` (Android: `(GetRandomNumber() & 16) != 0`)
    bSequenceOtherWay = ((UInt8)CGeneral::GetRandomNumber() & 16) != 0;
}

Int32 CCarCtrl::FindSequenceElement(Int32 Element)
{
    if (bSequenceOtherWay)
    {
        return (Element + SequenceRandomOffset) % SequenceElements;
    }
    else
    {
        return (SequenceRandomOffset - Element + SequenceElements) % SequenceElements;
    }
}

void CCarCtrl::SetUpDriverAndPassengersForVehicle(CVehicle *pNewVehicle, Int32 CarRating, Int32 MinPassengers,
                                                  bool bMustBeMale, bool bCriminal, Int32 MaxPassengers)
{
    pNewVehicle->SetUpDriver(CarRating, bMustBeMale, bCriminal);

    if (CarRating >= CARRATING_GANG1 && CarRating <= CARRATING_GANG10)
    {
        if (CGeneral::GetRandomTrueFalse())
        {
            pNewVehicle->pDriver->GiveObjectToPedToHold(miCjCiggy, true);
        }
    }

    const int nMaxPassengers = MIN(pNewVehicle->m_nMaxPassengers, MaxPassengers);

    int iRandom;
    int nPassengers = MinPassengers;
    for (iRandom = MinPassengers; iRandom < nMaxPassengers; iRandom++)
    {
        nPassengers += CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.125f;
    }
    nPassengers = MIN(nPassengers, nMaxPassengers);

    const int iModelID = pNewVehicle->GetModelIndex();
    if (CModelInfo::IsCarModel(iModelID))
    {
        const int iVanAnimBlockIndex = CAnimManager::GetAnimationBlockIndex("van");
        CBaseModelInfo *pVehicleModelInfo = CModelInfo::GetModelInfo(iModelID);
        const int iAnimBlockIndex = pVehicleModelInfo->GetAnimFileIndex();
        if (iAnimBlockIndex == iVanAnimBlockIndex)
        {
            nPassengers = MIN(nPassengers, 1);
        }
    }

    int k;
    for (k = 0; k < nPassengers; k++)
    {
        CPed *pNewPassenger = pNewVehicle->SetupPassenger(k, CarRating, bMustBeMale, bCriminal);
        if (pNewPassenger)
        {
            pNewPassenger->UpdateStatEnteringVehicle();

            if (CarRating >= CARRATING_GANG1 && CarRating <= CARRATING_GANG10)
            {
                if (CGeneral::GetRandomTrueFalse())
                {
                    pNewPassenger->GiveObjectToPedToHold(miCjCiggy, true);
                }
            }
        }
    }
}

int32 CCarCtrl::ChooseCarModelToLoad(int32 CarGroup)
{
    for (Int32 C = 0; C < 16; C++)
    {
        int32 index = CGeneral::GetRandomNumberInRange(0, CPopulation::GetNumCarsInGroup(CarGroup));

        Int32 MI = CPopulation::GetCarGroupCar(CarGroup, index);
        if (!CStreaming::HasModelLoaded(MI))
        {
            return MI;
        }
    }
    return -1;
}

int32 CCarCtrl::ChooseBoatModel()
{
    return CPopulation::m_LoadedBoats.PickLeastUsedModel(1);
}

int32 CCarCtrl::ChoosePoliceCarModel(Bool bNoBikes)
{
    // 427: the SWAT van (enforcer), 285: the SWAT ped
    if (FindPlayerWanted(-1)->AreSwatRequired() && CStreaming::HasModelLoaded(427) && CStreaming::HasModelLoaded(285))
    {
        if (CGeneral::GetRandomNumberInRange(0, 3) == 2)
        {
            return 427;
        }
    }
    // 490: the FBI rancher, 286: the FBI ped
    else if (FindPlayerWanted(-1)->AreFbiRequired() && CStreaming::HasModelLoaded(490) &&
             CStreaming::HasModelLoaded(286))
    {
        return 490;
    }
    // 432: the Rhino, 433: the Barracks, 287: the army ped
    else if (FindPlayerWanted(-1)->AreArmyRequired() && CStreaming::HasModelLoaded(432) &&
             CStreaming::HasModelLoaded(433) && CStreaming::HasModelLoaded(287))
    {
        return CGeneral::GetRandomTrueFalse() ? 433 : 432;
    }

    return CStreaming::GetDefaultCopCarModel(bNoBikes);
}

int32 CCarCtrl::ChooseGangCarModel(int32 gang)
{
    return CPopulation::PickGangCar(gang);
}

bool CCarCtrl::ThisVehicleShouldTryNotToTurn(CVehicle *pVehicle)
{
    switch (pVehicle->GetModelIndex())
    {
    case 403:  // linerun
    case 406:  // dumper
    case 431:  // bus
    case 437:  // coach
    case 443:  // packer
    case 455:  // flatbed
    case 514:  // petro
    case 515:  // rdtrain
    case 524:  // cement
        return true;
    }
    return false;
}

UInt8 CCarCtrl::FindPathDirection(CNodeAddress OldNode, CNodeAddress CurrentNode, CNodeAddress NewNode,
                                  bool *pSharpTurn)
{
    float Length, DeltaOldY, DeltaOldX, DeltaNewY, DeltaNewX, DotProduct, CrossProduct;
    *pSharpTurn = false;

    if (OldNode.IsEmpty())
        return PATHDIR_UNKNOWN;
    if (CurrentNode.IsEmpty())
        return PATHDIR_UNKNOWN;
    if (NewNode.IsEmpty())
        return PATHDIR_UNKNOWN;

    if (!ThePaths.IsRegionLoaded(OldNode))
        return PATHDIR_UNKNOWN;
    if (!ThePaths.IsRegionLoaded(CurrentNode))
        return PATHDIR_UNKNOWN;
    if (!ThePaths.IsRegionLoaded(NewNode))
        return PATHDIR_UNKNOWN;

    DeltaOldX = ThePaths.FindNodePointer(CurrentNode)->GetCoors().x - ThePaths.FindNodePointer(OldNode)->GetCoors().x;
    DeltaOldY = ThePaths.FindNodePointer(CurrentNode)->GetCoors().y - ThePaths.FindNodePointer(OldNode)->GetCoors().y;

    DeltaNewX = ThePaths.FindNodePointer(NewNode)->GetCoors().x - ThePaths.FindNodePointer(CurrentNode)->GetCoors().x;
    DeltaNewY = ThePaths.FindNodePointer(NewNode)->GetCoors().y - ThePaths.FindNodePointer(CurrentNode)->GetCoors().y;

    Length = CMaths::Sqrt(DeltaOldX * DeltaOldX + DeltaOldY * DeltaOldY);
    if (Length == 0.0f)
        return PATHDIR_UNKNOWN;

    DeltaOldX /= Length;
    DeltaOldY /= Length;

    Length = CMaths::Sqrt(DeltaNewX * DeltaNewX + DeltaNewY * DeltaNewY);
    if (Length == 0.0f)
        return PATHDIR_UNKNOWN;

    DeltaNewX /= Length;
    DeltaNewY /= Length;

    CrossProduct = DeltaOldX * DeltaNewY - DeltaOldY * DeltaNewX;
    DotProduct = DeltaOldX * DeltaNewX + DeltaOldY * DeltaNewY;

    if (DotProduct > 0.4f)
        return PATHDIR_STRAIGHT;

    if (DotProduct < -0.3f)
        *pSharpTurn = true;

    if (CrossProduct > 0.0f)
        return PATHDIR_LEFT;
    else
        return PATHDIR_RIGHT;
}

void CCarCtrl::SwitchBetweenPhysicsAndGhost(CVehicle *pVehicle)
{
    if (!pVehicle->m_nPhysicalFlags.bDontLoadCollision || pVehicle->GetVehicleCreatedBy() != MISSION_VEHICLE)
        return;

    if (pVehicle->GetVehicleType() == VEHICLE_TYPE_BOAT || pVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE ||
        pVehicle->GetVehicleType() == VEHICLE_TYPE_HELI)
        return;

    if (pVehicle->GetStatus() == STATUS_PHYSICS)
    {
        if (!CColStore::HasCollisionLoaded(pVehicle->GetPosition(), 0))
        {
            pVehicle->SetStatus(STATUS_GHOST);
            if (pVehicle->GetVehicleType() == VEHICLE_TYPE_CAR)
            {
                for (Int32 C = 0; C <= 3; C++)
                    ((CAutomobile *)pVehicle)->Damage.SetWheelStatus(C, DT_WHEEL_INTACT);
            }
        }
    }
    else if (pVehicle->GetStatus() == STATUS_GHOST)
    {
        if (CColStore::HasCollisionLoaded(pVehicle->GetPosition(), 0))
        {
            pVehicle->SetStatus(STATUS_PHYSICS);
            switch (pVehicle->GetBaseVehicleType())
            {
            case VEHICLE_TYPE_BIKE:
                ((CBike *)pVehicle)->PlaceOnRoadProperly();
                break;
            case VEHICLE_TYPE_CAR:
                ((CAutomobile *)pVehicle)->PlaceOnRoadProperly();
                break;
            }
        }
    }
}

float CCarCtrl::FindGhostRoadHeight(CVehicle *pVehicle)
{
    float OldNodeDist, NewNodeDist, NewNodeHeight, OldNodeHeight, ReqHeight;

    if (pVehicle->AutoPilot.OldNode.IsEmpty())
        return 0.0f;
    if (pVehicle->AutoPilot.NewNode.IsEmpty())
        return 0.0f;

    if (!ThePaths.IsRegionLoaded(pVehicle->AutoPilot.OldNode))
        return 0.0f;
    if (!ThePaths.IsRegionLoaded(pVehicle->AutoPilot.NewNode))
        return 0.0f;

    OldNodeHeight = ThePaths.FindNodePointer(pVehicle->AutoPilot.OldNode)->GetCoors().z;
    NewNodeHeight = ThePaths.FindNodePointer(pVehicle->AutoPilot.NewNode)->GetCoors().z;

    OldNodeDist =
        (ThePaths.FindNodePointer(pVehicle->AutoPilot.OldNode)->GetCoors() - pVehicle->GetPosition()).Magnitude2D();
    NewNodeDist =
        (ThePaths.FindNodePointer(pVehicle->AutoPilot.NewNode)->GetCoors() - pVehicle->GetPosition()).Magnitude2D();

    ReqHeight = (OldNodeHeight * NewNodeDist + NewNodeHeight * OldNodeDist) / (NewNodeDist + OldNodeDist);

    return ReqHeight;
}

float CCarCtrl::FindSpeedMultiplier(float Angle, float MaxAngle, float MinAngle, float MinSpeed)
{
    float Result;

    while (Angle < -PI)
        Angle += TWOPI;
    while (Angle > PI)
        Angle -= TWOPI;

    Angle = ABS(Angle);
    Angle = MAX(0.0f, Angle - MaxAngle);
    Result = 1.0f - (Angle / (MinAngle - MaxAngle)) * (1.0f - MinSpeed);
    if (Angle > MinAngle - MaxAngle)
        Result = MinSpeed;

    return Result;
}

bool CCarCtrl::StopCarIfNodesAreInvalid(CVehicle *pVehicle)
{
    if (pVehicle->AutoPilot.OldLink.IsEmpty() || !ThePaths.IsRegionLoaded(pVehicle->AutoPilot.OldLink) ||
        pVehicle->AutoPilot.NewLink.IsEmpty() || !ThePaths.IsRegionLoaded(pVehicle->AutoPilot.NewLink) ||
        pVehicle->AutoPilot.OldNode.IsEmpty() || !ThePaths.IsRegionLoaded(pVehicle->AutoPilot.OldNode) ||
        pVehicle->AutoPilot.NewNode.IsEmpty() || !ThePaths.IsRegionLoaded(pVehicle->AutoPilot.NewNode))
    {
        pVehicle->AutoPilot.bWaitForValidNodes = true;
        return true;
    }
    return false;
}

#ifdef NONMATCHING
// Only the x87 scheduling differs: in the x term the original subtracts the first GetPosition()'s x from the copy on top
// of the stack (`fld st(0); fsub [ebx]; fxch; fsub [edi]`), where this subtracts the second one first. Writing the y
// term first, or the terms the other way round (position minus link), moved more
float CCarCtrl::FindPercDependingOnDistToLink(CVehicle *pVehicle, CLinkAddress Link)
{
    CCarPathLink *pLink = ThePaths.FindLinkPointer(Link);
    float Distance = CMaths::Sqrt(
        (pLink->GetCoorsX() - pVehicle->GetPosition().x) * (pLink->GetCoorsX() - pVehicle->GetPosition().x) +
        (pLink->GetCoorsY() - pVehicle->GetPosition().y) * (pLink->GetCoorsY() - pVehicle->GetPosition().y));

    if (Distance < 5.0f)
        return 0.5f;
    else if (Distance < 15.0f)
        return (Distance - 5.0f) * 0.5f / 10.0f + 0.5f;
    else
        return 1.0f;
}
#endif

// Where the line through Center1 along Dir1 crosses the one through Center2 along Dir2 (Center1 when they're parallel)
void CCarCtrl::FindIntersection2Lines(float Center1X, float Center1Y, float Dir1X, float Dir1Y, float Center2X,
                                      float Center2Y, float Dir2X, float Dir2Y, float *pResultX, float *pResultY)
{
    float Change, Dist, AlongLine;

    Dist = (Center2X - Center1X) * Dir2Y - (Center2Y - Center1Y) * Dir2X;
    Change = Dir1X * Dir2Y - Dir1Y * Dir2X;

    if (Change != 0.0f)
        AlongLine = Dist / Change;
    else
        AlongLine = 0.0f;

    *pResultX = Center1X + AlongLine * Dir1X;
    *pResultY = Center1Y + AlongLine * Dir1Y;
}

void CCarCtrl::RegisterVehicleOfInterest(CVehicle *pVeh)
{
    Int16 C, OldestC;
    UInt32 OldestTime;

    for (C = 0; C < 2; C++)
    {
        if (pVeh == apCarsToKeep[C])
        {
            aCarsToKeepTime[C] = CTimer::GetTimeInMilliseconds();
            return;
        }
    }

    for (C = 0; C < 2; C++)
    {
        if (apCarsToKeep[C] == NULL)
        {
            apCarsToKeep[C] = pVeh;
            aCarsToKeepTime[C] = CTimer::GetTimeInMilliseconds();
            return;
        }
    }

    OldestTime = 0xffffffff;
    OldestC = 0;
    for (C = 0; C < 2; C++)
    {
        if (apCarsToKeep[C] && aCarsToKeepTime[C] < OldestTime)
        {
            OldestC = C;
            OldestTime = aCarsToKeepTime[C];
        }
    }

    apCarsToKeep[OldestC] = pVeh;
    aCarsToKeepTime[OldestC] = CTimer::GetTimeInMilliseconds();
}

UInt8 CCarCtrl::IsThisVehicleInteresting(CVehicle *pVeh)
{
    Int16 C;

    for (C = 0; C < 2; C++)
    {
        if (apCarsToKeep[C] == pVeh)
            return true;
    }
    return false;
}

void CCarCtrl::RemoveFromInterestingVehicleList(CVehicle *pVeh)
{
    Int16 C;

    for (C = 0; C < 2; C++)
    {
        if (apCarsToKeep[C] == pVeh)
            apCarsToKeep[C] = NULL;
    }
}

void CCarCtrl::ClearInterestingVehicleList()
{
    Int16 C;

    for (C = 0; C < 2; C++)
    {
        apCarsToKeep[C] = NULL;
    }
}

void CCarCtrl::PruneVehiclesOfInterest()
{
    if ((CTimer::m_FrameCounter & 63) == 19)
    {
        if (FindPlayerCoors(-1).z < 950.0f)
        {
            for (Int32 C = 0; C < 2; C++)
            {
                if (apCarsToKeep[C] && CTimer::GetTimeInMilliseconds() > aCarsToKeepTime[C] + 180000)
                {
                    apCarsToKeep[C] = NULL;
                }
            }
        }
    }
}

UInt8 CCarCtrl::IsThisVehicleOnRadar(CVehicle *pVeh, int32 *pColourCode)
{
    if (pVeh->GetIsLawEnforcer())
    {
        *pColourCode = 2;
        return true;
    }
    else if (pVeh->m_nVehicleFlags.bIsLocked)
    {
        *pColourCode = 3;
        return true;
    }
    else
    {
        *pColourCode = 1;
        return true;
    }
}

void CCarCtrl::SwitchVehicleToRealPhysics(CVehicle *pVeh)
{
    pVeh->SetStatus(STATUS_PHYSICS);

    pVeh->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;

    pVeh->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds() + 2000;
    pVeh->AutoPilot.LastTimeMoving = CTimer::GetTimeInMilliseconds();

    pVeh->m_nNoOfStaticFrames = 0;
}

// AddOrSub 0 counts the car in, anything else counts it out
void CCarCtrl::UpdateCarCount(CVehicle *pVeh, UInt8 AddOrSub)
{
    if (AddOrSub == 0)
    {
        switch (pVeh->GetVehicleCreatedBy())
        {
        case RANDOM_VEHICLE:
        {
            if (pVeh->GetIsLawEnforcer())
            {
                NumLawEnforcerCars++;
            }
            NumRandomCars++;
            break;
        }
        case MISSION_VEHICLE:
        {
            if (pVeh->GetIsLawEnforcer())
            {
                pVeh->m_nVehicleFlags.bIsLawEnforcer = false;
                NumLawEnforcerCars--;
            }
            NumMissionCars++;
            break;
        }
        case PARKED_VEHICLE:
        {
            NumParkedCars++;
            break;
        }
        case PERMANENT_VEHICLE:
        {
            NumPermanentVehicles++;
            break;
        }
        default:
            break;
        }
    }
    else
    {
        switch (pVeh->GetVehicleCreatedBy())
        {
        case RANDOM_VEHICLE:
        {
            if (pVeh->GetIsLawEnforcer())
            {
                NumLawEnforcerCars--;
                if (NumLawEnforcerCars < 0)
                    NumLawEnforcerCars = 0;
            }
            NumRandomCars--;
            if (NumRandomCars < 0)
                NumRandomCars = 0;
            break;
        }
        case MISSION_VEHICLE:
        {
            NumMissionCars--;
            if (NumMissionCars < 0)
                NumMissionCars = 0;
            break;
        }
        case PARKED_VEHICLE:
        {
            NumParkedCars--;
            if (NumParkedCars < 0)
                NumParkedCars = 0;
            break;
        }
        case PERMANENT_VEHICLE:
        {
            NumPermanentVehicles--;
            if (NumPermanentVehicles < 0)
                NumPermanentVehicles = 0;
            break;
        }
        }
    }
}

bool CCarCtrl::ThisRoadObjectCouldMove(UInt32 ModelIndex)
{
    return false;
}

bool CCarCtrl::MapCouldMoveInThisArea(float TestX, float TestY)
{
    return false;
}

bool CCarCtrl::BoatWithTallMast(UInt32 MI)
{
    switch (MI)
    {
    case 454:  // tropic
    case 484:  // marquis
        return true;
    }
    return false;
}

// The cruise speed multiplier for the path node's speed (its 2-bit Speed: 0, 1 or 2, 1 the normal one; -1 for the
// drive-throughs, PickNextNodeAccordingStrategy)
float CCarCtrl::FindSpeedMultiplierWithSpeedFromNodes(Int8 SpeedFromNodes)
{
    float ReturnVal;

    switch (SpeedFromNodes)
    {
    case -1:
        ReturnVal = 0.5f;
        break;
    case 0:
        ReturnVal = 0.65f;
        break;
    case 2:
        ReturnVal = 2.3f;
        break;
    default:
        ReturnVal = 1.0f;
        break;
    }
    return ReturnVal;
}

float CCarCtrl::FindMaxSteerAngle(CVehicle *pVehicle)
{
    float Speed = pVehicle->GetMoveSpeed().Magnitude();
    float MaxForSpeed, BaseVal;

    if (Speed > 0.7f)
        MaxForSpeed = 0.2f;
    else
        MaxForSpeed = 0.9f - Speed;

    BaseVal = 0.7f;
    return MIN(BaseVal, MaxForSpeed);
}

#ifdef NONMATCHING
// The instructions are the original's, but its loop starts 4 bytes earlier (a 2-byte `lea ebx, [ebx]` aligns it where
// cl pads with 6), it reads the flags as [ecx + esi - 1] where cl has [esi + ecx - 1], and its 0x55 bytes end in four
// stray ones (eb 4c ec 49) before the padding: what cl makes of this is exactly 0x59 bytes, so the function looks
// rewritten in place after linking. Its neighbour IsPoliceVehicleInPursuit, the same loop, matches
bool CCarCtrl::IsAnyoneParking()
{
    CVehiclePool &pool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    int32 i = pool.GetSize();

    while (i--)
    {
        pVehicle = pool.GetSlot(i);
        if (pVehicle)
        {
            if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_PARK_PERPENDICULAR ||
                pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_PARK_PARALLEL ||
                pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_PARK_PERPENDICULAR_2 ||
                pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_PARK_PARALLEL_2)
            {
                return true;
            }
        }
    }
    return false;
}
#endif

bool CCarCtrl::IsPoliceVehicleInPursuit(Int32 Range)
{
    CVehiclePool &pool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    int32 i = pool.GetSize();

    while (i--)
    {
        pVehicle = pool.GetSlot(i);
        if (pVehicle && pVehicle->GetIsLawEnforcer())
        {
            switch (pVehicle->AutoPilot.Mission)
            {
            case CAutoPilot::MISSION_RAMPLAYER_FARAWAY:
            case CAutoPilot::MISSION_RAMPLAYER_CLOSE:
            case CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY:
            case CAutoPilot::MISSION_BLOCKPLAYER_CLOSE:
            case CAutoPilot::MISSION_BLOCKPLAYER_HANDBRAKESTOP:
            case CAutoPilot::MISSION_BOAT_ATTACKPLAYER:
            case CAutoPilot::MISSION_HELI_ATTACK_PLAYER:
            case CAutoPilot::MISSION_BLOCKPLAYER_FORWARDANDBACK:
            case CAutoPilot::MISSION_PLANE_ATTACK_PLAYER:
            case CAutoPilot::MISSION_HELI_POLICE_BEHAVIOUR:
            case CAutoPilot::MISSION_APPROACHPLAYER_FARAWAY:
            case CAutoPilot::MISSION_APPROACHPLAYER_CLOSE:
            case CAutoPilot::MISSION_PLANE_ATTACK_PLAYER_POLICE:
            case CAutoPilot::MISSION_BOAT_CIRCLEPLAYER:
                if ((FindPlayerCoors(-1) - pVehicle->GetPosition()).Magnitude() <= Range)
                    return true;
                break;
            }
        }
    }
    return false;
}

void CCarCtrl::RemoveDistantCars()
{
    CVehiclePool &pool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    int32 i;

    for (i = pool.GetSize(); i--;)
    {
        pVehicle = pool.GetSlot(i);
        if (pVehicle)
        {
            PossiblyRemoveVehicle(pVehicle);
            if (pVehicle->m_nVehicleFlags.bCreateRoadBlockPeds)
            {
                CVector vecCentre = FindPlayerCentreOfWorld(CWorld::PlayerInFocus);
                if (CMaths::Sqrt((pVehicle->GetPosition().x - vecCentre.x) * (pVehicle->GetPosition().x - vecCentre.x) +
                                 (pVehicle->GetPosition().y - vecCentre.y) *
                                     (pVehicle->GetPosition().y - vecCentre.y)) < 54.5f)
                {
                    if (pVehicle->IsLawEnforcementVehicle())
                    {
                        CRoadBlocks::GenerateRoadBlockPedsForCar(pVehicle, pVehicle->PedsPositionForRoadBlock,
                                                                 PEDTYPE_COP);
                    }
                    else
                    {
                        CRoadBlocks::GenerateRoadBlockPedsForCar(pVehicle, pVehicle->PedsPositionForRoadBlock,
                                                                 PEDTYPE_GANG1);
                    }

                    pVehicle->m_nVehicleFlags.bCreateRoadBlockPeds = false;
                }
            }
        }
    }
}

void CCarCtrl::RemoveCarsIfThePoolGetsFull()
{
    if ((CTimer::m_FrameCounter & 7) == 3)
    {
        CVehiclePool &pool = CPools::GetVehiclePool();

        if (pool.GetNoOfFreeSpaces() < 8)
        {
            int32 i;
            CVehicle *pVehicle;
            float NearestDist = 10000000.0f, Dist;
            CVehicle *pNearestVehicle = NULL;

            for (i = pool.GetSize(); i--;)
            {
                pVehicle = pool.GetSlot(i);
                if (pVehicle)
                {
                    if (!IsThisVehicleInteresting(pVehicle) && !pVehicle->m_nVehicleFlags.bIsLocked &&
                        pVehicle->CanBeDeleted() && !CCranes::IsThisCarBeingTargettedByAnyCrane(pVehicle))
                    {
                        Dist = (TheCamera.GetPosition() - pVehicle->GetPosition()).Magnitude();
                        if (Dist < NearestDist)
                        {
                            NearestDist = Dist;
                            pNearestVehicle = pVehicle;
                        }
                    }
                }
            }

            if (pNearestVehicle)
            {
                CWorld::Remove(pNearestVehicle);
                delete pNearestVehicle;
            }
        }
    }
}

bool CCarCtrl::PickNextNodeAccordingStrategy(CVehicle *pVehicle)
{
    pVehicle->AutoPilot.SpeedFromNodes = ThePaths.FindNodePointer(pVehicle->AutoPilot.NewNode)->Speed;
    switch (ThePaths.FindNodePointer(pVehicle->AutoPilot.NewNode)->SpecialFunction)
    {
    case CPathNode::SPECIAL_DRIVE_THROUGH:
    case CPathNode::SPECIAL_DRIVE_THROUGH_WINDOW:
        pVehicle->AutoPilot.SpeedFromNodes = -1;
        break;
    }

    switch (pVehicle->AutoPilot.Mission)
    {
    case CAutoPilot::MISSION_RAMPLAYER_FARAWAY:
    case CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY:
    case CAutoPilot::MISSION_APPROACHPLAYER_FARAWAY:
        return PickNextNodeToChaseCar(pVehicle, FindPlayerCoors(-1).x, FindPlayerCoors(-1).y, FindPlayerCoors(-1).z,
                                      FindPlayerVehicle(-1, false));
    case CAutoPilot::MISSION_RAMCAR_FARAWAY:
    case CAutoPilot::MISSION_BLOCKCAR_FARAWAY:
    case CAutoPilot::MISSION_FOLLOWCAR_FARAWAY:
    case CAutoPilot::MISSION_KILLPED_FARAWAY:
    case CAutoPilot::MISSION_DO_DRIVEBY_FARAWAY:
    case CAutoPilot::MISSION_ESCORT_LEFT_FARAWAY:
    case CAutoPilot::MISSION_ESCORT_RIGHT_FARAWAY:
    case CAutoPilot::MISSION_ESCORT_REAR_FARAWAY:
    case CAutoPilot::MISSION_ESCORT_FRONT_FARAWAY:
        return PickNextNodeToChaseCar(pVehicle, pVehicle->AutoPilot.pTargetEntity->GetPosition().x,
                                      pVehicle->AutoPilot.pTargetEntity->GetPosition().y,
                                      pVehicle->AutoPilot.pTargetEntity->GetPosition().z,
                                      (CVehicle *)pVehicle->AutoPilot.pTargetEntity);
    case CAutoPilot::MISSION_GOTOCOORDINATES:
    case CAutoPilot::MISSION_GOTOCOORDINATES_ACCURATE:
        return PickNextNodeToFollowPath(pVehicle);
    default:
        PickNextNodeRandomly(pVehicle);
        return false;
    }
}

void CCarCtrl::JoinCarWithRoadAccordingToMission(CVehicle *pVehicle)
{
    switch (pVehicle->AutoPilot.Mission)
    {
    case CAutoPilot::MISSION_NONE:
    case CAutoPilot::MISSION_CRUISE:
    case CAutoPilot::MISSION_WAITFORDELETION:
    case CAutoPilot::MISSION_EMERGENCYVEHICLE_STOP:
    case CAutoPilot::MISSION_STOP_FOREVER:
    case CAutoPilot::MISSION_FOLLOW_RECORDED_PATH:
    case CAutoPilot::MISSION_PARK_PERPENDICULAR:
    case CAutoPilot::MISSION_PARK_PARALLEL:
    case CAutoPilot::MISSION_PARK_PERPENDICULAR_2:
    case CAutoPilot::MISSION_PARK_PARALLEL_2:
        CCarCtrl::JoinCarWithRoadSystem(pVehicle);
        break;
    case CAutoPilot::MISSION_RAMPLAYER_FARAWAY:
    case CAutoPilot::MISSION_RAMPLAYER_CLOSE:
    case CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY:
    case CAutoPilot::MISSION_BLOCKPLAYER_CLOSE:
    case CAutoPilot::MISSION_BLOCKPLAYER_HANDBRAKESTOP:
    case CAutoPilot::MISSION_BOAT_ATTACKPLAYER:
    case CAutoPilot::MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_1:
    case CAutoPilot::MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_2:
    case CAutoPilot::MISSION_BLOCKPLAYER_FORWARDANDBACK:
    case CAutoPilot::MISSION_APPROACHPLAYER_FARAWAY:
    case CAutoPilot::MISSION_APPROACHPLAYER_CLOSE:
    case CAutoPilot::MISSION_BOAT_CIRCLEPLAYER:
        CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, FindPlayerCoors(-1), true,
                                                 pVehicle->GetVehicleType() == VEHICLE_TYPE_BOAT);
        break;
    case CAutoPilot::MISSION_GOTOCOORDINATES:
    case CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE:
    case CAutoPilot::MISSION_GOTOCOORDINATES_ACCURATE:
    case CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE_ACCURATE:
    case CAutoPilot::MISSION_GOTOCOORDINATES_ASTHECROWSWIMS:
    case CAutoPilot::MISSION_GOTOCOORDINATES_RACING:
        CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, pVehicle->AutoPilot.TargetCoors, true,
                                                 pVehicle->GetVehicleType() == VEHICLE_TYPE_BOAT);
        break;
    case CAutoPilot::MISSION_RAMCAR_FARAWAY:
    case CAutoPilot::MISSION_RAMCAR_CLOSE:
    case CAutoPilot::MISSION_BLOCKCAR_FARAWAY:
    case CAutoPilot::MISSION_BLOCKCAR_CLOSE:
    case CAutoPilot::MISSION_BLOCKCAR_HANDBRAKESTOP:
    case CAutoPilot::MISSION_PROTECTION_REAR:
    case CAutoPilot::MISSION_PROTECTION_FRONT:
    case CAutoPilot::MISSION_ESCORT_LEFT:
    case CAutoPilot::MISSION_ESCORT_RIGHT:
    case CAutoPilot::MISSION_ESCORT_REAR:
    case CAutoPilot::MISSION_ESCORT_FRONT:
    case CAutoPilot::MISSION_FOLLOWCAR_FARAWAY:
    case CAutoPilot::MISSION_FOLLOWCAR_CLOSE:
    case CAutoPilot::MISSION_KILLPED_FARAWAY:
    case CAutoPilot::MISSION_KILLPED_CLOSE:
    case CAutoPilot::MISSION_DO_DRIVEBY_CLOSE:
    case CAutoPilot::MISSION_DO_DRIVEBY_FARAWAY:
    case CAutoPilot::MISSION_ESCORT_LEFT_FARAWAY:
    case CAutoPilot::MISSION_ESCORT_RIGHT_FARAWAY:
    case CAutoPilot::MISSION_ESCORT_REAR_FARAWAY:
    case CAutoPilot::MISSION_ESCORT_FRONT_FARAWAY:
        if (pVehicle->AutoPilot.pTargetEntity)
            CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, pVehicle->AutoPilot.pTargetEntity->GetPosition(), true,
                                                     pVehicle->GetVehicleType() == VEHICLE_TYPE_BOAT);
        break;
    }
}

void CCarCtrl::GenerateRandomCars()
{
    Int16 Tries;

    if (CCutsceneMgr::IsCutsceneRunning())
    {
        CountDownToCarsAtStart = 2;
        return;
    }

    if (CGangWars::DontCreateCivilians())
    {
        return;
    }

    if (CGame::currArea != AREA_MAIN_MAP)
    {
        return;
    }

    if (CGameLogic::LaRiotsActiveHere() && TimeNextMadDriverChaseCreated > 480.0f)
    {
        TimeNextMadDriverChaseCreated = CGeneral::GetRandomNumberInRange(240.0f, 480.0f);
    }
    TimeNextMadDriverChaseCreated -= CTimer::GetTimeStepInSeconds();

    if (NumRandomCars < 45)
    {
        if (CountDownToCarsAtStart)
        {
            CountDownToCarsAtStart--;
            if (CountDownToCarsAtStart == 0)
            {
                for (Tries = 0; Tries < 100; Tries++)
                {
                    GenerateOneRandomCar();
                }

                CTheCarGenerators::GenerateEvenIfPlayerIsCloseCounter = 20;
            }
        }
        else
        {
            GenerateOneRandomCar();
            GenerateOneRandomCar();
        }
    }

    CTrain::DoTrainGenerationAndRemoval();
    CPlane::DoPlaneGenerationAndRemoval();

    if (CTimer::GetTimeInMilliseconds() / 4096 != CTimer::GetPreviousTimeInMilliseconds() / 4096)
    {
        GenerateEmergencyServicesCar();
    }
}
