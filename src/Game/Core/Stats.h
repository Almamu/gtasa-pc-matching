#pragma once

#include "dma.h"

class CBike;
class CBmx;
class CVehicle;

#define STAT_DAYS_PASSED_IN_GAME 134

// The float stats' indices, from the DWARF: an anonymous enum in the original's Stats.h (line 62)
enum
{
    PROGRESS_MADE,
    TOTAL_PROGRESS,
    LONGEST_BASKETBALL,
    DIST_FOOT,
    DIST_CAR,
    DIST_BIKE,
    DIST_BOAT,
    DIST_GOLF_CART,
    DIST_HELICOPTOR,
    DIST_PLANE,
    LONGEST_WHEELIE_DIST,
    LONGEST_STOPPIE_DIST,
    LONGEST_2WHEEL_DIST,
    WEAPON_BUDGET,
    FASHION_BUDGET,
    PROPERTY_BUDGET,
    SPRAYING_BUDGET,
    LONGEST_WHEELIE_TIME,
    LONGEST_STOPPIE_TIME,
    LONGEST_2WHEEL_TIME,
    FOOD_BUDGET,
    FAT,
    STAMINA,
    BODY_MUSCLE,
    MAX_HEALTH,
    SEX_APPEAL,
    DIST_SWIMMING,
    DIST_CYCLE,
    DIST_TREADMILL,
    DIST_EXCERSISE_BIKE,
    TATTOO_BUDGET,
    HAIRDRESSING_BUDGET,
    NOT_USED_FLOAT_6,
    PROSTITUTE_BUDGET,
    NOT_USED_FLOAT_2,
    MONEY_SPENT_GAMBLING,
    MONEY_MADE_PIMPING,
    MONEY_WON_GAMBLING,
    BIGGEST_GAMBLING_WIN,
    BIGGEST_GAMBLING_LOSS,
    LARGEST_BURGLARY_SWAG,
    MONEY_MADE_BURGLARY,
    NOT_USED_FLOAT_3,
    NOT_USED_FLOAT_4,
    LONGEST_TREADMILL_TIME,
    LONGEST_EXCERSISE_BIKE_TIME,
    HEAVIEST_WEIGHT_BENCH_PRESS,
    HEAVIEST_WEIGHT_DUMBELLS,
    BEST_TIME_HOTRING,
    BEST_TIME_BMX,
    NOT_USED_INT_11,
    LONGEST_CHASE_TIME,
    LAST_CHASE_TIME,
    WAGE_BILL,
    STRIP_CLUB_BUDGET,
    CAR_MOD_BUDGET,
    TIME_SPENT_SHOPPING,
    NOT_USED_INT_1,
    NOT_USED_INT_3,
    NOT_USED_INT_4,
    NOT_USED_INT_19,
    NOT_USED_INT_5,
    TOTAL_SHOPPING_BUDGET,
    TIME_SPENT_UNDERWATER,
    RESPECT_TOTAL,
    RESPECT_GIRLFRIEND,
    RESPECT_CLOTHES,
    RESPECT_FITNESS,
    RESPECT,
    WEAPONTYPE_PISTOL_SKILL,
    WEAPONTYPE_PISTOL_SILENCED_SKILL,
    WEAPONTYPE_DESERT_EAGLE_SKILL,
    WEAPONTYPE_SHOTGUN_SKILL,
    WEAPONTYPE_SAWNOFF_SHOTGUN_SKILL,
    WEAPONTYPE_SPAS12_SHOTGUN_SKILL,
    WEAPONTYPE_MICRO_UZI_SKILL,
    WEAPONTYPE_MP5_SKILL,
    WEAPONTYPE_AK47_SKILL,
    WEAPONTYPE_M4_SKILL,
    WEAPONTYPE_SNIPERRIFLE_SKILL,
    SEX_APPEAL_CLOTHES,
    GAMBLING,
    MAX_FLOAT_STATS,
};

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
    TIMES_CHEATED,
    SPRAYINGS,
    MAX_JUMP_DISTANCE,
    MAX_JUMP_HEIGHT,
    MAX_JUMP_FLIPS,
    MAX_JUMP_SPINS,
    BEST_STUNT,
    UNIQUE_JUMPS_FOUND,
    UNIQUE_JUMPS_DONE,
    MISSIONS_ATTEMPTED,
    MISSIONS_PASSED,
    TOTAL_MISSIONS,
    TAXI_MONEY_MADE,
    PASSENGERS_DELIVERED_IN_TAXI,
    LIVES_SAVED,
    CRIMINALS_CAUGHT,
    FIRES_EXTINGUISHED,
    PIZZAS_DELIVERED,
    ASSASSINATIONS,
    LATEST_DANCE_SCORE,
    VIGILANTE_LEVEL,
    AMBULANCE_LEVEL,
    FIREFIGHTER_LEVEL,
    DRIVING_SKILL,
    TRUCK_MISSIONS_PASSED,
    TRUCK_MONEY_MADE,
    RECRUITED_GANG_MEMBERS_KILLED,
    ARMOUR,
    ENERGY,
    PHOTOS_TAKEN,
    KILL_FRENZIES_ATTEMPTED,
    KILL_FRENZIES_PASSED,
    FLIGHT_TIME,
    TIMES_DROWNED,
    NUM_GIRLS_PIMPED,
    BEST_POSITION_HOTRING,
    FLIGHT_TIME_JETPACK,
    SHOOTING_RANGE_SCORE,
    VALET_CARS_PARKED,
    KILLS_SINCE_LAST_CHECKPOINT,
    TOTAL_LEGITIMATE_KILLS,
    BLOODRING_KILLS,
    BLOODRING_TIME,
    NO_MORE_HURRICANES,
    CITIES_PASSED,
    POLICE_BRIBES,
    CARS_STOLEN,
    CURRENT_GIRLFRIENDS,
    BAD_DATES,
    GIRLS_DATED,
    TIMES_SCORED_WITH_GIRL,
    DATES,
    GIRLS_DUMPED,
    TIMES_VISITED_PROSTITUTE,
};

