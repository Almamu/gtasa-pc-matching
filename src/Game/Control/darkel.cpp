#include <stdio.h>
#include "darkel.h"
#include "gamelogic.h"
#include "gangwars.h"
#include "../Audio/AudioEngine.h"
#include "replay.h"
#include "../Core/Debug.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../FrontEnd/hud.h"
#include "../FrontEnd/hud_colour.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedType.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/PopCycle.h"
#include "../Peds/population.h"
#include "../Renderer/font.h"
#include "../Text/messages.h"
#include "../Text/text.h"
#include "../skeleton/skeleton.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/Weapon.h"
#include "../Weapons/WeaponInfo.h"

// a size on a 640x448 screen scaled to this one, as in hud.cpp: the names are ours
#define HUD_X(a) ((a) * (RsGlobal.screenWidth / 640.0f))
#define HUD_Y(a) ((a) * (RsGlobal.screenHeight / 448.0f))

uint16 CDarkel::Status;
eWeaponType CDarkel::WeaponType;
int32 CDarkel::ModelToKill;
int32 CDarkel::ModelToKill2;
int32 CDarkel::ModelToKill3;
int32 CDarkel::ModelToKill4;
int32 CDarkel::KillsNeeded;
int32 CDarkel::TimeLimit;
int32 CDarkel::PreviousTime;
uint32 CDarkel::TimeOfFrenzyStart;
eWeaponType CDarkel::InterruptedWeaponTypeSelected;
eWeaponType CDarkel::InterruptedWeaponType;
int32 CDarkel::AmmoInterruptedWeapon;
GxtChar *CDarkel::pStartMessage;
int16 CDarkel::RegisteredKills[800][2];
bool CDarkel::bStandardSoundAndMessages;
bool CDarkel::bNeedHeadShot;
bool CDarkel::bProperKillFrenzy;

void CDarkel::Init()
{
    Status = 0;
}

void CDarkel::Update()
{
    int32 TimeLeft;
    int32 NewTimeInSeconds;

    switch (Status)
    {
    case 1:
    case 4:
        TimeLeft = TimeLimit - (CTimer::m_snTimeInMilliseconds - TimeOfFrenzyStart);

        if ((TimeLeft <= 0 && TimeLimit >= 0) || (Status == 4 && !CWorld::Players[1].pPed))
        {
            if (Status == 4)
            {
                CGameLogic::GameState = 3;
                CGameLogic::TimeOfLastEvent = CTimer::m_snTimeInMilliseconds;
            }

            Status = 3;
            CPopulation::m_AllRandomPedsThisType = -1;
            TimeOfFrenzyStart = CTimer::m_snTimeInMilliseconds;

            DealWithWeaponChangeAtEndOfFrenzy();
        }
        else
        {
            NewTimeInSeconds = TimeLeft / 1000;

            if (NewTimeInSeconds != PreviousTime)
            {
                if (PreviousTime < 12)
                {
                    AudioEngine.ReportFrontendAudioEvent(33, 0.0f, 1.0f);
                }
                PreviousTime = NewTimeInSeconds;
            }
        }

        if (KillsNeeded <= 0)
        {
            if (Status == 4)
            {
                CGameLogic::GameState = 4;
                CGameLogic::TimeOfLastEvent = CTimer::m_snTimeInMilliseconds;
            }

            Status = 2;
            CPopulation::m_AllRandomPedsThisType = -1;

            if (bProperKillFrenzy)
                CStats::IncrementStat(168, 1.0f);
            TimeOfFrenzyStart = CTimer::m_snTimeInMilliseconds;
            FindPlayerPed(-1)->SetWantedLevel(0);

            DealWithWeaponChangeAtEndOfFrenzy();
        }
    }
}

