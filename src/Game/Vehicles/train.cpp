#include <new>
#include "train.h"
#include "Heli.h"
#include "../Collision/ColPoint.h"
#include "../Control/gamelogic.h"
#include "../Core/Pools.h"
#include "../Core/PtrList.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/Debug.h"
#include "../Core/FileMgr.h"
#include "../Collision/ColTriangle.h"
#include "../Collision/ColModel.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "handlingMgr.h"
#include "../Core/General.h"
#include <stdio.h>
#include <string.h>
#include "../Core/ModelIndices.h"
#include "../Core/player.h"
#include "../Core/zones.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ClumpModelInfo.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/HierarchyIds.h"
#include "../Event/EventGroup.h"
#include "../Event/Events.h"
#include "../Maths/matrix.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/population.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskCar.h"
#include "../Task/TaskCarUtils.h"
#include "../Task/TaskSeekEntity.h"
#include "../Peds/PedGroup.h"
#include "../Peds/copped.h"

class CReplay
{
public:
    static uint8 Mode;
};

// Android's PedIntelligence.h declares it; no header here does yet
class CDecisionMakerTypes
{
public:
    enum
    {
        DECISION_MAKER_PED_EMPTY = 6,
    };
};

CVector CTrain::aStationCoors[6] = {
    CVector(1741.0f, -1954.0f, 15.0f), CVector(1297.0f, -1898.0f, 3.0f), CVector(-1945.0f, 128.0f, 29.0f),
    CVector(1434.0f, 2632.0f, 13.0f),  CVector(2783.0f, 1758.0f, 12.0f), CVector(2865.0f, 1281.0f, 12.0f),
};

bool CTrain::bDisableRandomTrains;
Int32 CTrain::GenTrain_Status;

Int32 NumTrackNodes[4];
CTrainNode *pTrackNodes[4];
float StationDist[6];
static float TotalLengthOfTrack[4];

// the same constant as handlingMgr.cpp's, which has its own copy
static const float GAME_AIR_RESISTANCE_MASS = 1000.0f;

void TrainHitStuff(CPtrList &list, CEntity *pException);

uint8 CTrainNode::GetLightingFromCollision()
{
    if (bLightingHasBeenCalculated)
        return lighting;

    CVector TestCoors;
    CColPoint TestColPoint;
    CEntity *TestEntity;
    bool ReturnValue = false;

    TestCoors.x = CoorX / 8.0f;
    TestCoors.y = CoorY / 8.0f;
    TestCoors.z = CoorZ / 8.0f + 1.0f;
    ReturnValue = CWorld::ProcessVerticalLine(TestCoors, -1000.0f, TestColPoint, TestEntity, true, false, false, false,
                                              false, false, NULL);
    if (ReturnValue)
    {
        lighting = TestColPoint.GetLightingB();
        bLightingHasBeenCalculated = true;
        return lighting;
    }
    return 72;
}

CTrain::CTrain(int nModelIndex, UInt8 CreatedBy)
    : CVehicle(CreatedBy)
{
    // FAKEMATCH (#851): Android's CDoor has a constructor, and here the six of them are cleared in one go by something that
    // loads edi before ecx as this loop does, where memset gets ecx first
    for (int32 i = 0; i < 6 * sizeof(CDoor) / sizeof(uint32); i++)
        ((uint32 *)Door)[i] = 0;

    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(nModelIndex);

    m_vehicleType = VEHICLE_TYPE_TRAIN;
    m_baseVehicleType = VEHICLE_TYPE_TRAIN;

    int32 nHandlingIndex = pModelInfo->GetHandlingId();

    pHandling = mod_HandlingManager.GetPointer(nHandlingIndex);

    hFlagsLocal = pHandling->hFlags;

    SetModelIndex(nModelIndex);

    if (GetModelIndex() == 570)
    {
        Door[2].Init(1.25f, 0.25f, 4, 2, 16);
        Door[3].Init(1.25f, 0.25f, 4, 2, 16);
    }
    else
    {
        Door[2].Init(-PI * 0.4f, 0.0f, 4, 2, 16);
        Door[3].Init(PI * 0.4f, 0.0f, 4, 2, 16);
    }

    m_nTrainFlags.bDoorsReady = true;
    m_nTrainFlags.bAtStation = false;
    m_nTrainFlags.bPassengersCanBoard = false;
    m_nTrainFlags.bMissionTrain = false;
    m_nTrainFlags.bStopForStations = true;
    m_nTrainFlags.bDerailed = false;
    m_nTrainFlags.bIsForcedToSlowDown = true;
    m_nTrainFlags.bHasPassengerCarriages = false;

    m_PassengersMode = 0;
    m_NumPassengersOnTrain = CGeneral::GetRandomNumber() & 3;
    m_NumPassengersToBoard = (CGeneral::GetRandomNumber() & 3) + 1;
    m_pRandomPedForTrain = NULL;

    m_nMaxPassengers = 5;
    m_nDoorTimer = CTimer::GetTimeInMilliseconds();
    DoorState = 0;
    TrainType = 0;
    PositionOnTrack = 0.0f;
    LinearSpeed = 0.0f;
    SetUsesCollision(true);
    m_StopAtStationTimer = 0;
    m_nPhysicalFlags.bDontProcessCollisionOurSelves = true;

    pModelInfo->ChooseVehicleColour(m_colour1, m_colour2, m_colour3, m_colour4, 1);

    m_fMass = pHandling->fMass;
    m_fTurnMass = pHandling->fTurnMass;
    m_vecCOM = pHandling->CentreOfMass;
    m_fElasticity = 0.05f;
    m_fBuoyancyConstant = pHandling->fBuoyancyConstant;

    if (pHandling->fDragCoeff > 0.01f)
        m_fAirResistance = pHandling->fDragCoeff / GAME_AIR_RESISTANCE_MASS * 0.5f;
    else
        m_fAirResistance = pHandling->fDragCoeff;

    m_nPhysicalFlags.bInfiniteMass = true;
    m_nPhysicalFlags.bInfiniteMassFixed = false;

    m_nFlags.bTunnelTransition = true;

    pLinkedToForward = NULL;
    pLinkedToBackward = NULL;

    SetStatus(STATUS_TRAIN_MOVING);
    AutoPilot.ActualSpeed = 0.0f;
    AutoPilot.CruiseSpeed = 0;

    m_VehicleAudioEntity.Initialise(this);
}

