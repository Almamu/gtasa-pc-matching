#include "Stats.h"
#include "Timer.h"
#include "World.h"
#include "player.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Bmx.h"
#include "../Control/cheat.h"
#include "../Control/gangwars.h"
#include "../Control/tag.h"
#include "../Control/stuntjump.h"
#include "../Control/gamelogic.h"
#include "FileLoader.h"
#include "FileMgr.h"
#include "localisation.h"
#include "../Weapons/WeaponInfo.h"
#include "../FrontEnd/hud.h"
#include "Game.h"
#include "../Audio/AudioEngine.h"
#include "Pad.h"
#include "../Animation/CutsceneMgr.h"
#include "../FrontEnd/menusystem.h"
#include "../Text/text.h"
#include "../Renderer/font.h"
#include "Debug.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include <stdio.h>
#include <string.h>

// PC only, unnamed: CheckForStatsMessage and DisplayScriptStatUpdateMessage show nothing while it's set (as in Draw.cpp)
extern "C" bool unk_b6f065;

UInt32 CStats::DebugStatValue;
bool8 CStats::m_byteB794D4;
// FAKEMATCH (#1259): with this many declarations ahead of the stat arrays, FindCriminalRatingString's two StatTypesInt
// loads come out in the original's registers; the count that works changes with the headers
struct D0;
struct D1;
struct D2;
struct D3;
struct D4;
struct D5;
struct D6;
struct D7;
struct D8;
struct D9;
float CStats::StatTypesFloat[82];
Int32 CStats::StatTypesInt[223];
float CStats::StatReactionValue[59];
uint16 CStats::m_ThisStatIsABarChart;
Int32 CStats::PedsKilledOfThisType[32];
Int32 CStats::FavoriteRadioStationList[14];
Int32 CStats::TimesMissionAttempted[100];
Int32 CStats::FavouriteVehicle[100];
Int32 CStats::FavouriteWeapon[57];
float CStats::MoneySpent[4];
float CStats::MoneyLost[4];
float CStats::BiggestWin[4];
float CStats::BiggestLoss[4];
bool CStats::bShowRespectStat;
bool CStats::bShowSexAppealStat;
bool8 CStats::bShowUpdateStats = true;
bool8 CStats::ShowChaseStatOnScreen;
Char CStats::LastMissionPassedName[8];
sStatMessageStruct CStats::StatMessage[128];
uint32 CStats::TotalNumStatMessages;
bool CStats::usingSexCheat;
bool CStats::usingRespectCheat;
UInt32 CStats::m_SprintStaminaCounter;
UInt32 CStats::m_CycleStaminaCounter;
UInt32 CStats::m_CycleSkillCounter;
UInt32 CStats::m_SwimStaminaCounter;
UInt32 CStats::m_SwimUnderWaterCounter;
UInt32 CStats::m_DrivingCounter;
UInt32 CStats::m_FlyingCounter;
UInt32 CStats::m_BoatCounter;
UInt32 CStats::m_BikeCounter;
UInt32 CStats::m_FatCounter;
UInt32 CStats::m_RunningCounter;
UInt32 CStats::m_WeaponCounter;
UInt32 CStats::m_DeathCounter;
UInt32 CStats::m_MaxHealthCounter;
UInt32 CStats::m_AddToHealthCounter;
int32 CStats::m_LastWeaponTypeFired;

// UpdateStatsWhenDriving's four constants, in a block of their own at 863e68 and not the copies every other function shares,
// so they aren't literals. Their names are placeholders.
extern const float fDrivingSpeedSlow;
extern const float fDrivingRateSlow;
extern const float fDrivingSpeedFast;
extern const float fDrivingRateFast;
// UpdateStatsWhenFlying's and UpdateStatsWhenOnMotorBike's, likewise in blocks of their own (863e78 and 863e88), with
// Android's names (TweakFloats there)
extern const float FLYING_STD_STAT_SPEED;
extern const float FLYING_STD_STAT_RATE;
extern const float FLYING_FAST_STAT_SPEED;
extern const float FLYING_FAST_STAT_RATE;
extern const float MOTORBIKE_STD_STAT_SPEED;
extern const float MOTORBIKE_STD_STAT_RATE;
extern const float MOTORBIKE_FAST_STAT_SPEED;
extern const float MOTORBIKE_FAST_STAT_RATE;
extern const float MOTORBIKE_STD_STAT_SPEED_MIN;
// UpdateStatsWhenCycling's, at 863e54
extern const float CYCLE_SKILL_SPEED_STD;
extern const float CYCLE_SKILL_SPEED_INAIR;
extern const float CYCLE_SKILL_INC_STD;
extern const float CYCLE_SKILL_INC_SPRINT;
extern const float CYCLE_SKILL_INC_SPECIAL;

void CStats::Init()
{
    Int32 i;

    for (i = 0; i < 82; i++)
        StatTypesFloat[i] = 0.0f;

    m_byteB794D4 = false;
    CTimer::m_snTimeInMilliseconds = 0;

    for (i = 0; i < 223; i++)
        StatTypesInt[i] = 0;

    SetStatValue(24, 569.0f);
    SetStatValue(22, 100.0f);

    for (i = 0; i < 32; i++)
        PedsKilledOfThisType[i] = 0;

    for (i = 0; i < 100; i++)
        TimesMissionAttempted[i] = 0;

    memset(LastMissionPassedName, 0, 8);

    PopulateFavoriteRadioStationList();

    LoadActionReactionStats();
    LoadStatUpdateConditions();

    m_SprintStaminaCounter = 0;
    m_CycleStaminaCounter = 0;
    m_SwimStaminaCounter = 0;
    m_DrivingCounter = 0;
    m_FlyingCounter = 0;
    m_BoatCounter = 0;
    m_BikeCounter = 0;
    m_FatCounter = 0;
    m_RunningCounter = 0;
}

bool8 CStats::GetStatType(UInt16 index)
{
    if (index < 82)
        return true;
    return false;
}

float CStats::GetStatValue(UInt16 index)
{
    if (index < 82)
        return StatTypesFloat[index];
    return (float)StatTypesInt[index - 120];
}

void CStats::ModifyStat(UInt16 index, float amount)
{
    if (amount >= 0.0f)
        IncrementStat(index, amount);
    else
        DecrementStat(index, -amount);
}

void CStats::IncrementStat(UInt16 index, float amount)
{
    if (amount > 0.0f)
    {
        if (index < 82)
        {
            StatTypesFloat[index] += amount;
            if (IsStatCapped(index))
                StatTypesFloat[index] = CMaths::Min(StatTypesFloat[index], 1000.0f);
        }
        else
        {
            CPlayerInfo *pPlayer = &CWorld::Players[CWorld::PlayerInFocus];

            switch (index)
            {
            case CALORIES:
            {
                Int32 healthNeeded = CWorld::Players[CWorld::PlayerInFocus].MaxHealth - pPlayer->pPed->m_nHealth;
                IncrementStat(HEALTH, amount);
                if (amount > healthNeeded)  // Android: healthNeeded < amount
                    IncrementStat(FAT, (amount - healthNeeded) * 0.5f);
                break;
            }
            case HEALTH:
            {
                pPlayer->TimeLastEaten = CMaths::Min(CMaths::Max(0.0f, pPlayer->TimeLastEaten + amount * -0.5f), 36.0f);
                // the ped through CWorld::Players here, as CALORIES' MaxHealth is in Android: through pPlayer, pPed stays
                // in a register to the end, where the original reads it again
                Int32 healthNeeded = pPlayer->MaxHealth - CWorld::Players[CWorld::PlayerInFocus].pPed->m_nHealth;
                if (amount >= healthNeeded)
                {
                    amount = healthNeeded;
                    pPlayer->TimeLastEaten = 0;
                }
                pPlayer->pPed->m_nHealth += amount;
                UpdateStatsAddToHealth(amount);
                break;
            }
            default:
                StatTypesInt[index - 120] += (Int16)amount;
                if (IsStatCapped(index))
                    StatTypesInt[index - 120] = CMaths::Min(StatTypesInt[index - 120], 1000.0f);
                break;
            }
        }

        ProcessReactionStatsOnIncrement(index);
        CheckForStatsMessage();
    }
}

