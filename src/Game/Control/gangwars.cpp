#include "gangwars.h"
#include "script.h"
#include "../Core/General.h"
#include "../Core/Stats.h"
#include "../Core/player.h"
#include "../Core/zones.h"
#include "../Maths/Maths.h"
#include "../Peds/PedType.h"
#include "../Peds/population.h"
#include "../Renderer/Streaming.h"

bool CGangWars::bGangWarsActive;
bool CGangWars::bTrainingMission;
Int32 CGangWars::ZoneInfoForTraining = -1;
bool CGangWars::bCanTriggerGangWarWhenOnAMission;
Int32 CGangWars::NumSpecificZones;
Int32 CGangWars::aSpecificZones[6];
Int32 CGangWars::State;
float CGangWars::Provocation;
float CGangWars::TimeTillNextAttack;
bool CGangWars::bIsPlayerOnAMission;

void CGangWars::InitAtStartOfGame()
{
    bGangWarsActive = false;
    State = 0;
    State2 = 0;
    Provocation = 0.0f;
    NumSpecificZones = 0;
    bIsPlayerOnAMission = false;
}

void CGangWars::AddKillToProvocation(Int32 PedType)
{
    if (bCanTriggerGangWarWhenOnAMission || !CTheScripts::IsPlayerOnAMission())
    {
        if (PedType == PEDTYPE_GANG1 || PedType == PEDTYPE_GANG3)
        {
            if (NumSpecificZones)
            {
                for (Int32 C = 0; C < NumSpecificZones; C++)
                {
                    if (CTheZones::ZoneInfoArray[CTheZones::NavigationZoneArray[aSpecificZones[C]].ZoneInfoIndex]
                            .aGangStrengths[PedType - PEDTYPE_GANG1] > 0)
                    {
                        Provocation += 1.0f;
                        return;
                    }
                }
            }
            else
            {
                Provocation += 1.0f;
            }
        }
    }
}

bool CGangWars::DontCreateCivilians()
{
    return State != 0;
}

bool CGangWars::PedStreamedInForThisGang(Int32 Gang)
{
    for (Int32 C = 0; C < CPopulation::GetNumPedsInGroup(Gang + 18, 0); C++)
    {
        if (CStreaming::HasModelLoaded(CPopulation::GetPedGroupPed(Gang + 18, C, 0)))
            return true;
    }
    return false;
}

bool CGangWars::PickStreamedInPedForThisGang(Int32 Gang, Int32 *pMI)
{
    static Int32 ModelToTry;

    for (Int32 C = 0; C < CPopulation::GetNumPedsInGroup(Gang + 18, 0); C++)
    {
        ModelToTry = (ModelToTry + 1) % CPopulation::GetNumPedsInGroup(Gang + 18, 0);
        *pMI = CPopulation::GetPedGroupPed(Gang + 18, ModelToTry, 0);
        if (CStreaming::HasModelLoaded(*pMI))
            return true;
    }
    return false;
}

bool CGangWars::GangWarGoingOn()
{
    return State != 0 || State2 != 0;
}

bool CGangWars::GangWarFightingGoingOn()
{
    return State != 0 || State2 == 2;
}

bool CGangWars::DoesPlayerControlThisZone(CZoneInfo *pZoneInfo)
{
    // FAKEMATCH (#657): the original holds the strength as an int, where Android reads the byte in each comparison
    Int32 Strength = pZoneInfo->aGangStrengths[1];

    if (Strength != 0 && Strength >= pZoneInfo->aGangStrengths[2] + pZoneInfo->aGangStrengths[0])
        return true;
    return false;
}

void CGangWars::TellStreamingWhichGangsAreNeeded(Int32 *pRequiredGangs)
{
    if (State2 != 0)
    {
        float DistToFight = (FindPlayerCoors(-1) - PointOfAttack).Magnitude2D();

        if (DistToFight < 150.0f)
            *pRequiredGangs |= 1 << Gang1;
    }
}

UInt32 CGangWars::CalculateTimeTillNextAttack()
{
    return CGeneral::GetRandomNumberInRange(0.6f, 1.5f) * 1080000;
}

#ifdef NONMATCHING
// the original pushes esi at the top, before the bTrainingMission path, and this only on the way to the loop
Bool8 CGangWars::CanPlayerStartAGangWarHere(CZoneInfo *pZoneToTest)
{
    if (bTrainingMission)
        return pZoneToTest == &CTheZones::ZoneInfoArray[ZoneInfoForTraining];

    if (NumSpecificZones == 0)
        return true;

    for (Int32 C = 0; C < NumSpecificZones; C++)
    {
        if (pZoneToTest == &CTheZones::ZoneInfoArray[CTheZones::NavigationZoneArray[aSpecificZones[C]].ZoneInfoIndex])
            return true;
    }
    return false;
}
#endif

