#include "GenericGameStorage.h"
#include "../Control/gamelogic.h"
#include "../Control/gangwars.h"
#include "../Control/pickups.h"
#include "../Core/Game.h"
#include "../Core/Stats.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Core/ropes.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"

char CGenericGameStorage::ms_SlotSaveDate[8][70];

char *GetSavedGameDateAndTime(int SlotNumber)
{
    return CGenericGameStorage::ms_SlotSaveDate[SlotNumber];
}

CDate::CDate()
{
    Sec = 0;
    Min = 0;
    Hour = 0;
    Day = 0;
    Month = 0;
    Year = 0;
}

bool CDate::operator>(const CDate &RhsDate) const
{
    if (Year > RhsDate.Year)
    {
        return true;
    }
    else if (Year == RhsDate.Year)
    {
        if (Month > RhsDate.Month)
        {
            return true;
        }
        else if (Month == RhsDate.Month)
        {
            if (Day > RhsDate.Day)
            {
                return true;
            }
            else if (Day == RhsDate.Day)
            {
                if (Hour > RhsDate.Hour)
                {
                    return true;
                }
                else if (Hour == RhsDate.Hour)
                {
                    if (Min > RhsDate.Min)
                    {
                        return true;
                    }
                    else if (Min == RhsDate.Min)
                    {
                        if (Sec > RhsDate.Sec)
                        {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool CDate::operator<(const CDate &RhsDate) const
{
    if (Year < RhsDate.Year)
    {
        return true;
    }
    else if (Year == RhsDate.Year)
    {
        if (Month < RhsDate.Month)
        {
            return true;
        }
        else if (Month == RhsDate.Month)
        {
            if (Day < RhsDate.Day)
            {
                return true;
            }
            else if (Day == RhsDate.Day)
            {
                if (Hour < RhsDate.Hour)
                {
                    return true;
                }
                else if (Hour == RhsDate.Hour)
                {
                    if (Min < RhsDate.Min)
                    {
                        return true;
                    }
                    else if (Min == RhsDate.Min)
                    {
                        if (Sec < RhsDate.Sec)
                        {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool CDate::operator==(const CDate &RhsDate) const
{
    if (Year == RhsDate.Year && Month == RhsDate.Month && Day == RhsDate.Day && Hour == RhsDate.Hour &&
        Min == RhsDate.Min && Sec == RhsDate.Sec)
        return true;
    return false;
}

void CDate::PopulateDateFields(const UInt8 &SecPara, const UInt8 &MinPara, const UInt8 &HourPara, const UInt8 &DayPara,
                               const UInt8 &MonthPara, const short YearPara)
{
    Sec = SecPara;
    Min = MinPara;
    Hour = HourPara;
    Day = DayPara;
    Month = MonthPara;
    Year = YearPara;
}

void CGenericGameStorage::InitRadioStationPositionList()
{
}

UInt32 CGenericGameStorage::GetSavedRadioStationPosition(Int32 i)
{
    return 0;
}

void CGenericGameStorage::DoGameSpecificStuffBeforeSave()
{
    CRopes::Shutdown();
    CPickups::RemovePickupObjects();
    CWorld::Players[0].pPed->m_nHealth = MIN(CWorld::Players[0].MaxHealth, 200);
    CGangWars::EndGangWar(false);
    CStats::IncrementStat(TIMES_SAVED, 1.0f);
    CGameLogic::PassTime(360);
    CWorld::Players[CWorld::PlayerInFocus].TimeLastEaten = 0;
    FindPlayerPed(-1)->ResetSprintEnergy();
    FindPlayerPed(-1)->SetWantedLevel(0);
    CGame::TidyUpMemory(true, false);
}

void CGenericGameStorage::InitNewSettingsAfterLoad()
{
}

bool CGenericGameStorage::RestoreForStartLoad()
{
    return false;
}
