#pragma once

#include "dma.h"

#define STAT_DAYS_PASSED_IN_GAME 134

// The integer stats' indices, as Android's anonymous enum has them (120-343 with no gaps), up to the last one used
enum
{
    PEOPLE_KILLED_BY_OTHERS = 120,
    PEOPLE_KILLED_BY_PLAYER,
    CARS_DESTROYED,
    BOATS_DESTROYED,
    HELICOPTORS_DESTROYED,
    PROPERTY_DESTROYED,
    ROUNDS_FIRED,
    EXPLOSIVES_USED,
    BULLETS_HIT,
    TYRES_POPPED,
    HEADS_POPPED,
    WANTED_STARS_ATTAINED,
    WANTED_STARS_EVADED,
    TIMES_ARRESTED,
    DAYS_PASSED,
    TIMES_DIED,
    TIMES_SAVED,
};

enum eStatModAbilities
{
    STAT_MODIFIER_CLIMB_HEIGHT,
    STAT_MODIFIER_CLIMB_SPEED,
    STAT_MODIFIER_JUMP_SPEED,
    STAT_MODIFIER_FIGHT_SPEED,
    STAT_MODIFIER_FIGHT_DAMAGE,
    STAT_MODIFIER_BMX_SPRINT_SPEED,
    STAT_MODIFIER_BMX_BUNNYHOP,
};

class CStats
{
public:
    static float GetStatValue(UInt16 index);
    static float GetFatAndMuscleModifier(eStatModAbilities ability);
    static void ModifyStat(UInt16 index, float amount);
    static Int32 PedsKilledOfThisType[32];
    static void IncrementStat(UInt16 index, float amount);
    static void DecrementStat(UInt16 index, float amount);
    static void DisplayScriptStatUpdateMessage(UInt8 type, UInt32 index, float amount);
    static Int32 FindMostFavoriteRadioStation();
    static void SetNewRecordStat(UInt16 index, float NewLevel);
    static void SetStatValue(UInt16 index, float NewValue);
};