#ifdef NONMATCHING
// (na5, 2026-11-12) Also no change: parentheses round each of the 51 variables and literals of the HUD block, one at a
// time; the kills sum as `(148.0f * scale) + (20.0f * scale)` or either product alone bracketed; HUD_Y with a `(float)`
// cast, the scale first, or both. Without the macro's parentheses round its argument cl factors the sum (236).
// (ntiny, 2026-11-12) Also no change: `HUD_Y(148.0f) + 20.0f * (screenHeight / 448.0f)`, casts on
// GetYPosBasedOnHealth's constant arguments, PlayerInFocus in a local (381 bytes), fTimeY's inner HUD_Y bracketed (7
// bytes).
// The same but for one swap: for the kills line, the original has faddp and then the push ecx that makes room for the
// float argument, where this has push ecx first. Writing the scale as RsGlobal.screenHeight / 448.0f instead of HUD_Y(1.0f)
// moves the faddp ahead of the mov dl of PlayerInFocus instead, so it's scheduling. Tried a local for the sum, the terms
// swapped, the locals declared first, and 0 to 65 forward declarations at the top of the file, which changed nothing
// Also tried (2026-11-12): the kills line's sum in brackets (whole, each term), HUD_Y written out, the terms swapped,
// the sum in a local, Android's TimeExpired read once ahead of the branches, 1-8 valued locals, brackets round every
// call of each inline in turn and a parentheses search with product terms (nr2/pg3.py): no change.
void CDarkel::DrawMessages()
{
    uint32 TimeExpired;

    if (CReplay::Mode == 1)
        return;

    switch (Status)
    {
    case 1:
    case 4:
    {
        if (bStandardSoundAndMessages)
        {
            TimeExpired = CTimer::m_snTimeInMilliseconds - TimeOfFrenzyStart;
            if (TimeExpired >= 3000)
            {
                if (TimeExpired < 11000 && pStartMessage)
                    CMessages::AddBigMessage((char *)pStartMessage, 3000, 0);
            }
        }
        else
        {
            TimeExpired = CTimer::m_snTimeInMilliseconds - TimeOfFrenzyStart;
            if (TimeExpired < 8000)
            {
                if (pStartMessage)
                    CMessages::AddBigMessage((char *)pStartMessage, 3000, 0);
            }
        }

        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetScale(HUD_X(0.5f), HUD_Y(1.0f));
        CFont::SetOrientation(2);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetFontStyle(2);
        CFont::SetWrapx(HUD_X(640.0f));
        CFont::SetEdge(2);
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetColor(HudColour.GetRGBA(4));

        float fTimeY = CHud::GetYPosBasedOnHealth(1, CHud::GetYPosBasedOnHealth(CWorld::PlayerInFocus, HUD_Y(148.0f), 12), 12);
        float fKillsY = CHud::GetYPosBasedOnHealth(
            1, CHud::GetYPosBasedOnHealth(CWorld::PlayerInFocus, HUD_Y(148.0f) + HUD_Y(20.0f), 12), 12);
        if (CWorld::Players[1].pPed)
        {
            fTimeY += HUD_Y(72.0f);
            fKillsY += HUD_Y(72.0f);
        }

        if (TimeLimit >= 0)
        {
            uint32 TimeLeft = TimeLimit - (CTimer::m_snTimeInMilliseconds - TimeOfFrenzyStart);
            sprintf(gString, "%d:%02d", TimeLeft / 60000, TimeLeft % 60000 / 1000);
            AsciiToGxtChar(gString, gGxtString);
            if (TimeLeft > 4000 || CTimer::m_FrameCounter & 1)
                CFont::PrintString(RsGlobal.screenWidth - HUD_X(32.0f), fTimeY, gGxtString);
        }

        sprintf(gString, "%d", KillsNeeded >= 0 ? KillsNeeded : 0);
        AsciiToGxtChar(gString, gGxtString);
        CFont::PrintString(RsGlobal.screenWidth - HUD_X(32.0f), fKillsY, gGxtString);
        break;
    }
    case 2:
        if (bStandardSoundAndMessages)
        {
            TimeExpired = CTimer::m_snTimeInMilliseconds - TimeOfFrenzyStart;
            if (TimeExpired < 5000)
                CMessages::AddBigMessage(TheText.Get("KILLPA"), 3000, 0);
        }
        break;
    case 3:
        return;
    }
}
#endif

uint16 CDarkel::ReadStatus()
{
    return Status;
}

