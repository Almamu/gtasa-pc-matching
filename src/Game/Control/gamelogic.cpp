#include "gamelogic.h"
#include "cheat.h"
#include "../Text/messages.h"
#include "../Peds/population.h"
#include "../Core/references.h"
#include "carctrl.h"
#include "pickups.h"
#include "../Clothes/clothes.h"
#include "../Core/Camera.h"
#include "../Core/Clock.h"
#include "../Core/Game.h"
#include "../Core/Pad.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/Streaming.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/Weapon.h"
#include "../Weapons/WeaponInfo.h"

extern bool gbLARiots;

class CCollision
{
public:
    static bool Test2DLineAgainst2DLine(float x1, float y1, float dx1, float dy1, float x2, float y2, float dx2,
                                        float dy2);
};

class CRenderer
{
public:
    static void RequestObjectsInDirection(const CVector &Pos, float Heading, Int32 Flags);
};

class CTimeCycle
{
public:
    static float FindFarClipForCoors(CVector Pos);
};

UInt8 CGameLogic::ActivePlayers;
UInt8 CGameLogic::GameState;
UInt32 CGameLogic::TimeOfLastEvent;
bool CGameLogic::bScriptCoopGameGoingOn;
float CGameLogic::SkipDestinationOrientation;
Int32 CGameLogic::SkipState;
UInt32 CGameLogic::SkipTimer;
CVehicle *CGameLogic::SkipVehicle;
bool CGameLogic::SkipToBeFinishedByScript;
Int32 CGameLogic::NumAfterDeathStartPoints;
bool CGameLogic::bLimitPlayerDistance = true;
float CGameLogic::MaxPlayerDistance = 20.0f;
uint32 CGameLogic::n2PlayerPedInFocus = 2;
uint32 CGameLogic::nPrintFocusHelpTimer;
uint32 CGameLogic::nPrintFocusHelpCounter;
CWeapon CGameLogic::SavedWeaponSlots[13];

// .data in the original, and CVector's constructor would make a definition dynamic
extern CVector AreaSanFran[9];
extern CVector AreaLasVegas[10];

void CGameLogic::InitAtStartOfGame()
{
    ActivePlayers = 1;

    SkipState = 0;

    NumAfterDeathStartPoints = 0;

    GameState = 0;
    TimeOfLastEvent = 0;
    nPrintFocusHelpTimer = 0;
    nPrintFocusHelpCounter = 0;
    bScriptCoopGameGoingOn = false;
}

void CGameLogic::ForceDeathRestart()
{
    CPlayerInfo *pPlayerInfo = &CWorld::Players[CWorld::PlayerInFocus];

    pPlayerInfo->PlayerState = 1;
    GameState = 1;
    TimeOfLastEvent = CTimer::GetTimeInMilliseconds() - 3001;
    TheCamera.SetFadeColour(0, 0, 0);
    TheCamera.Fade(4.0f, 0);
}

void CGameLogic::StopPlayerMovingFromDirection(Int32 Player, CVector VecToOther)
{
    CPlayerPed *pPed = CWorld::Players[Player].pPed;
    CPhysical *pPlayerPhysical;

    if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
    {
        pPlayerPhysical = pPed->m_pMyVehicle;
    }
    else
    {
        pPlayerPhysical = pPed;
        if (!pPed->GetIsStanding() && !pPed->GetPedIntelligence()->GetTaskJetPack())
            return;
    }

    if (VecToOther.z < 0.0f)
        VecToOther.z = 0.0f;

    CVector Speed = pPlayerPhysical->GetMoveSpeed();
    float DotPr = DotProduct(Speed, VecToOther);
    if (DotPr < 0.0f)
    {
        Speed -= DotPr * VecToOther;
    }
    pPlayerPhysical->GetMoveSpeed() = Speed;
}

bool CGameLogic::IsCoopGameGoingOn()
{
    return CWorld::Players[0].pPed && CWorld::Players[1].pPed;
}

