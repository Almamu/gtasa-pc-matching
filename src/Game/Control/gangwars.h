// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CZone;
class CZoneInfo;

class CGangWars
{
public:
    static bool bGangWarsActive;
    static bool bTrainingMission;
    static Int32 ZoneInfoForTraining;
    static Int32 State;
    static UInt32 TimeStarted;
    static float Provocation;
    static CZoneInfo *pZoneInfoToFightOver;
    static CZone *pZoneToFightOver;
    static CVector CoorsOfPlayerAtStartOfWar;
    static Int32 Gang1;
    static Int32 Gang2;
    static Int32 WarFerocity;
    static UInt32 LastTimeInArea;
    static Int32 State2;
    static float TimeTillNextAttack;
    static CVector PointOfAttack;
    static Int32 FightTimer;
    static Int32 RadarBlip;
    static bool bPlayerIsCloseby;
    static bool bCanTriggerGangWarWhenOnAMission;
    static float TerritoryUnderControlPercentage;
    static float Difficulty;
    static Int32 NumSpecificZones;
    static Int32 aSpecificZones[6];
    static Int32 GangRatings[3];
    static Int32 GangRatingStrength[3];
    static bool bIsPlayerOnAMission;
    static void CheerVictory();
    static void InitAtStartOfGame();
    static void StartOffensiveGangWar();
    static void StartDefensiveGangWar();
    static void DoStuffWhenPlayerVictorious();
    static void Update();
    static void AddKillToProvocation(Int32 PedType);
    static bool DontCreateCivilians();
    static void EndGangWar(const bool bMakePedsWanderAway);
    static void ClearTheStreets();
    static void TellGangMembersTo(Int32 ToDoWhat);
    static bool PedStreamedInForThisGang(Int32 Gang);
    static bool PickStreamedInPedForThisGang(Int32 Gang, Int32 *pMI);
    static bool CreateAttackWave(Int32 Ferocity, Int32 Number);
    static bool CreateDefendingGroup(Int32 Ferocity);
    static bool AttackWaveOvercome();
    static Int32 ReleasePedsInAttackWave(bool bKillAllBlips, const bool bMakePedsWanderAway);
    static void ReleaseCarsInAttackWave();
    static void SetGangWarsActive(bool bActive);
    static void SwitchGangWarsActive();
    static bool GangWarGoingOn();
    static bool GangWarFightingGoingOn();
    static bool MakePlayerGainInfluenceInZone(float Perc);
    static void MakeEnemyGainInfluenceInZone(Int32 Gang, Int32 Points);
    static void StrengthenPlayerInfluenceInZone(Int32 Amount);
    static bool DoesPlayerControlThisZone(CZoneInfo *pZoneInfo);
    static bool PickZoneToAttack();
    static void TellStreamingWhichGangsAreNeeded(Int32 *pRequiredGangs);
    static UInt32 CalculateTimeTillNextAttack();
    static float GetTerritoryUnderControlPercentage() { return TerritoryUnderControlPercentage; }
    static void UpdateTerritoryUnderControlPercentage();
    static Bool8 CanPlayerStartAGangWarHere(CZoneInfo *pZoneToTest);
    static void ClearSpecificZonesToTriggerGangWar();
    static void SetSpecificZoneToTriggerGangWar(Int32 Zone);
    static bool Save();
    static bool Load();
};