// Equivalent: The same but for one encoding: the original's cmp ax, 1 and cmp ax, 4 are 66 83 F8 imm8, and cl here gives 66 3D imm16, as it
// does in ResetOnPlayerDeath, which matches. Tried a local copy, casts on either side, enums, char constants, an if, inline
// functions, and a switch (that goes through movzx)
bool CDarkel::FrenzyOnGoing()
{
    return Status == 1 || Status == 4;
}

void CDarkel::ResetOnPlayerDeath()
{
    CHud::SetHelpMessage(NULL, true, false, false);

    if (Status == 1 || Status == 4)
    {
        Status = 3;
        CPopulation::m_AllRandomPedsThisType = -1;
        TimeOfFrenzyStart = CTimer::m_snTimeInMilliseconds;

        DealWithWeaponChangeAtEndOfFrenzy();
    }
}

void CDarkel::FailKillFrenzy()
{
    if (Status == 4)
    {
        CGameLogic::GameState = 3;
        CGameLogic::TimeOfLastEvent = CTimer::m_snTimeInMilliseconds;
    }

    ResetOnPlayerDeath();
}

void CDarkel::RegisterKillByPlayer(const CPed *pKilledPed, eWeaponType WeaponUsed, bool bHeadShot, int32 PlayerNo)
{
    bool8 bMatchFound = false;

    switch (pKilledPed->GetPedType())
    {
    case PEDTYPE_COP:
    case PEDTYPE_DEALER:
        CStats::IncrementStat(68, 1.5f);
        break;
    case PEDTYPE_GANG1:
    case PEDTYPE_GANG3:
    case PEDTYPE_GANG4:
    case PEDTYPE_GANG5:
    case PEDTYPE_GANG6:
    case PEDTYPE_GANG7:
    case PEDTYPE_GANG8:
    case PEDTYPE_GANG9:
    case PEDTYPE_GANG10:
        CStats::IncrementStat(68, 0.75f);
        CStats::IncrementStat(239, 1.0f);
        break;
    case PEDTYPE_GANG2:
        CStats::DecrementStat(68, 5.0f);
        CStats::IncrementStat(240, 1.0f);

        if (CPedGroups::ms_groups[FindPlayerPed(-1)->GetPlayerData()->m_PlayerGroup].GetGroupMembership()->IsMember(
                pKilledPed))
        {
            CStats::IncrementStat(163, 1.0f);
            CStats::DisplayScriptStatUpdateMessage(0, 336, 1.0f);
        }
        break;
    }

    if (Status == 1 || Status == 4)
    {
        if (((WeaponType == WEAPONTYPE_ANYMELEE || WeaponType == WEAPONTYPE_ANYWEAPON) &&
             CheckDamagedWeaponType(WeaponUsed, WeaponType)) ||
            WeaponUsed == WeaponType || WeaponUsed == WEAPONTYPE_EXPLOSION ||
            (WeaponUsed == WEAPONTYPE_UZI_DRIVEBY && WeaponType == WEAPONTYPE_MICRO_UZI) ||
            (WeaponUsed == WEAPONTYPE_RAMMEDBYCAR && WeaponType == WEAPONTYPE_RUNOVERBYCAR) ||
            (WeaponUsed == WEAPONTYPE_RUNOVERBYCAR && WeaponType == WEAPONTYPE_RAMMEDBYCAR) ||
            (WeaponUsed == WEAPONTYPE_FLAMETHROWER && WeaponType == WEAPONTYPE_MOLOTOV))
        {
            if (ThisPedShouldBeKilledForFrenzy(pKilledPed))
            {
                if (!bNeedHeadShot || bHeadShot)
                {
                    KillsNeeded--;

                    AudioEngine.ReportFrontendAudioEvent(43, 0.0f, 1.0f);
                }
            }

            if (pKilledPed->GetPedType() == PEDTYPE_COP)
            {
                CStats::IncrementStat(206, 1.0f);
            }
            else
            {
                CStats::IncrementStat(205, 1.0f);
            }
        }
    }

    RegisteredKills[pKilledPed->GetModelIndex()][PlayerNo]++;

    CStats::IncrementStat(121, 1.0f);

    if (pKilledPed->m_nPedFlags.bChrisCriminal)
        CStats::PedsKilledOfThisType[PEDTYPE_CRIMINAL]++;
    else
        CStats::PedsKilledOfThisType[pKilledPed->GetPedType()]++;

    if (bHeadShot)
        CStats::IncrementStat(130, 1.0f);
    CStats::IncrementStat(176, 1.0f);

    if (PlayerNo == 0 && !CWorld::Players[PlayerNo].pPed->m_nPedFlags.bInVehicle)
        CGangWars::AddKillToProvocation(pKilledPed->GetPedType());

    if (pKilledPed->GetPedType() >= PEDTYPE_DEALER)
        CPopCycle::PlayerKilledADealer();
}

