#include "Automobile.h"
#include "Heli.h"
#include "Planes.h"
#include "handlingMgr.h"
#include "../Control/cheat.h"
#include "../Core/Crime.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Effects/fxSystem.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ClumpModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PlayerPed.h"
#include <rpmatfx.h>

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