CTrain::~CTrain()
{
    m_VehicleAudioEntity.Terminate();
}

void CTrain::SetModelIndex(uint32 index)
{
    CVehicle::SetModelIndex(index);

    for (int32 i = 0; i < 17; i++)
        m_aTrainNodes[i] = NULL;
    CClumpModelInfo::FillFrameArray((RpClump *)m_pRwObject, m_aTrainNodes);
}

bool CTrain::IsInTunnel()
{
    // declared in this order, not the DWARF's listing order (docs/decompiling.md §4.11)
    CColPoint TestColPoint;
    CEntity *TestEntity;

    // FAKEMATCH (#851): the original turns the byte into a bool here (`test al, al; setne al`), so CWorld::ProcessVerticalLine
    // probably returns a byte on PC
    Bool8 bHit = CWorld::ProcessVerticalLine(GetPosition(), GetPosition().z + 100.0f, TestColPoint, TestEntity, true,
                                             false, false, false, false, false, NULL);
    return bHit;
}

void CTrain::PreRender()
{
    CVehicle::PreRender();

    if (m_nTrainFlags.bEngine)
    {
        if (GetModelIndex() == 449)
            DoVehicleLights(GetMatrix(), 5);
        else
            DoVehicleLights(GetMatrix(), 37);
    }
    else if (m_nTrainFlags.bCaboose)
        DoVehicleLights(GetMatrix(), 21);
}

void CTrain::Render()
{
    CVehicle::Render();
}

void CTrain::InitTrains()
{
    bDisableRandomTrains = false;
    GenTrain_Status = 0;

    if (pTrackNodes[0] == NULL)
        ReadAndInterpretTrackFile("data\\paths\\tracks.dat", &pTrackNodes[0], &NumTrackNodes[0], &TotalLengthOfTrack[0],
                                  0);
    if (pTrackNodes[1] == NULL)
        ReadAndInterpretTrackFile("data\\paths\\tracks3.dat", &pTrackNodes[1], &NumTrackNodes[1],
                                  &TotalLengthOfTrack[1], 1);
    if (pTrackNodes[2] == NULL)
        ReadAndInterpretTrackFile("data\\paths\\tracks2.dat", &pTrackNodes[2], &NumTrackNodes[2],
                                  &TotalLengthOfTrack[2], 2);
    if (pTrackNodes[3] == NULL)
        ReadAndInterpretTrackFile("data\\paths\\tracks4.dat", &pTrackNodes[3], &NumTrackNodes[3],
                                  &TotalLengthOfTrack[3], 3);

    for (Int32 St = 0; St < 6; St++)
    {
        Int32 Temp;
        Int32 StationNode = FindClosestTrackNode(aStationCoors[St], &Temp);
        StationDist[St] = pTrackNodes[0][StationNode].GetLengthFromStart();
    }
}

void CTrain::Shutdown()
{
    for (Int32 C = 0; C < 4; C++)
    {
        if (pTrackNodes[C])
            delete[] pTrackNodes[C];
        pTrackNodes[C] = NULL;
    }
}

void CTrain::UpdateTrains()
{
}

void ProcessTrainAnnouncements()
{
}

void PlayAnnouncement(UInt8 Event, UInt8 iStation)
{
}


Int32 CTrain::FindClosestTrackNode(CVector Coors, Int32 *pTrackType)
{
    Int32 TestNode, ClosestNode;
    float ClosestDist = 99999.9f, Dist;

    for (Int32 TrackType = 0; TrackType < 4; TrackType++)
    {
        for (TestNode = 0; TestNode < NumTrackNodes[TrackType]; TestNode++)
        {
            Dist = (Coors - CVector(pTrackNodes[TrackType][TestNode].GetCoorsX(),
                                    pTrackNodes[TrackType][TestNode].GetCoorsY(),
                                    pTrackNodes[TrackType][TestNode].GetCoorsZ()))
                       .Magnitude();
            if (Dist < ClosestDist)
            {
                ClosestNode = TestNode;
                *pTrackType = TrackType;
                ClosestDist = Dist;
            }
        }
    }
    return ClosestNode;
}

float CTrain::GetDooorAngleOpenRatio(uint32 iDoorIndex) const
{
    float f = 0.0f;

    switch (iDoorIndex)
    {
    case 10:
        f = GetDooorAngleOpenRatio(FRONT_LEFT_DOOR);
        break;
    case 8:
        f = GetDooorAngleOpenRatio(FRONT_RIGHT_DOOR);
        break;
    case 11:
        f = GetDooorAngleOpenRatio(REAR_LEFT_DOOR);
        break;
    case 9:
        f = GetDooorAngleOpenRatio(REAR_RIGHT_DOOR);
        break;
    case 18:
        f = 0.0f;
        break;
    }
    return f;
}

float CTrain::GetDooorAngleOpenRatio(const eDoors DoorId) const
{
    return Door[DoorId].GetAngleOpenRatio();
}