void CStats::DecrementStat(UInt16 index, float amount)
{
    if (amount > 0.0f)
    {
        if (index < 82)
        {
            // FAKEMATCH (#1191): this copy matches without fNew, but where it's inlined with a constant index
            // (ProcessReactionStatsOnIncrement, UpdateFatAndMuscleStats) only the local keeps the clamp on the FPU
            StatTypesFloat[index] -= amount;
            float fNew = CMaths::Max(StatTypesFloat[index], 0.0f);
            StatTypesFloat[index] = fNew;
        }
        else
        {
            StatTypesInt[index - 120] -= (Int16)amount;
            StatTypesInt[index - 120] = CMaths::Max(StatTypesInt[index - 120], 0.0f);
        }

        ProcessReactionStatsOnDecrement(index);
        CheckForStatsMessage();
    }
}

void CStats::SetNewRecordStat(UInt16 index, float NewLevel)
{
    SetStatValue(index, CMaths::Max(GetStatValue(index), NewLevel));
}

void CStats::SetStatValue(UInt16 index, float NewValue)
{
    if (index < 82)
    {
        StatTypesFloat[index] = NewValue;
        CheckForStatsMessage();
    }
    else
    {
        // Through Int16: where an integer reaches here inlined (RegisterFastestTime's first SetStatValue), the
        // original stores it sign-extended from 16 bits (sxth), which only an int16 conversion folds to.
        StatTypesInt[index - 120] = (Int16)NewValue;
        CheckForStatsMessage();
    }
}

uint8 CStats::GetTimesMissionAttempted(UInt8 MissionNumber)
{
    return TimesMissionAttempted[MissionNumber];
}

void CStats::RegisterMissionAttempted(UInt8 MissionNumber)
{
    if (TimesMissionAttempted[MissionNumber] != -1)
        TimesMissionAttempted[MissionNumber]++;
}

void CStats::RegisterMissionPassed(UInt8 MissionNumber)
{
    TimesMissionAttempted[MissionNumber] = -1;
}

void CStats::RegisterFastestTime(Int32 StatIndex, Int32 NewTime)
{
    if (!GetStatValue(StatIndex))
        SetStatValue(StatIndex, NewTime);
    else
        SetStatValue(StatIndex, CMaths::Min(GetStatValue(StatIndex), NewTime));
}

void CStats::RegisterBestPosition(Int32 StatIndex, Int32 NewPosition)
{
    if (!GetStatValue(StatIndex))
        SetStatValue(StatIndex, NewPosition);
    else
        SetStatValue(StatIndex, CMaths::Min(GetStatValue(StatIndex), NewPosition));
}

bool8 CStats::PopulateFavoriteRadioStationList()
{
    bool8 bStillZero = true;
    Int32 *pStationListenTimes = AudioEngine.GetRadioStationListenTimes();

    for (Int32 i = 0; i < 14; i++)
    {
        FavoriteRadioStationList[i] = pStationListenTimes[i];
        if (FavoriteRadioStationList[i] != 0)
            bStillZero = false;
    }

    return bStillZero;
}

float CStats::GetFavoriteRadioStationList(Int32 station)
{
    return 0.0f;
}

Int32 *CStats::GetFullFavoriteRadioStationList()
{
    return FavoriteRadioStationList;
}

Int32 CStats::FindMostFavoriteRadioStation()
{
    Int32 MaxListenTime = 0;
    Int32 FavouriteStation = 1;

    for (int i = 1; i < 13; i++)
    {
        if (FavoriteRadioStationList[i] > MaxListenTime)
        {
            MaxListenTime = FavoriteRadioStationList[i];
            FavouriteStation = i;
        }
    }

    return FavouriteStation;
}

Int32 CStats::FindLeastFavoriteRadioStation()
{
    Int32 MinListenTime = FavoriteRadioStationList[1];
    Int32 LeastFavouriteStation = 1;

    for (int i = 1; i < 13; i++)
    {
        if (FavoriteRadioStationList[i] < MinListenTime)
        {
            MinListenTime = FavoriteRadioStationList[i];
            LeastFavouriteStation = i;
        }
    }

    return LeastFavouriteStation;
}

float CStats::GetPercentageProgress()
{
    float Percentage;

    if (GetStatValue(1) == 0.0f)
        Percentage = 0.0f;
    else
        Percentage = GetStatValue(0) * 100.0f / GetStatValue(1);

    Percentage = MIN(100.0f, Percentage);
    return Percentage;
}

// PC's "%.2fm" and "%.2fft" have no space, and its weight in kilograms goes to sprintf as a double, with no (Int32).
// Type is switched on, where Android has an if: the original tests it with a dec and puts the case last
void CStats::BuildStatLine(char *TEXT, void *NumberPtr, Int32 bNumberIsFloat, void *NumberPtr2, Int32 Type)
{
    int32 inum1, inum2;
    float fnum1, fnum2;

    if (TEXT == NULL)
        return;

    gString2[0] = '\0';

    switch (Type)
    {
    case 1:
    {
        int32 n1 = *(int32 *)NumberPtr;
        int32 n2 = *(int32 *)NumberPtr2;
        if (n2 < 10)
            sprintf(gString2, "%d:0%d", n1, n2);
        else
            sprintf(gString2, "%d:%d", n1, n2);
        break;
    }
    default:
    if (NumberPtr2 != NULL)
        {
            switch (bNumberIsFloat)
            {
            case NUMBER_IS_INT:
                inum1 = *(Int32 *)NumberPtr;
                inum2 = *(Int32 *)NumberPtr2;
                sprintf(gString2, " %d %s %d", inum1, GxtCharToAscii(TheText.Get("FEST_OO"), 0), inum2);
                break;
            case NUMBER_IS_FLOAT:
                fnum1 = *(float *)NumberPtr;
                fnum2 = *(float *)NumberPtr2;
                sprintf(gString2, "%.2f %s %.2f", fnum1, GxtCharToAscii(TheText.Get("FEST_OO"), 0), fnum2);
                break;
            case NUMBER_IS_CASH:
                fnum1 = *(float *)NumberPtr;
                fnum2 = *(float *)NumberPtr2;
                sprintf(gString2, "$%.2f %s $%.2f", fnum1, GxtCharToAscii(TheText.Get("FEST_OO"), 0), fnum2);
                break;
            }
        }
        else if (NumberPtr != NULL)
        {
            switch (bNumberIsFloat)
            {
            case NUMBER_IS_INT:
                inum1 = *(Int32 *)NumberPtr;
                sprintf(gString2, "%d", inum1);
                break;
            case NUMBER_IS_FLOAT:
                fnum1 = *(float *)NumberPtr;
                sprintf(gString2, "%.2f", fnum1);
                break;
            case NUMBER_IS_PERCENT:
                fnum1 = *(float *)NumberPtr;
                sprintf(gString2, "%0.2f%%", fnum1);
                break;
            case NUMBER_IS_DEGREES:
                inum1 = *(Int32 *)NumberPtr;
                sprintf(gString2, "%d|", inum1);
                break;
            case NUMBER_IS_WEIGHT:
                inum1 = *(Int32 *)NumberPtr;
                if (CLocalisation::Metric())
                    sprintf(gString2, "%dkgs", inum1 * 0.4536f);
                else
                    sprintf(gString2, "%dlbs", inum1);
                break;
            case NUMBER_IS_CASH:
                fnum1 = *(float *)NumberPtr;
                sprintf(gString2, "$%.2f", fnum1);
                break;
            case NUMBER_IS_METERS:
                fnum1 = *(float *)NumberPtr;
                sprintf(gString2, "%.2fm", fnum1);
                break;
            case NUMBER_IS_FEET:
                fnum1 = *(float *)NumberPtr;
                sprintf(gString2, "%.2fft", fnum1 / 0.3f);
                break;
            case NUMBER_IS_MILES:
                fnum1 = *(float *)NumberPtr;
                sprintf(gString2, "%.2f %s", fnum1, GxtCharToAscii(TheText.Get("ST_MILE"), 0));
                break;
            case NUMBER_IS_SECONDS:
                inum1 = *(Int32 *)NumberPtr;
                sprintf(gString2, "%d %s", inum1, GxtCharToAscii(TheText.Get("ST_SECS"), 0));
                break;
            }
        }
        break;
    }

    GxtCharStrcpy(gGxtString, TheText.Get(TEXT));

    CFont::FilterOutTokensFromString(gGxtString);

    AsciiToGxtChar(gString2, gGxtString2);
}

