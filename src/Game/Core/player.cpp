#include "player.h"
#include "Camera.h"
#include "General.h"
#include "Stats.h"
#include "Timer.h"
#include "World.h"
#include "../Control/carctrl.h"
#include "../Control/darkel.h"
#include "../Control/entryexits.h"
#include "../Control/gamelogic.h"
#include "../Control/gangwars.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"
#include "../Text/messages.h"
#include "../Text/text.h"
#include "../Vehicles/Vehicle.h"

bool CPlayerInfo::IsPlayerInRemoteMode()
{
    if (pRemoteVehicle)
        return true;
    if (bAfterRemoteVehicleExplosion)
        return true;
    return false;
}

// PC has no GetNearestCarDoor check: the closest car is taken whatever its doors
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