void CTrain::OpenDoor(CPed *pPed, int32 index, eDoors DoorID, float timeRatio, bool bPlaySoundSample)
{
    if (DoorID != FRONT_LEFT_DOOR && DoorID != FRONT_RIGHT_DOOR)
        return;

    if (DoorID == FRONT_LEFT_DOOR)
        index = TRAIN_DOORLHS;
    else
        index = TRAIN_DOORRHS;

    if (m_aTrainNodes[index] == NULL)
        return;

    CMatrix matrix(RwFrameGetMatrix(m_aTrainNodes[index]), false);
    CVector posn = matrix.GetTranslate();
    float orien[3] = {0.0f, 0.0f, 0.0f};
    bool bClosedAtStart = false;

    if (Door[DoorID].IsClosed())
    {
        RwFrameForAllObjects(m_aTrainNodes[index], CVehicleModelInfo::ClearAtomicFlagCB, (void *)0x400);
        bClosedAtStart = true;
    }

    Door[DoorID].Open(timeRatio);

    if (bClosedAtStart)
    {
        if (Door[DoorID].RetDoorAngle() != Door[DoorID].RetAngleWhenClosed())
        {
            RwFrameForAllObjects(m_aTrainNodes[index], CVehicleModelInfo::SetAtomicFlagCB, (void *)0x400);
            if (pPed)
            {
                CEventSoundQuiet eventFootstepNoise(pPed, 60.0f, -1, CVector(0.0f, 0.0f, 0.0f));
                GetEventGlobalGroup()->Add(eventFootstepNoise, false);
            }
        }
    }
    else if (timeRatio == 0.0f && pPed)
    {
        CEventSoundQuiet eventFootstepNoise(pPed, 120.0f, -1, CVector(0.0f, 0.0f, 0.0f));
        GetEventGlobalGroup()->Add(eventFootstepNoise, false);
    }

    if (GetModelIndex() != 570)
    {
        orien[Door[DoorID].m_nAxis] = Door[DoorID].RetDoorAngle();
        matrix.SetRotate(orien[0], orien[1], orien[2]);
        matrix.Translate(posn);
        matrix.UpdateRW();
    }
    else
    {
        posn.y = Door[DoorID].RetAngleWhenClosed() +
                 timeRatio * (Door[DoorID].RetAngleWhenOpen() - Door[DoorID].RetAngleWhenClosed());
        matrix.SetTranslate(posn);
        matrix.UpdateRW();
    }
}

#ifdef NONMATCHING
// the same instructions, but for where the last few loads and stores fall: the original's z of the result shares y's slot
void CTrain::FindCoorsFromPositionOnTrack(float Position, Int32 Track, CVector *pCoors)
{
    for (Int32 Node = 0; Node < NumTrackNodes[Track]; Node++)
    {
        Int32 NextNode = (Node + 1) % NumTrackNodes[Track];
        float Dist1 = Position - pTrackNodes[Track][Node].GetLengthFromStart();
        float Dist2 = pTrackNodes[Track][NextNode].GetLengthFromStart() - Position;
        if (Dist1 >= 0.0f && Dist2 >= 0.0f)
        {
            CVector vecResult =
                (pTrackNodes[Track][Node].GetCoors() * Dist2 + pTrackNodes[Track][NextNode].GetCoors() * Dist1) /
                (Dist1 + Dist2);
            *pCoors = vecResult;
            return;
        }
    }
}

#endif

void MarkSurroundingEntitiesForCollisionWithTrain(CVector CenterPoint, float Size, CEntity *pException,
                                                  bool bOnlyVehicles)
{
    float MinX, MaxX, MinY, MaxY;
    Int32 nTop, nRight, nBottom, nLeft;
    Int32 LoopY, LoopX;

    MinX = CenterPoint.x - Size;
    MaxX = CenterPoint.x + Size;
    MinY = CenterPoint.y - Size;
    MaxY = CenterPoint.y + Size;

    nLeft = MAX((Int32)CMaths::Floor(MinX / 50.0f + 60.0f), 0);
    nTop = MAX((Int32)CMaths::Floor(MinY / 50.0f + 60.0f), 0);
    nRight = MIN((Int32)CMaths::Floor(MaxX / 50.0f + 60.0f), 119);
    nBottom = MIN((Int32)CMaths::Floor(MaxY / 50.0f + 60.0f), 119);

    CWorld::AdvanceCurrentScanCode();

    for (LoopY = nTop; LoopY <= nBottom; LoopY++)
    {
        for (LoopX = nLeft; LoopX <= nRight; LoopX++)
        {
            CRepeatSector &sector = CWorld::GetRepeatSector(LoopX, LoopY);
            TrainHitStuff(sector.GetOverlapVehiclePtrList(), pException);
            if (!bOnlyVehicles)
            {
                TrainHitStuff(sector.GetOverlapPedPtrList(), pException);
                TrainHitStuff(sector.GetOverlapObjectPtrList(), pException);
            }
        }
    }
}

#ifdef NONMATCHING
// the original has a slot of its own for MinDistToStation (`push ecx`), and this keeps it in pMaxSpeed's home
bool CTrain::FindMaximumSpeedToStopAtStations(float *pMaxSpeed)
{
    float MinDistToStation, DistToStation;

    *pMaxSpeed = 50.0f;
    MinDistToStation = 10000.0f;
    if (TrainType == 0)
    {
    for (Int32 Station = 0; Station < 6; Station++)
    {
        DistToStation = StationDist[Station] - PositionOnTrack;
        if (m_nTrainFlags.bDirection)
        {
            DistToStation += 40.0f;
        }
        else
        {
            DistToStation -= 40.0f;
        }
        while (DistToStation > TotalLengthOfTrack[0] * 0.5f)
            DistToStation -= TotalLengthOfTrack[0];
        while (DistToStation < -TotalLengthOfTrack[0] * 0.5f)
            DistToStation += TotalLengthOfTrack[0];

        if (m_nTrainFlags.bDirection)
        {
            if (DistToStation > 0.0f)
                MinDistToStation = MIN(DistToStation, MinDistToStation);
        }
        else
        {
            if (DistToStation < 0.0f)
                MinDistToStation = MIN(-DistToStation, MinDistToStation);
        }
    }

    if (MinDistToStation < 500.0f)
        *pMaxSpeed = (1.0f - (500.0f - MinDistToStation) / 500.0f) * 50.0f;
    else
        *pMaxSpeed = 100000.0f;

    if (MinDistToStation < 5.0f)
        return true;
    }
    return false;
}

#endif

Int32 CTrain::FindNumCarriagesPulled()
{
    Int32 Number = 0;
    CTrain *pTrain = this;

    while (pTrain->pLinkedToBackward)
    {
        Number++;
        pTrain = pTrain->pLinkedToBackward;
    }
    return Number;
}