// sub_559540 and sub_559560 in the asm: ConvertToMins and ConvertToSecs, between BuildStatLine and SafeToShowThisStat as in
// Android's file, and ConstructStatLine calls them one after the other as Android's does. PC tests > 59 where Android has
// >= 60: cl works the loop out as (TimeInSecs - 60) / 60 + 1 only from that form
Int32 CStats::ConvertToMins(Int32 TimeInSecs)
{
    Int32 theCurrentTime = 0;

    while (TimeInSecs > 59)
    {
        TimeInSecs -= 60;
        theCurrentTime++;
    }

    return theCurrentTime;
}

Int32 CStats::ConvertToSecs(Int32 TimeInSecs)
{
    while (TimeInSecs > 59)
        TimeInSecs -= 60;

    return ABS(TimeInSecs);
}

void CStats::ProcessReactionStatsOnIncrement(UInt8 index)
{
    switch (index)
    {
    case 22:
    case 225:
        if (GetStatValue(165) < 0.0f)
            DecrementStat(21, 23.0f);
        break;
    case 165:
        if (GetStatValue(165) > 1000.0f)
            IncrementStat(21, GetStatValue(165) - 1000.0f);
        break;
    }
}

bool8 CStats::CheckForThreshold(float *stored_value, float new_value)
{
    bool8 bResult = false;
    if (*stored_value + 40.0f < new_value || *stored_value - 40.0f > new_value)
    {
        bResult = true;
        *stored_value = new_value;
    }
    return bResult;
}

// An if chain here, in this order, where Android has a switch
bool8 CStats::IsStatCapped(UInt16 index)
{
    if (index == RESPECT_GIRLFRIEND || index == RESPECT_CLOTHES || index == RESPECT_FITNESS || index == FAT ||
        index == STAMINA || index == BODY_MUSCLE || index == MAX_HEALTH || index == SEX_APPEAL ||
        index == WEAPONTYPE_PISTOL_SKILL || index == WEAPONTYPE_PISTOL_SILENCED_SKILL ||
        index == WEAPONTYPE_DESERT_EAGLE_SKILL || index == WEAPONTYPE_SHOTGUN_SKILL ||
        index == WEAPONTYPE_SAWNOFF_SHOTGUN_SKILL || index == WEAPONTYPE_SPAS12_SHOTGUN_SKILL ||
        index == WEAPONTYPE_MICRO_UZI_SKILL || index == WEAPONTYPE_MP5_SKILL || index == WEAPONTYPE_AK47_SKILL ||
        index == WEAPONTYPE_M4_SKILL || index == WEAPONTYPE_SNIPERRIFLE_SKILL || index == SEX_APPEAL_CLOTHES ||
        index == ARMOUR || index == ENERGY || index == DRIVING_SKILL || index == FLYING_SKILL ||
        index == UNDERWATER_BREATH_STAMINA || index == BIKE_SKILL || index == LUCK || index == HORSESHOES_COLLECTED ||
        index == TOTAL_HORSESHOES || index == OYSTERS_COLLECTED || index == TOTAL_OYSTERS || index == CYCLE_SKILL)
        return true;
    return false;
}

void CStats::ProcessReactionStatsOnDecrement(UInt8 index)
{
    switch (index)
    {
    case 165:
        if (GetStatValue(165) < 0.0f)
            DecrementStat(21, 23.0f);
        break;
    }
}

Int32 CStats::FindMaxNumberOfGroupMembers()
{
    float Respect = GetStatValue(64);
    if (Respect < 10.0f)
        return 0;
    if (Respect < 60.0f)
        return 2;
    if (Respect < 160.0f)
        return 3;
    if (Respect < 330.0f)
        return 4;
    if (Respect < 540.0f)
        return 5;
    return Respect < 800.0f ? 6 : 7;
}

void CStats::UpdateStatsWhenSprinting()
{
    UpdateFatAndMuscleStats(StatReactionValue[30]);

    if (m_SprintStaminaCounter > StatReactionValue[35] * 1000.0f)
    {
        m_SprintStaminaCounter = 0;
        IncrementStat(22, StatReactionValue[2]);
        DisplayScriptStatUpdateMessage(1, 22, StatReactionValue[2]);
    }
    else
        m_SprintStaminaCounter += CTimer::GetTimeElapsedInMilliseconds();
}

void CStats::UpdateStatsWhenRunning()
{
    UpdateFatAndMuscleStats(StatReactionValue[31]);

    if (m_RunningCounter > StatReactionValue[36] * 1000.0f)
    {
        m_RunningCounter = 0;
        IncrementStat(22, StatReactionValue[3]);
        DisplayScriptStatUpdateMessage(1, 22, StatReactionValue[3]);
    }
    else
        m_RunningCounter += CTimer::GetTimeElapsedInMilliseconds();
}

void CStats::UpdateStatsWhenDriving(CVehicle *pVehicle)
{
    CAutomobile *pCar = NULL;
    if (pVehicle->GetBaseVehicleType() == 0)
        pCar = (CAutomobile *)pVehicle;

    if (m_DrivingCounter > StatReactionValue[37] * 1000.0f)
    {
        m_DrivingCounter = 0;
        IncrementStat(160, StatReactionValue[4]);
        DisplayScriptStatUpdateMessage(1, 160, StatReactionValue[4]);
    }
    else
    {
        float fSpeed = pVehicle->m_vecMoveSpeed.Magnitude();
        if (fSpeed > fDrivingSpeedFast || (pCar && pCar->nNoOfContactWheels == 0))
            m_DrivingCounter += fDrivingRateFast * CTimer::GetTimeElapsedInMilliseconds();
        else if (fSpeed > fDrivingSpeedSlow)
            m_DrivingCounter += fDrivingRateSlow * CTimer::GetTimeElapsedInMilliseconds();
    }
}

void CStats::UpdateStatsWhenFighting()
{
    UpdateFatAndMuscleStats(StatReactionValue[32]);
}

void CStats::UpdateStatsOnRespawn()
{
    if (m_DeathCounter > StatReactionValue[57])
    {
        if (GetStatValue(24) > 400.0f)
        {
            IncrementStat(24, StatReactionValue[25]);
            DisplayScriptStatUpdateMessage(0, 24, StatReactionValue[25]);
        }
        m_DeathCounter = 0;
    }
    else
        m_DeathCounter++;
}

void CStats::UpdateStatsAddToHealth(uint32 nAdd)
{
    m_AddToHealthCounter += nAdd;

    if (m_AddToHealthCounter > StatReactionValue[58])
    {
        IncrementStat(24, StatReactionValue[11]);
        DisplayScriptStatUpdateMessage(1, 24, StatReactionValue[11]);
        m_AddToHealthCounter = 0;
    }
}

