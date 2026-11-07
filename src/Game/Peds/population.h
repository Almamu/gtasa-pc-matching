// Partial: declarations are added as decompiled units need them.
#pragma once

#include "PedType.h"
#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CPed;
class CVector;

class CPopulation
{
public:
    static Int32 MaxNumberOfPedsInUse;
    static UInt16 m_PedGroups[57][21];
    static Int16 m_nNumPedsInGroup[57];
    static UInt32 m_TranslationArray[33][3];
    static Int32 CurrentWorldZone;
    static Int32 m_AllRandomPedsThisType;
    static Int32 ms_nNumGang[10];
    static Int32 ms_nNumDealers;
    static Int32 ms_nNumCop;
    static Int32 ms_nNumCivMale;
    static Int32 ms_nNumCivFemale;
    static Int32 NumberOfPedsInUseInterior;
    static bool bInPoliceStation;
    static bool m_bOnlyCreateRandomGangMembers;
    static bool m_bDontCreateRandomGangMembers;
    static bool m_bDontCreateRandomCops;
    static float PedDensityMultiplier;
    static CPed *AddPed(ePedType PedType, UInt32 PedModelIndex, const CVector &CreationCoors, bool bGiveWeapon);
    static void RemovePed(CPed *pPed);
    static void CreateWaitingCoppers(CVector SpawnCoors, float SpawnOrientation);
    static void PopulateInterior(Int32 NumPeds, CVector Coors);
    static Int32 ChoosePolicePedOccupation();
    static Int32 ChooseGangOccupation(Int32 gang);
    static Int32 ChooseCivilianOccupation(bool bMustBeMale, bool bMustBeFemale, Int32 MustHaveAnimGroup,
                                          Int32 AvoidThisOccupation, Int32 compatibleWithThisPedStat, bool bOnlyOnFoots,
                                          bool bTestForUsedOccupations, bool bAtAttractor, char *pAttractorScriptName);
    static Int32 GetPedGroupPed(Int32 PedGroup, Int32 PedWithinGroup, Int32 WorldZone);
    static Int32 GetNumPedsInGroup(Int32 PedGroup, Int32 WorldZone);
};

inline Int32 CPopulation::GetPedGroupPed(Int32 PedGroup, Int32 PedWithinGroup, Int32 WorldZone)
{
    Int32 Result = m_PedGroups[m_TranslationArray[PedGroup][WorldZone]][PedWithinGroup];
    return Result;
}

inline Int32 CPopulation::GetNumPedsInGroup(Int32 PedGroup, Int32 WorldZone)
{
    return m_nNumPedsInGroup[m_TranslationArray[PedGroup][WorldZone]];
}