bool CGameLogic::IsScriptCoopGameGoingOn()
{
    return bScriptCoopGameGoingOn;
}

void CGameLogic::Remove2ndPlayerIfPresent()
{
    if (CWorld::Players[1].pPed)
    {
        CWorld::Remove(CWorld::Players[1].pPed);
        delete CWorld::Players[1].pPed;
        CWorld::Players[1].pPed = NULL;

        CClothes::RebuildPlayer(CWorld::Players[0].pPed, false);
        CWorld::Players[0].pPed->m_nPedFlags.CantBeKnockedOffBike = 0;
    }
    n2PlayerPedInFocus = 2;
}

void CGameLogic::SortOutStreamingAndMemory(const CVector &posn, float heading)
{
    CTimer::Stop();
    float farClip = CTimeCycle::FindFarClipForCoors(posn);
    RwCameraSetFarClipPlane(TheCamera, farClip);
    CStreaming::FlushRequestList();
    CStreaming::DeleteRwObjectsAfterDeath(posn);
    CStreaming::RemoveUnusedModelsInLoadedList();
    CGame::DrasticTidyUpMemory(true);
    CStreaming::LoadSceneCollision(posn);
    CRenderer::RequestObjectsInDirection(posn, heading, 0x20);
    CStreaming::LoadScene(posn);
    CTimer::Update();
}

void CGameLogic::PassTime(UInt32 GameMinutes)
{
    Int32 Minutes = CClock::GetGameClockMinutes() + GameMinutes;
    Int32 Hours = CClock::GetGameClockHours();
    Int32 Days = CClock::CurrentDay;

    while (Minutes >= 60)
    {
        Minutes -= 60;
        Hours++;
    }

    while (Hours >= 24)
    {
        Hours -= 24;
        Days++;
        if (Days > 7)
            Days = 1;
        CStats::IncrementStat(134, 1.0f);
    }

    CClock::SetGameClock(Hours, Minutes, Days);
    CPickups::PassTime(GameMinutes * 1000);
}

void CGameLogic::ClearSkip(bool bLeaveAfterMission)
{
    if (bLeaveAfterMission && SkipState == 4)
        return;

    if (SkipState == 2)
    {
        TheCamera.SetFadeColour(0, 0, 0);
        TheCamera.Fade(0.5f, 1);
    }

    SkipState = 0;

    CPad::GetPad(0)->EnableControlsShortCut();
}

#ifdef NONMATCHING
// the code is right, but the original has a near je after cmp ecx, 9 at +56, where a short one reaches
bool CGameLogic::SkipCanBeActivated()
{
    if (CGame::currArea != 0)
        return false;

    if (TheCamera.m_bFading)
        return false;

    if (SkipState == 1 || SkipState == 4)
    {
        if (FindPlayerVehicle(-1, false))
        {
            if (FindPlayerVehicle(-1, false)->GetVehicleType() == 9 ||
                FindPlayerVehicle(-1, false)->GetVehicleType() == 0 ||
                FindPlayerVehicle(-1, false)->GetVehicleType() == 1 ||
                FindPlayerVehicle(-1, false)->GetVehicleType() == 2 ||
                FindPlayerVehicle(-1, false)->GetVehicleType() == 10)
            {
                if (!SkipVehicle || SkipVehicle == FindPlayerVehicle(-1, false))
                    return true;
            }
        }
        if (SkipState == 4 && FindPlayerPed(-1)->GetPedIntelligence()->GetTaskSwim())
            return true;
    }

    return false;
}
#endif

bool CGameLogic::IsSkipWaitingForScriptToFadeIn()
{
    if (SkipState == 5)
    {
        SkipState = 0;
        return true;
    }
    return false;
}