const float fDrivingSpeedSlow = 0.2f;
const float fDrivingRateSlow = 0.5f;
const float fDrivingSpeedFast = 0.8f;
const float fDrivingRateFast = 1.5f;

char *CStats::FindCriminalRatingString()
{
    Int32 CriminalRating;

    CriminalRating = FindCriminalRatingNumber();

    if (CriminalRating < 0)
    {
        if (CriminalRating > -500)
            return TheText.Get("RATNG53");
        else if (CriminalRating > -2000)
            return TheText.Get("RATNG54");
        else if (CriminalRating > -4000)
            return TheText.Get("RATNG55");
        else if (CriminalRating > -6000)
            return TheText.Get("RATNG56");
        else
            return TheText.Get("RATNG57");
    }
    else
    {
        if (CriminalRating < 20)
            return TheText.Get("RATNG1");
        else if (CriminalRating < 50)
            return TheText.Get("RATNG2");
        else if (CriminalRating < 75)
            return TheText.Get("RATNG3");
        else if (CriminalRating < 100)
            return TheText.Get("RATNG4");
        else if (CriminalRating < 120)
            return TheText.Get("RATNG5");
        else if (CriminalRating < 150)
            return TheText.Get("RATNG6");
        else if (CriminalRating < 200)
            return TheText.Get("RATNG7");
        else if (CriminalRating < 240)
            return TheText.Get("RATNG8");
        else if (CriminalRating < 270)
            return TheText.Get("RATNG9");
        else if (CriminalRating < 300)
            return TheText.Get("RATNG10");
        else if (CriminalRating < 335)
            return TheText.Get("RATNG11");
        else if (CriminalRating < 370)
            return TheText.Get("RATNG12");
        else if (CriminalRating < 400)
            return TheText.Get("RATNG13");
        else if (CriminalRating < 450)
            return TheText.Get("RATNG14");
        else if (CriminalRating < 500)
            return TheText.Get("RATNG15");
        else if (CriminalRating < 550)
            return TheText.Get("RATNG16");
        else if (CriminalRating < 600)
            return TheText.Get("RATNG17");
        else if (CriminalRating < 610)
            return TheText.Get("RATNG18");
        else if (CriminalRating < 650)
            return TheText.Get("RATNG19");
        else if (CriminalRating < 700)
            return TheText.Get("RATNG20");
        else if (CriminalRating < 850)
            return TheText.Get("RATNG21");
        else if (CriminalRating < 1000)
            return TheText.Get("RATNG22");
        else if (CriminalRating < 1005)
            return TheText.Get("RATNG23");
        else if (CriminalRating < 1150)
            return TheText.Get("RATNG24");
        else if (CriminalRating < 1300)
        {
            if (GetStatValue(TIMES_ARRESTED) > 0)
                return TheText.Get("RATNG25");
            else
                return TheText.Get("RATNG24");
        }
        else if (CriminalRating < 1500)
            return TheText.Get("RATNG26");
        else if (CriminalRating < 1700)
            return TheText.Get("RATNG27");
        else if (CriminalRating < 2000)
            return TheText.Get("RATNG28");
        else if (CriminalRating < 2100)
            return TheText.Get("RATNG29");
        else if (CriminalRating < 2300)
            return TheText.Get("RATNG30");
        else if (CriminalRating < 2500)
            return TheText.Get("RATNG31");
        else if (CriminalRating < 2750)
            return TheText.Get("RATNG32");
        else if (CriminalRating < 3000)
            return TheText.Get("RATNG33");
        else if (CriminalRating < 3500)
            return TheText.Get("RATNG34");
        else if (CriminalRating < 4000)
            return TheText.Get("RATNG35");
        else if (CriminalRating < 5000)
            return TheText.Get("RATNG36");
        else if (CriminalRating < 7500)
            return TheText.Get("RATNG37");
        else if (CriminalRating < 10000)
            return TheText.Get("RATNG38");
        else if (CriminalRating < 20000)
            return TheText.Get("RATNG39");
        else if (CriminalRating < 30000)
            return TheText.Get("RATNG40");
        else if (CriminalRating < 40000)
            return TheText.Get("RATNG41");
        else if (CriminalRating < 50000)
            return TheText.Get("RATNG42");
        else if (CriminalRating < 65000)
            return TheText.Get("RATNG43");
        else if (CriminalRating < 80000)
            return TheText.Get("RATNG44");
        else if (CriminalRating < 100000)
            return TheText.Get("RATNG45");
        else if (CriminalRating < 150000)
            return TheText.Get("RATNG46");
        else if (CriminalRating < 200000)
            return TheText.Get("RATNG47");
        else if (CriminalRating < 300000)
            return TheText.Get("RATNG48");
        else if (CriminalRating < 375000)
            return TheText.Get("RATNG49");
        else if (CriminalRating < 500000)
        {
            // without the brackets, cl folds the two divisions into one multiply
            Int32 FlightHours = (GetStatValue(FLIGHT_TIME) / 60000.0f) / 60.0f;
            if (FlightHours > 10)
                return TheText.Get("RATNG50");
            else
                return TheText.Get("RATNG49");
        }
        else if (CriminalRating < 1000000)
            return TheText.Get("RATNG51");
        else if (CWorld::Players[CWorld::PlayerInFocus].DisplayScore > 10000000)
            return TheText.Get("RATNG52");
        else
            return TheText.Get("RATNG51");
    }
}

Int32 CStats::FindCriminalRatingNumber()
{
    // PC sums these in another order than Android. 1 and 0 are TOTAL_PROGRESS and PROGRESS_MADE, the float stats
    Int32 CriminalRating = GetStatValue(TOTAL_LEGITIMATE_KILLS) - GetStatValue(TIMES_ARRESTED) * 3 -
                           GetStatValue(TIMES_DIED) * 3 +
                           (GetStatValue(AMBULANCE_LEVEL) + GetStatValue(FIREFIGHTER_LEVEL)) * 10 +
                           CWorld::Players[CWorld::PlayerInFocus].Score / 5000 +
                           GetStatValue(HELICOPTORS_DESTROYED) * 30 + GetStatValue(LIVES_SAVED) +
                           GetStatValue(CRIMINALS_CAUGHT) + GetStatValue(FIRES_EXTINGUISHED);

    if (CCheat::m_bHasPlayerCheated || GetStatValue(TIMES_CHEATED) > 0)
    {
        CriminalRating -= GetStatValue(TIMES_CHEATED) * 10;
        CriminalRating = MAX(CriminalRating, -10000);
    }
    else
        CriminalRating = MAX(CriminalRating, 0);

    if (GetStatValue(ROUNDS_FIRED) > 100)
        CriminalRating += GetStatValue(BULLETS_HIT) / GetStatValue(ROUNDS_FIRED) * 500.0f;

    if (GetStatValue(1) != 0)
        CriminalRating += GetStatValue(0) / GetStatValue(1) * 1000.0f;

    return CriminalRating;
}

bool8 CStats::SafeToShowThisStat(uint8 index)
{
    if (CLocalisation::GermanGame())
    {
        switch (index)
        {
        case HIGHEST_PED_KILLS_ON_SPREE:
        case HIGHEST_POLICE_KILLS_ON_SPREE:
        case HIGHEST_CIV_VEHICLES_DESTROYED_ON_SPREE:
        case HIGHEST_COP_VEHICLES_DESTROYED_ON_SPREE:
        case HIGHEST_TANKS_DESTROYED_ON_SPREE:
        case KILL_FRENZIES_ATTEMPTED:
        case KILL_FRENZIES_PASSED:
        case TOTAL_LEGITIMATE_KILLS:
            return false;
        }
    }
    return true;
}

