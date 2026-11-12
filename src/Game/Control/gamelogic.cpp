#include "gamelogic.h"
#include "cheat.h"
#include "../Text/messages.h"
#include "../Text/text.h"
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
#include "../Animation/CutsceneMgr.h"
#include "../Core/General.h"
#include "../Weapons/WeaponEffects.h"
#include "restart.h"
#include "../Collision/Collision.h"
#include "../Core/TimeCycle.h"
#include "../Audio/AudioEngine.h"
#include "../Audio/audiozones.h"
#include "../Core/Fire.h"
#include "../Renderer/PostEffects.h"
#include "../Renderer/mblur.h"
#include "../Vehicles/WaterLevel.h"
#include "entryexits.h"
#include "garages.h"
#include "shopping.h"
#include "../FrontEnd/hud.h"
#include "script.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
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

class CRenderer
{
public:
    static void RequestObjectsInDirection(const CVector &Pos, float Heading, Int32 Flags);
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

void CGameLogic::Update()
{
    CPlayerInfo *pPlayerInfo;
    UInt32 TimeSinceEvent, OldTimeSinceEvent;
    float NewHeading;
    CVector vCurrentPos;

    CStats::UpdateRespectStat(0);
    CStats::UpdateSexAppealStat();
    SetPlayerWantedLevelForForbiddenTerritories(false);

    if (CCutsceneMgr::IsCutsceneProcessing())
        return;

    if (!IsCoopGameGoingOn())
    {
        UpdateSkip();
    }
    else
    {
        float DistBetweenPlayers =
            (CWorld::Players[0].pPed->GetPosition() - CWorld::Players[1].pPed->GetPosition()).Magnitude2D();
        static float OldDistBetweenPlayers;

        if (DistBetweenPlayers > 100.0f)
        {
            if (GameState != GAMESTATE_FAILEDMISSION)
            {
                GameState = GAMESTATE_FAILEDMISSION;
                TimeOfLastEvent = CTimer::GetTimeInMilliseconds();
            }
        }
        else if (DistBetweenPlayers > 85.0f && OldDistBetweenPlayers <= 85.0f)
        {
            CHud::SetHelpMessage(TheText.Get("WRN_2P"), false, false, false);
        }
        else if (DistBetweenPlayers > MaxPlayerDistance && nPrintFocusHelpCounter < 5)
        {
            if (OldDistBetweenPlayers <= MaxPlayerDistance && CTimer::GetTimeInMilliseconds() > nPrintFocusHelpTimer)
            {
                CHud::SetHelpMessage(TheText.Get("WRN1_2P"), false, false, false);
                nPrintFocusHelpTimer = CTimer::GetTimeInMilliseconds() + 15000;
                nPrintFocusHelpCounter++;
            }
            else if (CTimer::GetTimeInMilliseconds() > nPrintFocusHelpTimer)
            {
                CHud::SetHelpMessage(TheText.Get("WRN2_2P"), false, false, false);
                nPrintFocusHelpTimer = CTimer::GetTimeInMilliseconds() + 60000;
                nPrintFocusHelpCounter++;
            }
        }

        if (n2PlayerPedInFocus != 2 && nPrintFocusHelpTimer > 0)
            nPrintFocusHelpTimer = CTimer::GetTimeInMilliseconds() + 30000;

        OldDistBetweenPlayers = DistBetweenPlayers;
    }

    for (Int32 P = 0; P < 2; P++)
    {
        pPlayerInfo = &CWorld::Players[P];
        if (pPlayerInfo->pPed && pPlayerInfo->PlayerState == 0)  // PLAYERSTATE_PLAYING
        {
            const CTask *pTaskSimplest = pPlayerInfo->pPed->GetPedIntelligence()->GetTaskActiveSimplest();

            if (pPlayerInfo->pPed->GetPedState() == PED_DEAD ||
                (pPlayerInfo->pPed->GetPedState() == PED_DIE && pPlayerInfo->pPed->m_nPedFlags.bIsDyingStuck))
            {
                pPlayerInfo->pPed->ClearAdrenaline();
                pPlayerInfo->KillPlayer();
                GameState = GAMESTATE_DEATH;
                TimeOfLastEvent = CTimer::GetTimeInMilliseconds();
            }
            if (pPlayerInfo->pPed->GetPedState() == PED_ARRESTED)
            {
                pPlayerInfo->pPed->ClearAdrenaline();
                pPlayerInfo->ArrestPlayer();
                pPlayerInfo->pPed->Say(15, 2300, 1.0f, true, true, true);  // CONTEXT_GLOBAL_ARRESTED
                GameState = GAMESTATE_ARREST;
                TimeOfLastEvent = CTimer::GetTimeInMilliseconds();

                // the WASTED/BUSTED row
                if (P == 1 && CHud::m_BigMessage[2][0] == 0)
                {
                    char *pText = TheText.Get("BUSTED");
                    CMessages::AddBigMessage(pText, 5000, 2);
                }
            }
        }
    }

    pPlayerInfo = &CWorld::Players[0];
    switch (GameState)
    {
    case GAMESTATE_PLAYING:
        break;
    case GAMESTATE_DEATH:
    {
        CWeaponEffects::ClearCrossHairs();

        TimeSinceEvent = CTimer::GetTimeInMilliseconds() - TimeOfLastEvent;
        OldTimeSinceEvent = CTimer::GetPreviousTimeInMilliseconds() - TimeOfLastEvent;

        if (TimeSinceEvent > 3000 && OldTimeSinceEvent <= 3000)
        {
            TheCamera.SetFadeColour(0, 0, 0);
            TheCamera.Fade(2.0f, 0);  // FADE_OUT
        }

        if (TimeSinceEvent > 3000 && !TheCamera.m_bFading)
        {
            CVector Temp;

            if (!IsCoopGameGoingOn())
            {
                if (bPenaltyForDeathApplies)
                {
                    if (pPlayerInfo->bFreeHealthCare)
                    {
                        pPlayerInfo->bFreeHealthCare = false;
                    }
                    else
                    {
                        if (pPlayerInfo->Score > 0)
                        {
                            pPlayerInfo->Score = MAX(0, pPlayerInfo->Score - 100);
                        }
                        pPlayerInfo->pPed->ClearWeapons();  // PC only
                    }
                }
            }

            pPlayerInfo->PlayerState = 0;  // PLAYERSTATE_PLAYING
            GameState = GAMESTATE_PLAYING;

            if (pPlayerInfo->pPed->m_nPedFlags.bInVehicle && pPlayerInfo->pPed->m_pMyVehicle)
            {
                if (pPlayerInfo->pPed->m_pMyVehicle->pDriver == pPlayerInfo->pPed)
                {
                    if (pPlayerInfo->pPed->m_pMyVehicle->pDriver)  // CLEAR_REFERENCE
                        pPlayerInfo->pPed->m_pMyVehicle->pDriver->CleanUpOldReference(
                            (CEntity **)&pPlayerInfo->pPed->m_pMyVehicle->pDriver);
                    pPlayerInfo->pPed->m_pMyVehicle->pDriver = NULL;

                    if (pPlayerInfo->pPed->m_pMyVehicle->GetStatus() != STATUS_WRECKED)
                    {
                        pPlayerInfo->pPed->m_pMyVehicle->SetStatus(STATUS_ABANDONED);
                    }
                }
                else
                {
                    pPlayerInfo->pPed->m_pMyVehicle->RemovePassenger(pPlayerInfo->pPed);
                }
            }

            CMessages::ClearMessages(false);
            CHud::SetHelpMessage(NULL, true, false, false);
            CCarCtrl::ClearInterestingVehicleList();
            CGarages::CloseHideOutGaragesBeforeSave();
            CWorld::ClearExcitingStuffFromArea(pPlayerInfo->GetPos(), 4000.0f, true);

            vCurrentPos = pPlayerInfo->pPed->GetPosition();
            if (pPlayerInfo->pPed->m_pLastEntryExit)
            {
                pPlayerInfo->pPed->m_pLastEntryExit->GetPositionRelativeToOutsideWorld(vCurrentPos);
            }

            CRestart::FindClosestHospitalRestartPoint(vCurrentPos, &Temp, &NewHeading);

            if (IsCoopGameGoingOn())
            {
                Temp = vec2PlayerStartLocation;
                NewHeading = f2PlayerStartHeading * RADTODEG;
                RestorePedsWeapons(FindPlayerPed(0));
            }
            Remove2ndPlayerIfPresent();

            PassTime(720);

            CWorld::Players[CWorld::PlayerInFocus].TimeLastEaten = 0;

            RestorePlayerStuffDuringResurrection(pPlayerInfo->pPed, Temp, NewHeading);

            SortOutStreamingAndMemory(pPlayerInfo->pPed->GetPosition(), pPlayerInfo->pPed->GetHeading());
            TheCamera.ResetCamShakeForce();
            TheCamera.SetMotionBlur(0, 0, 0, 0, 0);
            CPad::GetPad(0)->StopShaking(0);

            CReferences::RemoveReferencesToPlayer();

            CCarCtrl::CountDownToCarsAtStart = 10;
            CPopulation::m_CountDownToPedsAtStart = 10;

            CPad::GetPad(CWorld::PlayerInFocus)->DisablePlayerControls = 0;

            if (CRestart::bFadeInAfterNextDeath)
            {
                TheCamera.SetFadeColour(0, 0, 0);
                TheCamera.Fade(3.0f, 1);  // FADE_IN
            }
            else
            {
                CRestart::bFadeInAfterNextDeath = true;
            }
        }
        break;
    }
    case GAMESTATE_ARREST:
    {
        CWeaponEffects::ClearCrossHairs();

        TimeSinceEvent = CTimer::GetTimeInMilliseconds() - TimeOfLastEvent;
        OldTimeSinceEvent = CTimer::GetPreviousTimeInMilliseconds() - TimeOfLastEvent;

        if (TimeSinceEvent > 3000 && OldTimeSinceEvent <= 3000)
        {
            TheCamera.SetFadeColour(0, 0, 0);
            TheCamera.Fade(2.0f, 0);  // FADE_OUT
        }

        // once per arrest off a mission: one time in four, status 1 and the next of the 28 bust messages (1-28),
        // else status 2
        if (!CTheScripts::IsPlayerOnAMission() && !pPlayerInfo->m_nBustedAudioStatus)
        {
            Int32 RandomInt = CGeneral::GetRandomNumberInRange(0, 4);
            if (RandomInt == 0)
            {
                pPlayerInfo->m_nBustedAudioStatus = 1;
                pPlayerInfo->m_nLastBustMessageNumber = (pPlayerInfo->m_nLastBustMessageNumber % 28) + 1;
            }
            else
            {
                pPlayerInfo->m_nBustedAudioStatus = 2;
            }
        }

        if (TimeSinceEvent >= 4000 && !TheCamera.m_bFading)
        {
            CVector Temp;

            pPlayerInfo->PlayerState = 0;  // PLAYERSTATE_PLAYING
            GameState = GAMESTATE_PLAYING;

            if (!IsCoopGameGoingOn())
            {
                Int32 Bribe;
                switch (pPlayerInfo->PlayerPedData.m_pWanted->m_WantedLevel)
                {
                case 2:
                    Bribe = 200;
                    break;
                case 3:
                    Bribe = 400;
                    break;
                case 4:
                    Bribe = 600;
                    break;
                case 5:
                    Bribe = 900;
                    break;
                case 6:
                    Bribe = 1500;
                    break;
                default:
                    Bribe = 100;
                    break;
                }

                if (bPenaltyForArrestApplies)
                {
                    if (pPlayerInfo->bGetOutOfJailFree)
                    {
                        pPlayerInfo->bGetOutOfJailFree = false;
                    }
                    else
                    {
                        if (pPlayerInfo->Score > 0)
                        {
                            pPlayerInfo->Score = MAX(0, pPlayerInfo->Score - Bribe);
                        }
                        pPlayerInfo->pPed->ClearWeapons();
                    }
                }
            }

            if (pPlayerInfo->pPed->m_nPedFlags.bInVehicle && pPlayerInfo->pPed->m_pMyVehicle)
            {
                if (pPlayerInfo->pPed->m_pMyVehicle->pDriver == pPlayerInfo->pPed)
                {
                    if (pPlayerInfo->pPed->m_pMyVehicle->pDriver)  // CLEAR_REFERENCE
                        pPlayerInfo->pPed->m_pMyVehicle->pDriver->CleanUpOldReference(
                            (CEntity **)&pPlayerInfo->pPed->m_pMyVehicle->pDriver);
                    pPlayerInfo->pPed->m_pMyVehicle->pDriver = NULL;

                    if (pPlayerInfo->pPed->m_pMyVehicle->GetStatus() != STATUS_WRECKED)
                    {
                        pPlayerInfo->pPed->m_pMyVehicle->SetStatus(STATUS_ABANDONED);
                    }
                }
                else
                {
                    pPlayerInfo->pPed->m_pMyVehicle->RemovePassenger(pPlayerInfo->pPed);
                }
            }

            CMessages::ClearMessages(false);
            CHud::SetHelpMessage(NULL, true, false, false);
            CCarCtrl::ClearInterestingVehicleList();
            CGarages::CloseHideOutGaragesBeforeSave();
            CWorld::ClearExcitingStuffFromArea(pPlayerInfo->GetPos(), 4000.0f, true);

            vCurrentPos = pPlayerInfo->pPed->GetPosition();
            if (pPlayerInfo->pPed->m_pLastEntryExit)
            {
                pPlayerInfo->pPed->m_pLastEntryExit->GetPositionRelativeToOutsideWorld(vCurrentPos);
            }

            CRestart::FindClosestPoliceRestartPoint(vCurrentPos, &Temp, &NewHeading);

            if (IsCoopGameGoingOn())
            {
                Temp = vec2PlayerStartLocation;
                NewHeading = f2PlayerStartHeading * RADTODEG;
                RestorePedsWeapons(FindPlayerPed(0));
            }
            Remove2ndPlayerIfPresent();

            PassTime(720);

            RestorePlayerStuffDuringResurrection(pPlayerInfo->pPed, Temp, NewHeading);

            SortOutStreamingAndMemory(pPlayerInfo->pPed->GetPosition(), pPlayerInfo->pPed->GetHeading());
            TheCamera.ResetCamShakeForce();
            TheCamera.SetMotionBlur(0, 0, 0, 0, 0);
            CPad::GetPad(0)->StopShaking(0);

            CReferences::RemoveReferencesToPlayer();

            CCarCtrl::CountDownToCarsAtStart = 10;
            CPopulation::m_CountDownToPedsAtStart = 10;

            CPad::GetPad(CWorld::PlayerInFocus)->DisablePlayerControls = 0;

            if (CRestart::bFadeInAfterNextArrest)
            {
                TheCamera.SetFadeColour(0, 0, 0);
                TheCamera.Fade(3.0f, 1);  // FADE_IN
            }
            else
            {
                CRestart::bFadeInAfterNextArrest = true;
            }
        }
        break;
    }
    case GAMESTATE_FAILEDMISSION:
    case GAMESTATE_PASSEDMISSION:
    {
        TimeSinceEvent = CTimer::GetTimeInMilliseconds() - TimeOfLastEvent;
        OldTimeSinceEvent = CTimer::GetPreviousTimeInMilliseconds() - TimeOfLastEvent;

        if (TimeSinceEvent > 3000 && OldTimeSinceEvent <= 3000)
        {
            TheCamera.SetFadeColour(0, 0, 0);
            TheCamera.Fade(2.0f, 0);  // FADE_OUT
        }

        if (TimeSinceEvent > 3000 && !TheCamera.m_bFading)
        {
            CVector Temp;

            pPlayerInfo->PlayerState = 0;  // PLAYERSTATE_PLAYING
            GameState = GAMESTATE_PLAYING;

            if (pPlayerInfo->pPed->m_nPedFlags.bInVehicle && pPlayerInfo->pPed->m_pMyVehicle)
            {
                if (pPlayerInfo->pPed->m_pMyVehicle->pDriver == pPlayerInfo->pPed)
                {
                    if (pPlayerInfo->pPed->m_pMyVehicle->pDriver)  // CLEAR_REFERENCE
                        pPlayerInfo->pPed->m_pMyVehicle->pDriver->CleanUpOldReference(
                            (CEntity **)&pPlayerInfo->pPed->m_pMyVehicle->pDriver);
                    pPlayerInfo->pPed->m_pMyVehicle->pDriver = NULL;

                    if (pPlayerInfo->pPed->m_pMyVehicle->GetStatus() != STATUS_WRECKED)
                    {
                        pPlayerInfo->pPed->m_pMyVehicle->SetStatus(STATUS_ABANDONED);
                    }
                }
                else
                {
                    pPlayerInfo->pPed->m_pMyVehicle->RemovePassenger(pPlayerInfo->pPed);
                }
            }

            CMessages::ClearMessages(false);
            CCarCtrl::ClearInterestingVehicleList();
            CGarages::CloseHideOutGaragesBeforeSave();
            CWorld::ClearExcitingStuffFromArea(pPlayerInfo->GetPos(), 4000.0f, true);

            vCurrentPos = pPlayerInfo->pPed->GetPosition();
            if (pPlayerInfo->pPed->m_pLastEntryExit)
            {
                pPlayerInfo->pPed->m_pLastEntryExit->GetPositionRelativeToOutsideWorld(vCurrentPos);
            }

            CRestart::FindClosestPoliceRestartPoint(vCurrentPos, &Temp, &NewHeading);

            if (IsCoopGameGoingOn())
            {
                Temp = vec2PlayerStartLocation;
                NewHeading = f2PlayerStartHeading * RADTODEG;
                RestorePedsWeapons(FindPlayerPed(0));
            }
            Remove2ndPlayerIfPresent();

            RestorePlayerStuffDuringResurrection(pPlayerInfo->pPed, Temp, NewHeading);

            SortOutStreamingAndMemory(pPlayerInfo->pPed->GetPosition(), pPlayerInfo->pPed->GetHeading());
            TheCamera.ResetCamShakeForce();
            TheCamera.SetMotionBlur(0, 0, 0, 0, 0);
            CPad::GetPad(0)->StopShaking(0);

            CReferences::RemoveReferencesToPlayer();

            CCarCtrl::CountDownToCarsAtStart = 10;
            CPopulation::m_CountDownToPedsAtStart = 10;

            CPad::GetPad(CWorld::PlayerInFocus)->DisablePlayerControls = 0;

            TheCamera.SetFadeColour(0, 0, 0);
            TheCamera.Fade(3.0f, 1);  // FADE_IN
        }
        break;
    }
    }

    if (bLimitPlayerDistance && CWorld::Players[0].pPed && CWorld::Players[1].pPed)
    {
        CVector VecToOther;
        float PlayerDist;

        PlayerDist =
            CMaths::Sqrt((CWorld::Players[0].pPed->GetPosition().x - CWorld::Players[1].pPed->GetPosition().x) *
                             (CWorld::Players[0].pPed->GetPosition().x - CWorld::Players[1].pPed->GetPosition().x) +
                         (CWorld::Players[0].pPed->GetPosition().y - CWorld::Players[1].pPed->GetPosition().y) *
                             (CWorld::Players[0].pPed->GetPosition().y - CWorld::Players[1].pPed->GetPosition().y));

        if (PlayerDist > MaxPlayerDistance)
        {
            VecToOther = CWorld::Players[1].pPed->GetPosition() - CWorld::Players[0].pPed->GetPosition();
            VecToOther.Normalise();

            StopPlayerMovingFromDirection(0, VecToOther);
            VecToOther = -VecToOther;
            StopPlayerMovingFromDirection(1, VecToOther);
        }
    }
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

// Equivalent: the crack moved this function and reassembled it with a near je after cmp ecx, 9 at +56, where cl's is
// short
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

void CGameLogic::SetPlayerWantedLevelForForbiddenTerritories(bool bAlways)
{
    if (bAlways || (CTimer::m_FrameCounter & 31) == 18)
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

#ifdef NONMATCHING
// the original has a frame of 0x18, keeps x on the x87 stack and copies y and z through memory. A Dist vector and a
// Bridge float, the DWARF's names, don't get that
// Also tried (nslot, 2026-11-12): class-type locals declared at the function's top or declared and then assigned, each
// function-scope local moved into the innermost block that holds its uses or into a block of its own, and chained
// assignments split: no change.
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

// Equivalent: the crack moved this function and reassembled it, with 3 bytes of padding before the loop where cl has 7
// and junk after the ret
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

void CGameLogic::RestorePlayerStuffDuringResurrection(CPlayerPed *pPlayerPed, CVector NewCoors, float NewHeading)
{
    CPlayerInfo *pPlayer;

    ClearSkip(false);

    if (pPlayerPed->m_nHealth <= 0.0f)
        CStats::UpdateStatsOnRespawn();

    pPlayer = pPlayerPed->GetPlayerInfoForThisPlayerPed();
    pPlayerPed->m_nHealth = pPlayer->MaxHealth;
    pPlayerPed->m_nArmour = 0.0f;
    pPlayerPed->m_nFlags.bIsVisible = true;
    pPlayerPed->m_nTimeOfDeath = 0;
    pPlayerPed->m_nPedFlags.bDoBloodyFootprints = false;
    pPlayerPed->m_nPhysicalFlags.bRenderScorched = false;

    pPlayerPed->GetPlayerData()->m_nDrunkenness = 0;
    pPlayerPed->GetPlayerData()->m_bFadeDrunkenness = false;
    CMBlur::ClearDrunkBlur();
    pPlayerPed->GetPlayerData()->m_nDrugLevel = 0;

    pPlayerPed->ClearAdrenaline();
    pPlayerPed->ResetSprintEnergy();

    if (pPlayerPed->m_pFire)
    {
        pPlayerPed->m_pFire->m_bCreatedByScript = false;
        pPlayerPed->m_pFire->Extinguish();
        pPlayerPed->m_pFire = NULL;
    }

    pPlayerPed->m_PedAudioEntity.TurnOffJetPack();

    pPlayerPed->m_nPedFlags.bInVehicle = false;
    if (pPlayerPed->m_pMyVehicle)  // CLEAR_REFERENCE
        pPlayerPed->m_pMyVehicle->CleanUpOldReference((CEntity **)&pPlayerPed->m_pMyVehicle);
    pPlayerPed->m_pMyVehicle = NULL;

    pPlayerPed->GetPlayerWanted()->Reset();

    pPlayerPed->RestartNonPartialAnims();

    pPlayer->MakePlayerSafe(false, 10000.0f);

    pPlayerPed->m_nFlags.bRemoveFromWorld = false;
    pPlayerPed->ClearWeaponTarget();
    pPlayerPed->SetInitialState(false);
    pPlayerPed->m_acquaintances = CPedType::GetPedTypeAcquaintances(pPlayerPed->GetPedType());

    CCarCtrl::ClearInterestingVehicleList();

    pPlayerPed->Teleport(NewCoors + CVector(0.0f, 0.0f, 1.0f), false);
    pPlayerPed->SetMoveSpeed(0.0f, 0.0f, 0.0f);

    // a local for the two headings and the conversion again for SetHeading, where Android converts NewHeading in
    // place: the original keeps the value on the x87 stack for both stores and copies it to a local of its own
    float Heading = NewHeading * (PI / 180.0f);
    pPlayerPed->m_fCurrentHeading = Heading;
    pPlayerPed->m_fDesiredHeading = Heading;
    pPlayerPed->SetHeading(NewHeading * (PI / 180.0f));

    CTheScripts::ClearSpaceForMissionEntity(NewCoors, pPlayerPed);
    CWorld::ClearExcitingStuffFromArea(NewCoors, 4000.0f, true);
    pPlayerPed->RestoreHeadingRate();

    pPlayerPed->SetAreaCode(0);  // AREA_MAIN_MAP
    pPlayerPed->m_pLastEntryExit = NULL;
    CEntryExitManager::ClearEntryExitStack();

    CGame::currArea = 0;
    CPopulation::bInPoliceStation = false;
    CStreaming::RemoveBuildingsNotInArea(0);

    TheCamera.SetCameraDirectlyBehindForFollowPed_CamOnAString();
    TheCamera.RestoreWithJumpCut();

    CReferences::RemoveReferencesToPlayer();
    CGarages::PlayerArrestedOrDied();
    CStats::SetStatValue(176, 0.0f);  // KILLS_SINCE_LAST_CHECKPOINT

    CShopping::RemoveLoadedShop();

    CWorld::Remove(pPlayerPed);
    CWorld::Add(pPlayerPed);

    CHud::ResetWastedText();

    CStreaming::StreamZoneModels(NewCoors);
    CPostEffects::m_waterEnable = false;

    CTimeCycle::StopExtraColour(false);
    CPostEffects::ScriptResetForEffects();  // where Android has EffectsOff

    CPedClothesDesc *pClothes = pPlayerPed->GetPlayerData()->m_pClothes;

    if (pClothes->GetModel(CLOTHES_EXTRA1))
    {
        pClothes->SetTextureAndModel((UInt32)0, (UInt32)0, CLOTHES_TEX_EXTRA1);
        CClothes::RebuildPlayer(pPlayerPed, false);
    }
    else
        CClothes::RebuildPlayerIfNeeded(pPlayerPed);

    CAudioZones::Update(true, NewCoors);
    AudioEngine.StopPoliceScanner(true);
    CWaterLevel::FindNearestWaterAndItsFlow();
    TheCamera.DistanceToWater = 99999.9f;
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

void CGameLogic::UpdateSkip()
{
    if (SkipState == SK_READY_TO_GO && (FindPlayerCoors(-1) - SkipDestination).Magnitude2D() < 25.0f)
    {
        SkipState = SK_INACTIVE;
    }

    // after mission first, where Android tests SK_READY_TO_GO first
    if ((SkipState == SK_READY_TO_GO_AFTER_MISSION || SkipState == SK_READY_TO_GO) &&
        CTimer::GetTimeInMilliseconds() > SkipTimer + 35000)
    {
        SkipState = SK_INACTIVE;
    }

    switch (SkipState)
    {
    case SK_READY_TO_GO:
    case SK_READY_TO_GO_AFTER_MISSION:
        // PC takes the skip on the d-pad's right, where Android only asks SkipCanBeActivated
        if (SkipCanBeActivated() && CPad::GetPad(0)->DPadRightJustDown() &&
            !FindPlayerPed(-1)->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_LEAVE_CAR))
        {
            SkipState = SK_FADEOUT;
            CPad::GetPad(0)->DisableControlsShortCut();
            TheCamera.SetFadeColour(0, 0, 0);
            TheCamera.Fade(2.5f, 0);  // FADE_OUT
            SkipTimer = CTimer::GetTimeInMilliseconds() + 3000;
            CMessages::AddBigMessage(TheText.Get("SKIP"), 4500, 1);
        }
        break;
    case SK_FADEOUT:
        if (CTimer::GetTimeInMilliseconds() > SkipTimer)
        {
            float Distance;

            CTimer::Suspend();
            CStreaming::LoadSceneCollision(SkipDestination);
            CStreaming::LoadScene(SkipDestination);
            Distance = (SkipDestination - FindPlayerCoors(-1)).Magnitude2D();

            if (FindPlayerVehicle(-1, false))
            {
                CTheScripts::ClearSpaceForMissionEntity(SkipDestination, FindPlayerVehicle(-1, false));
                FindPlayerVehicle(-1, false)->Teleport(SkipDestination, false);
                FindPlayerVehicle(-1, false)->SetHeading(SkipDestinationOrientation * (PI / 180.0f));
                if (FindPlayerVehicle(-1, false)->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
                {
                    ((CBike *)FindPlayerVehicle(-1, false))->PlaceOnRoadProperly();
                }
                else if (FindPlayerVehicle(-1, false)->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
                {
                    ((CAutomobile *)FindPlayerVehicle(-1, false))->PlaceOnRoadProperly();
                }
                FindPlayerVehicle(-1, false)->SetMoveSpeed(FindPlayerVehicle(-1, false)->GetMatrix().GetForward() *
                                                           0.4f);
                TheCamera.Cams[TheCamera.ActiveCam].Beta = FindPlayerVehicle(-1, false)->GetHeading() - HALFPI;
            }
            else
            {
                CTheScripts::ClearSpaceForMissionEntity(SkipDestination, FindPlayerPed(-1));
                FindPlayerPed(-1)->Teleport(SkipDestination, false);
                FindPlayerPed(-1)->GetPosition().z =
                    CWorld::FindGroundZForCoord(SkipDestination.x, SkipDestination.y) + 1.0f;
            }

            SkipTimer = CTimer::GetTimeInMilliseconds() + 1500;
            CHud::SetMessage(NULL);
            CTimer::Resume();
            PassTime(Distance / 20.0f + 23.0f);
            if (SkipToBeFinishedByScript)
            {
                SkipState = SK_WAITING_FOR_SCRIPT_TO_FADE_IN;
                CPad::GetPad(0)->EnableControlsShortCut();
            }
            else
            {
                TheCamera.SetFadeColour(0, 0, 0);
                TheCamera.Fade(1.5f, 1);  // FADE_IN
                SkipState = SK_FADEIN;
            }
        }
        break;
    case SK_FADEIN:
        if (CTimer::GetTimeInMilliseconds() > SkipTimer)
        {
            SkipState = SK_INACTIVE;
            CPad::GetPad(0)->EnableControlsShortCut();
        }
        break;
    }
}

// Equivalent: the crack moved this function and reassembled it, with 2 bytes of padding before the loop against cl's 3,
// [esi + eax + 5a0h] for [eax + esi + 5a0h] and junk after the ret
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
