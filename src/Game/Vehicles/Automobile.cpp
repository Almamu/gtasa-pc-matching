#include "Automobile.h"
#include "Heli.h"
#include "Planes.h"
#include "handlingMgr.h"
#include "../Collision/ColData.h"
#include "../Collision/ColLine.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColSphere.h"
#include "../Control/carctrl.h"
#include "../Control/cheat.h"
#include "../Control/darkel.h"
#include "../Core/Camera.h"
#include "../Core/Crime.h"
#include "../Core/Fire.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Effects/fx.h"
#include "../Effects/fxSystem.h"
#include "../Effects/fxUtils.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ClumpModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PlayerPed.h"
#include "../RwStuff/MemoryMgr.h"
#include "../RwStuff/VisibilityPlugins.h"
#include "../RwStuff/handy.h"
#include "../Weapons/explosion.h"
#include <rpmatfx.h>

#define VEHICLE_ATOMIC_PIPE_NO_EXTRA_PASSES 16384

static const float GAME_AIR_RESISTANCE_MASS = 1000.0f;

Bool8 CAutomobile::m_sAllTaxiLights;
static RwTexture *pOldMatTexture;

float CAutomobile::GetRearHeightAboveRoad() const
{
    return m_fRearHeightAboveRoad;
}

RwObject *GetCurrentAtomicObjectCB(RwObject *pObject, void *data)
{
    if (RpAtomicGetFlags(pObject) & rpATOMICRENDER)
        *(RpAtomic **)data = (RpAtomic *)pObject;

    return pObject;
}

void CAutomobile::SetupModelNodes()
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());

    for (int32 i = 0; i < 25; i++)
        m_aCarNodes[i] = NULL;
    CClumpModelInfo::FillFrameArray((RpClump *)m_pRwObject, m_aCarNodes);
}

void CAutomobile::GetComponentWorldPosition(int32 component, CVector &posn)
{
    RwMatrix *pMatrix;
    if (m_aCarNodes[component])
    {
        pMatrix = RwFrameGetLTM(m_aCarNodes[component]);
        posn = pMatrix->pos;
    }
}

bool CAutomobile::IsComponentPresent(int32 component) const
{
    return m_aCarNodes[component];
}

float CAutomobile::GetDooorAngleOpenRatio(const eDoors DoorId) const
{
    return Door[DoorId].GetAngleOpenRatio();
}

bool CAutomobile::IsDoorReady(eDoors DoorID) const
{
    if (Door[DoorID].IsClosed() || IsDoorMissing(DoorID))
    {
        return true;
    }
    return false;
}

bool CAutomobile::IsDoorFullyOpen(eDoors DoorID) const
{
    if (Door[DoorID].IsFullyOpen() || IsDoorMissing(DoorID))
    {
        return true;
    }
    return false;
}

bool CAutomobile::IsDoorClosed(eDoors DoorID) const
{
    return Door[DoorID].IsClosed() ? true : false;
}

bool CAutomobile::IsDoorMissing(eDoors DoorID) const
{
    uint8 Status = Damage.GetDoorStatus(DoorID);
    if (Status == DT_DOOR_MISSING)
    {
        return true;
    }
    return false;
}

bool CAutomobile::IsOpenTopCar() const
{
    if (GetModelIndex() == 480 && m_comp1 != 0 && m_comp2 != 0)
    {
        return true;
    }
    if (GetModelIndex() == 439 && m_comp1 != 0 && m_comp2 != 0)
    {
        return true;
    }
    return false;
}

void CAutomobile::TellHeliToGoToCoors(float TargetX, float TargetY, float TargetZ, float MinHeightAboveTerrain,
                                      float LowestFlightHeight)
{
    AutoPilot.Mission = 20;  // MISSION_HELI_FLYTOCOORS
    AutoPilot.TargetCoors.x = TargetX;
    AutoPilot.TargetCoors.y = TargetY;
    AutoPilot.TargetCoors.z = TargetZ;
    AutoPilot.CruiseSpeed = 100;
    ((CHeli *)this)->m_MinHeightAboveTerrain = MinHeightAboveTerrain;
    ((CHeli *)this)->m_LowestFlightHeight = LowestFlightHeight;
    SetStatus(STATUS_PHYSICS);

    if (ZRot == 0.0f)
    {
        ZRot = CGeneral::GetATanOfXY(GetMatrix().GetForward().x, GetMatrix().GetForward().y) + PI;
        while (ZRot > TWOPI)
            ZRot -= TWOPI;
    }
}

void CAutomobile::SetHeliOrientation(float Orientation)
{
    HeliRequestedOrientation = Orientation;
}

void CAutomobile::ClearHeliOrientation()
{
    HeliRequestedOrientation = -1.0f;
}

void CAutomobile::TellPlaneToGoToCoors(float TargetX, float TargetY, float TargetZ, float MinHeightAboveTerrain,
                                       float LowestFlightHeight)
{
    AutoPilot.Mission = 22;  // MISSION_PLANE_FLYTOCOORS
    AutoPilot.TargetCoors.x = TargetX;
    AutoPilot.TargetCoors.y = TargetY;
    AutoPilot.TargetCoors.z = TargetZ;
    AutoPilot.CruiseSpeed = 0;
    ((CPlane *)this)->m_MinHeightAboveTerrain = MinHeightAboveTerrain;
    ((CPlane *)this)->m_LowestFlightHeight = CMaths::Max(LowestFlightHeight, TargetZ);
    SetStatus(STATUS_PHYSICS);

    if (ZRot == 0.0f)
    {
        ZRot = CGeneral::GetATanOfXY(GetMatrix().GetForward().x, GetMatrix().GetForward().y);
    }

    m_nVehicleFlags.bEngineOn = true;
}

void CAutomobile::HideAllComps()
{
}

void CAutomobile::ShowAllComps()
{
}

RpMaterial *DisableMatFx(RpMaterial *pMaterial, void *data)
{
    RpMatFXMaterialSetEffects(pMaterial, rpMATFXEFFECTNULL);
    return pMaterial;
}

void CAutomobile::ReduceHornCounter()
{
    if (m_cHorn > 0)
    {
        m_cHorn--;
    }
}

void CAutomobile::ProcessControlCollisionCheck(bool bDoMovement)
{
    CMatrix matOld(GetMatrix());

    SetIsStuck(false);

    SkipPhysics();

    m_fTrueDistanceTravelled = 0.0f;
    m_nPhysicalFlags.bSkipLineCol = false;
    m_nPhysicalFlags.bHalfSpeedCollision = false;

    for (int i = 0; i < 4; i++)
        m_aWheelRatios[i] = BILLS_EXTENSION_LIMIT;

    if (bDoMovement)
    {
        ApplyMoveSpeed();
        ApplyTurnSpeed();

        uint16 nCounter = 0;
        while (CheckCollision() && nCounter++ < 5)
        {
            GetMatrix() = matOld;
            ApplyMoveSpeed();
            ApplyTurnSpeed();
        }
    }
    else
    {
        bool bUsesCollision = GetUsesCollision();
        SetUsesCollision(false);
        CheckCollision();
        SetUsesCollision(bUsesCollision);
    }

    SetIsInSafePosition(true);
    SetIsStuck(false);
}