bool CDarkel::CheckDamagedWeaponType(int32 DamagedBy, int32 GeneralWeaponType)
{
    if (DamagedBy == -1)
        return false;

    if (GeneralWeaponType == WEAPONTYPE_ANYMELEE)
    {
        switch (DamagedBy)
        {
        case WEAPONTYPE_UNARMED:
        case WEAPONTYPE_BRASSKNUCKLE:
        case WEAPONTYPE_GOLFCLUB:
        case WEAPONTYPE_NIGHTSTICK:
        case WEAPONTYPE_KNIFE:
        case WEAPONTYPE_BASEBALLBAT:
        case WEAPONTYPE_SHOVEL:
        case WEAPONTYPE_POOL_CUE:
        case WEAPONTYPE_KATANA:
        case WEAPONTYPE_CHAINSAW:
        case WEAPONTYPE_DILDO1:
        case WEAPONTYPE_DILDO2:
        case WEAPONTYPE_VIBE1:
        case WEAPONTYPE_VIBE2:
        case WEAPONTYPE_FLOWERS:
        case WEAPONTYPE_CANE:
            return true;
        case WEAPONTYPE_GRENADE:
        case WEAPONTYPE_TEARGAS:
        case WEAPONTYPE_MOLOTOV:
        case WEAPONTYPE_ROCKET:
        case WEAPONTYPE_ROCKET_HS:
        case WEAPONTYPE_FREEFALL_BOMB:
        case WEAPONTYPE_PISTOL:
        case WEAPONTYPE_PISTOL_SILENCED:
        case WEAPONTYPE_DESERT_EAGLE:
        case WEAPONTYPE_SHOTGUN:
        case WEAPONTYPE_SAWNOFF_SHOTGUN:
        case WEAPONTYPE_SPAS12_SHOTGUN:
        case WEAPONTYPE_MICRO_UZI:
        case WEAPONTYPE_MP5:
        case WEAPONTYPE_AK47:
        case WEAPONTYPE_M4:
        case WEAPONTYPE_TEC9:
        case WEAPONTYPE_COUNTRYRIFLE:
        case WEAPONTYPE_SNIPERRIFLE:
        case WEAPONTYPE_ROCKETLAUNCHER:
        case WEAPONTYPE_ROCKETLAUNCHER_HS:
        case WEAPONTYPE_FLAMETHROWER:
        case WEAPONTYPE_MINIGUN:
        case WEAPONTYPE_REMOTE_SATCHEL_CHARGE:
        case WEAPONTYPE_DETONATOR:
        case WEAPONTYPE_SPRAYCAN:
        case WEAPONTYPE_EXTINGUISHER:
        case WEAPONTYPE_CAMERA:
        case WEAPONTYPE_NIGHTVISION:
        case WEAPONTYPE_INFRARED:
        case WEAPONTYPE_PARACHUTE:
        case WEAPONTYPE_LAST_WEAPONTYPE:
        case WEAPONTYPE_ARMOUR:
        case WEAPONTYPE_RAMMEDBYCAR:
        case WEAPONTYPE_RUNOVERBYCAR:
        case WEAPONTYPE_EXPLOSION:
        case WEAPONTYPE_UZI_DRIVEBY:
        case WEAPONTYPE_DROWNING:
        case WEAPONTYPE_FALL:
        case WEAPONTYPE_UNIDENTIFIED:
        case WEAPONTYPE_FLARE:
            return false;
        }
    }
    else if (GeneralWeaponType == WEAPONTYPE_ANYWEAPON)
    {
        switch (DamagedBy)
        {
        case WEAPONTYPE_UNARMED:
        case WEAPONTYPE_BRASSKNUCKLE:
        case WEAPONTYPE_GOLFCLUB:
        case WEAPONTYPE_NIGHTSTICK:
        case WEAPONTYPE_KNIFE:
        case WEAPONTYPE_BASEBALLBAT:
        case WEAPONTYPE_SHOVEL:
        case WEAPONTYPE_POOL_CUE:
        case WEAPONTYPE_KATANA:
        case WEAPONTYPE_CHAINSAW:
        case WEAPONTYPE_DILDO1:
        case WEAPONTYPE_DILDO2:
        case WEAPONTYPE_VIBE1:
        case WEAPONTYPE_VIBE2:
        case WEAPONTYPE_FLOWERS:
        case WEAPONTYPE_CANE:
        case WEAPONTYPE_GRENADE:
        case WEAPONTYPE_TEARGAS:
        case WEAPONTYPE_MOLOTOV:
        case WEAPONTYPE_ROCKET:
        case WEAPONTYPE_ROCKET_HS:
        case WEAPONTYPE_FREEFALL_BOMB:
        case WEAPONTYPE_PISTOL:
        case WEAPONTYPE_PISTOL_SILENCED:
        case WEAPONTYPE_DESERT_EAGLE:
        case WEAPONTYPE_SHOTGUN:
        case WEAPONTYPE_SAWNOFF_SHOTGUN:
        case WEAPONTYPE_SPAS12_SHOTGUN:
        case WEAPONTYPE_MICRO_UZI:
        case WEAPONTYPE_MP5:
        case WEAPONTYPE_AK47:
        case WEAPONTYPE_M4:
        case WEAPONTYPE_TEC9:
        case WEAPONTYPE_COUNTRYRIFLE:
        case WEAPONTYPE_SNIPERRIFLE:
        case WEAPONTYPE_ROCKETLAUNCHER:
        case WEAPONTYPE_ROCKETLAUNCHER_HS:
        case WEAPONTYPE_FLAMETHROWER:
        case WEAPONTYPE_MINIGUN:
        case WEAPONTYPE_REMOTE_SATCHEL_CHARGE:
        case WEAPONTYPE_DETONATOR:
        case WEAPONTYPE_SPRAYCAN:
        case WEAPONTYPE_EXTINGUISHER:
        case WEAPONTYPE_CAMERA:
        case WEAPONTYPE_NIGHTVISION:
        case WEAPONTYPE_INFRARED:
        case WEAPONTYPE_EXPLOSION:
        case WEAPONTYPE_UZI_DRIVEBY:
            return true;
        case WEAPONTYPE_PARACHUTE:
        case WEAPONTYPE_LAST_WEAPONTYPE:
        case WEAPONTYPE_ARMOUR:
        case WEAPONTYPE_RAMMEDBYCAR:
        case WEAPONTYPE_RUNOVERBYCAR:
        case WEAPONTYPE_DROWNING:
        case WEAPONTYPE_FALL:
        case WEAPONTYPE_UNIDENTIFIED:
        case WEAPONTYPE_FLARE:
            return false;
        }
    }

    return false;
}