void TrainHitStuff(CPtrList &list, CEntity *pException)
{
    CPtrNode *pNode;
    CPhysical *pPhysical;

    pNode = list.GetHeadPtr();
    while (pNode)
    {
        pPhysical = (CPhysical *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();
        if (pPhysical != pException)
        {
            pPhysical->m_nPhysicalFlags.bTrainForceCol = true;
            if (pPhysical->GetIsTypeObject() && pPhysical->GetIsStatic() &&
                (pPhysical->GetModelIndex() == MI_OBJECTFORMAGNOCRANE1 ||
                 pPhysical->GetModelIndex() == MI_OBJECTFORMAGNOCRANE2 ||
                 pPhysical->GetModelIndex() == MI_OBJECTFORMAGNOCRANE3))
            {
                pPhysical->SetIsStatic(false);
                pPhysical->AddToMovingList();
                pPhysical->m_nNoOfStaticFrames = 0;
            }
        }
    }
}

void CTrain::OpenTrainDoor(float timeRatio)
{
}

void CTrain::AddPassenger(CPed *pPed)
{
}

void CTrain::RemovePassenger(CPed *pPed)
{
}

void CTrain::RemoveRandomPassenger()
{
    if (CReplay::Mode == 1)
        return;

    CPlayerPed *pPlayerPed = FindPlayerPed(-1);

    if (pPlayerPed->m_pMyVehicle == this)
        return;

    CTask *pTaskPlayer = pPlayerPed->GetPedIntelligence()->GetTaskPrimary();
    if (pTaskPlayer && (pTaskPlayer->GetTaskType() == CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER ||
                        pTaskPlayer->GetTaskType() == CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER))
    {
        CTaskComplexEnterCar *pTaskEnterCar = (CTaskComplexEnterCar *)pTaskPlayer;
        if (pTaskEnterCar->GetTargetVehicle() == this)
            return;
    }

    int iSide = FindSideStationIsOn();
    CPlayerPed *player = FindPlayerPed(-1);
    if (player->m_nPedFlags.bInVehicle && player->m_pMyVehicle == this)
    {
        if (iSide == 1)
        {
            if (pDriver == player)
                return;
        }
        else if (iSide == 0)
        {
            if (pDriver != player)
                return;
        }
    }

    if (m_NumPassengersOnTrain == 0)
        return;

    if (m_pRandomPedForTrain)
    {
        if (m_pRandomPedForTrain->m_nPedFlags.bInVehicle)
            return;
        m_pRandomPedForTrain->CleanUpOldReference((CEntity **)&m_pRandomPedForTrain);
        m_pRandomPedForTrain = NULL;
    }

    int iCarRating = CGeneral::GetRandomNumberInRange(0, 12);
    if (iCarRating == 12)
        iCarRating = 11;
    if ((CGeneral::GetRandomNumber() & 0xFFFF) < 100)
        iCarRating = 25;

    CPed *pPed = CPopulation::AddPedInCar(this, iSide == 0, iCarRating, 0, false, false);
    if (pPed)
    {
        pPed->m_nPedFlags.bJustGotOffTrain = true;
        m_NumPassengersOnTrain--;
        m_pRandomPedForTrain = pPed;
        pPed->RegisterReference((CEntity **)&m_pRandomPedForTrain);

        CTaskComplexLeaveCarAndWander *pTaskLeaveCarAndWander = new CTaskComplexLeaveCarAndWander(this, 0, 0, true);
        CPedIntelligence *pPedAI = pPed->GetPedIntelligence();
        pPedAI->AddTaskPrimary(pTaskLeaveCarAndWander, false);
    }
}


// The DWARF's file-scope constant (train.cpp:2053): peds farther than 25 m don't board
const float fMaxBoardingDistanceSqr = 625.0f;

void CTrain::AddNearbyPedAsRandomPassenger()
{
    CPlayerPed *pPlayerPed = FindPlayerPed(-1);

    if (pPlayerPed->m_pMyVehicle == this)
        return;

    CTask *pTaskPlayer = pPlayerPed->GetPedIntelligence()->GetTaskPrimary();
    if (pTaskPlayer && (pTaskPlayer->GetTaskType() == CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER ||
                        pTaskPlayer->GetTaskType() == CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER))
    {
        CTaskComplexEnterCar *pTaskEnterCar = (CTaskComplexEnterCar *)pTaskPlayer;
        if (pTaskEnterCar->GetTargetVehicle() == this)
            return;
    }

    int iSide = FindSideStationIsOn();

    if (m_NumPassengersOnTrain == m_NumPassengersToBoard)
        return;

    if (m_pRandomPedForTrain)
    {
        if ((!m_pRandomPedForTrain->m_nPedFlags.bJustGotOffTrain && !m_pRandomPedForTrain->m_nPedFlags.bInVehicle) ||
            (m_pRandomPedForTrain->m_nPedFlags.bJustGotOffTrain && m_pRandomPedForTrain->m_nPedFlags.bInVehicle))
            return;
        if (m_pRandomPedForTrain->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_LEAVE_CAR_AND_WANDER))
            return;

        if (m_pRandomPedForTrain)
            m_pRandomPedForTrain->CleanUpOldReference((CEntity **)&m_pRandomPedForTrain);
        if (!m_pRandomPedForTrain->m_nPedFlags.bJustGotOffTrain && m_pRandomPedForTrain->m_nPedFlags.bInVehicle &&
            m_pRandomPedForTrain->m_pMyVehicle == this)
            CPopulation::RemovePed(m_pRandomPedForTrain);
        m_pRandomPedForTrain = NULL;
    }

    float fRightPlaneDist = -DotProduct(GetPosition(), GetMatrix().GetRight());

    CPed *pClosestFreePed = NULL;
    float fClosestDistSqr = 999999.0f;
    CVector vDiff;
    CPedPool &pool = CPools::GetPedPool();
    int32 k = pool.GetSize();

    while (k--)
    {
        CPed *pPed = pool.GetSlot(k);
        if (pPed == NULL || pPed->GetCharCreatedBy() != RANDOM_CHAR || CPedGroups::GetPedsGroup(pPed) ||
            pPed->GetPlayerData())
            continue;
        if (pPed->GetPedType() == PEDTYPE_COP)
            continue;
        if (pPed->m_nPedFlags.bInVehicle || pPed->m_nPedFlags.bJustGotOffTrain)
            continue;
        if (pPed->GetPedState() == PED_DIE || pPed->GetPedState() == PED_DEAD ||
            pPed->GetPedState() == PED_DIE_BY_STEALTH)
            continue;
        CTaskComplexEnterCarAsPassenger *pTask =
            (CTaskComplexEnterCarAsPassenger *)pPed->GetPedIntelligence()->FindTaskByType(
                CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER);
        if (pTask)
            continue;

        vDiff = pPed->GetPosition() - GetPosition();
        vDiff.z = 0.0f;
        float fDistSqr = vDiff.MagnitudeSqr();
        if (fDistSqr > fMaxBoardingDistanceSqr)
            continue;

        float fPedDist = DotProduct(pPed->GetPosition(), GetMatrix().GetRight()) + fRightPlaneDist;
        if ((iSide == 0 && fPedDist > 0) || (iSide == 1 && fPedDist < 0))
            continue;

        if (fDistSqr < fClosestDistSqr)
        {
            fClosestDistSqr = fDistSqr;
            pClosestFreePed = pPed;
        }
    }

    // an if around the rest where Android returns early: the block lets iDoor share fRightPlaneDist's stack slot
    if (pClosestFreePed)
    {
        CVector vWorldDoorPos, vLocalDoorPos;
        int iDoor = 0;
        bool ret = CCarEnterExit::GetNearestCarDoor(*pClosestFreePed, *this, vWorldDoorPos, iDoor);
        CMatrix mInvTrainMat;
        Invert(GetMatrix(), mInvTrainMat);
        vLocalDoorPos = mInvTrainMat * vWorldDoorPos;
        if (iSide == 0)
            vLocalDoorPos -= GetMatrix().GetRight();
        else
            vLocalDoorPos += GetMatrix().GetRight();

        TTaskComplexSeekEntityXYOffset *pTaskSeekEntity = new TTaskComplexSeekEntityXYOffset(
            this, 50000, 1000, TTaskComplexSeekEntityXYOffset::ms_fTargetRadius,
            TTaskComplexSeekEntityXYOffset::ms_fSlowDownDistance,
            TTaskComplexSeekEntityXYOffset::ms_fFollowNodeThresholdHeightChange, true, true);
        CEntitySeekPosCalculatorXYOffset seekPosCalculator(vLocalDoorPos);
        pTaskSeekEntity->SetEntitySeekPosCalculator(seekPosCalculator);
        pTaskSeekEntity->SetMaximumMoveState(PEDMOVE_SPRINT);

        CTaskComplexSequence *pTaskSequence = new CTaskComplexSequence();
        pTaskSequence->AddTask(pTaskSeekEntity);
        if (iSide == 0)
        {
            CTaskComplexEnterCarAsDriver *pTaskEnterCar = new CTaskComplexEnterCarAsDriver(this);
            pTaskSequence->AddTask(pTaskEnterCar);
        }
        else
        {
            CTaskComplexEnterCarAsPassenger *pTaskEnterCar = new CTaskComplexEnterCarAsPassenger(this, 0, false);
            pTaskSequence->AddTask(pTaskEnterCar);
        }

        CPedIntelligence *pPedAI = pClosestFreePed->GetPedIntelligence();
        pPedAI->AddTaskPrimary(pTaskSequence, false);

        m_NumPassengersOnTrain++;
        m_pRandomPedForTrain = pClosestFreePed;
        pClosestFreePed->RegisterReference((CEntity **)&m_pRandomPedForTrain);
    }
}

