#include "player.h"
#include <string.h>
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
#include "../Control/remote.h"
#include "../Clothes/clothes.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/PlayerSkin.h"
#include "../Renderer/Streaming.h"
#include "../Text/messages.h"
#include "../Text/text.h"
#include "../Vehicles/Vehicle.h"

CPlayerInfo::CPlayerInfo()
{
    m_pSkinTexture = NULL;
    m_bParachuteReferenced = false;
    m_nRequireParachuteTimer = 0;
}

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