// PC doesn't show one while the pad's just out of the front end, another help message is up or one was shown since the
// last call (m_byteB794D4), and clears m_byteB794D4 when it doesn't
void CStats::DisplayScriptStatUpdateMessage(UInt8 IncOrDec, UInt32 StatIndex, float fValue)
{
    if (CPad::GetPad(0)->JustOutOfFrontEnd || !bShowUpdateStats || unk_b6f065 || CHud::HelpMessageShown() ||
        m_byteB794D4 || CMenuSystem::NumMenusInUse())
    {
        m_byteB794D4 = false;
        return;
    }

    if (IsStatCapped(StatIndex) && GetStatValue(StatIndex) >= 1000.0f)
        return;

    // the girlfriends before RESPECT_TOTAL, where Android has them after: only in this order do the girlfriends' call
    // and the skills' share their code, as the original's do. And !(<=), which is how the original tests fValue
    switch (StatIndex)
    {
    case GIRLFRIEND_DENISE:
    case GIRLFRIEND_MICHELLE:
    case GIRLFRIEND_HELENA:
    case GIRLFRIEND_BARBARA:
    case GIRLFRIEND_KATIE:
    case GIRLFRIEND_MILLIE:
        CHud::SetHelpMessageStatUpdate(IncOrDec, StatIndex, fValue, 100.0f);
        break;
    case RESPECT_TOTAL:
        CHud::SetHelpMessageStatUpdate(IncOrDec, StatIndex, fValue, 1000.0f);
        break;
    case PIMPING_LEVEL:
        CHud::SetHelpMessageStatUpdate(IncOrDec, StatIndex, fValue, 10.0f);
        break;
    case GANG_MEMBER_COUNT:
        if (FindPlayerPed(-1))
        {
            float max_members =
                MIN(FindMaxNumberOfGroupMembers(), FindPlayerPed(-1)->GetPlayerData()->m_nScriptLimitToGangSize);
            CHud::SetHelpMessageStatUpdate(IncOrDec, StatIndex, fValue, max_members);
        }
        break;
    case FAT:
    case STAMINA:
    case BODY_MUSCLE:
    case MAX_HEALTH:
    case SEX_APPEAL:
    case WEAPONTYPE_PISTOL_SKILL:
    case WEAPONTYPE_PISTOL_SILENCED_SKILL:
    case WEAPONTYPE_DESERT_EAGLE_SKILL:
    case WEAPONTYPE_SHOTGUN_SKILL:
    case WEAPONTYPE_SAWNOFF_SHOTGUN_SKILL:
    case WEAPONTYPE_SPAS12_SHOTGUN_SKILL:
    case WEAPONTYPE_MICRO_UZI_SKILL:
    case WEAPONTYPE_MP5_SKILL:
    case WEAPONTYPE_AK47_SKILL:
    case WEAPONTYPE_M4_SKILL:
    case WEAPONTYPE_SNIPERRIFLE_SKILL:
    case GAMBLING:
    case DRIVING_SKILL:
    case ARMOUR:
    case ENERGY:
    case FLYING_SKILL:
    case UNDERWATER_BREATH_STAMINA:
    case BIKE_SKILL:
    case CYCLE_SKILL:
    case LUCK:
        if (!(fValue <= 1.0f))
            CHud::SetHelpMessageStatUpdate(IncOrDec, StatIndex, fValue, 1000.0f);
        break;
    }
}

// PC's has no bInitialize, and doesn't show a message while another is up (it sets m_byteB794D4 when it shows one). It
// doesn't re-arm the messages with the opposite condition either
void CStats::CheckForStatsMessage()
{
    if (CPad::GetPad(0)->JustOutOfFrontEnd || !bShowUpdateStats || unk_b6f065 || CCutsceneMgr::IsCutsceneProcessing() ||
        CHud::HelpMessageShown() || CMenuSystem::NumMenusInUse())
        return;

    for (uint32 c = 0; c < 128 && c < TotalNumStatMessages; c++)
    {
        if (StatMessage[c].processed)
            continue;

        if (StatMessage[c].condition)
        {
            if (GetStatValue(StatMessage[c].stat_num) >= StatMessage[c].value)
            {
                StatMessage[c].processed = true;
                CHud::SetHelpMessage(TheText.Get(StatMessage[c].TextLabel), false, false, false);
                m_byteB794D4 = true;
            }
        }
        else
        {
            if (GetStatValue(StatMessage[c].stat_num) <= StatMessage[c].value)
            {
                StatMessage[c].processed = true;
                CHud::SetHelpMessage(TheText.Get(StatMessage[c].TextLabel), false, false, false);
                m_byteB794D4 = true;
            }
        }
    }
}

// PC clears processed for both conditions, where Android sets it for "lessthan"
void CStats::LoadStatUpdateConditions()
{
    char name[80];
    char cond[9];
    char textid[8];
    float value = 0.0f;
    int32 num = 0;
    uint32 c;
    char *pLine;

    CFileMgr::SetDir("");
    int32 fid = CFileMgr::OpenFile("DATA\\STATDISP.DAT", "rb");

    TotalNumStatMessages = 0;
    c = 0;

    while ((pLine = CFileLoader::LoadLine(fid)) != NULL)
    {
        if (*pLine != '#' && *pLine != '\0')
        {
            sscanf(pLine, "%d %s %s %f %s", &num, name, cond, &value, textid);

            StatMessage[c].stat_num = num;
            StatMessage[c].processed = false;

            if (!strcmp(cond, "lessthan"))
                StatMessage[c].condition = 0;
            else if (!strcmp(cond, "morethan"))
                StatMessage[c].condition = 1;

            StatMessage[c].value = value;
            strcpy(StatMessage[c].TextLabel, textid);

            c++;
        }
    }

    TotalNumStatMessages = c;

    CFileMgr::CloseFile(fid);
}

void CStats::LoadActionReactionStats()
{
    char name[80];
    float value = 0.0f;
    int32 num = 0;
    char *pLine;

    CFileMgr::SetDir("");
    int32 fid = CFileMgr::OpenFile("DATA\\AR_STATS.DAT", "rb");

    while ((pLine = CFileLoader::LoadLine(fid)) != NULL)
    {
        if (*pLine == '#' || *pLine == '\0')
            continue;
        sscanf(pLine, "%d %s %f", &num, name, &value);
        StatReactionValue[num] = value;
    }
    CFileMgr::CloseFile(fid);
}

