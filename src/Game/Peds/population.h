// Partial: declarations are added as decompiled units need them.
#pragma once

#include "PedType.h"
#include "../Core/dma.h"
#include "../Core/Game.h"
#include "../Maths/Vector.h"

class C2dEffect;
class CObject;
class CPed;
class CVehicle;
class CVector;

// The DWARF's anonymous enum (population.h:44), as Android's population.h has it: the world zone a ped group's
// models are read for (CPopulation::GetNumPedsInGroup, GetPedGroupPed)
enum
{
    POP_WORLD_ZONE_DEFAULT,
    POP_WORLD_ZONE_SF,
    POP_WORLD_ZONE_VEGAS,
    POP_WORLD_ZONES,
};

// The DWARF's anonymous enum (population.h:62): a ped model's race (CPopulation::FindPedRaceFromName)
enum
{
    RACE_UNKNOWN,
    RACE_BLACK,
    RACE_WHITE,
    RACE_ORIENTAL,
    RACE_HISPANIC,
};

class CLoadedCarGroup
{
public:
    Int16 aMembers[23];
    void Clear();
    void AddMember(Int32 NewMember);
    void RemoveMember(Int32 OldMember);
    Int32 GetMember(Int32 Member);
    Int32 CountMembers();
    Int32 PickRandomCar(bool bNotTooMany, const bool bOnlyPickNormalCars);
    Int32 PickLeastUsedModel(Int32 MaxUsage);
    void SortBasedOnUsage();
};