void CAutomobile::ResetSuspension()
{
    for (int32 i = 0; i < 4; i++)
    {
        m_aWheelRatios[i] = 1.0f;
        m_aWheelCounts[i] = 0.0f;
        m_aWheelPitchAngles[i] = 0.0f;
        m_aWheelState[i] = WS_ROLLING;
    }
}

void CAutomobile::CustomCarPlate_BeforeRenderingStart(CVehicleModelInfo *pModelInfo)
{
    if (pModelInfo->GetCustomPlateMaterial())
    {
        RpMaterial *pMaterial = pModelInfo->GetCustomPlateMaterial();
        pOldMatTexture = RpMaterialGetTexture(pMaterial);
        RwTextureAddRef(pOldMatTexture);
        RpMaterialSetTexture(pMaterial, pCustomPlateTexture);
    }
}

void CAutomobile::CustomCarPlate_AfterRenderingStop(CVehicleModelInfo *pModelInfo)
{
    if (pModelInfo->GetCustomPlateMaterial())
    {
        RpMaterial *pMaterial = pModelInfo->GetCustomPlateMaterial();
        RpMaterialSetTexture(pMaterial, pOldMatTexture);
        RwTextureDestroy(pOldMatTexture);
        pOldMatTexture = NULL;
    }
}

Bool8 CAutomobile::GetAllWheelsOffGround() const
{
    return m_nDriveWheelsOnGround == 0;
}

void CAutomobile::DebugCode()
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(m_nModelIndex);

    if ((FindPlayerVehicle(-1, false) == this && CWorld::Players[CWorld::PlayerInFocus].pRemoteVehicle == NULL) ||
        CWorld::Players[CWorld::PlayerInFocus].pRemoteVehicle == this)
    {
        int32 nHandlingIndex = pModelInfo->GetHandlingId();

        tHandlingData *pHandling = mod_HandlingManager.GetPointer(nHandlingIndex);

        m_fMass = pHandling->fMass;
        m_fTurnMass = pHandling->fTurnMass;
        m_fBuoyancyConstant = pHandling->fBuoyancyConstant;

        if (pHandling->fDragCoeff > 0.01f)
        {
            m_fAirResistance = pHandling->fDragCoeff / GAME_AIR_RESISTANCE_MASS * 0.5f;
        }
        else
        {
            m_fAirResistance = pHandling->fDragCoeff;
        }
    }
}

void CAutomobile::RemoveRefsToVehicle(CEntity *pEntity)
{
    for (int32 i = 0; i < 4; i++)
    {
        if (m_aGroundPhysicalPtrs[i] == pEntity)
        {
            m_aGroundPhysicalPtrs[i] = NULL;
        }
    }
}

void CAutomobile::FixTyre(eWheels tyre)
{
    Damage.SetWheelStatus(tyre, DT_WHEEL_INTACT);
}

void CAutomobile::FixDoor(int32 index, eDoors iDoor)
{
    if (pHandling->bNoDoors)
    {
        return;
    }

    Door[iDoor].Open(0.0f);
    Damage.SetDoorStatus(iDoor, DT_DOOR_INTACT);

    if (m_aCarNodes[index])
    {
        SetComponentVisibility(m_aCarNodes[index], 1);

        CMatrix matrix(RwFrameGetMatrix(m_aCarNodes[index]), false);
        matrix.SetTranslate(matrix.GetTranslate());
        matrix.UpdateRW();
    }
}

void CAutomobile::FixPanel(int32 index, ePanels iPanel)
{
    Damage.SetPanelStatus(iPanel, DT_PANEL_INTACT);

    // 4, one past the 3 panels: that the next member's bytes get tested is the original's own
    for (int i = 0; i < 4; i++)
    {
        if (BouncingPanels[i].m_nComponentIndex == index)
        {
            BouncingPanels[i].m_nComponentIndex = -1;
        }
    }

    if (m_aCarNodes[index])
    {
        SetComponentVisibility(m_aCarNodes[index], 1);

        CMatrix matrix(RwFrameGetMatrix(m_aCarNodes[index]), false);
        matrix.SetTranslate(matrix.GetTranslate());
        matrix.UpdateRW();
    }
}

void CAutomobile::SetTaxiLight(bool State)
{
    m_nAutomobileFlags.bTaxiLight = State;
}

void CAutomobile::SetAllTaxiLights(bool State)
{
    m_sAllTaxiLights = State;
}

void CAutomobile::PlayCarHorn()
{
    UInt32 r;

    if (IsAlarmActivated())
    {
        return;
    }

    if (m_cHorn != 0)
    {
        return;
    }

    if (m_NoHornCount > 0)
    {
        m_NoHornCount--;
        return;
    }

    m_NoHornCount = (CGeneral::GetRandomNumber() & 127) + 150;

    r = m_NoHornCount & 7;

    if (r < 2)
    {
        m_cHorn = 45;
    }
    else if (r < 4)
    {
        if (pDriver && AutoPilot.SlowingDownForCar)
        {
            pDriver->Say(22, 0, 1.0f, false, false, false);
        }
        m_cHorn = 45;
    }
    else
    {
        if (pDriver)
        {
            pDriver->Say(22, 0, 1.0f, false, false, false);
        }
    }
}

bool CAutomobile::IsRoomForPedToLeaveCar(uint32 nDoor, CVector *pvecCarJackOffset)
{
    return true;
}

void CAutomobile::StopNitroEffect()
{
    if (m_pFxSysNitro1)
    {
        m_pFxSysNitro1->Kill();
        m_pFxSysNitro1 = NULL;
    }
    if (m_pFxSysNitro2)
    {
        m_pFxSysNitro2->Kill();
        m_pFxSysNitro2 = NULL;
    }
}

void CAutomobile::PopBootUsingPhysics()
{
    switch (Damage.GetDoorStatus(BOOT))
    {
    case DT_DOOR_INTACT:
        Damage.SetDoorStatus(BOOT, DT_DOOR_SWINGING_FREE);
    case DT_DOOR_BASHED:
        Damage.SetDoorStatus(BOOT, DT_DOOR_BASHED_AND_SWINGING_FREE);
        break;
    }

    Door[BOOT].m_fAngVel = -2.0f;
}

void CAutomobile::CloseAllDoors()
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());

    if (!IsDoorMissing(FRONT_LEFT_DOOR))
        OpenDoor(NULL, CAR_DOOR_LF, FRONT_LEFT_DOOR, 0.0f, true);

    if (pModelInfo->GetNumberOfDoors() > 1)
    {
        if (!IsDoorMissing(FRONT_RIGHT_DOOR))
            OpenDoor(NULL, CAR_DOOR_RF, FRONT_RIGHT_DOOR, 0.0f, true);

        if (pModelInfo->GetNumberOfDoors() > 2)
        {
            if (!IsDoorMissing(REAR_LEFT_DOOR))
                OpenDoor(NULL, CAR_DOOR_LR, REAR_LEFT_DOOR, 0.0f, true);

            if (!IsDoorMissing(REAR_RIGHT_DOOR))
                OpenDoor(NULL, CAR_DOOR_RR, REAR_RIGHT_DOOR, 0.0f, true);
        }
    }
}

CAutomobile::~CAutomobile()
{
    if (m_fxSysEngFire)
    {
        m_fxSysEngFire->Kill();
        m_fxSysEngFire = NULL;
    }

    StopNitroEffect();

    m_VehicleAudioEntity.Terminate();
}