// PC has no loading screen test and no usingRespectCheat
void CStats::UpdateRespectStat(bool8 reset)
{
    static float old_diff_value = -99.0f;
    static float oldRespect_Total = -99.0f;
    float Respect_Total = 0.0f;

    if (reset)
    {
        oldRespect_Total = -99.0f;
        old_diff_value = -99.0f;
        return;
    }

    float Added_Running_Respect = GetStatValue(RESPECT);
    Respect_Total += Added_Running_Respect * 0.4f;

    // in two statements: as one expression, cl multiplies by 1000 after the division's Max
    float Added_Mission_Respect = GetStatValue(RESPECT_MISSION) * 1000.0f;
    Added_Mission_Respect /= CMaths::Max(1.0f, GetStatValue(RESPECT_MISSION_TOTAL));
    Respect_Total += Added_Mission_Respect * 0.36f;

    float Added_Girlfriend = GetStatValue(RESPECT_GIRLFRIEND);
    Respect_Total += Added_Girlfriend * 0.03f;

    float Added_Territory = CMaths::Max(0.0f, CGangWars::GetTerritoryUnderControlPercentage() - 0.2f) * 1000.0f / 0.8f;
    Respect_Total += Added_Territory * 0.05f;

    float Added_Money = CMaths::Min(1.0f, CWorld::Players[CWorld::PlayerInFocus].Score / 10000000.0f) * 1000.0f;
    Respect_Total += Added_Money * 0.05f;

    float Added_Muscle = GetStatValue(BODY_MUSCLE);
    Respect_Total += Added_Muscle * 0.03f;

    float Added_Clothes = GetStatValue(RESPECT_CLOTHES);
    Respect_Total += Added_Clothes * 0.03f;

    float Added_Tags = CTagManager::GetPercentageTagged() * 10;
    Respect_Total += Added_Tags * 0.05f;

    if (Respect_Total < 0.0f)
        Respect_Total = 0.0f;

    if (CCheat::IsCheatActive(CCheat::RESPECT_CHEAT))
        Respect_Total = 1000.0f;

    if ((Int32)oldRespect_Total != (Int32)Respect_Total)
    {
        SetStatValue(RESPECT_TOTAL, Respect_Total);

        if (Respect_Total > old_diff_value || oldRespect_Total < 2.0f)
        {
            if (oldRespect_Total != -99.0f && old_diff_value != -99.0f)
            {
                if (CheckForThreshold(&old_diff_value, Respect_Total) || oldRespect_Total < 2.0f)
                    DisplayScriptStatUpdateMessage(1, RESPECT_TOTAL, Respect_Total);
            }

            if (Respect_Total < oldRespect_Total)
                old_diff_value = Respect_Total;
        }
        else
        {
            if (oldRespect_Total != -99.0f && old_diff_value != -99.0f)
            {
                if (CheckForThreshold(&old_diff_value, Respect_Total) || Respect_Total < 2.0f)
                    DisplayScriptStatUpdateMessage(0, RESPECT_TOTAL, Respect_Total);
            }

            if (Respect_Total > oldRespect_Total)
                old_diff_value = Respect_Total;
        }

        oldRespect_Total = Respect_Total;
    }
}

// PC has no loading screen test and no usingSexCheat, and sets the stat's value directly
void CStats::UpdateSexAppealStat()
{
    static CVehicle *pLastVehicle;

    float Added_Sex_Appeal_Clothes = GetStatValue(SEX_APPEAL_CLOTHES) * 0.5f;
    float Added_Car = 0.0f;

    if (FindPlayerVehicle(-1, false))
    {
        pLastVehicle = FindPlayerVehicle(-1, false);
        pLastVehicle->RegisterReference((CEntity **)&pLastVehicle);
    }

    if (pLastVehicle && (pLastVehicle->GetPosition() - FindPlayerCoors(-1)).Magnitude2D() < 35.0f)
    {
        Added_Car = CMaths::Max(0.0f, CMaths::Min(1000.0f, pLastVehicle->m_nHealth * 2 - 1000.0f));

        switch (((CVehicleModelInfo *)CModelInfo::GetModelInfo(pLastVehicle->GetModelIndex()))->GetVehicleList())
        {
        case 2:
        case 3:
        case 9:
            break;
        case 4:
        case 6:
        case 10:
            Added_Car *= 0.3f;
            break;
        case 1:
        case 5:
        case 7:
        case 11:
            Added_Car *= 0.1f;
            break;
        default:
            Added_Car *= 0.5f;
            break;
        }
    }

    float Sex_Appeal_Total = Added_Sex_Appeal_Clothes + Added_Car * 0.5f;
    if (Sex_Appeal_Total < 0.0f)
        Sex_Appeal_Total = 0.0f;
    else if (Sex_Appeal_Total > 1000.0f)
        Sex_Appeal_Total = 1000.0f;

    if (CCheat::IsCheatActive(CCheat::SEXAPPEAL_CHEAT))
        Sex_Appeal_Total = 1000.0f;

    SetStatValue(SEX_APPEAL, Sex_Appeal_Total);
}

void CStats::UpdateFatAndMuscleStats(uint32 nExerciseRate)
{
    static uint8 dispMessage;

    // StatReactionValue: [42] STAT_TIMELIMIT_FAT_ADJUST, [23] STAT_DEC_FAT, [9] STAT_INC_BODY_MUSCLE,
    // [24] STAT_DEC_BODY_MUSCLE, [45] STAT_TIMELIMIT_MAX_HEALTH, [11] STAT_INC_MAX_HEALTH; stats 21 FAT, 23 BODY_MUSCLE
    // and 24 MAX_HEALTH
    if (m_FatCounter > StatReactionValue[42] * 1000.0f)
    {
        m_FatCounter = 0;

        if (GetStatValue(21) > 0.0f)
        {
            DecrementStat(21, StatReactionValue[23]);
            IncrementStat(23, StatReactionValue[9]);

            if (dispMessage == 1)
                dispMessage = 2;
            else
                dispMessage = 1;

            if (dispMessage == 1)
                DisplayScriptStatUpdateMessage(0, 21, StatReactionValue[23]);
            else
                DisplayScriptStatUpdateMessage(1, 23, StatReactionValue[9]);
        }
        else
        {
            DecrementStat(23, StatReactionValue[24]);
            dispMessage = 3;
            DisplayScriptStatUpdateMessage(0, 23, StatReactionValue[24]);
        }
    }
    else
        m_FatCounter += CTimer::GetTimeElapsedInMilliseconds() * nExerciseRate / 10;

    if (m_MaxHealthCounter > StatReactionValue[45] * 1000.0f)
    {
        IncrementStat(24, StatReactionValue[11]);
        DisplayScriptStatUpdateMessage(1, 24, StatReactionValue[11]);
        m_MaxHealthCounter = 0;
    }
    else
        m_MaxHealthCounter += CTimer::GetTimeElapsedInMilliseconds();
}

void CStats::UpdateStatsWhenCycling(bool bSprinting, CBmx *pBmx)
{
    // StatReactionValue: [27] and [26] STAT_EXERCISE_RATE_CYCLE_SPRINT and _CYCLE, [33] STAT_TIMELIMIT_CYCLE_STAMINA,
    // [0] STAT_INC_CYCLE_STAMINA, [39] STAT_TIMELIMIT_CYCLE_SKILL, [6] STAT_INC_CYCLE_SKILL; stats 22 STAMINA and 230
    // CYCLE_SKILL. PC takes the gas pedal's absolute value, and tests fIncMult before adding it
    if (CMaths::Abs(pBmx->m_fGasPedal) > 0.0f || bSprinting)
    {
        UpdateFatAndMuscleStats(bSprinting ? StatReactionValue[27] : StatReactionValue[26]);

        if (m_CycleStaminaCounter > StatReactionValue[33] * 1000.0f)
        {
            m_CycleStaminaCounter = 0;
            IncrementStat(22, StatReactionValue[0]);
            DisplayScriptStatUpdateMessage(1, 22, StatReactionValue[0]);
        }
        else
            m_CycleStaminaCounter += CTimer::GetTimeElapsedInMilliseconds();
    }

    if (m_CycleSkillCounter > StatReactionValue[39] * 1000.0f)
    {
        m_CycleSkillCounter = 0;
        IncrementStat(230, StatReactionValue[6]);
        DisplayScriptStatUpdateMessage(1, 230, StatReactionValue[6]);
    }
    else
    {
        float fIncMult = 0.0f;
        if (pBmx->nNoOfContactWheels < 2 &&
            pBmx->m_vecMoveSpeed.MagnitudeSqr() > CYCLE_SKILL_SPEED_INAIR * CYCLE_SKILL_SPEED_INAIR)
            fIncMult = CYCLE_SKILL_INC_SPECIAL;
        else if (pBmx->m_vecMoveSpeed.MagnitudeSqr() > CYCLE_SKILL_SPEED_STD * CYCLE_SKILL_SPEED_STD)
            fIncMult = bSprinting ? CYCLE_SKILL_INC_SPRINT : CYCLE_SKILL_INC_STD;

        if (fIncMult > 0.0f)
            m_CycleSkillCounter += (UInt32)CMaths::Ceil(fIncMult * CTimer::GetTimeElapsedInMilliseconds());
    }
}