class CPopulation
{
public:
    static Int32 ms_nNumEmergency;
    static Int32 ms_nTotalCarPassengerPeds;
    static Int32 ms_nTotalCivPeds;
    static Int32 ms_nTotalGangPeds;
    static Int32 ms_nTotalPeds;
    static Int32 ms_nTotalMissionPeds;
    static UInt8 m_CountDownToPedsAtStart;
    static bool m_bIsHospital;
    static bool m_bMoreCarsAndFewerPeds;
    static float PedDensityMultiplier;
    static CLoadedCarGroup m_LoadedGangCars[11];
    static void Initialise();
    static Int32 FindPedRaceFromName(char *NameString);
    static void ManageAllPopulation();
    static void LoadPedGroups();
    static void LoadCarGroups();
    static float FindDummyDistForModel(Int32 ModelIndex);
    static float FindPedDensityMultiplierCullZone();
    static bool PedMICanBeCreatedAtAttractor(Int32 MI);
    static bool PedMICanBeCreatedInInterior(Int32 MI);
    static bool IsMale(const Int32 iOccupation);
    static bool IsFemale(const Int32 iOccupation);
    static bool IsSecurityGuard(const ePedType pedType);
    static bool IsSkateable(const CVector &vPos);
    static float PedCreationDistMultiplier();
    static bool IsSunbather(const Int32 iModelID);
    static bool CanSolicitPlayerOnFoot(const Int32 iModelID);
    static bool CanSolicitPlayerInCar(const Int32 iModelID);
    static bool CanJeerAtStripper(const Int32 iModelID);
    static void PlaceGangMembers(const ePedType eGangPedType, const int iNoOfGangMembers, const CVector &vCentrePos);
    static void PlaceMallPedsAsStationaryGroup(const CVector &vCentrePos, const Int32 iPedGroup);
    static void LoadSpecificDriverModelsForCar(Int32 CarMI);
    static Int32 FindSpecificDriverModelForCar_ToUse(Int32 CarMI);
    static void RemoveSpecificDriverModelsForCar(Int32 CarMI);
    static bool IsCorrectTimeOfDayForEffect(const C2dEffect *pEffect);
    static float FindCarMultiplierMotorway();
    static float FindPedMultiplierMotorway();
    static Int32 FindNumberOfPedsWeCanPlaceOnBenches();
    static void RemoveAllRandomPeds();
    static void ConvertAllObjectsToDummyObjects();
    static void ConvertToDummyObject(CObject *pObject);
    static void ConvertToRealObject(class CDummyObject *pDummyObject);
    static bool TestRoomForDummyObject(CObject *pObject);
    static void RemovePedsIfThePoolGetsFull();
    static void ManageDummy(class CDummy *pDummy, const CVector &vecCentre);
    static void ManagePed(CPed *pPed, const CVector &vecCentre);
    static void ManageObject(CObject *pObj, const CVector &vecCentre);
    static void UpdatePedCount(CPed *pPed, UInt8 AddOrSub);
    static bool TestSafeForRealObject(class CDummyObject *pDummy);
    static Int32 PickGangCar(Int32 Gang);
    static Int32 MaxNumberOfPedsInUse;
    static Int32 NumMiamiViceCops;
    static UInt16 m_PedGroups[57][21];
private:
    static Int16 m_nNumPedsInGroup[57];
public:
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
    static CPed *AddPed(ePedType PedType, UInt32 PedOcc, const CVector &vecPosition, bool bGiveDefaultTask);
    static CPed *AddPedInCar(CVehicle *pVehicle, bool bDriver, Int32 CarRating, int32 seat_num, bool bMustBeMale,
                             bool bCriminal);
    static void RemovePed(CPed *pPed);
    static void CreateWaitingCoppers(CVector SpawnCoors, float SpawnOrientation);
    static void PopulateInterior(Int32 NumPeds, CVector Coors);
    static Int32 ChoosePolicePedOccupation();
    static Int32 ChooseGangOccupation(int32 gang);
    static Int32 ChooseCivilianOccupation(bool bMustBeMale, bool bMustBeFemale, Int32 MustHaveAnimGroup,
                                          Int32 AvoidThisOccupation, Int32 compatibleWithThisPedStat, bool bOnlyOnFoots,
                                          bool bTestForUsedOccupations, bool bAtAttractor, char *pAttractorScriptName);
    static Int32 GetPedGroupPed(Int32 PedGroup, Int32 PedWithinGroup, Int32 WorldZone);
    // ahead of GetCarGroupCar: the first body that reads m_PedGroups has to come before the first that reads m_CarGroups
    // for Population.cpp's .bss to be the original's (the inlines here touch them before its definitions do,
    // docs/decompiling.md, "The order of a file's .bss")
    static void SetPedGroupPed(Int32 TotalPedGroup, Int32 PedWithinGroup, Int32 MI)
    {
        m_PedGroups[TotalPedGroup][PedWithinGroup] = MI;
    }
    static Int32 GetCarGroupCar(Int32 CarGroup, Int32 CarWithinGroup) { return m_CarGroups[CarGroup][CarWithinGroup]; }
    static void SetPedGroupPedIsEmpty(Int32 TotalPedGroup, Int32 PedWithinGroup)
    {
        m_PedGroups[TotalPedGroup][PedWithinGroup] = 2000;
    }
    static void SetCarGroupCar(Int32 CarGroup, Int32 CarWithinGroup, Int32 MI) { m_CarGroups[CarGroup][CarWithinGroup] = MI; }
    static void SetCarGroupCarIsEmpty(Int32 CarGroup, Int32 CarWithinGroup)
    {
        m_CarGroups[CarGroup][CarWithinGroup] = 2000;
    }
    static void SetNumPedsInGroup(Int32 TotalPedGroup, Int32 Num) { m_nNumPedsInGroup[TotalPedGroup] = Num; }
    static void SetNumCarsInGroup(Int32 CarGroup, Int32 Num) { m_nNumCarsInGroup[CarGroup] = Num; }
    static Int32 GetNumCarsInGroup(Int32 CarGroup) { return m_nNumCarsInGroup[CarGroup]; }
    static bool GetCarGroupCarIsEmpty(Int32 CarGroup, Int32 CarWithinGroup)
    {
        return m_CarGroups[CarGroup][CarWithinGroup] == 2000;
    }
    static bool GetPedGroupPedIsEmpty(Int32 PedGroup, Int32 PedWithinGroup, Int32 WorldZone)
    {
        return m_PedGroups[m_TranslationArray[PedGroup][WorldZone]][PedWithinGroup] == 2000;
    }
    static bool IsCarInCarGroup(Int32 CarGroup, Int32 MI)
    {
        for (Int32 C = 0; C < m_nNumCarsInGroup[CarGroup]; C++)
        {
            if (m_CarGroups[CarGroup][C] == MI)
                return true;
        }
        return false;
    }
private:
    static UInt16 m_CarGroups[34][23];
    static Int16 m_nNumCarsInGroup[34];
public:
    static CLoadedCarGroup m_AppropriateLoadedCars;
    static CLoadedCarGroup m_InAppropriateLoadedCars;
    static CLoadedCarGroup m_LoadedBoats;
    // Android's four, declared as its population.h has them; nothing defines or reads them yet
    static CVector RegenerationPoint_a;
    static CVector RegenerationPoint_b;
    static CVector RegenerationFront;
    static bool bZoneChangeHasHappened;
    static Int32 GetNumPedsInGroup(Int32 PedGroup, Int32 WorldZone);
    static void Shutdown();
    static void Update(bool bAddPeds);
    static bool AddToPopulation(float fMinRad, float fMaxRad, float fMinRadClose, float fMaxRadClose);
    static CPed *AddExistingPedInCar(CPed *pPed, CVehicle *pVehicle);
    static CPed *AddDeadPedInFrontOfCar(const CVector &vPedPos, CVehicle *pVehicle);
    static void GeneratePedsAtStartOfGame();
    static void ManagePopulation();
    static bool8 ArePedStatsCompatible(int32 pedStat1, int32 pedStat2);
    static bool PedMICanBeCreatedAtThisAttractor(Int32 MI, char *pBrain);
    static int32 ChooseCivilianOccupationForVehicle(bool bMustBeMale, CVehicle *pVeh);
    static void PlaceCouple(const ePedType malePedType, const Int32 iMaleOccupation, const ePedType femalePedType,
                            const Int32 iFemaleOccupation, const CVector vManPos);
    static void ChooseCivilianCoupleOccupations(Int32 &iPedMaleOccupation, Int32 &iPedFemaleOccupation);
    static void MoveCarsAndPedsOutOfAbandonedZones();
    // declared only, as the DWARF has them (population.h:122-124); libGTASA defines none of the three
    static void FindCollisionZoneForCoors(CVector *, Int32 *, eLevelName *);
    static bool IsPointInSafeZone(CVector *);
    static void FindClosestZoneForCoors(CVector *, Int32 *, eLevelName, eLevelName);
    static void DealWithZoneChange(eLevelName OldLevel, eLevelName NewLevel, bool bAtStart);
    static Int32 GeneratePedsAtAttractors(CVector Coors, float minRad, float maxRad, float minRadClose,
                                          float maxRadClose, int32 decisionMaker, Int32 NumToCreate);
    static bool8 AddPedAtAttractor(int32 pedModelIndex, C2dEffect *pEffect, CVector effectPos, class CEntity *pEntity,
                                   int32 decisionMaker);
    static float FindDistanceToNearestPedOfType(ePedType PedType, CVector TestCoors);
    static Int32 PickRiotRoadBlockCar();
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