typedef struct
{
    uint16 stat_num;  // 0x0
    bool8 processed;  // 0x2
    uint8 condition;  // 0x3
    float value;  // 0x4
    char TextLabel[8];  // 0x8
} sStatMessageStruct;

typedef struct
{
    int16 stat_num;  // 0x0
    uint8 type;  // 0x2
    bool8 show;  // 0x3
    bool8 details;  // 0x4
} sStatStruct;

enum eStatModAbilities
{
    STAT_MODIFIER_CLIMB_HEIGHT,
    STAT_MODIFIER_CLIMB_SPEED,
    STAT_MODIFIER_JUMP_SPEED,
    STAT_MODIFIER_FIGHT_SPEED,
    STAT_MODIFIER_FIGHT_DAMAGE,
    STAT_MODIFIER_BMX_SPRINT_SPEED,
    STAT_MODIFIER_BMX_BUNNYHOP,
    STAT_MODIFIER_SPRINT_ENERGY,
    STAT_MODIFIER_BREATH_UNDERWATER,
    STAT_MODIFIER_MAX_HEALTH,
    STAT_MODIFIER_MAX_HEALTH_LIMIT,
    STAT_MODIFIER_BIKE_WHEELIE_MULT,
    STAT_MODIFIER_BIKE_BALANCE_FORCE,
    STAT_MODIFIER_BIKE_BALANCE_DAMPING,
    STAT_MODIFIER_CAR_INAIR_BALANCE,
    STAT_MODIFIER_TAKE_DAMAGE_MULT,
};