const float CYCLE_SKILL_SPEED_STD = 0.2f;
const float CYCLE_SKILL_SPEED_INAIR = 0.05f;
const float CYCLE_SKILL_INC_STD = 1.0f;
const float CYCLE_SKILL_INC_SPRINT = 1.5f;
const float CYCLE_SKILL_INC_SPECIAL = 3.0f;

void CStats::UpdateStatsWhenSwimming(bool bUnderWater, bool bSprinting)
{
    // StatReactionValue[29] and [28]: STAT_EXERCISE_RATE_SWIM_SPRINT and STAT_EXERCISE_RATE_SWIM
    UpdateFatAndMuscleStats((bUnderWater || bSprinting) ? StatReactionValue[29] : StatReactionValue[28]);

    if (m_SwimStaminaCounter > StatReactionValue[34] * 1000.0f)
    {
        m_SwimStaminaCounter = 0;
        IncrementStat(22, StatReactionValue[1]);
        DisplayScriptStatUpdateMessage(1, 22, StatReactionValue[1]);
    }
    else
        m_SwimStaminaCounter += CTimer::GetTimeElapsedInMilliseconds();

    if (bUnderWater)  // no == true here
    {
        if (m_SwimUnderWaterCounter > StatReactionValue[44] * 1000.0f)
        {
            m_SwimUnderWaterCounter = 0;
            IncrementStat(UNDERWATER_BREATH_STAMINA, StatReactionValue[10]);
            DisplayScriptStatUpdateMessage(1, UNDERWATER_BREATH_STAMINA, StatReactionValue[10]);
        }
        else
            m_SwimUnderWaterCounter += CTimer::GetTimeElapsedInMilliseconds();
    }
}

void CStats::UpdateStatsWhenFlying(CVehicle *pVehicle)
{
    if (pVehicle->GetBaseVehicleType() == 0)
    {
        CAutomobile *pCar = (CAutomobile *)pVehicle;

        if (m_FlyingCounter > StatReactionValue[38] * 1000.0f)
        {
            m_FlyingCounter = 0;
            IncrementStat(FLYING_SKILL, StatReactionValue[5]);
            DisplayScriptStatUpdateMessage(1, FLYING_SKILL, StatReactionValue[5]);
        }
        else if (pCar->nNoOfContactWheels == 0)
        {
            float fSpeed = pVehicle->m_vecMoveSpeed.Magnitude();
            if (fSpeed > FLYING_FAST_STAT_SPEED || pVehicle->GetMatrix().GetUp().z < 0.0f)
                m_FlyingCounter += FLYING_FAST_STAT_RATE * CTimer::GetTimeElapsedInMilliseconds();
            else if (fSpeed > FLYING_STD_STAT_SPEED)
                m_FlyingCounter += FLYING_STD_STAT_RATE * CTimer::GetTimeElapsedInMilliseconds();
        }
    }
}

void CStats::UpdateStatsWhenOnMotorBike(CBike *pBike)
{
    if (m_BikeCounter > StatReactionValue[40] * 1000.0f)
    {
        m_BikeCounter = 0;
        IncrementStat(BIKE_SKILL, StatReactionValue[7]);
        DisplayScriptStatUpdateMessage(1, BIKE_SKILL, StatReactionValue[7]);
    }
    else
    {
        // the wheels before the speed here, where Android tests the speed first
        float fSpeed = pBike->m_vecMoveSpeed.Magnitude();
        if (fSpeed > MOTORBIKE_FAST_STAT_SPEED ||
            (pBike->nNoOfContactWheels < 3 && fSpeed > MOTORBIKE_STD_STAT_SPEED_MIN))
            m_BikeCounter += MOTORBIKE_FAST_STAT_RATE * CTimer::GetTimeElapsedInMilliseconds();
        else if (fSpeed > MOTORBIKE_STD_STAT_SPEED)
            m_BikeCounter += MOTORBIKE_STD_STAT_RATE * CTimer::GetTimeElapsedInMilliseconds();
    }
}

const float FLYING_STD_STAT_SPEED = 0.5f;
const float FLYING_STD_STAT_RATE = 0.5f;
const float FLYING_FAST_STAT_SPEED = 1.3f;
const float FLYING_FAST_STAT_RATE = 1.5f;
const float MOTORBIKE_STD_STAT_SPEED = 0.2f;
const float MOTORBIKE_STD_STAT_RATE = 0.5f;
const float MOTORBIKE_FAST_STAT_SPEED = 0.6f;
const float MOTORBIKE_FAST_STAT_RATE = 1.5f;
const float MOTORBIKE_STD_STAT_SPEED_MIN = 0.1f;

void CStats::UpdateStatsWhenWeaponHit(int32 nWeaponType)
{
    int32 nStatIndex = CWeaponInfo::GetSkillStatIndex((eWeaponType)nWeaponType);
    int32 nWeaponIndex = nStatIndex - 69;  // WEAPONTYPE_PISTOL_SKILL
    float fOldSkill = GetStatValue(nStatIndex);

    if (!CGameLogic::IsCoopGameGoingOn() && fOldSkill < 1000.0f)
    {
        // the skill's STAT_INC_*_SKILL and STAT_TIMELIMIT_*_SKILL rows, by weapon index here where Android counts back
        // from nStatIndex (- 57 and - 23), and the miss first
        IncrementStat(nStatIndex, StatReactionValue[nWeaponIndex + 12]);

        if (m_LastWeaponTypeFired != nWeaponIndex)
        {
            m_WeaponCounter = 0;
            m_LastWeaponTypeFired = nWeaponIndex;
        }
        else if (m_WeaponCounter > StatReactionValue[nWeaponIndex + 46])
        {
            DisplayScriptStatUpdateMessage(1, nStatIndex, StatReactionValue[nWeaponIndex + 12] * m_WeaponCounter);
            m_WeaponCounter = 0;
        }
        else
            m_WeaponCounter++;
    }
}

