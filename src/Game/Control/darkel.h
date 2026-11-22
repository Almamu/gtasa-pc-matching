#pragma once

#include "../Core/dma.h"
#include "../Weapons/WeaponInfo.h"

class CPed;
class CVehicle;

class CDarkel
{
public:
    // the DWARF's anonymous enum in CDarkel (darkel.h:31), Status's values
    enum
    {
        DARKSTAT_INITIALLY,
        DARKSTAT_FRENZYONGOING,
        DARKSTAT_FRENZYPASSED,
        DARKSTAT_FRENZYFAILED,
        DARKSTAT_2PFRENZYONGOING,
    };

    static UInt16 Status;
    static eWeaponType WeaponType;
    static int32 ModelToKill;
    static int32 ModelToKill2;
    static int32 ModelToKill3;
    static int32 ModelToKill4;
    static int32 KillsNeeded;
    static int32 TimeLimit;
    static int32 PreviousTime;
    static uint32 TimeOfFrenzyStart;
    static eWeaponType InterruptedWeaponTypeSelected;
    static eWeaponType InterruptedWeaponType;
    static int32 AmmoInterruptedWeapon;
    static GxtChar *pStartMessage;
    static int16 RegisteredKills[800][2];
    static bool bStandardSoundAndMessages;
    static bool bNeedHeadShot;
    static bool bProperKillFrenzy;
    static void Init();
    static void Update();
    static void DrawMessages();
    static uint16 ReadStatus();
    static void StartFrenzy(eWeaponType ArgWeaponType, Int32 ArgTimeLimit, UInt16 NumKillsRequired,
                            Int32 ArgModelToKill, GxtChar *pArgStartMessage, Int32 Arg2ndModelToKill,
                            Int32 Arg3rdModelToKill, Int32 Arg4thModelToKill, bool ArgStandardSoundAndMessages,
                            bool bArgNeedHeadShot);
    static void RegisterKillByPlayer(const CPed *pKilledPed, eWeaponType WeaponUsed, bool bHeadShot, Int32 PlayerNo);
    static void RegisterKillNotByPlayer(const CPed *pKilledPed, eWeaponType WeaponUsed);
    static void RegisterCarBlownUpByPlayer(CVehicle *pDestroyedAuto, Int32 Player);
    static bool ThisPedShouldBeKilledForFrenzy(const CPed *pPed);
    static bool ThisVehicleShouldBeKilledForFrenzy(const CVehicle *pVeh);
    static bool FrenzyOnGoing();
    static void ResetOnPlayerDeath();
    static void FailKillFrenzy();
    static void ResetModelsKilledByPlayer(Int32 PlayerIndex);
    static int16 QueryModelsKilledByPlayer(Int32 ModelIndex, Int32 PlayerIndex);
    static int32 FindTotalPedsKilledByPlayer(Int32 PlayerIndex);
    static uint8 CalcFade(UInt32 Time, UInt32 Start, UInt32 End);
    static void DealWithWeaponChangeAtEndOfFrenzy();
    static bool CheckDamagedWeaponType(Int32 DamagedBy, Int32 GeneralWeaponType);
};