// Equivalent: The same but for one encoding: the original's cmp ax, 1 and cmp ax, 4 are 66 83 F8 imm8, and cl here gives 66 3D imm16, as it
// does in ResetOnPlayerDeath, which matches. Tried a local copy, casts on either side, enums, char constants, an if, inline
// functions, and a switch (that goes through movzx)
bool CDarkel::ThisPedShouldBeKilledForFrenzy(const CPed *pPed)
{
    if (Status == 1 || Status == 4)
    {
        if (ModelToKill == -1 || pPed->GetModelIndex() == ModelToKill || pPed->GetModelIndex() == ModelToKill2 ||
            pPed->GetModelIndex() == ModelToKill3 || pPed->GetModelIndex() == ModelToKill4)
        {
            if (pPed->GetPedType() != PEDTYPE_PLAYER1 && pPed->GetPedType() != PEDTYPE_PLAYER2)
                return true;
        }
    }
    return false;
}

void CDarkel::RegisterKillNotByPlayer(const CPed *pKilledPed, eWeaponType WeaponUsed)
{
    if (pKilledPed != FindPlayerPed(-1) &&
        CPedGroups::ms_groups[FindPlayerPed(-1)->GetPlayerData()->m_PlayerGroup].GetGroupMembership()->IsMember(
            pKilledPed))
    {
        CStats::DecrementStat(68, 2.0f);
        CStats::IncrementStat(163, 1.0f);
        CStats::DisplayScriptStatUpdateMessage(0, 336, 1.0f);
    }

    CStats::IncrementStat(120, 1.0f);

    switch (pKilledPed->GetPedType())
    {
    case PEDTYPE_GANG1:
    case PEDTYPE_GANG3:
    case PEDTYPE_GANG4:
    case PEDTYPE_GANG5:
    case PEDTYPE_GANG6:
    case PEDTYPE_GANG7:
    case PEDTYPE_GANG8:
    case PEDTYPE_GANG9:
    case PEDTYPE_GANG10:
        CStats::IncrementStat(239, 1.0f);
        break;
    case PEDTYPE_GANG2:
        CStats::IncrementStat(240, 1.0f);
        break;
    }
}