void CTrain::DisableRandomTrains(bool bDisable)
{
    bDisableRandomTrains = bDisable;
}

// Each configuration's model indices, engine first, zero-terminated: the random trains on the main track take
// configurations 0-7 in turn, San Fierro's tram tracks 8 or 9 (449, the tram); 538 is the passenger engine (with
// 570's carriages), 537 the freight one (569's).
static Int32 TrainConfigs[16][16] = {
    {537, 569, 569, 569, 569},
    {538, 570, 570},
    {538, 570, 570},
    {537, 569, 569, 569},
    {538, 570, 570},
    {538, 570, 570, 570},
    {537, 569, 569},
    {538, 570, 570},
    {449, 449},
    {449},
    {537, 569},
    {538, 570, 570},
    {537, 569, 569, 569, 537},
    {537, 569, 569, 569, 569, 569},
    {449},
    {538},
};

void CTrain::CreateMissionTrain(CVector StartCoors, bool bDirection, UInt32 TrainConfig, CTrain **ppEngine,
                                CTrain **ppLastCarriage, Int32 Node, Int32 TrackType, bool bIsMissionTrain)
{
    Int32 CarriageIndex = 0, *pTrainConfig;
    CTrain *pTrainsToBeAdded[16];
    UInt32 NumTrainsToBeAdded = 0;

    if (Node < 0)
        Node = FindClosestTrackNode(StartCoors, &TrackType);
    float TrackDist = pTrackNodes[TrackType][Node].GetLengthFromStart();

    CTrain *pNewTrain, *pPreviousTrain = NULL;
    pTrainConfig = TrainConfigs[TrainConfig];
    while (pTrainConfig[CarriageIndex])
    {
        pNewTrain = new CTrain(pTrainConfig[CarriageIndex], PERMANENT_VEHICLE);
        pNewTrain->GetMatrix().SetTranslate(0.0f, 0.0f, 0.0f);

        pNewTrain->SetStatus(STATUS_ABANDONED);
        pNewTrain->m_nVehicleFlags.bIsLocked = true;
        pNewTrain->CurrentNode = Node;
        pNewTrain->PositionOnTrack = TrackDist;
        pNewTrain->m_nTrainFlags.bMissionTrain = bIsMissionTrain;
        pNewTrain->m_nTrainFlags.bDirection = bDirection;
        pNewTrain->TrainType = TrackType;
        if (bIsMissionTrain)
            pNewTrain->m_nTrainFlags.bStopForStations = false;

        if (bIsMissionTrain && !pPreviousTrain)
        {
            pNewTrain->SetPosition(StartCoors);
            pNewTrain->FindPositionOnTrackFromCoors();
        }

        if (!pPreviousTrain)
            pNewTrain->OffsetFromLeader = 0.0f;
        else
        {
            if (bDirection)
            {
                float Offset = CModelInfo::GetColModel(pNewTrain->GetModelIndex()).GetBoundBoxMax().y -
                               CModelInfo::GetColModel(pNewTrain->GetModelIndex()).GetBoundBoxMin().y;
                pNewTrain->OffsetFromLeader = -Offset;
                TrackDist -= Offset;
            }
            else
            {
                float Offset = CModelInfo::GetColModel(pPreviousTrain->GetModelIndex()).GetBoundBoxMax().y -
                               CModelInfo::GetColModel(pPreviousTrain->GetModelIndex()).GetBoundBoxMin().y;
                pNewTrain->OffsetFromLeader = Offset;
                TrackDist += Offset;
            }
        }

        pTrainsToBeAdded[NumTrainsToBeAdded++] = pNewTrain;

        if (pPreviousTrain == NULL)
        {
            pNewTrain->m_nTrainFlags.bEngine = true;
            if (ppEngine)
                *ppEngine = pNewTrain;
        }
        else
        {
            pNewTrain->m_nTrainFlags.bEngine = false;
            pNewTrain->m_nVehicleFlags.bHasBeenOwnedByPlayer = true;
            pPreviousTrain->m_nTrainFlags.bCaboose = false;
        }
        pNewTrain->m_nTrainFlags.bCaboose = true;
        if (ppLastCarriage)
            *ppLastCarriage = pNewTrain;

        pNewTrain->pLinkedToForward = pPreviousTrain;
        if (pPreviousTrain)
            pPreviousTrain->RegisterReference((CEntity **)&pNewTrain->pLinkedToForward);
        pNewTrain->pLinkedToBackward = NULL;

        if (pPreviousTrain)
        {
            pPreviousTrain->pLinkedToBackward = pNewTrain;
            pNewTrain->RegisterReference((CEntity **)&pPreviousTrain->pLinkedToBackward);
        }

        pNewTrain->ProcessControl();
        pPreviousTrain = pNewTrain;
        CarriageIndex++;
    }

    for (Int32 C = NumTrainsToBeAdded - 1; C >= 0; C--)
    {
        CWorld::Remove(pTrainsToBeAdded[C]);
        CWorld::Add(pTrainsToBeAdded[C]);
    }

    if ((*ppEngine)->GetModelIndex() != 449)
    {
        CPopulation::AddPedInCar(*ppEngine, true, -1, 0, false, false);
        if (*ppEngine && (*ppEngine)->pDriver)
            (*ppEngine)->pDriver->GetPedIntelligence()->SetPedDecisionMakerType(
                CDecisionMakerTypes::DECISION_MAKER_PED_EMPTY);
    }

    bool bPassenger = false;
    CTrain *pHead = *ppEngine;
    while (pHead)
    {
        if (pHead->GetModelIndex() == 538)
        {
            bPassenger = true;
            break;
        }
        pHead = pHead->pLinkedToBackward;
    }
    for (pHead = *ppEngine; pHead; pHead = pHead->pLinkedToBackward)
        pHead->m_nTrainFlags.bHasPassengerCarriages = bPassenger;
}