void CAutomobile::SetModelIndex(uint32 index)
{
    CVehicle::SetModelIndex(index);
    SetupModelNodes();
}

#ifdef NONMATCHING
// keeps 0.0f on the stack through the switch and loads another one for CAR_WINDSCREEN; ours folds the two
float CAutomobile::GetDooorAngleOpenRatio(uint32 iDoorIndex) const
{
    float fRatio = 0.0f;
    switch (iDoorIndex)
    {
    case CAR_DOOR_LF:
        return GetDooorAngleOpenRatio(FRONT_LEFT_DOOR);
    case CAR_DOOR_RF:
        return GetDooorAngleOpenRatio(FRONT_RIGHT_DOOR);
    case CAR_DOOR_LR:
        return GetDooorAngleOpenRatio(REAR_LEFT_DOOR);
    case CAR_DOOR_RR:
        return GetDooorAngleOpenRatio(REAR_RIGHT_DOOR);
    case CAR_WINDSCREEN:
        return 0.0f;
    }
    return fRatio;
}
#endif

bool CAutomobile::IsDoorReady(uint32 iDoorIndex) const
{
    bool bResult = false;
    switch (iDoorIndex)
    {
    case CAR_DOOR_LF:
        return IsDoorReady(FRONT_LEFT_DOOR);
    case CAR_DOOR_RF:
        return IsDoorReady(FRONT_RIGHT_DOOR);
    case CAR_DOOR_LR:
        return IsDoorReady(REAR_LEFT_DOOR);
    case CAR_DOOR_RR:
        return IsDoorReady(REAR_RIGHT_DOOR);
    case CAR_WINDSCREEN:
        bResult = true;
        break;
    }
    return bResult;
}

#ifdef NONMATCHING
// sets al to false ahead of the switch and again for CAR_WINDSCREEN; ours folds the two, whichever of a
// bool result, `return false` or the base class's call it says
bool CAutomobile::IsDoorFullyOpen(uint32 iDoorIndex) const
{
    bool bResult = false;
    switch (iDoorIndex)
    {
    case CAR_DOOR_LF:
        return IsDoorFullyOpen(FRONT_LEFT_DOOR);
    case CAR_DOOR_RF:
        return IsDoorFullyOpen(FRONT_RIGHT_DOOR);
    case CAR_DOOR_LR:
        return IsDoorFullyOpen(REAR_LEFT_DOOR);
    case CAR_DOOR_RR:
        return IsDoorFullyOpen(REAR_RIGHT_DOOR);
    case CAR_WINDSCREEN:
        return false;
    }
    return bResult;
}
#endif

#ifdef NONMATCHING
// as IsDoorFullyOpen(uint32)
bool CAutomobile::IsDoorClosed(uint32 iDoorIndex) const
{
    bool bResult = false;
    switch (iDoorIndex)
    {
    case CAR_DOOR_LF:
        return IsDoorClosed(FRONT_LEFT_DOOR);
    case CAR_DOOR_RF:
        return IsDoorClosed(FRONT_RIGHT_DOOR);
    case CAR_DOOR_LR:
        return IsDoorClosed(REAR_LEFT_DOOR);
    case CAR_DOOR_RR:
        return IsDoorClosed(REAR_RIGHT_DOOR);
    case CAR_WINDSCREEN:
        return false;
    }
    return bResult;
}
#endif

bool CAutomobile::IsDoorMissing(uint32 iDoorIndex) const
{
    bool bResult = false;
    switch (iDoorIndex)
    {
    case CAR_DOOR_LF:
        return IsDoorMissing(FRONT_LEFT_DOOR);
    case CAR_DOOR_RF:
        return IsDoorMissing(FRONT_RIGHT_DOOR);
    case CAR_DOOR_LR:
        return IsDoorMissing(REAR_LEFT_DOOR);
    case CAR_DOOR_RR:
        return IsDoorMissing(REAR_RIGHT_DOOR);
    case CAR_WINDSCREEN:
        bResult = true;
        break;
    }
    return bResult;
}

void CAutomobile::ProcessFlyingCarStuff()
{
    if (GetStatus() == STATUS_PLAYER || GetStatus() == STATUS_PLAYER_REMOTE || GetStatus() == STATUS_PHYSICS)
    {
        if (CCheat::IsCheatActive(CCheat::FLYINGCARS_CHEAT) && GetMoveSpeed().Magnitude() > 0.0f &&
            CTimer::GetTimeStep() > 0.0f)
        {
            FlyingControl(FLIGHTMODEL_PLANE, -9999.99f, -9999.99f, -9999.99f, -9999.99f);
        }
    }
}

void CAutomobile::Teleport(CVector NewCoors, Bool8 bClearOrientation)
{
    CWorld::Remove(this);

    SetPosition(NewCoors);

    if (bClearOrientation)
        SetOrientation(0.0f, 0.0f, 0.0f);

    SetMoveSpeed(0.0f, 0.0f, 0.0f);
    SetTurnSpeed(0.0f, 0.0f, 0.0f);

    ResetSuspension();
    CWorld::Add(this);
}

CPhysical *CAutomobile::RemoveBonnetInPedCollision()
{
    if (m_aCarNodes[CAR_BONNET] && (Damage.GetDoorStatus(BONNET) == DT_DOOR_SWINGING_FREE ||
                                    Damage.GetDoorStatus(BONNET) == DT_DOOR_BASHED_AND_SWINGING_FREE))
    {
        if (Door[BONNET].RetDoorAngle() > Door[BONNET].RetAngleWhenOpen() * 0.4f)
        {
            CPhysical *pBonnet = SpawnFlyingComponent(CAR_BONNET, 2);

            m_VehicleAudioEntity.AddAudioEvent(93, pBonnet);

            SetComponentVisibility(m_aCarNodes[CAR_BONNET], 0);
            Damage.SetDoorStatus(BONNET, DT_DOOR_MISSING);
            return pBonnet;
        }
    }

    return NULL;
}

void CAutomobile::PopDoor(int32 index, eDoors iDoor, bool bSpawnStuff)
{
    uint8 Status = Damage.GetDoorStatus(iDoor);

    if (Status == DT_DOOR_MISSING)
    {
        return;
    }

    if (bSpawnStuff)
    {
        // the original compares the frame index with eDoors values
        switch (index)
        {
        case BOOT:
            SpawnFlyingComponent(index, 4);
            break;
        case BONNET:
            m_VehicleAudioEntity.AddAudioEvent(93 /* AUDIO_EVENT_BONNET_FLUBBER_FLUBBER */,
                                               SpawnFlyingComponent(index, 3));
            break;
        default:
            SpawnFlyingComponent(index, 2);
            break;
        }
    }

    Damage.SetDoorStatus(iDoor, DT_DOOR_MISSING);
    SetComponentVisibility(m_aCarNodes[index], 0);
}

void CAutomobile::PopPanel(int32 index, ePanels iPanel, bool bSpawnStuff)
{
    uint8 Status = Damage.GetPanelStatus(iPanel);

    if (Status == DT_PANEL_MISSING)
    {
        return;
    }

    if (bSpawnStuff)
    {
        // the original compares the frame index with ePanels values
        if (index >= FRONT_BUMPER && index <= REAR_BUMPER)
        {
            SpawnFlyingComponent(index, 0);
        }
        else
        {
            SpawnFlyingComponent(index, 5);
        }
    }

    Damage.SetPanelStatus(iPanel, DT_PANEL_MISSING);
    SetComponentVisibility(m_aCarNodes[index], 0);
}

