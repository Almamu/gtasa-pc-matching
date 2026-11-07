#include "Stats.h"
#include "Timer.h"
#include "World.h"
#include "player.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
#include "../Control/cheat.h"
#include "../Control/gangwars.h"
#include "../Control/tag.h"
#include "../Control/stuntjump.h"
#include "../Control/gamelogic.h"
#include "FileLoader.h"
#include "../FrontEnd/hud.h"
#include "Game.h"
#include "../Audio/AudioEngine.h"
#include <stdio.h>
#include <string.h>

UInt32 CStats::DebugStatValue;
bool8 CStats::m_byteB794D4;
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

// Not matching yet, so it isn't linked and the asm's is used. DecrementStat only inlines ProcessReactionStatsOnDecrement
// with this and ProcessReactionStatsOnIncrement in the file. What differs: the player's stats are reached through a pointer
// the original keeps in esi, with the health part scheduled differently.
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
            case 245:
            {
                Int32 healthNeeded = pPlayer->MaxHealth - pPlayer->pPed->m_nHealth;
                IncrementStat(335, amount);
                if (healthNeeded < amount)
                    IncrementStat(21, (amount - healthNeeded) * 0.5f);
                break;
            }
            case 335:
            {
                pPlayer->TimeLastEaten = CMaths::Min(CMaths::Max(0.0f, pPlayer->TimeLastEaten + amount * -0.5f), 36.0f);
                Int32 healthNeeded = pPlayer->MaxHealth - pPlayer->pPed->m_nHealth;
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
            StatTypesFloat[index] -= amount;
            StatTypesFloat[index] = CMaths::Max(StatTypesFloat[index], 0.0f);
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

Int32 CStats::ConvertToMins(Int32 TimeInSecs)
{
    Int32 theCurrentTime = 0;

    while (TimeInSecs >= 60)
    {
        TimeInSecs -= 60;
        theCurrentTime++;
    }

    return theCurrentTime;
}

Int32 CStats::ConvertToSecs(Int32 TimeInSecs)
{
    while (TimeInSecs >= 60)
        TimeInSecs -= 60;

    return ABS(TimeInSecs);
}

// Not matching yet, so it isn't linked and the asm's is used, and it's here for the same reason as IncrementStat. The original
// has this DecrementStat's maximum written back at one place, with no out-of-line block.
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