void CTrain::RemoveMissionTrains()
{
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    Int32 i;
    CVehicle *pVeh;

    i = VehiclePool.GetSize();
    while (i--)
    {
        pVeh = VehiclePool.GetSlot(i);
        if (pVeh && pVeh->GetBaseVehicleType() == VEHICLE_TYPE_TRAIN && pVeh != FindPlayerVehicle(-1, false) &&
            ((CTrain *)pVeh)->m_nTrainFlags.bMissionTrain)
        {
            CWorld::Remove(pVeh);
            delete pVeh;
        }
    }
}

void CTrain::RemoveOneMissionTrain(CTrain *pEngine)
{
    CTrain *pThisCar, *pNextCar;

    if (pEngine == NULL)
        return;

    pThisCar = pEngine;
    while (pThisCar)
    {
        pNextCar = pThisCar->pLinkedToBackward;
        CWorld::Remove(pThisCar);
        delete pThisCar;
        pThisCar = pNextCar;
    }
}

void CTrain::RemoveAllTrains()
{
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    Int32 i;
    CVehicle *pVeh;

    i = VehiclePool.GetSize();
    while (i--)
    {
        pVeh = VehiclePool.GetSlot(i);
        if (pVeh && pVeh->GetBaseVehicleType() == VEHICLE_TYPE_TRAIN)
        {
            bool bPartOfPlayerTrain = false;
            CTrain *pTrain;

            for (pTrain = (CTrain *)pVeh; pTrain; pTrain = pTrain->pLinkedToForward)
                if (pTrain == FindPlayerVehicle(-1, false))
                    bPartOfPlayerTrain = true;
            for (pTrain = (CTrain *)pVeh; pTrain; pTrain = pTrain->pLinkedToBackward)
                if (pTrain == FindPlayerVehicle(-1, false))
                    bPartOfPlayerTrain = true;

            if (!bPartOfPlayerTrain)
            {
                CWorld::Remove(pVeh);
                delete pVeh;
            }
        }
    }
}

void CTrain::ReleaseMissionTrains()
{
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    Int32 i;
    CVehicle *pVeh;
    CTrain *pTrain;

    i = VehiclePool.GetSize();
    while (i--)
    {
        pVeh = VehiclePool.GetSlot(i);
        if (pVeh && pVeh->GetBaseVehicleType() == VEHICLE_TYPE_TRAIN)
        {
            pTrain = (CTrain *)pVeh;
            if (pTrain != FindPlayerVehicle(-1, false))
                pTrain->m_nTrainFlags.bMissionTrain = false;
        }
    }
}