void CAutomobile::ScanForCrimes()
{
    CVector vecEvent;

    if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
    {
        if (FindPlayerVehicle(-1, false)->IsAlarmActivated())
        {
            CVector Dist = FindPlayerVehicle(-1, false)->GetPosition() - GetPosition();
            // FAKEMATCH (#891): Android has Dist.MagnitudeSqr(), and only this order of the squares gets the x87 stack
            if (Dist.y * Dist.y + Dist.x * Dist.x + Dist.z * Dist.z < 20.0f * 20.0f)
            {
                CWorld::Players[CWorld::PlayerInFocus].pPed->SetWantedLevelNoDrop(1);
            }
        }
    }
}

void CAutomobile::BlowUpCarsInPath()
{
    if (m_vecMoveSpeed.Magnitude() > 0.1f && m_nAutomobileFlags.bTankExplodesCars)
    {
        for (int32 i = 0; i < m_nNoOfCollisionRecords; i++)
        {
            if (m_aCollisionRecordPtrs[i])
            {
                if (m_aCollisionRecordPtrs[i]->GetIsTypeVehicle())
                {
                    if (m_aCollisionRecordPtrs[i]->GetModelIndex() != 432)  // rhino
                    {
                        if (!((CVehicle *)m_aCollisionRecordPtrs[i])->m_nPhysicalFlags.bRenderScorched)
                        {
                            if (this == FindPlayerVehicle(-1, false))
                                CCrime::ReportCrime(CRIME_CAUSE_EXPLOSION, m_aCollisionRecordPtrs[i],
                                                    FindPlayerPed(-1));

                            ((CVehicle *)m_aCollisionRecordPtrs[i])->BlowUpCar(this, false);
                        }
                    }
                }
            }
        }
    }
}

bool CAutomobile::GetTowHitchPos(CVector &vecResult, bool bGenericPosOk, CVehicle *pVeh)
{
    if (bGenericPosOk)
    {
        vecResult.x = 0.0f;
        vecResult.y = CModelInfo::GetModelInfo(GetModelIndex())->GetColModel().GetBoundBox().m_vecMax.y - 0.5f;
        vecResult.z = 0.5f - m_fHeightAboveRoad;

        vecResult = GetMatrix() * vecResult;
        return true;
    }

    return false;
}

void CAutomobile::PlayHornIfNecessary()
{
    if ((AutoPilot.SlowingDownForCar || AutoPilot.SlowingDownForPed) && !HasCarStoppedBecauseOfLight())
    {
        PlayCarHorn();
    }
}

#ifdef NONMATCHING
// the original tests nStatus through dl and then loads the time into edx; ours has nTime and the start in the other
// registers, in the four shapes tried
void CAutomobile::SetBusDoorTimer(uint32 nTime, uint8 nStatus)
{
    if (nTime < 1000)
        nTime = 1000;

    uint32 nStartTime = CTimer::GetTimeInMilliseconds();

    if (nStatus)
        nStartTime -= 500;

    m_nBusDoorStart = nStartTime;
    m_nBusDoorTimer = nStartTime + nTime;
}
#endif

CPed *CAutomobile::KnockPedOutCar(eWeaponType nHitType, uint16 nDoor, CPed *pPed)
{
    return pPed;
}

float CAutomobile::GetCarRoll()
{
    float fMag = GetMatrix().GetRight().Magnitude2D();

    if (GetMatrix().GetUp().z < 0.0f)
        fMag *= -1.0f;

    return CMaths::ATan2(GetMatrix().GetRight().z, fMag) * RADTODEG;
}

float CAutomobile::GetCarPitch()
{
    float fMag = GetMatrix().GetForward().Magnitude2D();

    if (GetMatrix().GetUp().z < 0.0f)
        fMag *= -1.0f;

    return CMaths::ATan2(GetMatrix().GetForward().z, fMag);
}

static const float KART_WHEEL_SKID_MULT = 1.5f;

float CAutomobile::FindWheelWidth(bool bRear)
{
    float fWheelWidth =
        ((CVehicleModelInfo *)CModelInfo::GetModelInfo(m_nModelIndex))->GetWheelScale(!bRear) / 0.7f * 0.25f;

    if (bRear && (hFlagsLocal & (HF_WHEEL_R_NARROW_X2 | HF_WHEEL_R_NARROW | HF_WHEEL_R_WIDE | HF_WHEEL_R_WIDE_X2)))
    {
        if (hFlagsLocal & HF_WHEEL_R_NARROW_X2)
            fWheelWidth *= 0.65f;
        else if (hFlagsLocal & HF_WHEEL_R_NARROW)
            fWheelWidth *= 0.8f;
        else if (hFlagsLocal & HF_WHEEL_R_WIDE)
            fWheelWidth *= 1.1f;
        else if (hFlagsLocal & HF_WHEEL_R_WIDE_X2)
            fWheelWidth *= 1.25f;
    }
    else if (!bRear &&
             (hFlagsLocal & (HF_WHEEL_F_NARROW_X2 | HF_WHEEL_F_NARROW | HF_WHEEL_F_WIDE | HF_WHEEL_F_WIDE_X2)))
    {
        if (hFlagsLocal & HF_WHEEL_F_NARROW_X2)
            fWheelWidth *= 0.65f;
        else if (hFlagsLocal & HF_WHEEL_F_NARROW)
            fWheelWidth *= 0.8f;
        else if (hFlagsLocal & HF_WHEEL_F_WIDE)
            fWheelWidth *= 1.1f;
        else if (hFlagsLocal & HF_WHEEL_F_WIDE_X2)
            fWheelWidth *= 1.25f;
    }

    if (m_nModelIndex == 571)  // kart
        fWheelWidth *= KART_WHEEL_SKID_MULT;

    return fWheelWidth;
}

bool8 CAutomobile::IsInAir()
{
    if (m_nPhysicalFlags.bCoorsFrozenByScript)
        return true;

    if (m_nPhysicalFlags.bIsInWater || m_aWheelRatios[0] < 1.0f || m_aWheelRatios[1] < 1.0f ||
        m_aWheelRatios[2] < 1.0f || m_aWheelRatios[3] < 1.0f ||
        (GetMoveSpeed().x == 0.0f && GetMoveSpeed().y == 0.0f && GetMoveSpeed().z == 0.0f))
        return false;

    return true;
}