bool CGameLogic::IsPointWithinLineArea(CVector *pPointArray, Int32 NumPoints, CVector TestPoint)
{
    Int32 NumTimesLineCrossed = 0;

    for (Int32 C = 0; C < NumPoints; C++)
    {
        if (CCollision::Test2DLineAgainst2DLine(TestPoint.x, TestPoint.y, 1000000.0f, 0.0f, pPointArray[C].x,
                                                pPointArray[C].y, pPointArray[(C + 1) % NumPoints].x - pPointArray[C].x,
                                                pPointArray[(C + 1) % NumPoints].y - pPointArray[C].y))
            NumTimesLineCrossed++;
    }

    return NumTimesLineCrossed & 1;
}

#ifdef NONMATCHING
// the frame counter: the original has mov eax, [m_FrameCounter]; and eax, 1fh; cmp al, 12h. The cast narrows the load to
// mov al; and al, and without it the comparison takes eax. % 32 and a UInt8 local were tried too
void CGameLogic::SetPlayerWantedLevelForForbiddenTerritories(bool bAlways)
{
    if (bAlways || (UInt8)(CTimer::m_FrameCounter & 31) == 18)
    {
        if (FindPlayerCoors(-1).z > 950.0f)
            return;

        if (FindPlayerPed(-1)->GetPedIntelligence()->GetTaskSwim())
            return;

        if (FindPlayerPed(-1)->GetWantedLevel() >= 4)
            return;

        if (CStats::GetStatValue(181) <= 1.0f)
        {
            if (IsPointWithinLineArea(AreaLasVegas, 10, FindPlayerCoors(-1)))
            {
                FindPlayerPed(-1)->SetWantedLevel(4);
                if (bAlways)
                    FindPlayerWanted(-1)->m_LastTimeWantedLevelChanged = 0;
            }
        }
        if (CStats::GetStatValue(181) <= 0.0f)
        {
            if (IsPointWithinLineArea(AreaSanFran, 9, FindPlayerCoors(-1)))
            {
                FindPlayerPed(-1)->SetWantedLevel(4);
                if (bAlways)
                    FindPlayerWanted(-1)->m_LastTimeWantedLevelChanged = 0;
            }
        }
    }
}
#endif

#ifdef NONMATCHING
// the original has a frame of 0x18, keeps x on the x87 stack and copies y and z through memory. A Dist vector and a
// Bridge float, the DWARF's names, don't get that
float CGameLogic::CalcDistanceToForbiddenTrainCrossing(CVector Point, CVector Forward, bool bIgnoreSpeed,
                                                       CVector *pVecToBarrier)
{
    float MinDistance = 100000.0f;

    if (CStats::GetStatValue(181) == 0.0f)
    {
        CVector Dist = CVector(82.0f, -1021.0f, 0.0f) - Point;
        if (DotProduct(Dist, Forward) > 0.0f || bIgnoreSpeed)
        {
            float Bridge = (Point - CVector(82.0f, -1021.0f, 0.0f)).Magnitude2D();
            if (Bridge < MinDistance)
            {
                MinDistance = Bridge;
                *pVecToBarrier = Dist;
            }
        }
    }

    if (CStats::GetStatValue(181) == 1.0f)
    {
        CVector Dist = CVector(-1568.0f, 537.0f, 0.0f) - Point;
        if (DotProduct(Dist, Forward) > 0.0f || bIgnoreSpeed)
        {
            float Bridge = (Point - CVector(-1568.0f, 537.0f, 0.0f)).Magnitude2D();
            if (Bridge < MinDistance)
            {
                MinDistance = Bridge;
                *pVecToBarrier = Dist;
            }
        }
    }

    if (CStats::GetStatValue(181) <= 1.0f)
    {
        CVector Dist = CVector(2770.0f, 277.0f, 0.0f) - Point;
        if (DotProduct(Dist, Forward) > 0.0f || bIgnoreSpeed)
        {
            float Bridge = (Point - CVector(2770.0f, 277.0f, 0.0f)).Magnitude2D();
            if (Bridge < MinDistance)
            {
                MinDistance = Bridge;
                *pVecToBarrier = Dist;
            }
        }
    }

    return MinDistance;
}
#endif

