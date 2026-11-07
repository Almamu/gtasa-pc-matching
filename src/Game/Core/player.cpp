#include "player.h"
#include <string.h>
#include "Camera.h"
#include "Clock.h"
#include "General.h"
#include "Stats.h"
#include "Timer.h"
#include "Fire.h"
#include "Pad.h"
#include "PtrList.h"
#include "World.h"
#include "../Animation/CutsceneMgr.h"
#include "../Audio/PC/GlobalSpeechContexts.h"
#include "../Control/carctrl.h"
#include "../Control/cheat.h"
#include "../Control/darkel.h"
#include "../Control/entryexits.h"
#include "../Control/gamelogic.h"
#include "../Control/gangwars.h"
#include "../Control/remote.h"
#include "../Clothes/clothes.h"
#include "../FrontEnd/hud.h"
#include "../FrontEnd/menusystem.h"
#include "../Maths/Maths.h"
#include "../Renderer/Coronas.h"
#include "../Renderer/Draw.h"
#include "../Renderer/Sprite.h"
#include "../Objects/Object.h"
#include "../Peds/PedGeometryAnalyser.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/PlayerSkin.h"
#include "../Renderer/Streaming.h"
#include "../skeleton/skeleton.h"
#include "../Task/TaskCarUtils.h"
#include "../Text/messages.h"
#include "../Text/text.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/cranes.h"
#include "../Weapons/ProjectileInfo.h"
#include "../Weapons/explosion.h"

// Replay.cpp has no header yet
class CReplay
{
public:
    static void DisableReplays();
    static void EnableReplays();
};

CPlayerInfo::CPlayerInfo()
{
    m_pSkinTexture = NULL;
    m_bParachuteReferenced = false;
    m_nRequireParachuteTimer = 0;
}

void CPlayerInfo::Clear()
{
    pPed = NULL;
    pRemoteVehicle = NULL;
    if (pSpecCar)
    {
        pSpecCar->m_nPhysicalFlags.bUsingSpecialColModel = false;
        pSpecCar = NULL;
    }

    Score = DisplayScore = 0;
    PlayerState = PLAYERSTATE_PLAYING;
    CarDensityForCurrentZone = 0;
    RoadDensityAroundPlayer = 1.0f;
    bAfterRemoteVehicleExplosion = false;
    bCreateRemoteVehicleExplosion = false;
    bFadeAfterRemoteVehicleExplosion = false;

    bTaxiTimerScore = m_bTryingToExitCar = false;
    TaxiTimer = 0;
    vehicle_time_counter = CTimer::GetTimeInMilliseconds();

    CollectablesPickedUp = 0;
    TotalNumCollectables = 3;

    LastTimeEnergyLost = 0;
    LastTimeArmourLost = 0;
    LastTimeBigGunFired = 0;
    TimesUpsideDownInARow = TimesStuckInARow = 0;
    nCarTwoWheelCounter = 0;
    fCarTwoWheelDist = 0.0f;
    nCarLess3WheelCounter = 0;
    nBikeRearWheelCounter = 0;
    fBikeRearWheelDist = 0.0f;
    nBikeFrontWheelCounter = 0;
    fBikeFrontWheelDist = 0.0f;
    nTempBufferCounter = 0;
    nBestCarTwoWheelsTimeMs = 0;
    fBestCarTwoWheelsDistM = 0.0f;
    nBestBikeWheelieTimeMs = 0;
    fBestBikeWheelieDistM = 0.0f;
    nBestBikeStoppieTimeMs = 0;
    fBestBikeStoppieDistM = 0.0f;

    DoesNotGetTired = false;
    FastReload = false;
    FireProof = false;
    MaxHealth = MaxArmour = 100;
    bGetOutOfJailFree = false;
    bFreeHealthCare = false;
    bCanDoDriveBy = true;

    TimeOfLastCarExplosionCaused = 0;
    ExplosionMultiplier = 0;
    HavocCaused = 0;

    // the player in focus's, not this one's
    CWorld::Players[CWorld::PlayerInFocus].TimeLastEaten = 0;

    CurrentChaseValue = 0.0f;

    m_nLastBustMessageNumber = 1;
    m_nBustedAudioStatus = 0;

    CrossHair.SwitchCrossHairOff();

    m_nRequireParachuteTimer = 0;
    if (m_bParachuteReferenced)
        StreamParachuteWeapon(false);
}

bool CPlayerInfo::IsPlayerInRemoteMode()
{
    if (pRemoteVehicle)
        return true;
    if (bAfterRemoteVehicleExplosion)
        return true;
    return false;
}