void CAutomobile::BlowUpCar(CEntity *pCulprit, Bool8 bInACutscene)
{
    if (!m_nVehicleFlags.bCanBeDamaged)
    {
        return;
    }

    if (pCulprit == FindPlayerPed(-1) || pCulprit == FindPlayerVehicle(-1, false))
    {
        CWorld::Players[CWorld::PlayerInFocus].HavocCaused += 20;
        CWorld::Players[CWorld::PlayerInFocus].CurrentChaseValue += 10.0f;
        CStats::IncrementStat(125, CGeneral::GetRandomNumber() % 6000 + 4000);
    }

    if (GetModelIndex() == 488)
    {
        CWanted::bUseNewsHeliInAdditionToPolice = false;
    }

    m_vecMoveSpeed.z += 0.13f;

    SetStatus(STATUS_WRECKED);
    m_nPhysicalFlags.bRenderScorched = true;
    m_nTimeOfDeath = CTimer::GetTimeInMilliseconds();

    CVisibilityPlugins::SetClumpForAllAtomicsFlag((RpClump *)m_pRwObject, VEHICLE_ATOMIC_PIPE_NO_EXTRA_PASSES);

    Damage.FuckCarCompletely(false);

    if (m_nModelIndex != 564 && m_nModelIndex != 441)
    {
        SetBumperDamage(FRONT_BUMPER, false);
        SetBumperDamage(REAR_BUMPER, false);

        SetDoorDamage(BONNET, false);
        SetDoorDamage(BOOT, false);

        SetDoorDamage(FRONT_LEFT_DOOR, false);
        SetDoorDamage(FRONT_RIGHT_DOOR, false);
        SetDoorDamage(REAR_LEFT_DOOR, false);
        SetDoorDamage(REAR_RIGHT_DOOR, false);

        SpawnFlyingComponent(CAR_WHEEL_LF, 1);

        RpAtomic *pCurrentAtomic = NULL;

        RwFrameForAllObjects(m_aCarNodes[CAR_WHEEL_LF], GetCurrentAtomicObjectCB, &pCurrentAtomic);
        if (pCurrentAtomic)
        {
            RpAtomicSetFlags(pCurrentAtomic, 0);
        }
    }

    m_nHealth = 0.0f;
    DelayedExplosion = 0;
    BombOnBoard = 0;

    TheCamera.CamShake(0.4f, GetPosition().x, GetPosition().y, GetPosition().z);

    KillPedsInVehicle();
    KillPedsGettingInVehicle();

    m_nVehicleFlags.bEngineOn = false;
    OverrideLights = 0;
    m_nVehicleFlags.bLightsOn = false;
    m_nVehicleFlags.bSirenOrAlarm = false;
    m_nAutomobileFlags.bTaxiLight = false;

    if (m_nVehicleFlags.bIsAmbulanceOnDuty)
    {
        m_nVehicleFlags.bIsAmbulanceOnDuty = false;
        CCarCtrl::NumAmbulancesOnDuty--;
    }

    if (m_nVehicleFlags.bIsFireTruckOnDuty)
    {
        m_nVehicleFlags.bIsFireTruckOnDuty = false;
        CCarCtrl::NumFireTrucksOnDuty--;
    }

    ChangeLawEnforcerState(false);

    gFireManager.StartFire(this, pCulprit, 0.8f, true, 7000, 0);

    CDarkel::RegisterCarBlownUpByPlayer(this, 0);

    CVector vecExplosionPos = GetPosition();
    float fOffsetRange = 0.1f;
    if (GetVehicleType() == VEHICLE_TYPE_CAR || GetVehicleType() == VEHICLE_TYPE_QUADBIKE)
        fOffsetRange = 0.75f;

    vecExplosionPos += CGeneral::GetRandomNumberInRange(-fOffsetRange, fOffsetRange) *
                       GetColModel().GetBoundBoxMax().x * GetMatrix().GetRight();
    vecExplosionPos += CGeneral::GetRandomNumberInRange(-fOffsetRange, fOffsetRange) *
                       GetColModel().GetBoundBoxMax().y * GetMatrix().GetForward();
    vecExplosionPos.z -= CGeneral::GetRandomNumberInRange(0.5f, 1.5f) * GetColModel().GetBoundBoxMax().z;

    if (m_nModelIndex == 564 || m_nModelIndex == 441)
    {
        CExplosion::AddExplosion(this, pCulprit, EXP_TYPE_CAR_QUICK, vecExplosionPos, 0, true, -1.0f, bInACutscene);
    }
    else
    {
        CExplosion::AddExplosion(this, pCulprit, EXP_TYPE_CAR, vecExplosionPos, 0, true, -1.0f, bInACutscene);
    }
}

void CAutomobile::BlowUpCarCutSceneNoExtras(bool bDontShakeCam, bool bDontSpawnStuff, bool bNoExplosion,
                                            bool bMakeSound)
{
    if (!m_nVehicleFlags.bCanBeDamaged)
    {
        return;
    }

    if (GetVehicleType() == VEHICLE_TYPE_PLANE && GetStatus() != STATUS_PLAYER)
    {
        switch (AutoPilot.Mission)
        {
        case 22:  // MISSION_PLANE_FLYTOCOORS
        case 35:  // MISSION_PLANE_ATTACK_PLAYER
        case 36:  // MISSION_PLANE_FLYINDIRECTION
        case 37:  // MISSION_PLANE_FOLLOW_ENTITY
        case 59:  // MISSION_PLANE_ATTACK_PLAYER_POLICE
        case 62:  // MISSION_PLANE_DOG_FIGHT_ENTITY
        case 63:  // MISSION_PLANE_DOG_FIGHT_PLAYER
            AutoPilot.Mission = 57;  // MISSION_PLANE_CRASH_AND_BURN
            return;
        }
    }

    if (GetModelIndex() == 488)
    {
        CWanted::bUseNewsHeliInAdditionToPolice = false;
    }

    if (!bNoExplosion)
    {
        m_vecMoveSpeed.z += 0.13f;
    }

    SetStatus(STATUS_WRECKED);
    m_nPhysicalFlags.bRenderScorched = true;
    m_nTimeOfDeath = CTimer::GetTimeInMilliseconds();

    CVisibilityPlugins::SetClumpForAllAtomicsFlag((RpClump *)m_pRwObject, VEHICLE_ATOMIC_PIPE_NO_EXTRA_PASSES);

    if (bNoExplosion)
    {
        Damage.FuckCarCompletely(true);
    }
    else
    {
        Damage.FuckCarCompletely(false);
    }

    if (GetModelIndex() != 441)
    {
        SetBumperDamage(FRONT_BUMPER, bDontSpawnStuff);
        SetBumperDamage(REAR_BUMPER, bDontSpawnStuff);

        SetDoorDamage(BONNET, bDontSpawnStuff);
        SetDoorDamage(BOOT, bDontSpawnStuff);

        SetDoorDamage(FRONT_LEFT_DOOR, bDontSpawnStuff);
        SetDoorDamage(FRONT_RIGHT_DOOR, bDontSpawnStuff);
        SetDoorDamage(REAR_LEFT_DOOR, bDontSpawnStuff);
        SetDoorDamage(REAR_RIGHT_DOOR, bDontSpawnStuff);

        if (!bDontSpawnStuff)
        {
            SpawnFlyingComponent(CAR_WHEEL_LF, 1);
        }

        RpAtomic *pCurrentAtomic = NULL;

        if (!bNoExplosion)
        {
            RwFrameForAllObjects(m_aCarNodes[CAR_WHEEL_LF], GetCurrentAtomicObjectCB, &pCurrentAtomic);
            if (pCurrentAtomic)
            {
                RpAtomicSetFlags(pCurrentAtomic, 0);
            }
        }
    }

    m_nHealth = 0.0f;
    DelayedExplosion = 0;
    BombOnBoard = 0;

    if (!bDontShakeCam)
    {
        TheCamera.CamShake(0.4f, GetPosition().x, GetPosition().y, GetPosition().z);
    }

    KillPedsInVehicle();

    m_nVehicleFlags.bEngineOn = false;
    OverrideLights = 0;
    m_nVehicleFlags.bLightsOn = false;
    m_nVehicleFlags.bSirenOrAlarm = false;
    m_nAutomobileFlags.bTaxiLight = false;

    if (m_nVehicleFlags.bIsAmbulanceOnDuty)
    {
        m_nVehicleFlags.bIsAmbulanceOnDuty = false;
        CCarCtrl::NumAmbulancesOnDuty--;
    }

    if (m_nVehicleFlags.bIsFireTruckOnDuty)
    {
        m_nVehicleFlags.bIsFireTruckOnDuty = false;
        CCarCtrl::NumFireTrucksOnDuty--;
    }

    ChangeLawEnforcerState(false);

    if (!bNoExplosion)
    {
        CDarkel::RegisterCarBlownUpByPlayer(this, 0);

        gFireManager.StartFire(this, NULL, 0.8f, true, 7000, 0);
        CExplosion::AddExplosion(this, NULL, EXP_TYPE_MOLOTOV, GetPosition(), 0, bMakeSound, -1.0f, false);
    }
}