void CTrain::ReleaseOneMissionTrain(CTrain *pEngine)
{
    if (pEngine == NULL)
        return;

    while (pEngine)
    {
        pEngine->m_nTrainFlags.bMissionTrain = false;
        pEngine = pEngine->pLinkedToBackward;
    }
}

void CTrain::SetTrainSpeed(CTrain *pTrain, float NewSpeed)
{
    pTrain->LinearSpeed = NewSpeed / 50.0f;
    if (!pTrain->m_nTrainFlags.bDirection)
        pTrain->LinearSpeed = -pTrain->LinearSpeed;
}

void CTrain::SetTrainCruiseSpeed(CTrain *pTrain, float NewSpeed)
{
    pTrain->AutoPilot.CruiseSpeed = (UInt8)NewSpeed;
}

CTrain *CTrain::FindCaboose(CTrain *pEngine)
{
    CTrain *pTrain = pEngine;

    while (pTrain->pLinkedToBackward)
        pTrain = pTrain->pLinkedToBackward;
    return pTrain;
}

CTrain *CTrain::FindEngine(CTrain *pEngine)
{
    CTrain *pTrain = pEngine;

    while (pTrain->pLinkedToForward)
        pTrain = pTrain->pLinkedToForward;
    return pTrain;
}

CTrain *CTrain::FindCarriage(CTrain *pEngine, UInt8 CarriageNumber)
{
    CTrain *pTrain = pEngine;
    UInt8 CurrentCarriageNumber = 0;

    while (CurrentCarriageNumber < CarriageNumber)
    {
        pTrain = pTrain->pLinkedToBackward;
        if (pTrain == NULL)
            return NULL;
        CurrentCarriageNumber++;
    }
    return pTrain;
}

bool CTrain::IsRoomForPedToLeaveCar(uint32 nDoor, CVector *pvecCarJackOffset)
{
    return true;
}

CTrain *CTrain::FindNearestTrain(CVector Coors, bool bOnlyEngine)
{
    float NearestDist = 10000000.0f;
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    Int32 i;
    CVehicle *pResult = NULL;
    CVehicle *pVeh;

    i = VehiclePool.GetSize();
    while (i--)
    {
        pVeh = VehiclePool.GetSlot(i);
        if (pVeh && pVeh->GetBaseVehicleType() == VEHICLE_TYPE_TRAIN)
        {
            float Dist = (pVeh->GetPosition() - Coors).Magnitude2D();
            if (Dist < NearestDist && (!bOnlyEngine || ((CTrain *)pVeh)->m_nTrainFlags.bEngine))
            {
                NearestDist = Dist;
                pResult = pVeh;
            }
        }
    }
    return (CTrain *)pResult;
}

void CTrain::SetNewTrainPosition(CTrain *pEngine, CVector NewCoors)
{
    pEngine->SetPosition(NewCoors);
    pEngine->FindPositionOnTrackFromCoors();
}

void CTrain::Teleport(CVector NewCoors, Bool8 bClearOrientation)
{
    CWorld::Remove(this);

    SetPosition(NewCoors);
    if (bClearOrientation)
        SetOrientation(0.0f, 0.0f, 0.0f);

    SetMoveSpeed(0.0f, 0.0f, 0.0f);
    m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);

    CWorld::Add(this);
}

bool CTrain::FindSideStationIsOn()
{
    return m_nTrainFlags.bDirection;
}

bool CTrain::IsNextStationAllowed(CTrain *pTrain)
{
    float PosOnTrack;
    Int32 Station;
    CTrain *pEngine;

    pEngine = FindEngine(pTrain);
    PosOnTrack = pEngine->PositionOnTrack;
    FindNextStationPositionInDirection(pEngine->m_nTrainFlags.bDirection, PosOnTrack, &PosOnTrack, &Station);
    float Level = CTheZones::GetLevelFromPosition(&aStationCoors[Station]);
    if (CStats::GetStatValue(181) + 1.0f >= Level)
        return true;
    return false;
}

void CTrain::SkipToNextAllowedStation(CTrain *pTrain)
{
    float PosOnTrack;
    CTrain *pEngine;
    Int32 Station;

    pEngine = FindEngine(pTrain);
    PosOnTrack = pEngine->PositionOnTrack;
    while (true)
    {
        FindNextStationPositionInDirection(pEngine->m_nTrainFlags.bDirection, PosOnTrack, &PosOnTrack, &Station);
        float Level = CTheZones::GetLevelFromPosition(&aStationCoors[Station]);
        if (CStats::GetStatValue(181) + 1.0f >= Level)
            break;
    }

    pEngine->PositionOnTrack = PosOnTrack;
    if (pEngine->m_nTrainFlags.bDirection)
    {
        pEngine->PositionOnTrack -= 20.0f;
        pEngine->LinearSpeed = 0.1f;
    }
    else
    {
        pEngine->PositionOnTrack += 20.0f;
        pEngine->LinearSpeed = -0.1f;
    }

    CStreaming::LoadScene(aStationCoors[Station]);
    CStreaming::LoadAllRequestedModels(false);
    {
        float Distance = (aStationCoors[Station] - pEngine->GetPosition()).Magnitude2D();
        CGameLogic::PassTime((UInt32)(Distance / 20.0f + 23.0f));
    }
}

void CTrain::FindNextStationPositionInDirection(bool bDir, float PosOnTrack, float *pResultPosOnTrack, Int32 *pStation)
{
    Int32 Station;

    for (Station = 0; Station < 6; Station++)
    {
        if (StationDist[Station] > PosOnTrack)
            break;
    }
    if (Station >= 6)
        Station = 0;

    if (!bDir)
    {
        Station--;
        if (Station < 0)
            Station += 6;
    }

    if (CMaths::Abs(PosOnTrack - StationDist[Station]) < 100.0f)
    {
        if (bDir)
            Station++;
        else
            Station--;
        if (Station < 0)
            Station += 6;
        if (Station >= 6)
            Station = 0;
    }

    *pStation = Station;
    *pResultPosOnTrack = StationDist[Station];
}