void CDarkel::RegisterCarBlownUpByPlayer(CVehicle *pDestroyedAuto, int32 Player)
{
    if (ThisVehicleShouldBeKilledForFrenzy(pDestroyedAuto))
    {
        KillsNeeded--;

        AudioEngine.ReportFrontendAudioEvent(43, 0.0f, 1.0f);
    }

    RegisteredKills[pDestroyedAuto->GetModelIndex()][Player]++;

    switch (pDestroyedAuto->GetVehicleAppearance())
    {
    case 4:
        CStats::IncrementStat(123, 1.0f);
        break;
    case 1:
    case 2:
        CStats::IncrementStat(122, 1.0f);
        break;
    case 3:
    case 5:
        CStats::IncrementStat(124, 1.0f);
        break;
    }

    if (Status == 1 || Status == 4)
    {
        if (pDestroyedAuto->GetModelIndex() == 432)
        {
            CStats::IncrementStat(209, 1.0f);
        }
        else if (pDestroyedAuto->IsLawEnforcementVehicle())
        {
            CStats::IncrementStat(208, 1.0f);
        }
        else
        {
            CStats::IncrementStat(207, 1.0f);
        }
    }
}

// Equivalent: The same but for one encoding: the original's cmp ax, 1 and cmp ax, 4 are 66 83 F8 imm8, and cl here gives 66 3D imm16, as it
// does in ResetOnPlayerDeath, which matches. Tried a local copy, casts on either side, enums, char constants, an if, inline
// functions, and a switch (that goes through movzx)
bool CDarkel::ThisVehicleShouldBeKilledForFrenzy(const CVehicle *pVeh)
{
    if (Status == 1 || Status == 4)
    {
        if (ModelToKill == -2 || pVeh->GetModelIndex() == ModelToKill || pVeh->GetModelIndex() == ModelToKill2 ||
            pVeh->GetModelIndex() == ModelToKill3 || pVeh->GetModelIndex() == ModelToKill4 ||
            (ModelToKill == -3 && pVeh->m_vehicleType == 9))
            return true;
    }
    return false;
}