extern uint16 TOWTRUCK_HOIST_DOWN_LIMIT;
extern uint32 TOWTRUCK_HOIST_UP_LIMIT;
static const float TOWTRUCK_HOIST_SPEED_DOWN = 6.0f;
static const float TOWTRUCK_HOIST_SPEED_UP = 2.0f;
static const float TOWTRUCK_PICKUP_LIMIT_XY = 0.5f;
static const float TOWTRUCK_PICKUP_LIMIT_Z = 1.0f;

void CAutomobile::TowTruckControl()
{
    if (GetStatus() != STATUS_PLAYER)
        return;

    CPad *pPad;
    if (pDriver && pDriver->IsPlayer() && (pPad = ((CPlayerPed *)pDriver)->GetPadFromPlayer()) != NULL)
    {
        if (CMaths::Abs(pPad->GetCarGunUpDown()) > 10.0f)
        {
            uint16 nMinHeight = 0;
            if (m_pVehicleBeingTowed)
                nMinHeight = TOWTRUCK_HOIST_UP_LIMIT;

            if (pPad->GetCarGunUpDown() > 0.0f)
            {
                m_nSuspensionHydraulics =
                    MAX(nMinHeight, m_nSuspensionHydraulics - (int16)(CTimer::GetTimeStep() * (pPad->GetCarGunUpDown() *
                                                                                               TOWTRUCK_HOIST_SPEED_UP)));
            }
            else if (m_nSuspensionHydraulics < TOWTRUCK_HOIST_DOWN_LIMIT)
            {
                m_nSuspensionHydraulics =
                    MIN(TOWTRUCK_HOIST_DOWN_LIMIT,
                        m_nSuspensionHydraulics -
                            (int16)(CTimer::GetTimeStep() * (pPad->GetCarGunUpDown() * TOWTRUCK_HOIST_SPEED_DOWN)));
            }
        }

        if (m_nSuspensionHydraulics == TOWTRUCK_HOIST_DOWN_LIMIT && m_pVehicleBeingTowed == NULL)
        {
            CVector vecTowBarPos(0.0f, 0.0f, 0.0f), vecTowHitchPos(0.0f, 0.0f, 0.0f);

            if (GetTowBarPos(vecTowBarPos, false, this))
            {
                CEntity *ppResults[16];
                int16 nNum, i;
                CWorld::FindObjectsInRange(vecTowBarPos, 10.0f, true, &nNum, 16, ppResults, false, true, false, false,
                                           false);

                CVehicle *pVehicle;
                for (i = 0; i < nNum; i++)
                {
                    pVehicle = (CVehicle *)ppResults[i];
                    if (pVehicle != this && pVehicle->GetTowHitchPos(vecTowHitchPos, true, this) &&
                        !pVehicle->m_nVehicleFlags.bIsLocked)
                    {
                        CVector vecDiff = vecTowHitchPos - vecTowBarPos;
                        if (vecDiff.Magnitude2D() < TOWTRUCK_PICKUP_LIMIT_XY && CMaths::Abs(vecDiff.z) < TOWTRUCK_PICKUP_LIMIT_Z)
                        {
                            pVehicle->SetTowLink(this, false);
                            m_nSuspensionHydraulics -= 100;
                            return;
                        }
                    }
                }
            }
        }
    }
}

void CAutomobile::SetupSuspensionLines()
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
    CColModel &colModel = GetColModel();
    CCollisionData *pColData = colModel.GetCollisionData();

    bool bFirstTime = false;
    if (pColData->m_pLineArray == NULL)
    {
        if (GetModelIndex() == 432)
            pColData->m_nNoOfLines = 12;
        else
            pColData->m_nNoOfLines = 4;

        pColData->m_pLineArray = (CColLine *)CMemoryMgr::Malloc(pColData->m_nNoOfLines * sizeof(CColLine), 0);
        bFirstTime = true;
    }

    int16 i;
    for (i = 0; i < 4; i++)
    {
        CVector posn;

        pModelInfo->GetWheelPosn(i, posn, false);

        if (GetVehicleType() == VEHICLE_TYPE_QUADBIKE)
        {
            posn.x = posn.x > 0.0f ? posn.x + 0.15f : posn.x - 0.15f;
        }

        m_aWheelSuspensionHeights[i] = posn.z;

        posn.z += pHandling->fSuspensionUpperLimit;
        pColData->m_pLineArray[i].m_vecStart = posn;
        posn.z += pHandling->fSuspensionLowerLimit - pHandling->fSuspensionUpperLimit -
                  pModelInfo->GetWheelScale(i == 0 || i == 2) * 0.5f;
        pColData->m_pLineArray[i].m_vecEnd = posn;

        m_fSuspensionLength[i] = pHandling->fSuspensionUpperLimit - pHandling->fSuspensionLowerLimit;
        m_fLineLength[i] = pColData->m_pLineArray[i].m_vecStart.z - pColData->m_pLineArray[i].m_vecEnd.z;
    }

    if (GetVehicleAppearance() == APR_PLANE || GetVehicleAppearance() == APR_HELI)
    {
    }

    float fStart = pColData->m_pLineArray[0].m_vecStart.z;
    float fLength = m_fSuspensionLength[0];
    fLength *= 1.0f - 1.0f / (pHandling->fSuspensionForce * 4.0f);
    m_fHeightAboveRoad = fLength + (pModelInfo->m_wheelScale * 0.5f - fStart);
    fStart = pColData->m_pLineArray[3].m_vecStart.z;
    fLength = m_fSuspensionLength[3];
    fLength *= 1.0f - 1.0f / (pHandling->fSuspensionForce * 4.0f);
    m_fRearHeightAboveRoad = fLength + (pModelInfo->m_wheelScaleRear * 0.5f - fStart);

    for (i = 0; i < 4; i++)
        m_aWheelSuspensionHeights[i] = pModelInfo->GetWheelScale(i == 0 || i == 2) * 0.5f - m_fHeightAboveRoad;

    if (pColData->m_pLineArray[0].m_vecEnd.z < colModel.GetBoundBox().m_vecMin.z)
        colModel.GetBoundBox().m_vecMin.z = pColData->m_pLineArray[0].m_vecEnd.z;

    float fMaxDist = MAX(colModel.GetBoundBox().m_vecMin.Magnitude(), colModel.GetBoundBox().m_vecMax.Magnitude());
    if (colModel.GetBoundRadius() < fMaxDist)
        colModel.SetBoundRadius(fMaxDist);

    if (GetModelIndex() == 441)
    {
        colModel.SetBoundRadius(2.0f);
        for (i = 0; i < pColData->m_nNoOfSpheres; i++)
            pColData->m_pSphereArray[i].m_fRadius = 0.3f;
    }

    if ((pHandling->mFlags & MF_FORCE_GRND_CLEARANCE) && bFirstTime)
    {
        float MIN_CLEARANCE_ON_MODEL = 0.25f;
        if (GetModelIndex() == 571)
            MIN_CLEARANCE_ON_MODEL = 0.12f;

        float fMinPos = MIN_CLEARANCE_ON_MODEL - m_fHeightAboveRoad;
        for (int i = 0; i < pColData->m_nNoOfSpheres; i++)
        {
            if (pColData->m_pSphereArray[i].m_vecCentre.z - pColData->m_pSphereArray[i].m_fRadius < fMinPos)
            {
                if (pColData->m_pSphereArray[i].m_fRadius > 0.4f)
                    pColData->m_pSphereArray[i].m_fRadius =
                        CMaths::Max(0.4f, pColData->m_pSphereArray[i].m_vecCentre.z - fMinPos);

                pColData->m_pSphereArray[i].m_vecCentre.z = fMinPos + pColData->m_pSphereArray[i].m_fRadius;
            }
        }
    }

    if (GetModelIndex() == 432)
    {
        for (int nSide = 0; nSide < 2; nSide++)
        {
            for (int16 nLine = 0; nLine < 4; nLine++)
            {
                // FAKEMATCH (#930): Android has fMinMult first and fMaxMult = 1.0f - fMinMult; this order gets the fxch
                float fMaxMult = 1.0f - (nLine + 1) * 0.2f;
                float fMinMult = (nLine + 1) * 0.2f;
                pColData->m_pLineArray[4 + nSide * 4 + nLine].m_vecStart =
                    fMaxMult * pColData->m_pLineArray[nSide * 2].m_vecStart +
                    fMinMult * pColData->m_pLineArray[nSide * 2 + 1].m_vecStart;
                pColData->m_pLineArray[4 + nSide * 4 + nLine].m_vecEnd =
                    fMaxMult * pColData->m_pLineArray[nSide * 2].m_vecEnd +
                    fMinMult * pColData->m_pLineArray[nSide * 2 + 1].m_vecEnd;
            }
        }
    }
}