Int32 CGameLogic::FindCityClosestToPoint(CVector Point)
{
    float NearestDist = (Point - CVector(1670.0f, -1137.0f, 0.0f)).Magnitude2D();
    Int32 NearestCity = 1;

    float TestDist = (Point - CVector(2161.0f, 2140.0f, 0.0f)).Magnitude2D();
    if (TestDist < NearestDist)
    {
        NearestDist = TestDist;
        NearestCity = 3;
    }

    TestDist = (Point - CVector(-1810.0f, 884.0f, 0.0f)).Magnitude2D();
    if (TestDist < NearestDist)
    {
        NearestDist = TestDist;
        NearestCity = 2;
    }

    return NearestCity;
}

bool CGameLogic::LaRiotsActiveHere()
{
    if (FindPlayerCoors(-1).z > 950.0f)
        return false;

    if (CCheat::IsCheatActive(CCheat::RIOT_CHEAT))
        return true;

    if (!gbLARiots)
        return false;

    CVector TestCoors = FindPlayerCoors(-1);
    if (TestCoors.x > 1620.0f && TestCoors.x < 2824.0f && TestCoors.y > -2178.0f && TestCoors.y < -1067.0f)
        return true;
    if (TestCoors.x > 157.0f && TestCoors.x < 1630.0f && TestCoors.y > -1950.0f && TestCoors.y < -1192.0f)
        return true;

    return false;
}

void CGameLogic::StorePedsWeapons(CPed *pPed)
{
    for (Int32 Slot = 0; Slot < 13; Slot++)
        SavedWeaponSlots[Slot] = pPed->m_WeaponSlots[Slot];
}

#ifdef NONMATCHING
// the bytes are right but for the padding before the loop, 3 bytes in the original and 7 here. The function has junk
// after its ret, or eax, 9000fffch, so it looks rewritten after compiling
void CGameLogic::RestorePedsWeapons(CPed *pPed)
{
    pPed->ClearWeapons();

    for (Int32 Slot = 0; Slot < 13; Slot++)
    {
        int32 id = CWeaponInfo::GetWeaponInfo(SavedWeaponSlots[Slot].m_eWeaponType, 1)->GetModelId();
        int32 id2 = CWeaponInfo::GetWeaponInfo(SavedWeaponSlots[Slot].m_eWeaponType, 1)->GetModelId2();

        if ((id == -1 || CStreaming::HasModelLoaded(id)) && (id2 == -1 || CStreaming::HasModelLoaded(id)))
        {
            pPed->GiveWeapon(SavedWeaponSlots[Slot].m_eWeaponType, SavedWeaponSlots[Slot].m_nAmmoTotal, true);
        }
    }
}
#endif

bool CGameLogic::IsPlayerAllowedToGoInThisDirection(CPlayerPed *pPlayerPed, CVector Dir, float fExtraDist)
{
    if (!IsCoopGameGoingOn() || !bLimitPlayerDistance)
        return true;

    if (n2PlayerPedInFocus < 2)
    {
        if (pPlayerPed == CWorld::Players[n2PlayerPedInFocus].pPed)
            return true;

        CVector vecThisPedsHead(0.0f, 0.0f, 0.2f);
        pPlayerPed->GetTransformedBonePosition(vecThisPedsHead, 5, false);

        if (!pPlayerPed->GetIsOnScreen() ||
            !CWorld::GetIsLineOfSightClear(*TheCamera.GetGameCamPosition(), vecThisPedsHead, true, false, false, false,
                                           false, true, false))
            return false;
    }

    float PlayerDist =
        CMaths::Sqrt((CWorld::Players[0].pPed->GetPosition().x - CWorld::Players[1].pPed->GetPosition().x) *
                         (CWorld::Players[0].pPed->GetPosition().x - CWorld::Players[1].pPed->GetPosition().x) +
                     (CWorld::Players[0].pPed->GetPosition().y - CWorld::Players[1].pPed->GetPosition().y) *
                         (CWorld::Players[0].pPed->GetPosition().y - CWorld::Players[1].pPed->GetPosition().y));

    if (PlayerDist < MaxPlayerDistance + fExtraDist)
        return true;

    float DotPr = DotProduct(Dir, CWorld::Players[0].pPed->GetPosition() - CWorld::Players[1].pPed->GetPosition());

    if (pPlayerPed == CWorld::Players[0].pPed)
    {
        return DotPr < 0.0f;
    }
    return DotPr > 0.0f;
}