void CGangWars::ClearSpecificZonesToTriggerGangWar()
{
    NumSpecificZones = 0;
    CTheZones::FillZonesWithGangColours(false);
}

void CGangWars::SetSpecificZoneToTriggerGangWar(Int32 Zone)
{
    aSpecificZones[NumSpecificZones++] = Zone;
    CTheZones::FillZonesWithGangColours(false);
}

void CGangWars::StrengthenPlayerInfluenceInZone(Int32 Amount)
{
    bool bPlayerControlsZoneInitially = DoesPlayerControlThisZone(pZoneInfoToFightOver);

    if (pZoneInfoToFightOver->aGangStrengths[1] < 55)
        pZoneInfoToFightOver->aGangStrengths[1] = MIN(pZoneInfoToFightOver->aGangStrengths[1] + Amount, 55);

    if (!bPlayerControlsZoneInitially && DoesPlayerControlThisZone(pZoneInfoToFightOver))
        CStats::IncrementStat(234, 1.0f);
}

#ifdef NONMATCHING
// the original then loads aGangStrengths[1] and stores it back, mov cl, [eax + 1]; mov [eax + 1], cl, which a plain
// self-assignment doesn't keep, and MAX(x, 0) adds a comparison
void CGangWars::MakeEnemyGainInfluenceInZone(Int32 Gang, Int32 Points)
{
    bool bPlayerControlsZoneInitially = DoesPlayerControlThisZone(pZoneInfoToFightOver);

    if (pZoneInfoToFightOver->aGangStrengths[1] + pZoneInfoToFightOver->aGangStrengths[2] +
            pZoneInfoToFightOver->aGangStrengths[0] ==
        0)
        return;

    pZoneInfoToFightOver->aGangStrengths[Gang] += Points;

    if (bPlayerControlsZoneInitially && !DoesPlayerControlThisZone(pZoneInfoToFightOver))
        CStats::IncrementStat(235, 1.0f);
}
#endif

bool CGangWars::MakePlayerGainInfluenceInZone(float Perc)
{
    Int32 TotalStrengthGivenToPlayer = 0;  // unused
    Int32 TotalEnemyStrengthRemaining = 0;
    bool bPlayerControlsZoneInitially = DoesPlayerControlThisZone(pZoneInfoToFightOver);

    for (Int32 Gang = 0; Gang < 10; Gang++)
    {
        if (Gang == 1)
            continue;

        Int32 OldStrength = pZoneInfoToFightOver->aGangStrengths[Gang];
        pZoneInfoToFightOver->aGangStrengths[Gang] = OldStrength * (1.0f - Perc);
        if (pZoneInfoToFightOver->aGangStrengths[Gang] < 4)
            pZoneInfoToFightOver->aGangStrengths[Gang] = 0;
        pZoneInfoToFightOver->aGangStrengths[1] += OldStrength - pZoneInfoToFightOver->aGangStrengths[Gang];
        TotalEnemyStrengthRemaining += pZoneInfoToFightOver->aGangStrengths[Gang];
    }

    if (!bPlayerControlsZoneInitially && DoesPlayerControlThisZone(pZoneInfoToFightOver))
        CStats::IncrementStat(234, 1.0f);

    return TotalEnemyStrengthRemaining == 0;
}

void CGangWars::EndGangWar(const bool bMakePedsWanderAway)
{
    State = 0;
    if (State2 != 0)
    {
        State2 = 0;
        TimeTillNextAttack = CalculateTimeTillNextAttack();
        MakeEnemyGainInfluenceInZone(Gang1, ReleasePedsInAttackWave(true, false) * 3);
    }
    Provocation = 0.0f;
    CTheZones::FillZonesWithGangColours(false);
    ReleasePedsInAttackWave(true, bMakePedsWanderAway);
    ReleaseCarsInAttackWave();
}

void CGangWars::SetGangWarsActive(bool bActive)
{
    if (bActive != bGangWarsActive)
    {
        CTheZones::FillZonesWithGangColours(!bActive);
        TimeTillNextAttack = CalculateTimeTillNextAttack();
        if (!bActive)
            EndGangWar(false);
    }
    bGangWarsActive = bActive;
}

void CGangWars::SwitchGangWarsActive()
{
    SetGangWarsActive(!bGangWarsActive);
}