#ifdef NONMATCHING
// PC's tuning values differ from Android's (MAX_HEALTH_MULT is 176 here, and the fat multipliers are negative and added),
// and it divides by 1000 less the base level where Android has the difference worked out (800 and 950).
// 46 bytes differ: JUMP_SPEED's and FIGHT_SPEED's common tail (the muscle term's division, the sum and the 0.8 clamp) is
// shared the other way round. The original keeps it in JUMP_SPEED and FIGHT_SPEED jumps back to it; cl keeps it in
// FIGHT_SPEED and JUMP_SPEED jumps forward. Swapping the two cases in the source swaps their layout too, and other
// forms of the clamp or the sums didn't change it
float CStats::GetFatAndMuscleModifier(eStatModAbilities nAbility)
{
    static float BASE_FAT_LEVEL = 200.0f;
    static float BASE_MUSCLE_LEVEL = 50.0f;
    static float MAX_HEALTH_MULT = 176.0f;
    static float CLIMB_FAT_MULT = -0.4f;
    static float CLIMB_MUSCLE_MULT = 0.2f;
    static float JUMP_FAT_MULT = -0.2f;
    static float JUMP_MUSCLE_MULT = -0.1f;
    static float FIGHT_FAT_MULT = -0.2f;
    static float FIGHT_MUSCLE_MULT = -0.1f;
    static float FIGHTDAM_FAT_MULT = 0.5f;
    static float FIGHTDAM_MUSCLE_MULT = 1.0f;
    static float BMXSPRINT_FAT_MULT = -1.0f;
    static float BMXSPRINT_MUSCLE_MULT = 0.5f;
    static float BMXSPRINT_STAMINA_MULT = 0.5f;
    static float BMXSPRINT_SKILL_MULT = 1.0f;
    static float BMXHOP_FAT_MULT = -0.5f;
    static float BMXHOP_SKILL_MULT = 1.0f;
    static float SPRINT_MAX_TIME = 3000.0f;
    static float BREATH_MAX_TIME = 3000.0f;
    static float BIKE_WHEELIE_FORCE_MULT = 0.5f;
    static float BIKE_BALANCE_FORCE_MULT = 0.3f;
    static float BIKE_BALANCE_DAMP_MULT = 0.25f;
    static float INAIR_DRIVING_SKILL_MULT = 0.5f;
    static float INAIR_FAT_MULT = 0.5f;
    static float TAKE_DAMAGE_FAT_MULT = -0.5f;
    static float TAKE_DAMAGE_MUSCLE_MULT = -0.25f;
    static float TAKE_DAMAGE_MIN_MOD = 0.5f;

    float fModifier = 1.0f;

    switch (nAbility)
    {
    case STAT_MODIFIER_CLIMB_HEIGHT:
        if (GetStatValue(FAT) > 800.0f)
            fModifier = 2.0f;
        else if (GetStatValue(FAT) > 400.0f)
            fModifier = 1.0f;
        else
            fModifier = 0.0f;
        break;
    case STAT_MODIFIER_CLIMB_SPEED:
        fModifier = 1.0f + CLIMB_FAT_MULT * CMaths::Max(0.0f, (GetStatValue(FAT) - BASE_FAT_LEVEL) /
                                                                  (1000.0f - BASE_FAT_LEVEL));
        fModifier += (GetStatValue(BODY_MUSCLE) - BASE_MUSCLE_LEVEL) * CLIMB_MUSCLE_MULT / (1000.0f - BASE_MUSCLE_LEVEL);
        if (fModifier < 0.7f)
            fModifier = 0.7f;
        break;
    case STAT_MODIFIER_JUMP_SPEED:
        fModifier = 1.0f + JUMP_FAT_MULT * CMaths::Max(0.0f, (GetStatValue(FAT) - BASE_FAT_LEVEL) /
                                                                 (1000.0f - BASE_FAT_LEVEL));
        fModifier += JUMP_MUSCLE_MULT * (GetStatValue(BODY_MUSCLE) - BASE_MUSCLE_LEVEL) / (1000.0f - BASE_MUSCLE_LEVEL);
        if (fModifier < 0.8f)
            fModifier = 0.8f;
        break;
    case STAT_MODIFIER_FIGHT_SPEED:
        fModifier = 1.0f + (GetStatValue(FAT) - BASE_FAT_LEVEL) * FIGHT_FAT_MULT / (1000.0f - BASE_FAT_LEVEL);
        fModifier += (GetStatValue(BODY_MUSCLE) - BASE_MUSCLE_LEVEL) * FIGHT_MUSCLE_MULT / (1000.0f - BASE_MUSCLE_LEVEL);
        if (fModifier < 0.8f)
            fModifier = 0.8f;
        break;
    case STAT_MODIFIER_FIGHT_DAMAGE:
        fModifier = 1.0f + (GetStatValue(FAT) - BASE_FAT_LEVEL) * FIGHTDAM_FAT_MULT / (1000.0f - BASE_FAT_LEVEL);
        fModifier +=
            (GetStatValue(BODY_MUSCLE) - BASE_MUSCLE_LEVEL) * FIGHTDAM_MUSCLE_MULT / (1000.0f - BASE_MUSCLE_LEVEL);
        if (fModifier > 2.0f)
            fModifier = 2.0f;
        break;
    case STAT_MODIFIER_BMX_SPRINT_SPEED:
        fModifier = 1.0f + (GetStatValue(FAT) - BASE_FAT_LEVEL) * BMXSPRINT_FAT_MULT / (1000.0f - BASE_FAT_LEVEL);
        fModifier +=
            (GetStatValue(BODY_MUSCLE) - BASE_MUSCLE_LEVEL) * BMXSPRINT_MUSCLE_MULT / (1000.0f - BASE_MUSCLE_LEVEL);
        fModifier += GetStatValue(STAMINA) / 1000.0f * BMXSPRINT_STAMINA_MULT;
        fModifier += GetStatValue(CYCLE_SKILL) / 1000.0f * BMXSPRINT_SKILL_MULT;
        if (fModifier > 2.0f)
            fModifier = 2.0f;
        else if (fModifier < 0.25f)
            fModifier = 0.25f;
        break;
    case STAT_MODIFIER_BMX_BUNNYHOP:
        fModifier = 1.0f + (GetStatValue(FAT) - BASE_FAT_LEVEL) * BMXHOP_FAT_MULT / (1000.0f - BASE_FAT_LEVEL);
        fModifier += GetStatValue(CYCLE_SKILL) / 1000.0f * BMXHOP_SKILL_MULT;
        if (fModifier > 2.0f)
            fModifier = 2.0f;
        else if (fModifier < 0.5f)
            fModifier = 0.5f;
        break;
    case STAT_MODIFIER_SPRINT_ENERGY:
        fModifier = GetStatValue(STAMINA) / 1000.0f * SPRINT_MAX_TIME + 150.0f;
        break;
    case STAT_MODIFIER_BREATH_UNDERWATER:
        fModifier =
            (GetStatValue(UNDERWATER_BREATH_STAMINA) + GetStatValue(STAMINA)) / 2000.0f * BREATH_MAX_TIME + 1000.0f;
        break;
    case STAT_MODIFIER_MAX_HEALTH:
        fModifier = GetStatValue(MAX_HEALTH) / 1000.0f * MAX_HEALTH_MULT;
        break;
    case STAT_MODIFIER_MAX_HEALTH_LIMIT:
        fModifier = MAX_HEALTH_MULT;
        break;
    case STAT_MODIFIER_BIKE_WHEELIE_MULT:
        fModifier = 1.0f + CMaths::Min(1.0f, GetStatValue(BIKE_SKILL) / 1000.0f) * BIKE_WHEELIE_FORCE_MULT;
        break;
    case STAT_MODIFIER_BIKE_BALANCE_FORCE:
        fModifier = 1.0f + CMaths::Min(1.0f, GetStatValue(BIKE_SKILL) / 1000.0f) * BIKE_BALANCE_FORCE_MULT;
        break;
    case STAT_MODIFIER_BIKE_BALANCE_DAMPING:
        fModifier = 1.0f + CMaths::Min(1.0f, GetStatValue(BIKE_SKILL) / 1000.0f) * BIKE_BALANCE_DAMP_MULT;
        break;
    case STAT_MODIFIER_CAR_INAIR_BALANCE:
        fModifier = 1.0f + GetStatValue(DRIVING_SKILL) / 1000.0f * INAIR_DRIVING_SKILL_MULT;
        fModifier += (GetStatValue(FAT) - BASE_FAT_LEVEL) * INAIR_FAT_MULT / (1000.0f - BASE_FAT_LEVEL);
        if (fModifier > 1.0f)
            fModifier = 1.0f;
        break;
    case STAT_MODIFIER_TAKE_DAMAGE_MULT:
        fModifier += TAKE_DAMAGE_FAT_MULT * (GetStatValue(FAT) - BASE_FAT_LEVEL) / (1000.0f - BASE_FAT_LEVEL);
        fModifier +=
            TAKE_DAMAGE_MUSCLE_MULT * (GetStatValue(BODY_MUSCLE) - BASE_MUSCLE_LEVEL) / (1000.0f - BASE_MUSCLE_LEVEL);
        if (fModifier < TAKE_DAMAGE_MIN_MOD)
            fModifier = TAKE_DAMAGE_MIN_MOD;
        break;
    }

    return fModifier;
}
#endif