Bool8 CGameLogic::IsPlayerUse2PlayerControls(CPlayerPed *pPlayerPed)
{
    if (IsCoopGameGoingOn())
    {
        if (n2PlayerPedInFocus == 2)
            return true;

        return pPlayerPed != CWorld::Players[n2PlayerPedInFocus].pPed;
    }

    return false;
}

void CGameLogic::SetUpSkip(CVector DestCoors, float DestOrientation, bool bAfterMission, CVehicle *pSpecificVehicle,
                           bool bScriptToFinish)
{
    ClearSkip(false);

    SkipState = bAfterMission ? 4 : 1;
    SkipDestination = DestCoors;
    SkipDestinationOrientation = DestOrientation;
    SkipTimer = CTimer::GetTimeInMilliseconds();
    SkipVehicle = pSpecificVehicle;
    if (pSpecificVehicle)
        pSpecificVehicle->RegisterReference((CEntity **)&SkipVehicle);
    SkipToBeFinishedByScript = bScriptToFinish;
}

#ifdef NONMATCHING
// the bytes are right but for the padding before the loop, 2 bytes against 3, and [esi + eax + 5a0h] for [eax + esi + 5a0h].
// The function has junk after its ret, sub al, 90h, so it looks rewritten after compiling
void CGameLogic::DoWeaponStuffAtStartOf2PlayerGame(bool bGivePlayer2Weapons)
{
    StorePedsWeapons(FindPlayerPed(0));

    if (bGivePlayer2Weapons)
    {
        for (Int32 Slot = 0; Slot < 13; Slot++)
        {
            if (FindPlayerPed(0)->m_WeaponSlots[Slot].m_eWeaponType)
            {
                FindPlayerPed(1)->GiveWeapon(FindPlayerPed(0)->m_WeaponSlots[Slot].m_eWeaponType,
                                             FindPlayerPed(0)->m_WeaponSlots[Slot].m_nAmmoTotal, true);
            }
        }

        FindPlayerPed(0)->PickWeaponAllowedFor2Player();
        FindPlayerPed(1)->GetPlayerData()->m_nChosenWeapon = FindPlayerPed(0)->GetPlayerData()->m_nChosenWeapon;
    }
}
#endif

void CGameLogic::ResetStuffUponResurrection()
{
    CPlayerInfo *pPlayerInfo = &CWorld::Players[CWorld::PlayerInFocus];

    CMessages::ClearMessages(false);
    CCarCtrl::ClearInterestingVehicleList();
    CWorld::ClearExcitingStuffFromArea(pPlayerInfo->GetPos(), 4000.0f, true);
    PassTime(720);
    RestorePlayerStuffDuringResurrection(pPlayerInfo->pPed, pPlayerInfo->pPed->GetPosition(),
                                         pPlayerInfo->pPed->m_fCurrentHeading * RADTODEG);
    SortOutStreamingAndMemory(pPlayerInfo->pPed->GetPosition(), pPlayerInfo->pPed->GetHeading());
    TheCamera.ResetCamShakeForce();
    TheCamera.SetMotionBlur(0, 0, 0, 0, 0);
    CPad::GetPad(0)->StopShaking(0);
    CReferences::RemoveReferencesToPlayer();
    CCarCtrl::CountDownToCarsAtStart = 10;
    CPopulation::m_CountDownToPedsAtStart = 10;
    CPad::GetPad(CWorld::PlayerInFocus)->DisablePlayerControls = 0;
    pPlayerInfo->pPed->ClearWeapons();  // PC only
    GameState = 0;  // GAMESTATE_PLAYING
    TimeOfLastEvent = 0;
}