void CTrain::FindPositionOnTrackFromCoors()
{
    Int32 TrackNode, OtherTrackNode;
    CVector Coors1, Coors2, TrainCoors, PointOnLine;
    float Length, DistAlongSegment;

    for (TrackNode = 0; TrackNode < NumTrackNodes[TrainType]; TrackNode++)
    {
        OtherTrackNode = (TrackNode + 1) % NumTrackNodes[TrainType];
        Coors1.x = pTrackNodes[TrainType][TrackNode].GetCoorsX();
        Coors1.y = pTrackNodes[TrainType][TrackNode].GetCoorsY();
        Coors1.z = 0.0f;
        Coors2.x = pTrackNodes[TrainType][OtherTrackNode].GetCoorsX();
        Coors2.y = pTrackNodes[TrainType][OtherTrackNode].GetCoorsY();
        Coors2.z = 0.0f;
        TrainCoors = GetPosition();
        TrainCoors.z = 0.0f;

        Length = (Coors1 - Coors2).Magnitude();
        DistAlongSegment = DotProduct(TrainCoors - Coors1, Coors2 - Coors1) / (Length * Length);
        if (DistAlongSegment > 0.001f && DistAlongSegment < 1.001f)
        {
            PointOnLine = Coors1 + (Coors2 - Coors1) * DistAlongSegment;
            if ((PointOnLine - TrainCoors).Magnitude() < 3.0f)
            {
                PositionOnTrack = pTrackNodes[TrainType][TrackNode].GetLengthFromStart() +
                                  (pTrackNodes[TrainType][OtherTrackNode].GetLengthFromStart() -
                                   pTrackNodes[TrainType][TrackNode].GetLengthFromStart()) *
                                      DistAlongSegment;
                float WagonLength = CModelInfo::GetColModel(GetModelIndex()).GetBoundBox().m_vecMax.y -
                                    CModelInfo::GetColModel(GetModelIndex()).GetBoundBox().m_vecMin.y;
                PositionOnTrack += WagonLength * -0.5f;
                if (PositionOnTrack < 0.0f)
                    PositionOnTrack += TotalLengthOfTrack[TrainType];

                LinearSpeed = m_vecMoveSpeed.Magnitude();
                bool bDir = (DotProduct(m_vecMoveSpeed, Coors2 - Coors1) > 0.0f);
                // FAKEMATCH (#851): Android has `==`, which gives `cmp dl, al` where the original has `xor dl, al`
                if (!(m_nTrainFlags.bDirection ^ bDir))
                    LinearSpeed = -LinearSpeed;
                return;
            }

            float light1 =
                CColTriangle::CalculateLighting(pTrackNodes[TrainType][TrackNode].GetLightingFromCollision(), 0.5f);
            float light2 = CColTriangle::CalculateLighting(
                pTrackNodes[TrainType][OtherTrackNode].GetLightingFromCollision(), 0.5f);
            m_lightingFromCollision = light1 + (light2 - light1) * DistAlongSegment;
        }
    }
}

void CTrain::ReadAndInterpretTrackFile(char *pFileName, CTrainNode **ppTrackNodes, Int32 *pNumTrackNodes,
                                       float *pTotalLengthOfTrack, Int32 TrackType)
{
    Int32 nFileSize;
    Int32 Node, NumStations;
    float RunningLength, Length;
    Int32 C;
    int32 pos, fpos;
    bool bFreshFile, bProcessed;
    UInt8 *pFileBuffer;

    bFreshFile = false;
    bProcessed = false;
    NumStations = 0;
    if (*ppTrackNodes == NULL)
    {
        bFreshFile = true;
        pFileBuffer = new UInt8[46384];
        CFileMgr::LoadFile(pFileName, pFileBuffer, 46384, "rb");

        fpos = 0;
        pos = 0;
        while (pFileBuffer[fpos] != '\n')
            gString[pos++] = pFileBuffer[fpos++];
        gString[pos] = 0;
        fpos++;

        if (!strcmp("processed", gString))
        {
            pos = 0;
            while (pFileBuffer[fpos] != '\n')
                gString[pos++] = pFileBuffer[fpos++];
            gString[pos] = 0;
            fpos++;
        }

        sscanf(gString, "%d", pNumTrackNodes);
        *ppTrackNodes = new CTrainNode[*pNumTrackNodes];

        for (Node = 0; Node < *pNumTrackNodes; Node++)
        {
            pos = 0;
            while (pFileBuffer[fpos] != '\n')
                gString[pos++] = pFileBuffer[fpos++];
            fpos++;

            float X, Y, Z;
            Int32 Station;
            sscanf(gString, "%f %f %f %d", &X, &Y, &Z, &Station);
            (*ppTrackNodes)[Node].SetCoorsX(X);
            (*ppTrackNodes)[Node].SetCoorsY(Y);
            (*ppTrackNodes)[Node].SetCoorsZ(Z);
            if (TrackType == 0 && Station)
            {
                aStationCoors[NumStations++] = CVector(X, Y, Z);
            }
        }
        delete[] pFileBuffer;
    }

    RunningLength = 0.0f;
    for (C = 0; C < *pNumTrackNodes; C++)
    {
        (*ppTrackNodes)[C].SetLengthFromStart(RunningLength);
        Length =
            CMaths::Sqrt(((*ppTrackNodes)[C].GetCoorsX() - (*ppTrackNodes)[(C + 1) % *pNumTrackNodes].GetCoorsX()) *
                             ((*ppTrackNodes)[C].GetCoorsX() - (*ppTrackNodes)[(C + 1) % *pNumTrackNodes].GetCoorsX()) +
                         ((*ppTrackNodes)[C].GetCoorsY() - (*ppTrackNodes)[(C + 1) % *pNumTrackNodes].GetCoorsY()) *
                             ((*ppTrackNodes)[C].GetCoorsY() - (*ppTrackNodes)[(C + 1) % *pNumTrackNodes].GetCoorsY()));
        RunningLength += Length;
    }
    *pTotalLengthOfTrack = RunningLength;
}