void CDarkel::StartFrenzy(eWeaponType ArgWeaponType, int32 ArgTimeLimit, uint16 NumKillsRequired, int32 ArgModelToKill,
                          GxtChar *pArgStartMessage, int32 Arg2ndModelToKill, int32 Arg3rdModelToKill,
                          int32 Arg4thModelToKill, bool ArgStandardSoundAndMessages, bool bArgNeedHeadShot)
{
    int32 Player;
    eWeaponType RealWeaponType;

    CGameLogic::ClearSkip(false);

    RealWeaponType = ArgWeaponType == WEAPONTYPE_UZI_DRIVEBY ? WEAPONTYPE_MICRO_UZI : ArgWeaponType;

    if (CGameLogic::IsCoopGameGoingOn())
    {
        Status = 4;
        CGameLogic::DoWeaponStuffAtStartOf2PlayerGame(false);
    }
    else
    {
        Status = 1;
    }

    WeaponType = ArgWeaponType;
    KillsNeeded = NumKillsRequired;
    ModelToKill = ArgModelToKill;
    ModelToKill2 = Arg2ndModelToKill;
    ModelToKill3 = Arg3rdModelToKill;
    ModelToKill4 = Arg4thModelToKill;
    pStartMessage = pArgStartMessage;

    if (pStartMessage == (GxtChar *)TheText.Get("PAGE_00"))
    {
        pStartMessage = NULL;
        bProperKillFrenzy = true;
    }
    else
    {
        bProperKillFrenzy = false;
    }

    bStandardSoundAndMessages = ArgStandardSoundAndMessages;
    bNeedHeadShot = bArgNeedHeadShot;
    TimeOfFrenzyStart = CTimer::m_snTimeInMilliseconds;
    TimeLimit = ArgTimeLimit;
    PreviousTime = ArgTimeLimit / 1000;

    if (RealWeaponType < WEAPONTYPE_LAST_WEAPONTYPE)
    {
        InterruptedWeaponTypeSelected = FindPlayerPed(-1)->GetWeapon()->m_eWeaponType;
        FindPlayerPed(-1)->RemoveWeaponAnims(InterruptedWeaponTypeSelected, -1000.0f);
        InterruptedWeaponType = FindPlayerPed(-1)
                                    ->m_WeaponSlots[CWeaponInfo::GetWeaponInfo(RealWeaponType, 1)->m_nWeaponSlot]
                                    .GetWeaponType();
        AmmoInterruptedWeapon =
            FindPlayerPed(-1)->m_WeaponSlots[CWeaponInfo::GetWeaponInfo(RealWeaponType, 1)->m_nWeaponSlot].m_nAmmoTotal;
        if (InterruptedWeaponType)
            CModelInfo::GetModelInfo(CWeaponInfo::GetWeaponInfo(InterruptedWeaponType, 1)->GetModelId())->AddRef();

        for (Player = 0; Player < 2; Player++)
        {
            if (FindPlayerPed(Player))
            {
                FindPlayerPed(Player)->GiveWeapon(RealWeaponType, 30000, true);
                FindPlayerPed(Player)->SetCurrentWeapon(RealWeaponType);
                FindPlayerPed(Player)->MakeChangesForNewWeapon(RealWeaponType);
            }
        }

        if (FindPlayerVehicle(-1, false))
        {
            FindPlayerPed(-1)->SetCurrentWeapon(FindPlayerPed(-1)->GetPlayerData()->m_nChosenWeapon);
            FindPlayerPed(-1)->GetWeapon()->m_nAmmoInClip =
                FindPlayerPed(-1)->GetWeapon()->m_nAmmoTotal <
                        CWeaponInfo::GetWeaponInfo(FindPlayerPed(-1)->GetWeapon()->GetWeaponType(), 1)->m_nAmmo
                    ? FindPlayerPed(-1)->GetWeapon()->m_nAmmoTotal
                    : CWeaponInfo::GetWeaponInfo(FindPlayerPed(-1)->GetWeapon()->GetWeaponType(), 1)->m_nAmmo;
            FindPlayerPed(-1)->ClearWeaponTarget();
        }
    }
}

void CDarkel::ResetModelsKilledByPlayer(int32 PlayerIndex)
{
    for (int16 MI = 0; MI < 800; MI++)
    {
        RegisteredKills[MI][PlayerIndex] = 0;
    }
}

int16 CDarkel::QueryModelsKilledByPlayer(int32 ModelIndex, int32 PlayerIndex)
{
    return RegisteredKills[ModelIndex][PlayerIndex];
}