void CAutomobile::dmgDrawCarCollidingParticles(const CVector &DamagePosition, float fImpulse, eWeaponType weaponType)
{
    if (GetIsOnScreen())
    {
        int32 iImpulse = (int32)fImpulse;

        if (weaponType != WEAPONTYPE_UNARMED && weaponType != WEAPONTYPE_FLOWERS)
        {
            CVector sparkDir = m_vecMoveSpeed;
            float sparkSpeed = sparkDir.NormaliseAndMag();
            sparkSpeed *= -10.0f;
            CVector pos = DamagePosition;
            g_fx.AddSparks(pos, sparkDir, sparkSpeed, (iImpulse / 10 + 4) & 63, m_vecMoveSpeed, true, 0.3f, 1.0f);
        }

        FxPrtMult_c fxMults(0.4f, 0.4f, 0.4f, 0.6f, 0.4f, 1.0f, 0.1f);

        CVector vel(0.0f, 0.0f, 0.0f);

        CVector carToDamage = DamagePosition - GetPosition();
        CVector pos = GetPosition() + carToDamage * 0.7f;

        CVector moveVec = m_vecMoveSpeed * CTimer::GetTimeStep();
        float vehSpeed = moveVec.Magnitude();
        int32 numParticles = (int32)(vehSpeed * 4.0f);
        if (numParticles < 1)
        {
            numParticles = 1;
        }

        for (int32 i = 0; i < numParticles; i++)
        {
            g_fx.m_fxSysSmokeHuge->AddParticle(&pos, &vel, 0.0f, &fxMults, -1.0f, 1.2f, 0.6f, 0);
        }

        if (m_vecMoveSpeed.MagnitudeSqr() > 0.25f * 0.25f)
        {
            RwRGBA col = CVehicleModelInfo::ms_vehicleColourTable[m_colour1];
            col.red = m_lightingFromCollision * col.red;
            col.green = m_lightingFromCollision * col.green;
            col.blue = m_lightingFromCollision * col.blue;
            g_fx.AddDebris(pos, col, 0.06f, iImpulse / 100 + 1);
        }
    }
}

void CAutomobile::Render()
{
    DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 3000;

    UInt32 alphaTestRef = 1;
    RwRenderStateGet(rwRENDERSTATEALPHATESTFUNCTIONREF, &alphaTestRef);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void *)1);

    if (CCheat::IsCheatActive(CCheat::ONLYRENDERWHEELS_CHEAT))
    {
        RpAtomicRender((RpAtomic *)GetFirstObject(m_aCarNodes[CAR_WHEEL_RR]));
        RpAtomicRender((RpAtomic *)GetFirstObject(m_aCarNodes[CAR_WHEEL_LR]));

        RpAtomicRender((RpAtomic *)GetFirstObject(m_aCarNodes[CAR_WHEEL_RF]));
        RpAtomicRender((RpAtomic *)GetFirstObject(m_aCarNodes[CAR_WHEEL_LF]));

        if (m_aCarNodes[CAR_WHEEL_RM])
            RpAtomicRender((RpAtomic *)GetFirstObject(m_aCarNodes[CAR_WHEEL_RM]));
        if (m_aCarNodes[CAR_WHEEL_LM])
            RpAtomicRender((RpAtomic *)GetFirstObject(m_aCarNodes[CAR_WHEEL_LM]));
    }
    else
    {
        CVehicle::Render();
    }

    if (GetModelIndex() == 432)
    {
        CColModel &rhinoCol = GetColModel();
        CCollisionData *pRhinoColData = rhinoCol.GetCollisionData();

        float aLineRatios[12];
        Door[4].GetExtraWheelPositions(aLineRatios[4], aLineRatios[5], aLineRatios[6], aLineRatios[7]);
        Door[5].GetExtraWheelPositions(aLineRatios[8], aLineRatios[9], aLineRatios[10], aLineRatios[11]);

        for (int nExtraWheel = 4; nExtraWheel < 12; nExtraWheel++)
        {
            float ratio = CMaths::Max(
                0.0f, aLineRatios[nExtraWheel] - (m_fLineLength[0] - m_fSuspensionLength[0]) / m_fLineLength[0]);
            CVector vecTempWheelOffset = ratio * pRhinoColData->m_pLineArray[nExtraWheel].m_vecEnd +
                                         (1.0f - ratio) * pRhinoColData->m_pLineArray[nExtraWheel].m_vecStart;

            if (nExtraWheel < 8)
            {
                vecTempWheelOffset -= CVector(RwFrameGetMatrix(m_aCarNodes[CAR_WHEEL_LR])->pos);
                RwMatrixTranslate(RwFrameGetMatrix(m_aCarNodes[CAR_WHEEL_LR]), &vecTempWheelOffset,
                                  rwCOMBINEPOSTCONCAT);
                RwFrameUpdateObjects(m_aCarNodes[CAR_WHEEL_LR]);
                RpAtomicRender((RpAtomic *)GetFirstObject(m_aCarNodes[CAR_WHEEL_LR]));
                vecTempWheelOffset *= -1.0f;
                RwMatrixTranslate(RwFrameGetMatrix(m_aCarNodes[CAR_WHEEL_LR]), &vecTempWheelOffset,
                                  rwCOMBINEPOSTCONCAT);
            }
            else
            {
                vecTempWheelOffset -= CVector(RwFrameGetMatrix(m_aCarNodes[CAR_WHEEL_RR])->pos);
                RwMatrixTranslate(RwFrameGetMatrix(m_aCarNodes[CAR_WHEEL_RR]), &vecTempWheelOffset,
                                  rwCOMBINEPOSTCONCAT);
                RwFrameUpdateObjects(m_aCarNodes[CAR_WHEEL_RR]);
                RpAtomicRender((RpAtomic *)GetFirstObject(m_aCarNodes[CAR_WHEEL_RR]));
                vecTempWheelOffset *= -1.0f;
                RwMatrixTranslate(RwFrameGetMatrix(m_aCarNodes[CAR_WHEEL_RR]), &vecTempWheelOffset,
                                  rwCOMBINEPOSTCONCAT);
            }
        }
    }

    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void *)alphaTestRef);

    if (m_nModelIndex != 441 && m_nModelIndex != -2 && m_nModelIndex != 432 && !m_nVehicleFlags.bIsRCVehicle &&
        GetVehicleAppearance() != APR_HELI)
    {
        if (m_bLightOnFR)
        {
            DoHeadLightBeam(0, GetMatrix(), true);
        }

        if (m_bLightOnFL)
        {
            DoHeadLightBeam(0, GetMatrix(), false);
        }
    }
}