// PC checks for a door to get in by here, before working out the distance, where Android does it in EvaluateCarPosition
void CPlayerInfo::FindClosestCarSectorList(CPtrList &list, CPed *pPed, float MinX, float MinY, float MaxX, float MaxY,
                                           float *pCloseness, CVehicle **ppClosestVehicle)
{
    float Distance;
    CPtrNode *pNode;

    for (pNode = list.GetHeadPtr(); pNode;)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != CWorld::GetCurrentScanCode() && pEntity->GetUsesCollision() &&
            pEntity->GetIsTypeVehicle())
        {
            pEntity->SetScanCode(CWorld::GetCurrentScanCode());

            if (pEntity->GetStatus() != STATUS_WRECKED && pEntity->GetStatus() != STATUS_TRAIN_MOVING)
            {
                if (pEntity->GetMatrix().GetUp().z > 0.3f ||
                    (pEntity->GetIsTypeVehicle() && ((CVehicle *)pEntity)->GetBaseVehicleType() == VEHICLE_TYPE_BIKE))
                {
                    CVector vecBoundCentre = pEntity->GetBoundCentre();

                    vecBoundCentre = pEntity->GetPosition();
                    vecBoundCentre.z = vecBoundCentre.z - ((CVehicle *)pEntity)->GetHeightAboveRoad() + 1.0f;

                    CVector vDiff;
                    vDiff.FromSubtract(pPed->GetPosition(), vecBoundCentre);

                    float fHeightDiff = DotProduct(vDiff, CVector(0.0f, 0.0f, 1.0f));

                    bool bIgnoreHeightCheck = false;
                    if (pEntity->GetModelIndex() == 577)
                    {
                        int iDoor = 0;
                        CVector vDoorPos;
                        if (CCarEnterExit::GetNearestCarDoor(*pPed, *(CVehicle *)pEntity, vDoorPos, iDoor))
                        {
                            fHeightDiff = CMaths::Abs(pPed->GetPosition().z - vDoorPos.z);
                            if (fHeightDiff < 1.0f)
                                bIgnoreHeightCheck = true;
                        }
                    }

                    if (bIgnoreHeightCheck || CMaths::Abs(fHeightDiff) < 2.0f ||
                        (((CVehicle *)pEntity)->GetBaseVehicleType() == VEHICLE_TYPE_BOAT &&
                         vecBoundCentre.z < pPed->GetPosition().z &&
                         vecBoundCentre.z > pPed->GetPosition().z - 4.0f) ||
                        (((CVehicle *)pEntity)->GetBaseVehicleType() == VEHICLE_TYPE_BOAT &&
                         pPed->m_pEntityStandingOn == pEntity))
                    {
                        if (((CVehicle *)pEntity)->m_nVehicleFlags.bConsideredByPlayer)
                        {
                            int iDoor = 0;
                            CVector vDoorPos;
                            if (CCarEnterExit::GetNearestCarDoor(*pPed, *(CVehicle *)pEntity, vDoorPos, iDoor))
                            {
                                CVector vDiff;
                                vDiff.FromSubtract(pPed->GetPosition(), pEntity->GetPosition());
                                vDiff.z = 0.0f;
                                Distance = vDiff.Magnitude();

                                if (Distance > 10.0f &&
                                    CPedGeometryAnalyser::LiesInsideBoundingBox(*pPed, pPed->GetPosition(), *pEntity))
                                    Distance = 10.0f;

                                if (Distance <= 10.0f)
                                {
                                    if (!CCranes::IsThisCarBeingCarriedByAnyCrane((CVehicle *)pEntity))
                                        EvaluateCarPosition(pEntity, pPed, Distance, pCloseness, ppClosestVehicle);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

// PC has no GetNearestCarDoor check here: FindClosestCarSectorList has made it
void CPlayerInfo::EvaluateCarPosition(CEntity *pEntity, CPed *pPed, float Distance, float *pCloseness,
                                      CVehicle **ppClosestVehicle)
{
    float PedOrientation, CarOrientation, AngleDiff, Closeness;

    PedOrientation = CGeneral::GetATanOfXY(pPed->m_pMat->GetForward().x, pPed->m_pMat->GetForward().y);
    CarOrientation = CGeneral::GetATanOfXY(pEntity->GetPosition().x - pPed->GetPosition().x,
                                           pEntity->GetPosition().y - pPed->GetPosition().y);
    AngleDiff = PedOrientation - CarOrientation;
    while (AngleDiff > PI)
        AngleDiff -= TWOPI;
    while (AngleDiff < -PI)
        AngleDiff += TWOPI;
    AngleDiff = ABS(AngleDiff);

    Closeness = (10.0f - Distance) * (1.0f - AngleDiff / TWOPI);

    if (Closeness >= *pCloseness)
    {
        *pCloseness = Closeness;
        *ppClosestVehicle = (CVehicle *)pEntity;
    }
}

// sub_56dbd0: Process's only callee of this shape, where Android calls FindObjectToSteal. PC looks twice as far ahead
// and around (3 where Android has 1.5, and 4.5 for the squared radius)
CObject *CPlayerInfo::FindObjectToSteal(CPed *pPed)
{
    CObject *pObject;
    CObject *pBestObject = NULL;
    float fBestValue = 1000.0f;

    CVector vecTargetPos = pPed->GetPosition() + 0.5f * pPed->m_pMat->GetForward() * 3.0f;
    CVector vecTempOffset;

    float MinX = vecTargetPos.x - 3.0f;
    float MaxX = vecTargetPos.x + 3.0f;
    float MinY = vecTargetPos.y - 3.0f;
    float MaxY = vecTargetPos.y + 3.0f;

    Int32 nLeft = MAX((Int32)CMaths::Floor(MinX / 50.0f + 60.0f), 0);
    Int32 nBottom = MAX((Int32)CMaths::Floor(MinY / 50.0f + 60.0f), 0);
    Int32 nRight = MIN((Int32)CMaths::Floor(MaxX / 50.0f + 60.0f), 119);
    Int32 nTop = MIN((Int32)CMaths::Floor(MaxY / 50.0f + 60.0f), 119);

    CWorld::AdvanceCurrentScanCode();

    for (Int32 LoopY = nBottom; LoopY <= nTop; LoopY++)
    {
        for (Int32 LoopX = nLeft; LoopX <= nRight; LoopX++)
        {
            CPtrNode *pNode = CWorld::GetRepeatSector(LoopX, LoopY).GetOverlapObjectPtrList().GetHeadPtr();
            while (pNode)
            {
                pObject = (CObject *)pNode->GetPtr();
                pNode = pNode->GetNextPtr();

                vecTempOffset = pObject->GetPosition() - vecTargetPos;

                if (pObject->m_nObjectFlags.bIsStealable && pObject->GetScanCode() != CWorld::GetCurrentScanCode() &&
                    vecTempOffset.MagnitudeSqr() < 4.5f)
                {
                    float fValue = CMaths::Abs(DotProduct(vecTempOffset, pPed->GetMatrix().GetRight())) * 3.0f;
                    if (DotProduct(vecTempOffset, pPed->GetMatrix().GetForward()) < 0.0f)
                        fValue += 10.0f - DotProduct(vecTempOffset, pPed->GetMatrix().GetForward());
                    else
                        fValue += DotProduct(vecTempOffset, pPed->GetMatrix().GetForward());

                    if (fValue < fBestValue)
                        pBestObject = pObject;
                }
            }
        }
    }
    return pBestObject;
}

CVector CPlayerInfo::GetSpeed()
{
    if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
        return pPed->m_pMyVehicle->GetMoveSpeed();
    return pPed->GetMoveSpeed();
}

CVector CPlayerInfo::GetPos()
{
    if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
        return pPed->m_pMyVehicle->GetPosition();
    return pPed->GetPosition();
}

CVector FindPlayerCoors(Int32 Player)
{
    if (Player < 0)
        Player = CWorld::PlayerInFocus;

    if (!CWorld::Players[Player].pPed)
        return CVector(0.0f, 0.0f, 0.0f);

    if (CWorld::Players[Player].pPed->m_nPedFlags.bInVehicle && CWorld::Players[Player].pPed->m_pMyVehicle)
        return CWorld::Players[Player].pPed->m_pMyVehicle->GetPosition();
    return CWorld::Players[Player].pPed->GetPosition();
}

const CVector &FindPlayerSpeed(Int32 Player)
{
    if (Player < 0)
        Player = CWorld::PlayerInFocus;

    if (CWorld::Players[Player].pPed->m_nPedFlags.bInVehicle && CWorld::Players[Player].pPed->m_pMyVehicle)
        return CWorld::Players[Player].pPed->m_pMyVehicle->GetMoveSpeed();
    return CWorld::Players[Player].pPed->GetMoveSpeed();
}

CVehicle *FindPlayerVehicle(Int32 Player, bool bReturnRemoteVehicle)
{
    if (Player < 0)
        Player = CWorld::PlayerInFocus;

    if (CWorld::Players[Player].pPed)
    {
        if (!CWorld::Players[Player].pPed->m_nPedFlags.bInVehicle)
            return NULL;

        // the remote-controlled vehicle (an RC car or plane) counts as the player's vehicle when asked for
        if (bReturnRemoteVehicle && CWorld::Players[Player].pRemoteVehicle)
            return CWorld::Players[Player].pRemoteVehicle;
        return CWorld::Players[Player].pPed->m_pMyVehicle;
    }
    return NULL;
}

CEntity *FindPlayerEntity(Int32 Player)
{
    if (Player < 0)
        Player = CWorld::PlayerInFocus;

    if (CWorld::Players[Player].pPed->m_nPedFlags.bInVehicle && CWorld::Players[Player].pPed->m_pMyVehicle)
        return CWorld::Players[Player].pPed->m_pMyVehicle;
    return CWorld::Players[Player].pPed;
}

CTrain *FindPlayerTrain(Int32 Player)
{
    if (Player < 0)
        Player = CWorld::PlayerInFocus;

    if (FindPlayerVehicle(Player, false) &&
        FindPlayerVehicle(Player, false)->GetBaseVehicleType() == VEHICLE_TYPE_TRAIN)
        return (CTrain *)FindPlayerVehicle(Player, false);
    return NULL;
}

// PC has no CHID::GetInstanceIndex() check
CPlayerPed *FindPlayerPed(Int32 Player)
{
    if (Player < 0)
        Player = CWorld::PlayerInFocus;
    return CWorld::Players[Player].pPed;
}

CWanted *FindPlayerWanted(Int32 Player)
{
    if (Player < 0)
        Player = CWorld::PlayerInFocus;
    return CWorld::Players[Player].PlayerPedData.m_pWanted;
}

#ifdef NONMATCHING
// The second inlined FindPlayerVehicle's result comes out in eax here, where the original has ecx: the vehicle's and
// the ped's GetPosition then tail-merge into one copy, where the original keeps three. Tried else-if chains, a const
// GetPosition for the vehicle and an inverted vehicle test. FindPlayerCentreOfWorld_NoSniperShift and
// FindPlayerHeading, of the same shape, match.
const CVector &FindPlayerCentreOfWorld(Int32 Player)
{
    if (Player < 0)
        Player = CWorld::PlayerInFocus;

    if (CCarCtrl::bCarsGeneratedAroundCamera)
        return TheCamera.GetPosition();
    if (CWorld::Players[Player].pRemoteVehicle)
        return CWorld::Players[Player].pRemoteVehicle->GetPosition();
    if (FindPlayerVehicle(-1, false))
        return FindPlayerVehicle(-1, false)->GetPosition();
    return CWorld::Players[Player].pPed->GetPosition();
}
#endif

static CVector NullVec(0.0f, 0.0f, 0.0f);

const CVector &FindPlayerCentreOfWorld_NoSniperShift(Int32 Player)
{
    if (CCarCtrl::bCarsGeneratedAroundCamera)
        return TheCamera.GetPosition();
    if (CWorld::Players[Player].pRemoteVehicle)
        return CWorld::Players[Player].pRemoteVehicle->GetPosition();
    if (FindPlayerVehicle(Player, false))
        return FindPlayerVehicle(Player, false)->GetPosition();
    if (CWorld::Players[Player].pPed)
        return CWorld::Players[Player].pPed->GetPosition();
    return NullVec;
}

CVector FindPlayerCentreOfWorldForMap(Int32 Player)
{
    CVector playerPosn = FindPlayerCentreOfWorld(Player);
    CEntryExitManager::GetPositionRelativeToOutsideWorld(playerPosn);
    return playerPosn;
}

float FindPlayerHeading(Int32 Player)
{
    if (CWorld::Players[Player].pRemoteVehicle)
        return CWorld::Players[Player].pRemoteVehicle->GetHeading();
    if (FindPlayerVehicle(Player, false))
        return FindPlayerVehicle(Player, false)->GetHeading();
    return CWorld::Players[Player].pPed->GetHeading();
}

float FindPlayerHeight()
{
    return CWorld::Players[CWorld::PlayerInFocus].pPed->GetPosition().z;
}

Bool8 CPlayerInfo::IsRestartingAfterDeath()
{
    return PlayerState == PLAYERSTATE_HASDIED;
}

Bool8 CPlayerInfo::IsRestartingAfterArrest()
{
    return PlayerState == PLAYERSTATE_HASBEENARRESTED;
}

Bool8 CPlayerInfo::IsRestartingAfterMissionFailed()
{
    return PlayerState == PLAYERSTATE_FAILEDMISSION;
}

void CPlayerInfo::KillPlayer()
{
    char *pText;

    if (PlayerState != PLAYERSTATE_PLAYING)
        return;

    PlayerState = PLAYERSTATE_HASDIED;
    CDarkel::ResetOnPlayerDeath();
    pText = TheText.Get("DEAD");
    CMessages::AddBigMessage(pText, 4000, 2);
    CStats::IncrementStat(TIMES_DIED, 1.0f);
    CGangWars::EndGangWar(false);
}

void CPlayerInfo::ArrestPlayer()
{
    if (PlayerState != PLAYERSTATE_PLAYING)
        return;

    PlayerState = PLAYERSTATE_HASBEENARRESTED;
    m_nBustedAudioStatus = 0;
    CDarkel::ResetOnPlayerDeath();
    CStats::IncrementStat(TIMES_ARRESTED, 1.0f);
    CGangWars::EndGangWar(false);
}

// PC's SetHelpMessage takes no label, its muscle loss is 25 as its fat loss is, and starving costs 2 health
void CPlayerInfo::WorkOutEnergyFromHunger()
{
    if (CCheat::IsCheatActive(CCheat::NOFOOD_CHEAT))
        return;

    static bool8 message_displayed = false;
    static uint8 lastGameClockHours = CClock::GetGameClockHours();
    static uint8 time_start_muscle_dec = 0;

    if (CPad::GetPad(0)->IsDisabled() || CMenuSystem::NumMenusInUse() || TheCamera.m_WideScreenOn ||
        CCutsceneMgr::IsCutsceneRunning() || CGameLogic::IsCoopGameGoingOn() || pRemoteVehicle || pPed == NULL ||
        pPed->m_pAttachToEntity)
        return;

    // TimeLastEaten counts game hours since the player last ate
    if (CClock::GetGameClockHours() != lastGameClockHours)
    {
        if (TimeLastEaten == 0)
            time_start_muscle_dec = 0;
        TimeLastEaten++;
    }

    if (TimeLastEaten > 48)
    {
        if (CClock::GetGameClockHours() != lastGameClockHours)
        {
            pPed->Say(CONTEXT_GLOBAL_STOMACH_RUMBLE, 0, 1.0f, false, false, false);
            CPad::GetPad(0)->StartShake(400, 110, 0);

            if (!message_displayed)
            {
                CHud::SetHelpMessage(TheText.Get("NOTEAT"), true, false, true);
                message_displayed = true;
            }
            else
            {
                bool8 stat_changed = false;
                if (CStats::GetStatValue(FAT) > 0.0f)
                {
                    CStats::DecrementStat(FAT, 25.0f);
                    CStats::DisplayScriptStatUpdateMessage(false, FAT, 25.0f);
                    stat_changed = true;
                    if (!time_start_muscle_dec)
                        time_start_muscle_dec = TimeLastEaten + 24;
                }

                if (CStats::GetStatValue(BODY_MUSCLE) > 0 &&
                    (TimeLastEaten > time_start_muscle_dec || time_start_muscle_dec == 0))
                {
                    CStats::DecrementStat(BODY_MUSCLE, 25.0f);
                    CStats::DisplayScriptStatUpdateMessage(false, BODY_MUSCLE, 25.0f);
                    stat_changed = true;
                }
                if (!stat_changed)
                    pPed->m_nHealth -= 2.0f;
            }
        }
    }
    else
        message_displayed = false;

    if (CClock::GetGameClockHours() != lastGameClockHours)
        lastGameClockHours = CClock::GetGameClockHours();
}

void CPlayerInfo::PlayerFailedCriticalMission()
{
    if (PlayerState != PLAYERSTATE_PLAYING)
        return;

    PlayerState = PLAYERSTATE_FAILEDMISSION;
    CGameLogic::GameState = CGameLogic::GAMESTATE_FAILEDMISSION;
    CGameLogic::TimeOfLastEvent = CTimer::GetTimeInMilliseconds();
    CDarkel::ResetOnPlayerDeath();
}

void CPlayerInfo::CancelPlayerEnteringCars(CVehicle *pSpecificCar)
{
}

// PC turns replays off while the player is safe, and has no m_bFreeAiming reset
void CPlayerInfo::MakePlayerSafe(bool bSafeState, float ExtinguishRange)
{
    CPad *pPad = pPed->GetPadFromPlayer();

    if (bSafeState)
    {
        PlayerPedData.m_pWanted->m_EverybodyBackOff = true;
        CWorld::StopAllLawEnforcersInTheirTracks();
        pPad->DisableControlsScript();
        CPad::StopPadsShaking();

        pPed->m_nPhysicalFlags.bOnlyDamagedByPlayer = true;
        pPed->m_nPhysicalFlags.bNotDamagedByBullets = true;
        pPed->m_nPhysicalFlags.bNotDamagedByFlames = true;
        pPed->m_nPhysicalFlags.bIgnoresExplosions = true;
        pPed->m_nPhysicalFlags.bNotDamagedByCollisions = true;
        pPed->m_nPhysicalFlags.bNotDamagedByMelee = true;
        pPed->SetPlayerCanBeDamaged(false);

        pPed->ClearAdrenaline();
        if (PlayerPedData.m_fSprintEnergy < 0.0f)
            PlayerPedData.m_fSprintEnergy = 0.0f;

        pPed->GetPedIntelligence()->ClearTasks(true, false);

        gFireManager.ExtinguishPoint(GetPos(), ExtinguishRange);
        CExplosion::RemoveAllExplosionsInArea(GetPos(), 4000.0f);
        CProjectileInfo::RemoveAllProjectiles();
        CWorld::SetAllCarsCanBeDamaged(false);
        CWorld::ExtinguishAllCarFiresInArea(GetPos(), ExtinguishRange);
        CReplay::DisableReplays();
        pPed->ClearWeaponTarget();
    }
    else
    {
        PlayerPedData.m_pWanted->m_EverybodyBackOff = false;
        pPad->EnableControlsScript();

        pPed->m_nPhysicalFlags.bOnlyDamagedByPlayer = false;
        pPed->m_nPhysicalFlags.bNotDamagedByBullets = false;
        pPed->m_nPhysicalFlags.bNotDamagedByFlames = false;
        pPed->m_nPhysicalFlags.bIgnoresExplosions = false;
        pPed->m_nPhysicalFlags.bNotDamagedByCollisions = false;
        pPed->m_nPhysicalFlags.bNotDamagedByMelee = false;
        pPed->SetPlayerCanBeDamaged(true);

        CWorld::SetAllCarsCanBeDamaged(true);
        CReplay::EnableReplays();
    }
}

void CPlayerInfo::BlowUpRCBuggy(bool bCauseExplosion)
{
    if (!pRemoteVehicle || pRemoteVehicle->m_nFlags.bRemoveFromWorld)
        return;

    CRemote::TakeRemoteControlledCarFromPlayer(bCauseExplosion);
    if (bCauseExplosion)
        pRemoteVehicle->BlowUpCar(FindPlayerPed(-1), false);
}

void CPlayerInfo::SetPlayerSkin(const char *pSkinName)
{
    strncpy(m_skinName, pSkinName, 32);
    LoadPlayerSkin();
}

void CPlayerInfo::LoadPlayerSkin()
{
    DeletePlayerSkin();
    m_pSkinTexture = CPlayerSkin::GetSkinTexture(m_skinName);
}

void CPlayerInfo::DeletePlayerSkin()
{
    if (m_pSkinTexture)
    {
        RwTextureDestroy(m_pSkinTexture);
        m_pSkinTexture = NULL;
    }
}

void CPlayerInfo::AddHealth(Int32 Amount)
{
    pPed->m_nHealth = MAX(pPed->m_nHealth, MIN(pPed->m_nHealth + Amount, (float)MaxHealth));
}

// How high above the ground a flying vehicle must be for the player to need a parachute: Android's TweakFloat, a
// constant in this file's .rdata here
static const float PLAYER_GET_PARACHUTE_HEIGHT = 50.0f;

void CPlayerInfo::StreamParachuteWeapon(bool bAllowParachute)
{
    if (CGameLogic::IsCoopGameGoingOn() && bAllowParachute)
        return;

    if (bAllowParachute)
    {
        if (pPed && pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle &&
            (pPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE ||
             pPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_HELI))
        {
            if (m_nRequireParachuteTimer > CTimer::GetTimeElapsedInMilliseconds())
                m_nRequireParachuteTimer -= CTimer::GetTimeElapsedInMilliseconds();
            else if (pPed->m_pMyVehicle->GetPosition().z - TheCamera.CalculateGroundHeight(0) >
                     PLAYER_GET_PARACHUTE_HEIGHT)
                m_nRequireParachuteTimer = 5000;
            else
                m_nRequireParachuteTimer = 0;
        }

        if (m_nRequireParachuteTimer > 0)
        {
            CStreaming::RequestModel(371, STRFLAG_MISSION_REQUIRED);
            m_bParachuteReferenced = true;
            return;
        }
    }

    if (m_bParachuteReferenced)
    {
        CStreaming::SetModelIsDeletable(371);
        m_bParachuteReferenced = false;
        m_nRequireParachuteTimer = 0;
    }
}

void CPlayerInfo::GivePlayerParachute()
{
    if (m_nRequireParachuteTimer > 0 && CStreaming::HasModelLoaded(371))
    {
        pPed->GiveWeapon(WEAPONTYPE_PARACHUTE, 1, true);
        pPed->m_eStoredWeapon = WEAPONTYPE_PARACHUTE;
    }
}

#ifdef NONMATCHING
// PC reads bInvertLook4Pad, and folds the half field of view into one PI / 360. Only scheduling differs: the original
// stores TargetCoors.z before loading x for "*= 200", and pushes CWeapon's 5000 before the first multiply, two
// instructions earlier than here. Tried an initialised TargetCoors, "TargetCoors = TargetCoors * 200.0f" (with and
// without the translation in it) and declaring it before CamShakeNoPos. CCamera::FindCamFOV's label is still the
// placeholder CCamera__GetZoomFactor (its callers, CPickups::PictureTaken and this, are Android's FindCamFOV's).
void CPlayerCrossHair::Update(Int32 PlayerIndex, CPad *pPad)
{
    if (!bActivated)
        return;

    TargetX += CTimer::GetTimeStep() * pPad->GetSteeringLeftRight() / 3000.0f;
    if (CPad::bInvertLook4Pad)
        TargetY += CTimer::GetTimeStep() * pPad->GetSteeringUpDown() / 3000.0f;
    else
        TargetY -= CTimer::GetTimeStep() * pPad->GetSteeringUpDown() / 3000.0f;

    if (TargetX > 0.9f)
        TargetX = 0.9f;
    if (TargetX < -0.9f)
        TargetX = -0.9f;
    if (TargetY > 0.9f)
        TargetY = 0.9f;
    if (TargetY < -0.9f)
        TargetY = -0.9f;

    if (pPad->GetCarGunFired())
    {
        CamShakeNoPos(&TheCamera, 0.2f);

        CVector TargetCoors;
        TargetCoors = TheCamera.m_cameraMatrix.GetForward() -
                      TheCamera.m_cameraMatrix.GetRight() * TargetX *
                          CMaths::Tan(TheCamera.FindCamFOV() * (PI / 360.0f)) -
                      TheCamera.m_cameraMatrix.GetUp() *
                          (TargetY * (CMaths::Tan(TheCamera.FindCamFOV() * (PI / 360.0f)) / CDraw::GetAspectRatio()));
        TargetCoors *= 200.0f;
        TargetCoors += TheCamera.m_cameraMatrix.GetTranslate();

        CWeapon tempWeapon(WEAPONTYPE_M4, 5000);
        CVector vecFirePos = TheCamera.GetPosition();
        bool bTemp = CWorld::Players[PlayerIndex].pPed->m_nPedFlags.bDoomAim;
        CWorld::Players[PlayerIndex].pPed->m_nPedFlags.bDoomAim = false;
        tempWeapon.FireInstantHit(CWorld::Players[PlayerIndex].pPed, &vecFirePos, &vecFirePos, NULL, &TargetCoors, NULL,
                                  true, true);
        CWorld::Players[PlayerIndex].pPed->m_nPedFlags.bDoomAim = bTemp;
    }
}
#endif

// Android's statics: declared, not defined, as Render writes them at several offsets, which the data check can't place
extern float OldTargetX[2][5];
extern float OldTargetY[2][5];
extern UInt32 OldTime[2][5];

// which corona texture the crosshair is drawn with: Android draws gpCoronaTexture[8] (name unknown)
Int32 unk_8cdf1c = 8;

// PC draws the sprites at a depth of 100, not 10
void CPlayerCrossHair::Render(Int32 PlayerIndex)
{
    Int32 Cor;  // unused, but in the DWARF

    if (bActivated)
    {
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVDESTALPHA);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(gpCoronaTexture[unk_8cdf1c]));

        UInt32 R, G, B;
        if (PlayerIndex != 0)
        {
            R = 50;
            G = 0;
            B = 255;
        }
        else
        {
            R = 0;
            G = 255;
            B = 50;
        }

        for (Int32 C = 4; C >= 1; C--)
        {
            OldTargetX[PlayerIndex][C] = OldTargetX[PlayerIndex][C - 1];
            OldTargetY[PlayerIndex][C] = OldTargetY[PlayerIndex][C - 1];
            // original bug: reads row 2, past the end of OldTime (into the next static), not PlayerIndex's
            OldTime[PlayerIndex][C] = OldTime[2][C - 1];
        }
        OldTargetX[PlayerIndex][0] = TargetX;
        OldTargetY[PlayerIndex][0] = TargetY;
        OldTime[PlayerIndex][0] = CTimer::GetTimeInMilliseconds();

        for (Int32 C = 0; C < 5; C++)
        {
            float Rotation = PI / 4.0f;
            float Scale = CMaths::Sin((OldTime[PlayerIndex][0] & 1023) * (TWOPI / 1024.0f)) * 0.2f + 1.0f;
            for (Int32 Bla = 0; Bla < 3; Bla++)
            {
                for (Int32 Four = 0; Four < 4; Four++)
                {
                    float X = (1.0f + OldTargetX[PlayerIndex][C]) * RsGlobal.screenWidth * 0.5f +
                              Scale * (Bla * 10.0f + 20.0f) * CMaths::Sin(Rotation + Four * (PI / 2.0f));
                    float Y = (1.0f + OldTargetY[PlayerIndex][C]) * RsGlobal.screenHeight * 0.5f +
                              Scale * (Bla * 10.0f + 20.0f) * CMaths::Cos(Rotation + Four * (PI / 2.0f));
                    CSprite::RenderOneXLUSprite_Rotate_Aspect(X, Y, 100.0f, 15.0f, 15.0f, R, G, B, 255, 0.01f, 0.0f,
                                                              255);
                }
            }
            R /= 2;
            G /= 2;
            B /= 2;
        }

        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    }
}

CPlayerPedData::CPlayerPedData()
{
    m_pWanted = NULL;
    m_pClothes = NULL;
    m_MeleeWeaponAnimReferenced = ANIM_STD_PED;
    m_MeleeWeaponAnimReferencedExtra = ANIM_STD_PED;
    SetInitialState();
    m_pSpecialAtomic = NULL;
    m_FireHSMissilePressedTime = 0;
    m_LastHSMissileTarget = NULL;
    m_LastHSMissileLOSTime = 0;
    m_bLastHSMissileLOS = true;
}

CPlayerPedData::~CPlayerPedData()
{
    if (m_pWanted)
    {
        delete m_pWanted;
        m_pWanted = NULL;
    }
    if (m_pClothes)
    {
        delete m_pClothes;
        m_pClothes = NULL;
    }
}

void CPlayerPedData::SetInitialState()
{
    m_ArrestingOfficer = NULL;
    m_vecFightMovement = CVector2D(0.0f, 0.0f);
    m_moveBlendRatio = 0.0f;
    m_nChosenWeapon = 0;
    m_nStandStillTimer = 0;
    m_bStoppedMoving = false;
    m_bAdrenaline = false;
    m_nCarDangerCounter = 0;
    m_pDangerCar = NULL;
    m_bHaveTargetSelected = false;
    m_nHitAnimDelayTimer = 0;
    m_fAttackButtonCounter = 0.0f;
    m_bFreeAiming = false;
    m_AdrenalineEndTime = 0;
    m_nDrunkenness = 0;
    m_bFadeDrunkenness = false;
    m_nDrugLevel = 0;
    m_nScriptLimitToGangSize = 99;
    m_fFPSMoveHeading = 0.0f;
    m_fLookPitch = 0.0f;
    m_fSkateBoardSpeed = 0.0f;
    m_fGunSpinSpeed = 0.0f;
    m_fGunSpinAngle = 0.0f;
    m_LastTimeFiring = 0;
    m_nTargetBone = 0;
    m_vecTargetBoneOffset = CVector(0.0f, 0.0f, 0.0f);
    m_busFaresCollected = 0;
    m_bPlayerSprintDisabled = false;
    m_bDontAllowWeaponChange = false;
    m_bInVehicleDontAllowWeaponChange = false;
    m_bForceInteriorLighting = false;
    m_DPadDownPressedInMilliseconds = 0;
    m_DPadUpPressedInMilliseconds = 0;
    m_JustBeenSnacking = false;
    bCanBeDamaged = true;
    m_bRenderWeapon = true;
    m_playersGangActive = true;
    m_wetness = 0;
    m_fSprintEnergy = CStats::GetFatAndMuscleModifier(STAT_MODIFIER_SPRINT_ENERGY);
    m_fSprintControlCounter = 0.0f;
    m_fBreath = CStats::GetFatAndMuscleModifier(STAT_MODIFIER_BREATH_UNDERWATER);
    m_bRequireHandleBreath = false;
    m_FireHSMissilePressedTime = 0;
    m_LastHSMissileTarget = NULL;
    m_LastHSMissileLOSTime = 0;
    m_bLastHSMissileLOS = true;
    m_pCurrentProstitutePed = NULL;
    m_pLastProstituteShagged = NULL;
    m_nModelIndexOfLastBuildingShot = -1;
}

void CPlayerPedData::AllocateData()
{
    if (!m_pWanted)
        m_pWanted = new CWanted();
    m_pWanted->Initialise();

    if (!m_pClothes)
        m_pClothes = new CPedClothesDesc;
    m_pClothes->Initialise();
}

void CPlayerPedData::DeAllocateData()
{
    if (m_pWanted)
        delete m_pWanted;
    m_pWanted = NULL;
    if (m_pClothes)
        delete m_pClothes;
    m_pClothes = NULL;
}