class CStats
{
public:
    static sStatMessageStruct StatMessage[128];
    static uint32 TotalNumStatMessages;
    static bool usingSexCheat;
    static bool usingRespectCheat;
    static UInt32 DebugStatValue;
    static bool8 m_byteB794D4;  // Init clears it
    static float StatTypesFloat[82];
    static Int32 StatTypesInt[223];
    static float StatReactionValue[59];
    static Int32 PedsKilledOfThisType[32];
    static Int32 FavoriteRadioStationList[14];
    static Int32 TimesMissionAttempted[100];
    static Int32 FavouriteVehicle[100];
    static Int32 FavouriteWeapon[57];
    static float MoneySpent[4];
    static float MoneyLost[4];
    static float BiggestWin[4];
    static float BiggestLoss[4];
    static bool bShowRespectStat;
    static bool bShowSexAppealStat;
    static bool8 bShowUpdateStats;
    static bool8 ShowChaseStatOnScreen;
    static Char LastMissionPassedName[8];
    static UInt32 m_SprintStaminaCounter;
    static UInt32 m_CycleStaminaCounter;
    static UInt32 m_CycleSkillCounter;
    static UInt32 m_SwimStaminaCounter;
    static UInt32 m_SwimUnderWaterCounter;
    static UInt32 m_DrivingCounter;
    static UInt32 m_FlyingCounter;
    static UInt32 m_BoatCounter;
    static UInt32 m_BikeCounter;
    static UInt32 m_FatCounter;
    static UInt32 m_RunningCounter;
    static UInt32 m_WeaponCounter;
    static UInt32 m_DeathCounter;
    static UInt32 m_MaxHealthCounter;
    static UInt32 m_AddToHealthCounter;
    static int32 m_LastWeaponTypeFired;
    static uint16 m_ThisStatIsABarChart;
    static char *GetStatID(UInt16 index);
    static bool8 GetStatType(UInt16 index);
    static float GetStatValue(UInt16 index);
    static void ModifyStat(UInt16 index, float amount);
    static void IncrementStat(UInt16 index, float amount);
    static void DecrementStat(UInt16 index, float amount);
    static void SetNewRecordStat(UInt16 index, float NewLevel);
    static void SetStatValue(UInt16 index, float NewValue);
    static uint8 GetTimesMissionAttempted(UInt8 MissionNumber);
    static void RegisterMissionAttempted(UInt8 MissionNumber);
    static void RegisterMissionPassed(UInt8 MissionNumber);
    static void RegisterFastestTime(Int32 StatIndex, Int32 NewTime);
    static void RegisterHighestScore(Int32, Int32);
    static void RegisterBestPosition(Int32 StatIndex, Int32 NewPosition);
    static float GetPercentageProgress();
    static bool8 PopulateFavoriteRadioStationList();
    static float GetFavoriteRadioStationList(Int32 station);
    static Int32 *GetFullFavoriteRadioStationList();
    static Int32 FindMostFavoriteRadioStation();
    static Int32 FindLeastFavoriteRadioStation();
    static void Init();
    static Int32 ConstructStatLine(Int32 LineID, uint8 CurrentCategory);
    static Int32 ProcessStatDetails(uint16, Int32, Int32);
    static void BuildStatLine(char *TEXT, void *NumberPtr, Int32 bNumberIsFloat, void *NumberPtr2, int32 Type);
    static GxtChar *FindCriminalRatingString();
    static Int32 FindCriminalRatingNumber();
    static bool Save();
    static bool Load();
    static bool8 CheckForThreshold(float *stored_value, float new_value);
    static bool8 IsStatCapped(UInt16 index);
    static Int32 ConvertToMins(Int32 TimeInSecs);
    static Int32 ConvertToSecs(Int32 TimeInSecs);
    static bool8 SafeToShowThisStat(uint8 index);
    static void ProcessReactionStatsOnIncrement(UInt8 index);
    static void ProcessReactionStatsOnDecrement(UInt8 index);
    static void DisplayScriptStatUpdateMessage(UInt8 type, UInt32 index, float amount);
    static void CheckForStatsMessage();
    static void LoadStatUpdateConditions();
    static void LoadActionReactionStats();
    static Int32 FindMaxNumberOfGroupMembers();
    static void UpdateRespectStat(bool8 reset);
    static void UpdateSexAppealStat();
    static void UpdateFatAndMuscleStats(uint32 nExerciseRate);
    static void UpdateStatsWhenSprinting();
    static void UpdateStatsWhenRunning();
    static void UpdateStatsWhenCycling(bool bSprinting, CBmx *pBmx);
    static void UpdateStatsWhenSwimming(bool bUnderWater, bool bSprinting);
    static void UpdateStatsWhenDriving(CVehicle *pVehicle);
    static void UpdateStatsWhenFlying(CVehicle *pVehicle);
    static void UpdateStatsWhenOnMotorBike(CBike *pBike);
    static void UpdateStatsWhenWeaponHit(int32 nWeaponType);
    static void UpdateStatsWhenFighting();
    static void UpdateStatsOnRespawn();
    static void UpdateStatsAddToHealth(uint32 nAdd);
    static float GetFatAndMuscleModifier(eStatModAbilities nAbility);
};