// Equivalent: One byte: the unrolled loop's last lea is [esi + edi] in the original and [edi + esi] here. Tried Result = x + Result, and an
// int16 MI, which doesn't unroll
int32 CDarkel::FindTotalPedsKilledByPlayer(int32 PlayerIndex)
{
    int32 Result = 0;

    for (int32 MI = 0; MI < 400; MI++)
    {
        Result += RegisteredKills[MI][PlayerIndex];
    }

    return Result;
}

uint8 CDarkel::CalcFade(uint32 Time, uint32 Start, uint32 End)
{
    if (Time >= Start && Time <= End)
    {
        if (Time < Start + 500)
            return 255 * (Time - Start) / 500;
        if (Time > End - 500)
            return 255 * (End - Time) / 500;
        return 255;
    }
    return 0;
}

void CDarkel::DealWithWeaponChangeAtEndOfFrenzy()
{
    eWeaponType RealWeaponType = WeaponType;
    if (RealWeaponType == WEAPONTYPE_UZI_DRIVEBY)
        RealWeaponType = WEAPONTYPE_MICRO_UZI;

    if (RealWeaponType < WEAPONTYPE_LAST_WEAPONTYPE && InterruptedWeaponType)
        CModelInfo::GetModelInfo(CWeaponInfo::GetWeaponInfo(InterruptedWeaponType, 1)->GetModelId())->RemoveRef();

    if (RealWeaponType < WEAPONTYPE_LAST_WEAPONTYPE)
    {
        uint8 Slot = CWeaponInfo::GetWeaponInfo(RealWeaponType, 1)->m_nWeaponSlot;
        FindPlayerPed(-1)->RemoveWeaponModel(
            CWeaponInfo::GetWeaponInfo(FindPlayerPed(-1)->m_WeaponSlots[Slot].m_eWeaponType, 1)->GetModelId());
        FindPlayerPed(-1)->m_WeaponSlots[Slot].m_eWeaponType = WEAPONTYPE_UNARMED;
        FindPlayerPed(-1)->m_WeaponSlots[Slot].m_nAmmoTotal = 0;
        FindPlayerPed(-1)->m_WeaponSlots[Slot].m_nAmmoInClip = 0;
        FindPlayerPed(-1)->m_WeaponSlots[Slot].m_eState = WEAPONSTATE_READY;
        FindPlayerPed(-1)->RemoveWeaponAnims(RealWeaponType, -1000.0f);
        if (CModelInfo::GetModelInfo(CWeaponInfo::GetWeaponInfo(RealWeaponType, 1)->GetModelId())->GetNumRefs() > 0)
            CModelInfo::GetModelInfo(CWeaponInfo::GetWeaponInfo(RealWeaponType, 1)->GetModelId())->RemoveRef();

        FindPlayerPed(-1)->GetPlayerData()->m_nChosenWeapon =
            CWeaponInfo::GetWeaponInfo(InterruptedWeaponTypeSelected, 1)->m_nWeaponSlot;
        FindPlayerPed(-1)->GiveWeapon(InterruptedWeaponType, AmmoInterruptedWeapon, true);
    }

    if (FindPlayerVehicle(-1, false))
    {
        FindPlayerPed(-1)->RemoveWeaponModel(
            CWeaponInfo::GetWeaponInfo(FindPlayerPed(-1)->GetWeapon()->GetWeaponType(), 1)->GetModelId());

        if (FindPlayerPed(-1)->m_WeaponSlots[4].m_eWeaponType == WEAPONTYPE_UNARMED)
        {
            FindPlayerPed(-1)->GetPlayerData()->m_nChosenWeapon = 0;
            FindPlayerPed(-1)->SetCurrentWeapon(FindPlayerPed(-1)->GetPlayerData()->m_nChosenWeapon);
        }
        else
        {
            FindPlayerPed(-1)->GetPlayerData()->m_nChosenWeapon = 4;
            FindPlayerPed(-1)->SetCurrentWeapon(FindPlayerPed(-1)->GetPlayerData()->m_nChosenWeapon);
        }
        FindPlayerPed(-1)->MakeChangesForNewWeapon(FindPlayerPed(-1)->GetWeapon()->GetWeaponType());
    }
}