#ifdef NONMATCHING
// exact up to the rear wheels' second test: the original keeps HeightFound on the x87 stack there and stores RearPoint.z
// from it, where ours copies it through memory as for the front wheels. A separate local for the rear doesn't change it
void CAutomobile::PlaceOnRoadProperly()
{
    CVector FrontPoint, RearPoint;
    CVector VecAlongLength, ResultCoors;
    CColPoint TestColPoint;
    CEntity *TestEntity;
    CVector Up;
    bool bHeightFound;
    float HeightFound;
    CColModel &colModel = GetColModel();
    CCollisionData *pColData = colModel.GetCollisionData();

    float CarLengthFront = pColData->m_pLineArray[0].m_vecStart.y;
    float CarLengthRear = -pColData->m_pLineArray[3].m_vecStart.y;

    // front wheels
    VecAlongLength = GetMatrix().GetForward();

    RearPoint.x = GetPosition().x - CarLengthRear * VecAlongLength.x;
    RearPoint.y = GetPosition().y - CarLengthRear * VecAlongLength.y;

    FrontPoint.x = GetPosition().x + CarLengthFront * VecAlongLength.x;
    FrontPoint.y = GetPosition().y + CarLengthFront * VecAlongLength.y;

    FrontPoint.z = GetPosition().z;

    bHeightFound = false;
    if (CWorld::ProcessVerticalLine(FrontPoint, FrontPoint.z + 5.0f, TestColPoint, TestEntity, true, false, false,
                                    false, false, false, NULL))
    {
        bHeightFound = true;
        HeightFound = TestColPoint.GetPosition().z;
        pEntityWeAreOnForVisibilityCheck = TestEntity;

        m_nFlags.bTunnel = TestEntity->m_nFlags.bTunnel;
        m_nFlags.bTunnelTransition = TestEntity->m_nFlags.bTunnelTransition;
    }
    if (CWorld::ProcessVerticalLine(FrontPoint, FrontPoint.z - 5.0f, TestColPoint, TestEntity, true, false, false,
                                    false, false, false, NULL))
    {
        if (!bHeightFound ||
            CMaths::Abs(FrontPoint.z - HeightFound) > CMaths::Abs(FrontPoint.z - TestColPoint.GetPosition().z))
        {
            HeightFound = TestColPoint.GetPosition().z;
            pEntityWeAreOnForVisibilityCheck = TestEntity;

            m_nFlags.bTunnel = TestEntity->m_nFlags.bTunnel;
            m_nFlags.bTunnelTransition = TestEntity->m_nFlags.bTunnelTransition;
        }
        bHeightFound = true;
    }

    if (bHeightFound)
    {
        FrontPoint.z = HeightFound;
        StoredCollPolys[0].lighting = TestColPoint.GetLightingB();
    }

    // rear wheels
    RearPoint.z = GetPosition().z;

    bHeightFound = false;
    if (CWorld::ProcessVerticalLine(RearPoint, RearPoint.z + 5.0f, TestColPoint, TestEntity, true, false, false, false,
                                    false, false, NULL))
    {
        bHeightFound = true;
        HeightFound = TestColPoint.GetPosition().z;
        pEntityWeAreOnForVisibilityCheck = TestEntity;

        m_nFlags.bTunnel = TestEntity->m_nFlags.bTunnel;
        m_nFlags.bTunnelTransition = TestEntity->m_nFlags.bTunnelTransition;
    }
    if (CWorld::ProcessVerticalLine(RearPoint, RearPoint.z - 5.0f, TestColPoint, TestEntity, true, false, false, false,
                                    false, false, NULL))
    {
        if (!bHeightFound ||
            CMaths::Abs(RearPoint.z - HeightFound) > CMaths::Abs(RearPoint.z - TestColPoint.GetPosition().z))
        {
            HeightFound = TestColPoint.GetPosition().z;
            pEntityWeAreOnForVisibilityCheck = TestEntity;

            m_nFlags.bTunnel = TestEntity->m_nFlags.bTunnel;
            m_nFlags.bTunnelTransition = TestEntity->m_nFlags.bTunnelTransition;
        }
        bHeightFound = true;
    }

    if (bHeightFound)
    {
        RearPoint.z = HeightFound;
        StoredCollPolys[1].lighting = TestColPoint.GetLightingB();
    }

    FrontPoint.z += GetHeightAboveRoad();
    RearPoint.z += GetRearHeightAboveRoad();

    // set the matrix
    GetMatrix().GetRight().x = (FrontPoint.y - RearPoint.y) / (CarLengthFront + CarLengthRear);
    GetMatrix().GetRight().y = -(FrontPoint.x - RearPoint.x) / (CarLengthFront + CarLengthRear);
    GetMatrix().GetRight().z = 0.0f;

    CVector FrontVec = FrontPoint - RearPoint;
    FrontVec.Normalise();
    GetMatrix().GetForward().x = FrontVec.x;
    GetMatrix().GetForward().y = FrontVec.y;
    GetMatrix().GetForward().z = FrontVec.z;

    Up = CrossProduct(GetMatrix().GetRight(), GetMatrix().GetForward());
    GetMatrix().GetUp().x = Up.x;
    GetMatrix().GetUp().y = Up.y;
    GetMatrix().GetUp().z = Up.z;

    ResultCoors = (FrontPoint * CarLengthRear + RearPoint * CarLengthFront) / (CarLengthFront + CarLengthRear);
    SetPosition(ResultCoors);

    if (GetVehicleType() == VEHICLE_TYPE_PLANE)
    {
        ((CPlane *)this)->m_TakeOffDirection =
            CGeneral::GetATanOfXY(GetMatrix().GetForward().x, GetMatrix().GetForward().y);
    }
}
#endif
