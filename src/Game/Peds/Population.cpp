#include "population.h"
#include "copped.h"
#include "Gangs.h"
#include "Ped.h"
#include "PedGroup.h"
#include "PopCycle.h"
#include "../Collision/ColPoint.h"
#include "../Collision/Collision.h"
#include "../Animation/AnimManager.h"
#include "../Animation/CutsceneMgr.h"
#include "../Collision/ColStore.h"
#include "../Control/cheat.h"
#include "../Control/darkel.h"
#include "../Control/script.h"
#include "../Control/gangwars.h"
#include "../Control/pathfind.h"
#include "../Core/Camera.h"
#include "../Core/Clock.h"
#include "../Core/Dummy.h"
#include "../Core/Game.h"
#include "../Core/General.h"
#include "../Core/Pools.h"
#include "../Core/Sector.h"
#include "../Core/SurfaceTable.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Core/ModelIndices.h"
#include "../ModelInfo/PedModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/DummyObject.h"
#include "../Objects/Object.h"
#include "../Renderer/2DEffect.h"
#include "../RwStuff/VisibilityPlugins.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/glass.h"
#include "../Renderer/weather.h"
#include "../Renderer/zonecull.h"
#include "../Task/TaskSecondary.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/Vehicle.h"
#include "CivilianPed.h"
#include "EmergencyPed.h"
#include "PedAttractor.h"
#include "pedplacement.h"
#include "../Task/TaskAttack.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskCarUtils.h"
#include "../Vehicles/Automobile.h"
#include "../Control/carctrl.h"
#include "../Task/TaskPartner.h"
#include "../Task/TaskSeekEntity.h"
#include "../Control/gamelogic.h"
#include "../Weapons/WeaponInfo.h"
#include "PedIntelligence.h"
#include "../Event/Events.h"
#include "../Task/TaskGoTo.h"
#include <float.h>
#include "PlayerPed.h"
#include <string.h>

#define strcasecmp _stricmp

inline CBoundingBox &CBaseModelInfo::GetBoundingBox()
{
    return *m_pColModel;
}

inline float CEntity::GetBoundRadius() const
{
    return CModelInfo::GetBoundingBox(m_nModelIndex).GetBoundRadius();
}

class CReplay
{
public:
    static uint8 Mode;
};

void CPopulation::Initialise()
{
    ms_nNumCivMale = 0;
    ms_nNumCivFemale = 0;
    ms_nNumCop = 0;
    ms_nNumEmergency = 0;
    for (Int32 C = 0; C < 10; C++)
    {
        ms_nNumGang[C] = 0;
    }
    ms_nTotalCarPassengerPeds = 0;
    ms_nTotalCivPeds = 0;
    ms_nTotalGangPeds = 0;
    ms_nTotalPeds = 0;
    ms_nTotalMissionPeds = 0;

    m_CountDownToPedsAtStart = 5;

    m_bIsHospital = false;

    PedDensityMultiplier = 1.0f;
    m_AllRandomPedsThisType = -1;
    MaxNumberOfPedsInUse = 25;
    NumberOfPedsInUseInterior = 40;
    bInPoliceStation = false;
    m_bDontCreateRandomGangMembers = false;
    m_bOnlyCreateRandomGangMembers = false;
    m_bDontCreateRandomCops = false;
    m_bMoreCarsAndFewerPeds = false;

    LoadPedGroups();
    LoadCarGroups();
}

void CPopulation::Shutdown()
{
}

float CPopulation::FindDummyDistForModel(Int32 ModelIndex)
{
    if (ModelIndex == MI_SAMSITE || ModelIndex == MI_SAMSITE2)
        return 750.0f;
    return 80.0f;
}

float CPopulation::FindPedDensityMultiplierCullZone()
{
    if (CCullZones::FewerPeds())
        return 0.6f;
    return 1.0f;
}

void CPopulation::RemovePed(CPed *pPed)
{
    CWorld::Remove(pPed);
    delete pPed;
}

Int32 CPopulation::ChoosePolicePedOccupation()
{
    return 0;
}

bool8 CPopulation::ArePedStatsCompatible(int32 pedStat1, int32 pedStat2)
{
    if (pedStat1 == PEDSTAT_PLAYER || pedStat2 == PEDSTAT_PLAYER || pedStat1 == PEDSTAT_COP ||
        pedStat2 == PEDSTAT_COP || pedStat1 == PEDSTAT_MEDIC || pedStat2 == PEDSTAT_MEDIC || pedStat1 == PEDSTAT_FIRE ||
        pedStat2 == PEDSTAT_FIRE || pedStat1 == PEDSTAT_TRAMP_MALE || pedStat2 == PEDSTAT_TRAMP_MALE ||
        pedStat1 == PEDSTAT_TRAMP_FEMALE || pedStat2 == PEDSTAT_TRAMP_FEMALE || pedStat1 == PEDSTAT_TOURIST ||
        pedStat2 == PEDSTAT_TOURIST || pedStat1 == PEDSTAT_PROSTITUTE || pedStat2 == PEDSTAT_PROSTITUTE ||
        pedStat1 == PEDSTAT_CRIMINAL || pedStat2 == PEDSTAT_CRIMINAL || pedStat1 == PEDSTAT_BUSKER ||
        pedStat2 == PEDSTAT_BUSKER || pedStat1 == PEDSTAT_TAXIDRIVER || pedStat2 == PEDSTAT_TAXIDRIVER ||
        pedStat1 == PEDSTAT_PSYCHO || pedStat2 == PEDSTAT_PSYCHO || pedStat1 == PEDSTAT_STEWARD ||
        pedStat2 == PEDSTAT_STEWARD || pedStat1 == PEDSTAT_SPORTSFAN || pedStat2 == PEDSTAT_SPORTSFAN ||
        pedStat1 == PEDSTAT_SHOPPER || pedStat2 == PEDSTAT_SHOPPER || pedStat1 == PEDSTAT_OLDSHOPPER ||
        pedStat2 == PEDSTAT_OLDSHOPPER || pedStat1 == PEDSTAT_BEACH_GUY || pedStat2 == PEDSTAT_BEACH_GUY ||
        pedStat1 == PEDSTAT_BEACH_GIRL || pedStat2 == PEDSTAT_BEACH_GIRL || pedStat1 == PEDSTAT_SKATER ||
        pedStat2 == PEDSTAT_SKATER || pedStat1 == PEDSTAT_STD_MISSION || pedStat2 == PEDSTAT_STD_MISSION ||
        pedStat1 == PEDSTAT_COWARD || pedStat2 == PEDSTAT_COWARD)
        return false;

    if ((pedStat1 >= PEDSTAT_GANG1 && pedStat1 <= PEDSTAT_GANG7) ||
        (pedStat2 >= PEDSTAT_GANG1 && pedStat2 <= PEDSTAT_GANG7))
        return false;

    if (pedStat1 == PEDSTAT_OLD_GUY || pedStat1 == PEDSTAT_OLD_GIRL)
    {
        if (pedStat2 == PEDSTAT_OLD_GUY || pedStat2 == PEDSTAT_OLD_GIRL)
            return true;
        return false;
    }

    return true;
}

bool CPopulation::PedMICanBeCreatedAtAttractor(Int32 MI)
{
    switch (((CPedModelInfo *)CModelInfo::GetModelInfo(MI))->GetDefaultPedType())
    {
    case PEDTYPE_DEALER:
    case PEDTYPE_MEDIC:
    case PEDTYPE_FIRE:
    case PEDTYPE_CRIMINAL:
    case PEDTYPE_BUM:
    case PEDTYPE_PROSTITUTE:
        return false;
    default:
        return true;
    }
}

bool CPopulation::PedMICanBeCreatedAtThisAttractor(Int32 MI, char *pBrain)
{
    if (pBrain == NULL)
        return true;

    ePedType PedType = ((CPedModelInfo *)CModelInfo::GetModelInfo(MI))->GetDefaultPedType();

    // the model indices are literals: the DWARF has no names for them
    if (!strcasecmp(pBrain, "COPSIT") || !strcasecmp(pBrain, "COPLOOK") || !strcasecmp(pBrain, "BROWSE"))
    {
        if (PedType == PEDTYPE_COP)
            return true;
        return false;
    }
    else if (PedType == PEDTYPE_COP)
    {
        return false;
    }
    else if (!strcasecmp(pBrain, "DANCER"))
    {
        switch (MI)
        {
        case 12:
        case 20:
        case 22:
        case 40:
        case 46:
        case 56:
        case 58:
        case 59:
        case 60:
        case 91:
        case 93:
        case 98:
        case 101:
            return true;
        }
        return false;
    }
    else if (!strcasecmp(pBrain, "BARGUY") || !strcasecmp(pBrain, "PEDROUL") || !strcasecmp(pBrain, "PEDCARD") ||
             !strcasecmp(pBrain, "PEDSLOT"))
    {
        switch (MI)
        {
        case 27:
        case 35:
        case 50:
        case 69:
        case 71:
        case 72:
        case 73:
        case 77:
        case 134:
        case 135:
        case 136:
        case 137:
        case 142:
        case 153:
        case 170:
        case 218:
        case 225:
        case 226:
        case 229:
        case 230:
        case 232:
        case 233:
        case 236:
        case 239:
            return false;
        }
        return true;
    }
    else if (!strcasecmp(pBrain, "STRIPW"))
    {
        switch (MI)
        {
        case 87:
        case 244:
        case 246:
        case 256:
        case 257:
            return true;
        }
        return false;
    }
    else if (!strcasecmp(pBrain, "STRIPM"))
    {
        // PC reads the model's ped type again here and returns the comparison (setne), as an inlined IsFemale does
        return !IsFemale(MI);
    }

    return true;
}

bool CPopulation::PedMICanBeCreatedInInterior(Int32 MI)
{
    switch (((CPedModelInfo *)CModelInfo::GetModelInfo(MI))->GetDefaultPedType())
    {
    case PEDTYPE_COP:
    case PEDTYPE_GANG1:
    case PEDTYPE_GANG2:
    case PEDTYPE_GANG3:
    case PEDTYPE_GANG4:
    case PEDTYPE_GANG5:
    case PEDTYPE_GANG6:
    case PEDTYPE_GANG7:
    case PEDTYPE_GANG8:
    case PEDTYPE_GANG9:
    case PEDTYPE_GANG10:
    case PEDTYPE_DEALER:
    case PEDTYPE_MEDIC:
    case PEDTYPE_FIRE:
    case PEDTYPE_CRIMINAL:
    case PEDTYPE_BUM:
    case PEDTYPE_PROSTITUTE:
        return false;
    default:
        return true;
    }
}

bool CPopulation::IsMale(const Int32 iOccupation)
{
    return ((CPedModelInfo *)CModelInfo::GetModelInfo(iOccupation))->GetDefaultPedType() == PEDTYPE_CIVMALE;
}

bool CPopulation::IsFemale(const Int32 iOccupation)
{
    return ((CPedModelInfo *)CModelInfo::GetModelInfo(iOccupation))->GetDefaultPedType() == PEDTYPE_CIVFEMALE;
}

bool CPopulation::IsSecurityGuard(const ePedType pedType)
{
    return false;
}

bool CPopulation::IsSkateable(const CVector &vPos)
{
    CColPoint colPoint;
    CEntity *pColEntity = NULL;

    CWorld::ProcessVerticalLine(vPos + CVector(0.0f, 0.0f, 2.0f), vPos.z - 2.0f, colPoint, pColEntity, true, false,
                                false, false, false, false, NULL);
    if (pColEntity)
    {
        return g_surfaceInfos.IsSkateable(colPoint.GetSurfaceTypeB());
    }

    return false;
}

Int32 CPopulation::ChooseGangOccupation(Int32 gang)
{
    return CGangs::ChooseGangPedModel(gang);
}

CPed *CPopulation::AddExistingPedInCar(CPed *pPed, CVehicle *pVehicle)
{
    return pPed;
}

void CPopulation::MoveCarsAndPedsOutOfAbandonedZones()
{
}

void CPopulation::DealWithZoneChange(eLevelName OldLevel, eLevelName NewLevel, bool bAtStart)
{
}

float CPopulation::PedCreationDistMultiplier()
{
    float Mult;
    if (FindPlayerVehicle(-1, false))
    {
        Mult = CMaths::Sqrt(
            FindPlayerVehicle(-1, false)->GetMoveSpeed().x * FindPlayerVehicle(-1, false)->GetMoveSpeed().x +
            FindPlayerVehicle(-1, false)->GetMoveSpeed().y * FindPlayerVehicle(-1, false)->GetMoveSpeed().y) - 0.1f + 1.0f;
        if (1.0f > Mult)
            return 1.0f;
        if (1.5f < Mult)
            return 1.5f;
    }
    // the no-vehicle 1.0f goes through Mult, so that its ret is shared with the unclamped one's
    else
        Mult = 1.0f;

    return Mult;
}

bool CPopulation::IsSunbather(const Int32 iModelID)
{
    CPedModelInfo *pModelInfo = (CPedModelInfo *)CModelInfo::GetModelInfo(iModelID);
    if (pModelInfo->GetDefaultPedStats() == PEDSTAT_BEACH_GUY || pModelInfo->GetDefaultPedStats() == PEDSTAT_BEACH_GIRL)
    {
        return true;
    }
    return false;
}

bool CPopulation::CanSolicitPlayerOnFoot(const Int32 iModelID)
{
    return false;
}

bool CPopulation::CanSolicitPlayerInCar(const Int32 iModelID)
{
    CPedModelInfo *pModelInfo = (CPedModelInfo *)CModelInfo::GetModelInfo(iModelID);
    if (pModelInfo->GetDefaultPedType() == PEDTYPE_PROSTITUTE)
        return true;
    return false;
}

bool CPopulation::CanJeerAtStripper(const Int32 iModelID)
{
    CPedModelInfo *pModelInfo = (CPedModelInfo *)CModelInfo::GetModelInfo(iModelID);
    if (pModelInfo->GetDefaultPedType() == PEDTYPE_CIVMALE)
        return true;
    return false;
}

void CPopulation::PlaceGangMembers(const ePedType eGangPedType, const int iNoOfGangMembers, const CVector &vCentrePos)
{
    CPedGroupPlacer groupPlacer;
    groupPlacer.PlaceGroup(eGangPedType, iNoOfGangMembers, vCentrePos, 5);
}

void CPopulation::PlaceMallPedsAsStationaryGroup(const CVector &vCentrePos, const Int32 iPedGroup)
{
    if (CGame::currArea == 4)
    {
    const int iOccupation = ChooseCivilianOccupation(false, false, -1, -1, -1, false, true, false, NULL);
    const ePedType pedType = ((CPedModelInfo *)CModelInfo::GetModelInfo(iOccupation))->GetDefaultPedType();
    const int iGangSize = CPedGroupPlacer::ComputeRandomisedGangSize();
    CPedGroupPlacer groupPlacer;
    groupPlacer.PlaceGroup(pedType, iGangSize, vCentrePos, 2);
    }
}

void CPopulation::LoadSpecificDriverModelsForCar(Int32 CarMI)
{
    // the model indices are literals: the DWARF has no names for them
    switch (CarMI)
    {
    case 481:
        CStreaming::RequestModel(23, 10);
        break;
    case 448:
        CStreaming::RequestModel(155, 10);
        break;
    case 420:
    case 438:
        CStreaming::RequestModel(CStreaming::GetDefaultCabDriverModel(), 10);
        break;
    case 463:
        CStreaming::RequestModel(247, 10);
        CStreaming::RequestModel(248, 10);
        break;
    case 409:
        CStreaming::RequestModel(255, 10);
        break;
    case 423:
        CStreaming::RequestModel(264, 10);
        break;
    case 428:
        CStreaming::RequestModel(71, 10);
        break;
    }
}

Int32 CPopulation::FindSpecificDriverModelForCar_ToUse(Int32 CarMI)
{
    switch (CarMI)
    {
    case 481:
        return 23;
    case 448:
        return 155;
    case 420:
    case 438:
        return CStreaming::GetDefaultCabDriverModel();
    case 463:
        switch (CGeneral::GetRandomNumberInRange(0, 3))
        {
        case 0:
            return 247;
        case 1:
            return 248;
        }
        break;
    case 409:
        return 255;
    case 423:
        return 264;
    case 428:
        return 71;
    }
    return -1;
}

void CPopulation::RemoveSpecificDriverModelsForCar(Int32 CarMI)
{
    switch (CarMI)
    {
    case 481:
        CStreaming::SetModelIsDeletable(23);
        CStreaming::SetModelTxdIsDeletable(23);
        break;
    case 448:
        CStreaming::SetModelIsDeletable(155);
        CStreaming::SetModelTxdIsDeletable(155);
        break;
    case 420:
    case 438:
    {
        Int32 MI = CStreaming::GetDefaultCabDriverModel();
        CStreaming::SetModelIsDeletable(MI);
        CStreaming::SetModelTxdIsDeletable(MI);
        break;
    }
    case 463:
        CStreaming::SetModelIsDeletable(247);
        CStreaming::SetModelTxdIsDeletable(247);
        CStreaming::SetModelIsDeletable(248);
        CStreaming::SetModelTxdIsDeletable(248);
        break;
    case 409:
        CStreaming::SetModelIsDeletable(255);
        CStreaming::SetModelTxdIsDeletable(255);
        break;
    case 423:
        CStreaming::SetModelIsDeletable(264);
        CStreaming::SetModelTxdIsDeletable(264);
        break;
    case 428:
        CStreaming::SetModelIsDeletable(71);
        CStreaming::SetModelTxdIsDeletable(71);
        break;
    }
}

bool CPopulation::IsCorrectTimeOfDayForEffect(const C2dEffect *pEffect)
{
    // the attractor types are literals: the DWARF has no enum for them
    if (pEffect->attr.q.m_type == 0 || pEffect->attr.q.m_type == 1 || pEffect->attr.q.m_type == 2 ||
        pEffect->attr.q.m_type == 8)
    {
        Int32 iTime = CClock::GetGameClockHours();
        return iTime > 8 && iTime < 20;
    }
    return true;
}

float CPopulation::FindCarMultiplierMotorway()
{
    if (m_bMoreCarsAndFewerPeds)
        return 1.7f;
    return 1.0f;
}

float CPopulation::FindPedMultiplierMotorway()
{
    if (m_bMoreCarsAndFewerPeds)
        return 1.0f;
    return 1.0f;
}

void CLoadedCarGroup::Clear()
{
    memset(aMembers, 0xff, sizeof(aMembers));
}

void CLoadedCarGroup::AddMember(Int32 NewMember)
{
    for (Int32 C = 0; C < 23; C++)
    {
        if (aMembers[C] < 0)
        {
            aMembers[C] = NewMember;
            return;
        }
    }
}

void CLoadedCarGroup::RemoveMember(Int32 OldMember)
{
    for (Int32 C = 0; C < 23; C++)
    {
        if (aMembers[C] == OldMember)
        {
            for (Int32 K = C; K < 22; K++)
            {
                aMembers[K] = aMembers[K + 1];
            }
            aMembers[22] = -1;
            return;
        }
    }
}

Int32 CLoadedCarGroup::GetMember(Int32 Member)
{
    return aMembers[Member];
}

Int32 CLoadedCarGroup::CountMembers()
{
    Int32 Result = 0;

    for (Int32 C = 0; C < 23; C++)
    {
        if (aMembers[C] >= 0)
            Result++;
        else
            break;
    }

    return Result;
}

Int32 CLoadedCarGroup::PickRandomCar(bool bNotTooMany, const bool bOnlyPickNormalCars)
{
    Int32 Num = CountMembers();
    if (Num == 0)
        return -1;

    Int32 TotalFreq = 0;
    Int32 C;
    Int16 aNormalMembers[23];
    Int32 NumberOfNormalCars;
    int32 VehicleClass;

    if (bOnlyPickNormalCars)
    {
        for (C = 0; C < 23; C++)
        {
            aNormalMembers[C] = -1;
        }
        NumberOfNormalCars = 0;
        for (C = 0; C < Num; C++)
        {
            VehicleClass = ((CVehicleModelInfo *)CModelInfo::GetModelInfo(aMembers[C]))->GetVehicleList();
            switch (VehicleClass)
            {
            case 0:
            case 1:
            case 2:
            case 8:
                aNormalMembers[NumberOfNormalCars] = aMembers[C];
                TotalFreq += ((CVehicleModelInfo *)CModelInfo::GetModelInfo(aMembers[C]))->GetVehicleFreq();
                NumberOfNormalCars++;
                break;
            }
        }
    }
    else
    {
        for (C = 0; C < Num; C++)
        {
            TotalFreq += ((CVehicleModelInfo *)CModelInfo::GetModelInfo(aMembers[C]))->GetVehicleFreq();
        }
    }

    if (TotalFreq == 0)
        return -1;

    for (C = 0; C < 10; C++)
    {
        Int32 Member = 0, MI;
        Int32 FreqRandom = CGeneral::GetRandomNumberInRange(0, TotalFreq);

        if (bOnlyPickNormalCars)
            MI = aNormalMembers[Member];
        else
            MI = aMembers[Member];

        while (FreqRandom > ((CVehicleModelInfo *)CModelInfo::GetModelInfo(MI))->GetVehicleFreq())
        {
            FreqRandom -= ((CVehicleModelInfo *)CModelInfo::GetModelInfo(MI))->GetVehicleFreq();
            Member++;
            if (bOnlyPickNormalCars)
                MI = aNormalMembers[Member];
            else
                MI = aMembers[Member];
        }

        if (!CTheScripts::HasCarModelBeenSuppressed(MI) && !CTheScripts::HasVehicleModelBeenBlockedByScript(MI))
        {
            if (!CStreaming::WeAreTryingToPhaseVehicleOut(MI))
            {
                if (!bNotTooMany || CModelInfo::GetModelInfo(MI)->GetNumRefs() < 3)
                    return MI;
            }
        }
    }

    return -1;
}

void CLoadedCarGroup::SortBasedOnUsage()
{
    Int32 Num = CountMembers();

    bool bChangeMade = true;
    while (bChangeMade)
    {
        bChangeMade = false;
        for (Int32 C = 0; C < Num - 1; C++)
        {
            if (((CVehicleModelInfo *)CModelInfo::GetModelInfo(aMembers[C]))->GetNumTimesUsed() <
                ((CVehicleModelInfo *)CModelInfo::GetModelInfo(aMembers[C + 1]))->GetNumTimesUsed())
            {
                Int32 Temp = aMembers[C];
                aMembers[C] = aMembers[C + 1];
                aMembers[C + 1] = Temp;
                bChangeMade = true;
            }
        }
    }
}

Int32 CLoadedCarGroup::PickLeastUsedModel(Int32 MaxUsage)
{
    Int32 Num = CountMembers();

    Int32 MI = -1;
    Int32 BestRefs = 999;
    Int32 BestUsage = 999;

    for (Int32 C = 0; C < Num; C++)
    {
        if (CModelInfo::GetModelInfo(aMembers[C])->GetNumRefs() < BestRefs ||
            (CModelInfo::GetModelInfo(aMembers[C])->GetNumRefs() == BestRefs &&
             ((CVehicleModelInfo *)CModelInfo::GetModelInfo(aMembers[C]))->GetNumTimesUsed() < BestUsage))
        {
            MI = aMembers[C];
            BestRefs = CModelInfo::GetModelInfo(MI)->GetNumRefs();
            BestUsage = ((CVehicleModelInfo *)CModelInfo::GetModelInfo(MI))->GetNumTimesUsed();
        }
    }

    if (BestUsage > MaxUsage)
        MI = -1;

    return MI;
}

Int32 CPopulation::FindNumberOfPedsWeCanPlaceOnBenches()
{
    Int32 ReturnVal;
    Int32 MaxNumCivilians = MIN(MaxNumberOfPedsInUse, CPopCycle::m_NumOther_Peds);
    MaxNumCivilians *= CPopulation::PedDensityMultiplier * CPopulation::FindPedDensityMultiplierCullZone();

    if (CGame::currArea)
    {
        MaxNumCivilians = NumberOfPedsInUseInterior;
    }

    ReturnVal = MaxNumCivilians - ms_nNumCivMale - ms_nNumCivFemale;

    ReturnVal += 2;

    return ReturnVal;
}

void CPopulation::RemoveAllRandomPeds()
{
    CPedPool &pool = CPools::GetPedPool();

    int32 i = pool.GetSize();
    while (i--)
    {
        CPed *pPed = pool.GetSlot(i);
        if (pPed)
        {
            if (pPed->CanBeDeleted())
            {
                CWorld::Remove(pPed);
                delete pPed;
            }
        }
    }
}

void CPopulation::RemovePedsIfThePoolGetsFull()
{
    if ((CTimer::m_FrameCounter & 7) == 5)
    {
        CPedPool &pool = CPools::GetPedPool();

        if (pool.GetNoOfFreeSpaces() < 8)
        {
            int32 i;
            CPed *pPed;
            float NearestDist, Dist;
            CPed *pNearestPed;

            NearestDist = 10000000.0f;
            pNearestPed = NULL;
            i = pool.GetSize();
            while (i--)
            {
                pPed = pool.GetSlot(i);
                if (pPed)
                {
                    if (pPed->CanBeDeleted())
                    {
                        Dist = (TheCamera.GetPosition() - pPed->GetPosition()).Magnitude();
                        if (Dist < NearestDist)
                        {
                            NearestDist = Dist;
                            pNearestPed = pPed;
                        }
                    }
                }
            }

            if (pNearestPed)
            {
                CWorld::Remove(pNearestPed);
                delete pNearestPed;
            }
        }
    }
}

void CPopulation::ManageDummy(CDummy *pDummy, const CVector &vecCentre)
{
    if (pDummy->GetAreaCode() == CGame::currArea || pDummy->GetAreaCode() == 13)
    {
        if (pDummy->m_nFlags.bIsVisible)
        {
            float fDistance = (pDummy->GetPosition() - vecCentre).Magnitude();

            if (fDistance < FindDummyDistForModel(pDummy->GetModelIndex()))
            {
                ConvertToRealObject((CDummyObject *)pDummy);
            }
        }
    }
}

bool CPopulation::TestRoomForDummyObject(CObject *pObject)
{
    Int16 Num;
    CVector Center;
    Center = pObject->GetRelatedDummy()->GetBoundCentre();
    float Radius = CModelInfo::GetModelInfo(pObject->GetModelIndex())->GetColModel().GetBoundRadius();

    CWorld::FindObjectsKindaColliding(Center, Radius, false, &Num, 2, NULL, false, true, true, false, false);

    if (Num)
        return false;

    return true;
}

void CPopulation::ConvertToDummyObject(CObject *pObject)
{
    CDummyObject *pDummyObject = pObject->GetRelatedDummy();

    if (pDummyObject)
    {
        if (!TestRoomForDummyObject(pObject))
            return;

        pDummyObject->m_nFlags.bIsVisible = true;
        pDummyObject->UpdateFromObject(pObject);
    }

    // a bug in the original: this runs without a related dummy too, and writes through the null pointer for glass
    if (CGlass::IsObjectGlass(pObject) && !CGlass::GlassObjectKeepsOwnModel(pObject))
    {
        pDummyObject->m_nFlags.bIsVisible = false;
    }

    CWorld::Remove(pObject);
    delete pObject;

    if (pDummyObject)
    {
        CWorld::Add(pDummyObject);
    }
}

void CPopulation::ConvertAllObjectsToDummyObjects()
{
    CObject *pObj;
    int32 i = CPools::GetObjectPool().GetSize();

    while (i--)
    {
        pObj = CPools::GetObjectPool().GetSlot(i);
        if (pObj && pObj->ObjectCreatedBy == RANDOM_OBJECT)
        {
            ConvertToDummyObject(pObj);
        }
    }
}

Int32 CPopulation::PickGangCar(Int32 Gang)
{
    return m_LoadedGangCars[Gang].PickRandomCar(false, false);
}
void CPopulation::ManageObject(CObject *pObj, const CVector &vecCentre)
{
    if (pObj->CanBeDeleted())
    {
        CVector vecTargetObject = pObj->GetPosition() - vecCentre;
        float fDistance = vecTargetObject.Magnitude();

        if (pObj->ObjectCreatedBy == TEMP_OBJECT)
        {
            if (pObj->GetModelIndex() == MI_ROADWORKBARRIER1 || pObj->GetModelIndex() == MI_ROADBLOCKFUCKEDCAR1 ||
                pObj->GetModelIndex() == MI_ROADBLOCKFUCKEDCAR2 || pObj->GetModelIndex() == MI_BEACHBALL)
            {
                if (fDistance > 120.0f)
                {
                    CWorld::Remove(pObj);
                    delete pObj;
                }
            }
            else if (pObj->GetModelIndex() >= MI_BEACHTOWEL01 && pObj->GetModelIndex() <= MI_BEACHTOWEL04)
            {
                if (fDistance > 64.5f || (fDistance > 35.0f && !pObj->GetIsOnScreen()))
                {
                    CWorld::Remove(pObj);
                    delete pObj;
                }
            }
            else
            {
                if (fDistance > 54.5f || (fDistance > 25.0f && !pObj->GetIsOnScreen()) ||
                    CTimer::GetTimeInMilliseconds() > pObj->m_nEndOfLifeTime)
                {
                    CWorld::Remove(pObj);
                    delete pObj;
                }
                else if (pObj->GetRwObject())
                {
                    if (RwObjectGetType(pObj->GetRwObject()) == rpCLUMP)
                    {
                        if (pObj->m_nObjectFlags.bFadeOut)
                        {
                            if (CVisibilityPlugins::GetClumpAlpha((RpClump *)pObj->GetRwObject()) == 0 ||
                                !pObj->IsVisible())
                            {
                                CWorld::Remove(pObj);
                                delete pObj;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            float fResetDist;
            if (pObj->GetRelatedDummy())
            {
                CVector vecResetDist = pObj->GetRelatedDummy()->GetPosition() - vecCentre;
                fResetDist = vecResetDist.Magnitude();
            }
            else
            {
                fResetDist = 100000.0f;
            }

            if (fDistance > FindDummyDistForModel(pObj->GetModelIndex()) &&
                fResetDist > FindDummyDistForModel(pObj->GetModelIndex()))
            {
                ConvertToDummyObject(pObj);
            }
        }
    }
}
void CPopulation::ManagePed(CPed *pPed, const CVector &vecCentre)
{
    // the columns at line 560 have a `!` before the call: the body is nested, not an early return
    if (!pPed->IsPlayer())
    {
        if (pPed->CanBeDeleted() && !pPed->m_nPedFlags.bInVehicle &&
            !(pPed->m_pAttachToEntity && pPed->m_pAttachToEntity->GetType() == ENTITY_TYPE_VEHICLE))
        {
            int32 timeSinceDead = CTimer::GetTimeInMilliseconds() - pPed->m_nTimeOfDeath;
            if (pPed->GetPedState() == PED_DEAD &&
                (timeSinceDead > 30000 || ((bool8)CDarkel::FrenzyOnGoing() && timeSinceDead > 15000) ||
                 (timeSinceDead > 8000 && CGangWars::GangWarFightingGoingOn())))
            {
                pPed->m_nPedFlags.bFadeOut = true;
            }

            if (pPed->m_nPedFlags.bFadeOut && CVisibilityPlugins::GetClumpAlpha((RpClump *)pPed->GetRwObject()) == 0)
            {
                RemovePed(pPed);
            }
            else
            {
                float DiffX = pPed->GetPosition().x - vecCentre.x;
                float DiffY = pPed->GetPosition().y - vecCentre.y;
                float Dist = CMaths::Sqrt(DiffX * DiffX + DiffY * DiffY);
                bool bRemovePed = false;

                {
                    float fDist = pPed->fRemoveRangeMultiplier * Dist;
                    if (pPed->GetPedType() >= PEDTYPE_GANG1 && pPed->GetPedType() <= PEDTYPE_GANG10)
                    {
                        fDist -= 30.0f;
                    }
                    else if (pPed->m_nPedFlags.bDeadPedInFrontOfCar && pPed->m_pMyAccidentVehicle)
                    {
                        fDist = 0.0f;
                    }

                    if (fDist > 65.0f * TheCamera.GenerationDistMultiplier * PedCreationDistMultiplier())
                    {
                        bRemovePed = true;
                    }
                    else if (!pPed->m_nPedFlags.bCullExtraFarAway &&
                             fDist > PedCreationDistMultiplier() * TheCamera.GenerationDistMultiplier * 54.5f)
                    {
                        bRemovePed = true;
                    }
                    else if (fDist > 25.0f * PedCreationDistMultiplier())
                    {
                        bool bPedIsOnScreen = pPed->GetIsOnScreen();

                        // the time test comes first (the member at column 54, the `&&` at 81, which the on-screen test
                        // takes): written the other way round, jump threading merges this test with line 667's
                        if (CTimer::GetTimeInMilliseconds() > pPed->DontUseSmallerRemovalRange && !bPedIsOnScreen)
                        {
                            // the camera modes are literals: no enum for them is in the DWARF. The Looking* tests are
                            // a continuation of the same condition (line 663 starts at the condition's column, 12)
                            if (TheCamera.Cams[TheCamera.ActiveCam].Mode != 7 &&
                                TheCamera.Cams[TheCamera.ActiveCam].Mode != 39 &&
                                TheCamera.Cams[TheCamera.ActiveCam].Mode != 46 &&
                                (!TheCamera.Cams[TheCamera.ActiveCam].LookingLeft) &&
                                (!TheCamera.Cams[TheCamera.ActiveCam].LookingRight) &&
                                (!TheCamera.Cams[TheCamera.ActiveCam].LookingBehind))
                            {
                                bRemovePed = true;
                            }
                        }

                        if (bPedIsOnScreen)
                        {
                            if (pPed->GetPedType() == PEDTYPE_COP)
                                pPed->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
                            else
                                pPed->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 4000;
                        }
                    }
                    else
                    {
                        if (pPed->GetPedType() == PEDTYPE_COP)
                            pPed->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
                        else
                            pPed->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 4000;
                    }
                }

                if (bRemovePed)
                {
                    if (pPed->GetIsOnScreen())
                        pPed->m_nPedFlags.bFadeOut = true;
                    else
                        RemovePed(pPed);
                }
            }
        }
    }
}
void CPopulation::ConvertToRealObject(CDummyObject *pDummyObject)
{
    CObject *pObject;

    if (TestSafeForRealObject(pDummyObject))
    {
        pObject = pDummyObject->CreateObject();
        if (pObject)
        {
            CWorld::Remove(pDummyObject);
            pDummyObject->m_nFlags.bIsVisible = false;

            pDummyObject->ResolveReferences();

            pObject->SetRelatedDummy(pDummyObject);

            CWorld::Add(pObject);

            if (CGlass::IsObjectGlass(pObject) && !CGlass::GlassObjectKeepsOwnModel(pObject))
            {
                pObject->m_nFlags.bIsVisible = false;
            }
            else if (pObject->GetModelIndex() == MI_BUOY || pObject->GetNeverGoStatic())
            {
                pObject->SetIsStatic(false);
                pObject->SetMoveSpeed(0.0f, 0.0f, -0.001f);
                pObject->m_nPhysicalFlags.bForceFullWaterCheck = true;
                pObject->AddToMovingList();
            }
        }
    }
}
void CPopulation::UpdatePedCount(CPed *pPed, UInt8 AddOrSub)
{
    if (AddOrSub == 0)
    {
        if (pPed->m_nPedFlags.bHasBeenAddedToPopulation)
            return;
        pPed->m_nPedFlags.bHasBeenAddedToPopulation = true;
        switch (pPed->GetPedType())
        {
        case PEDTYPE_CIVMALE:
            ms_nNumCivMale++;
            return;
        case PEDTYPE_CIVFEMALE:
            ms_nNumCivFemale++;
            return;
        case PEDTYPE_COP:
            ms_nNumCop++;
            return;
        case PEDTYPE_MEDIC:
        case PEDTYPE_FIRE:
            ms_nNumEmergency++;
            return;
        case PEDTYPE_GANG1:
        case PEDTYPE_GANG2:
        case PEDTYPE_GANG3:
        case PEDTYPE_GANG4:
        case PEDTYPE_GANG5:
        case PEDTYPE_GANG6:
        case PEDTYPE_GANG7:
        case PEDTYPE_GANG8:
        case PEDTYPE_GANG9:
        case PEDTYPE_GANG10:
            ms_nNumGang[pPed->GetPedType() - PEDTYPE_GANG1]++;
            return;
        case PEDTYPE_DEALER:
            ms_nNumDealers++;
            return;
        case PEDTYPE_CRIMINAL:
            ms_nNumCivMale++;
            return;
        case PEDTYPE_PROSTITUTE:
            ms_nNumCivFemale++;
            return;
        }
    }
    else
    {
        if (!pPed->m_nPedFlags.bHasBeenAddedToPopulation)
            return;
        pPed->m_nPedFlags.bHasBeenAddedToPopulation = false;
        switch (pPed->GetPedType())
        {
        case PEDTYPE_CIVMALE:
            ms_nNumCivMale--;
            return;
        case PEDTYPE_CIVFEMALE:
            ms_nNumCivFemale--;
            return;
        case PEDTYPE_COP:
            ms_nNumCop--;
            return;
        case PEDTYPE_MEDIC:
        case PEDTYPE_FIRE:
            ms_nNumEmergency--;
            return;
        case PEDTYPE_GANG1:
        case PEDTYPE_GANG2:
        case PEDTYPE_GANG3:
        case PEDTYPE_GANG4:
        case PEDTYPE_GANG5:
        case PEDTYPE_GANG6:
        case PEDTYPE_GANG7:
        case PEDTYPE_GANG8:
        case PEDTYPE_GANG9:
        case PEDTYPE_GANG10:
            ms_nNumGang[pPed->GetPedType() - PEDTYPE_GANG1]--;
            return;
        case PEDTYPE_DEALER:
            ms_nNumDealers--;
            return;
        case PEDTYPE_CRIMINAL:
            ms_nNumCivMale--;
            return;
        case PEDTYPE_PROSTITUTE:
            ms_nNumCivFemale--;
            return;
        }
    }
}

void CPopulation::Update(bool bAddPeds)
{
    switch (CWeather::WeatherRegion)
    {
    case WEATHER_REGION_DEFAULT:
    case WEATHER_REGION_LA:
    case WEATHER_REGION_DESERT:
        CurrentWorldZone = 0;
        break;
    case WEATHER_REGION_SF:
        CurrentWorldZone = 1;
        break;
    case WEATHER_REGION_VEGAS:
        CurrentWorldZone = 2;
        break;
    }

    // PC does nothing more while a replay plays back (Android has no such test)
    if (CReplay::Mode == 1)
        return;

    ManagePopulation();
    RemovePedsIfThePoolGetsFull();

    MoveCarsAndPedsOutOfAbandonedZones();

    if (m_CountDownToPedsAtStart)
    {
        if (--m_CountDownToPedsAtStart == 0)
            GeneratePedsAtStartOfGame();
    }
    else
    {
        ms_nTotalCivPeds = ms_nNumCivMale + ms_nNumCivFemale;
        ms_nTotalGangPeds = 0;
        for (Int32 C = 0; C < 10; C++)
        {
            ms_nTotalGangPeds += ms_nNumGang[C];
        }
        ms_nTotalPeds = ms_nTotalCivPeds + ms_nTotalGangPeds + ms_nNumCop + ms_nNumEmergency;

        if (!CCutsceneMgr::IsCutsceneProcessing() && bAddPeds)
        {
            bool bMorePedsNeeded =
                AddToPopulation(TheCamera.GenerationDistMultiplier * 42.5f * PedCreationDistMultiplier(),
                                TheCamera.GenerationDistMultiplier * 50.5f * PedCreationDistMultiplier(),
                                25.0f * PedCreationDistMultiplier() - 10.0f, 25.0f * PedCreationDistMultiplier());

            if (bMorePedsNeeded)
            {
                GeneratePedsAtAttractors(FindPlayerCentreOfWorld(CWorld::PlayerInFocus),
                                         TheCamera.GenerationDistMultiplier * 42.5f * PedCreationDistMultiplier(),
                                         TheCamera.GenerationDistMultiplier * 50.5f * PedCreationDistMultiplier(),
                                         25.0f * PedCreationDistMultiplier() - 10.0f,
                                         25.0f * PedCreationDistMultiplier(), !CGame::currArea ? -1 : 7, 1);
            }
        }
    }
}

void CPopulation::GeneratePedsAtStartOfGame()
{
    Int16 Tries;

    for (Tries = 0; Tries < 100; Tries++)
    {
        ms_nTotalCivPeds = ms_nNumCivMale + ms_nNumCivFemale;
        ms_nTotalGangPeds = 0;
        for (Int32 C = 0; C < 10; C++)
        {
            ms_nTotalGangPeds += ms_nNumGang[C];
        }
        ms_nTotalPeds =
            ms_nTotalCivPeds + ms_nTotalGangPeds + ms_nNumCop + ms_nNumEmergency - ms_nTotalCarPassengerPeds;

        AddToPopulation(10.0f, 50.5f * PedCreationDistMultiplier(), 10.0f, 50.5f * PedCreationDistMultiplier());
    }

    // PC doesn't clear m_bIsHospital here, where Android does
    GeneratePedsAtAttractors(FindPlayerCentreOfWorld(CWorld::PlayerInFocus), 10.0f, 50.5f * PedCreationDistMultiplier(),
                             10.0f, 50.5f * PedCreationDistMultiplier(), -1, 1);
}

void CPopulation::ManageAllPopulation()
{
    CVector vecCentre = FindPlayerCentreOfWorld(CWorld::PlayerInFocus);

    CObject *pObjHeld = NULL;
    CTask *pTask = FindPlayerPed(0)->GetPedIntelligence()->GetTaskHold(false);
    if (pTask && pTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_HOLD_ENTITY)
    {
        if (((CTaskSimpleHoldEntity *)pTask)->GetEntityBeingHeld()->GetIsTypeObject())
            pObjHeld = (CObject *)((CTaskSimpleHoldEntity *)pTask)->GetEntityBeingHeld();
    }

    CObjectPool &objectPool = CPools::GetObjectPool();
    int32 i = objectPool.GetSize();
    while (i--)
    {
        CObject *pObject = objectPool.GetSlot(i);
        if (pObject && pObject != pObjHeld)
            ManageObject(pObject, vecCentre);
    }

    CDummyPool &dummyPool = CPools::GetDummyPool();
    i = dummyPool.GetSize();
    while (i--)
    {
        CDummy *pDummy = dummyPool.GetSlot(i);
        if (pDummy)
            ManageDummy(pDummy, vecCentre);
    }
}

void CPopulation::ManagePopulation()
{
    CVector vecCentre;
    CVector vecTargetObject, vecResetDist;
    CVector vecTargetPed;
    CPedPool &pPedPool = CPools::GetPedPool();
    CDummyPool &pDummyPool = CPools::GetDummyPool();
    CObjectPool &pObjPool = CPools::GetObjectPool();
    CPed *pPed;
    CDummy *pDummy;
    CObject *pObj;
    Int32 CurrSlot;
    Int16 Batch;
    int32 PoolSize;

    Batch = CTimer::m_FrameCounter & 31;

    vecCentre = FindPlayerCentreOfWorld(CWorld::PlayerInFocus);

    PoolSize = pObjPool.GetSize();
    for (CurrSlot = PoolSize * Batch / 32; CurrSlot < PoolSize * (Batch + 1) / 32; CurrSlot++)
    {
        pObj = pObjPool.GetSlot(CurrSlot);
        if (pObj)
            ManageObject(pObj, vecCentre);
    }

    PoolSize = pDummyPool.GetSize();
    for (CurrSlot = PoolSize * Batch / 32; CurrSlot < PoolSize * (Batch + 1) / 32; CurrSlot++)
    {
        pDummy = pDummyPool.GetSlot(CurrSlot);
        if (pDummy)
            ManageDummy(pDummy, vecCentre);
    }

    CurrSlot = pPedPool.GetSize();
    while (CurrSlot--)
    {
        pPed = pPedPool.GetSlot(CurrSlot);
        if (pPed)
            ManagePed(pPed, vecCentre);
    }
}

#ifdef NONMATCHING
// (steamdr, 2026-11-15) VC10 against Steam's 630b50 from this text: 287 bytes (21 masked instructions). Steam's frame
// has one more dword: it keeps Usage in a stack slot ([ebp-8]) and compatibleWithThisPedStat in ebx, where VC10 keeps
// Usage in ebx. No form tested.
// (ifconv, 2026-11-14) Only the first stage has to be refused, and the original's arms are 7 first, -1 in a block:
// with stage 1 off alone (no `over` patch), `if (!bTestForUsedOccupations) return 7; return -1;` and `if (!bTest...)
// { return 7; } else { return -1; }` already give the original's end exactly: the jump optimiser's `over` rule never
// fires with the 7 arm first. With the -1 arm first (`if (bTest...) { return -1; } return 7;`) it does fire (`retarget
// over`, `mov eax, -1; jne; mov eax, 7`), and with both stages off that form branches the other way (`je` to the 7
// epilogue). r15c's rows (tools/line-diff.py --text) put the select's five instructions on the -1 return's line in
// every if form; libGTASA has them at depth 2 (2522:3), which `return -1;` inside a block gives (the 7-first if/else:
// no hunk at all) and a top-level `return -1;` doesn't (shift). So the original's end is most likely `if
// (!bTestForUsedOccupations) { ... return 7; } else { return -1; }`, with something in it that stopped C2's
// IfConvert_branch (1072f76f). Read off C2, that pass refuses only when: the compare isn't the tuple right before the
// jump, another jump goes to the taken arm's label, a label sits inside either arm, an arm is more than one
// assignment (609 to one variable in both, or 626 return value in both), the arms' values are volatile, the type is a
// float or class, both compare operands are constants, the select costs too much, or the branch tuple carries a
// flag bit (byte 9, bit 8). None of these forms got there: a dead store in an arm (to MaxUsage, Usage, the flag),
// `MI = 7; return MI;`, `MI = -1; return MI;`, an empty loop in or between the arms, an unreferenced label, an inline
// returning 7, the flag tested twice (`!b || !b`, `if (b) ...; if (!b) ...`), unreachable `return`s after the if/else:
// cl's optimiser removes all of them before the pass. A side-effect-free search loop with a `break` survives, but to
// the end (it's in the code), so it isn't what the original had. A `goto found` into the loop's `return MI` does stop
// it, but gives MI in esi.
// (idasw, 2026-11-14) Read off C2.DLL (docs/symptoms/2026-11-14-1103-*, -1104-*): no switch on the bool gives the
// original's `test al, al; jne`. C2 writes a one-case `case true` as a chain of subtractions (`dec al`), which it
// chooses whenever a case is 1 or 2 past the one before it, counting from 0. That chain is never if-converted. Without
// `case true`, the compare is a plain `test`, and the if-converter turns it into sete/lea. The original's end is
// exactly what cl makes of `if (!bTestForUsedOccupations) return 7; return -1;` when neither of its if-conversion
// stages fires (the select node after the optimiser, and the jump optimiser's `over` rule after register allocation):
// checked in a logging C2 with both turned off. Both stages need the arms next to each other with one jump to each,
// one assignment each; in this draft they always are, and no tried text of the end changes that. The switch stays,
// 3 bytes off.
// (solo41, 2026-11-14) What VC10 if-converts: the two constant returns 8 apart (-1 and 7) become `sete; lea eax,
// [eax*8 - 1]`. None of these keeps the branch in VC10 or cl 13: an empty inline call (`static inline void f(const
// char *) {}`) in either arm, an empty `__asm {}` in the -1 arm, the if/else in a block of its own, a three-arm
// switch (`case true`, `case false`, default), `if (*(volatile bool *)&bTest...)` (VC10 16 off, cl 13 30 bytes) and
// a `volatile bool` parameter (43, 30). Steam's arms hold nothing but the two constants and the epilogues.
// (solo37, 2026-11-14) VC10 against Steam's 630b50 (certain) says the end isn't a switch: with this one VC10 tests the
// flag as `movzx eax; dec eax; je` and allocates the loops differently (Usage in ebx, 21 normalised instructions off),
// where with any if-shaped end (`if (flag) return -1; return 7;`, either way round, an else, `?:`, a goto, `for (;;)`,
// `do ... while (0)`, a cast to Int32, MI or Usage set and returned, a dead store before `return 7`) VC10 has Steam's
// whole body: Usage in [ebp - 8], compatibleWithThisPedStat in ebx, the same frame. Left in all of those is the end
// alone: Steam's `cmp byte ptr [ebp + 20h], 0; jne` to an `or eax, -1` epilogue against VC10's sete/lea (15
// instructions, 13 with `MI = -1; if (!flag) MI = 7; return MI;`, which shares one epilogue). So both compilers
// if-convert every plain form of the end the original has; the switch stays as the closer form for cl 13 (3 bytes).
// (last3, 2026-11-14) The flag is `bool` in Android's DWARF. cl lowers a one-case switch on it as `sub al, <case>`,
// which is `dec al; je` for `case true` (or `case 1`, `case TRUE`, `(bool)` of it, the default written first, the case
// in a block of its own, or `case false: break;` beside it: all 3 bytes), and `sub al, 0` for a 0 that isn't alone
// (`case false: return 7; case true: return -1;`, in either order, with or without a default or a return after the
// switch: 46 to 56 bytes). A one-case `case false` is if-converted (34) whatever the order, a default or a
// `case true: default:` beside it. So the original's `test al, al; jne` isn't cl's switch lowering of the bare flag. Also
// tried: `switch (flag & 1)` (44), `flag ^ 1` (30), `flag - 1` (33), `-flag` (36), `flag ? 1 : 0`, `!!flag`, `flag ==
// true`, `flag != 0` (46), casts to char, signed char, Int16, UInt32, UInt8 (7), and the select as a loop
// (`while (flag) return -1;`, `for (; !flag;) return 7;`, 34, if-converted).
// (tagacc, 2026-11-15) No exact form found, even invented: gotos to either constant return (from an if, an else or
// a `case`), a `case false: break;` switch, a `while (flag) return -1;` and a dead `case 2:` are 3 bytes (the case
// forms, still `dec al; je`) or 34-44 (if-converted).
// (gline, 2026-11-14) The end is a `switch` on the flag. Android's row for the 7/-1 select (2522:3) carries the flag's
// load and compare at a statement keyword's column, and r15c (W1) only puts a compare there for a `switch` (or a loop
// header): every if/else, `?:` and early-return form puts it at the condition's column. With `switch
// (bTestForUsedOccupations) { case true: return -1; default: return 7; }` cl keeps the two constant-return epilogues
// in the original's order with the `return MI` one between them (no sete/lea): 34 bytes to 3, 11 masked instructions to
// 2. Left: cl compares the case value with `dec al; je` where the original has `test al, al; jne`. With `case false:`
// (either arm order, with or without a default or a return after the switch) cl if-converts again (11), `case 1`, `case
// TRUE`, a `break` and a return after the switch, or MI set in the cases are the same 2, a cast of the flag to int32 or
// uint8 is 3, a switch on `!flag` or `flag == false` is 6. The row is at column 3 (two indents), so the original's
// switch may sit inside a block the line table doesn't show; the eleven rowless lines to the brace fit its cases.
// (misc3, 2026-11-15) Per stage 1's checks (docs/symptoms/2026-11-14-1156-*: labels aren't skipped, the taken label
// must have no other jump), the original's branch needs a second jump INTO the 7 arm or to the -1 arm's label at stage
// 1. A statement, a call or a store would show in the original's arms, which hold only the constants and the
// epilogues, and its only other jump near the end is the outer loop's guard (`jle` to the flag test itself, not into an
// arm). So that second jump is one cl removed after stage 1.
// (pullsweep, 2026-11-15) `case false: return 7;` first, a lone `case false` with `return -1` after the switch, and both
// cases written out all if-convert the end (34 bytes or more against 3).
// (lines, 2026-11-14) Android's line table doesn't settle the end: the 7/-1 choice is one select at line 2522,
// column 3 (two indents, where a test at one indent would put its condition at column 6), and the closing brace is at
// 2533, eleven lines later. So the original's end is not a plain one-indent `if` after the loops; what sits at two
// indents there is unknown. The loops are `for (Int32 Usage = 0; ...)`-shaped (the outer increment at column 41).
// (free1, 2026-11-13) Two more ends that keep a branch: `MI = -1; if (!bTest...) MI = 7; return MI;` gives `or eax, -1;
// test cl, cl; jne; mov eax, 7` into ONE shared epilogue (8 instructions off by sequence diff, against 9 here), and
// `if (!bTest... && MaxUsage == 7) return 7; return -1;` gives the original's `jne` to its own `or eax, -1` epilogue
// with `mov eax, 7` inside the other, but adds `cmp eax, 7` and, as with `return MaxUsage`, swaps the latch's
// eax/ecx (MaxUsage live after the loop). So the original's end is two constant returns that if-conversion didn't
// see as a diamond, without MaxUsage being read after the loop. `== false`, an if/else into MI, and `return -1;` first
// with `MI = 7; return MI;` all give the base's sete/lea.
// (src9, 2026-11-13) `return MaxUsage` for the 7 (`if (!bTest...) return MaxUsage; return -1;`, the test the other
// way round, or `bTest... ? -1 : MaxUsage`) keeps a branch, but it's `je` over `or eax, -1`, with MaxUsage already in
// eax, and the loop's latch swaps eax and ecx: 0x1dc bytes, 20 short.
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: if-conversion before block layout (no blocks
// line): sete/lea against the original's branch to its own `or eax, -1` epilogue; VC10 if-converts this source too.
// The end differs: the original tests bTestForUsedOccupations with jne to its own `or eax, -1` epilogue and returns 7 from
// another, where cl computes the result without branches (sete; lea eax, [eax*8 - 1]) whichever way the two returns are
// written (if/else, ?:, a local set before or in the if, == false or != true): 13 bytes short.
// Also tried (2026-11-11): a switch on the flag, MI set in an if/else and returned, `if (MaxUsage == 7)`
// VC10 against Steam's 630b50 (du4, 2026-11-12): Steam's ends the same way as 1.0's (`cmp byte ptr [ebp + 0x20], 0`,
// `jne` to an `or eax, -1` epilogue, `mov eax, 7` on the way through), and VC10 makes the same sete/lea of it as cl 13
// does, 6 bytes short, from this, a result local set then overridden either way round, an if/else into the local, the
// test the other way round, and `return MaxUsage`.
Int32 CPopulation::ChooseCivilianOccupation(bool bMustBeMale, bool bMustBeFemale, Int32 MustHaveAnimGroup,
                                            Int32 AvoidThisOccupation, Int32 compatibleWithThisPedStat,
                                            bool bOnlyOnFoots, bool bTestForUsedOccupations, bool bAtAttractor,
                                            char *pAttractorScriptName)
{
    Int32 MaxUsage;
    Int32 Usage, i;
    Int32 MI;

    MaxUsage = 3;
    if (CGame::currArea && NumberOfPedsInUseInterior > 20)
        MaxUsage = 5;

    if (!bTestForUsedOccupations)
        MaxUsage = 7;

    for (Usage = 0; Usage < MaxUsage; Usage++)
    {
        for (i = 0; i < 8; i++)
        {
            MI = CStreaming::ms_pedsLoaded[i];

            if (MI >= 0 && CStreaming::HasModelLoaded(MI) && CModelInfo::GetModelInfo(MI)->GetNumRefs() == Usage &&
                MI != AvoidThisOccupation)
            {
                if ((CPopCycle::PedIsAcceptableInCurrentZone(MI) || CGame::currArea) &&
                    (bOnlyOnFoots == false || ((CPedModelInfo *)CModelInfo::GetModelInfo(MI))->CanPedDriveCars(12)))
                {
                    if (bMustBeMale == false || IsMale(MI))
                    {
                        if (bMustBeFemale == false || IsFemale(MI))
                        {
                            if (MustHaveAnimGroup < 0 ||
                                MustHaveAnimGroup ==
                                    ((CPedModelInfo *)CModelInfo::GetModelInfo(MI))->GetMotionAnimGroup())
                            {
                                if (!bAtAttractor ||
                                    (PedMICanBeCreatedAtAttractor(MI) &&
                                     PedMICanBeCreatedAtThisAttractor(MI, pAttractorScriptName)))
                                {
                                    if (!CGame::currArea || PedMICanBeCreatedInInterior(MI))
                                    {
                                        if (compatibleWithThisPedStat > -1)
                                        {
                                            if (!ArePedStatsCompatible(((CPedModelInfo *)CModelInfo::GetModelInfo(MI))
                                                                           ->GetDefaultPedStats(),
                                                                       compatibleWithThisPedStat))
                                                continue;
                                        }
                                        if (CWeather::Rain < 0.1f || !IsSunbather(MI))
                                            return MI;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    switch (bTestForUsedOccupations)
    {
    case true:
        return -1;
    default:
        return 7;
    }
}
#endif

void CPopulation::ChooseCivilianCoupleOccupations(Int32 &iPedMaleOccupation, Int32 &iPedFemaleOccupation)
{
    bool bFirstIsMale = true;
    bool bSecondIsMale = false;

    if (CWeather::WeatherRegion == WEATHER_REGION_SF && (CGeneral::GetRandomNumber() & 16))
    {
        if (CGeneral::GetRandomNumber() & 32)
            bFirstIsMale = bSecondIsMale = true;
        else
            bFirstIsMale = bSecondIsMale = false;
    }

    iPedMaleOccupation = ChooseCivilianOccupation(bFirstIsMale, bSecondIsMale, -1, -1, -1, false, true, false, NULL);

    if (iPedMaleOccupation >= 0)
    {
        iPedFemaleOccupation = ChooseCivilianOccupation(
            bSecondIsMale, bFirstIsMale, -1, iPedMaleOccupation,
            ((CPedModelInfo *)CModelInfo::GetModelInfo(iPedMaleOccupation))->GetDefaultPedStats(), false, true, false,
            NULL);
    }

    if (iPedFemaleOccupation < 0)
    {
        iPedFemaleOccupation = -1;
        iPedMaleOccupation = -1;
    }
    else
    {
        CPedModelInfo *pMaleModelInfo = (CPedModelInfo *)CModelInfo::GetModelInfo(iPedMaleOccupation);
        CPedModelInfo *pFemaleModelInfo = (CPedModelInfo *)CModelInfo::GetModelInfo(iPedFemaleOccupation);

        // a skater only goes with a skater
        if (pMaleModelInfo->GetDefaultPedStats() == PEDSTAT_SKATER ||
            pFemaleModelInfo->GetDefaultPedStats() == PEDSTAT_SKATER)
        {
            if (pMaleModelInfo->GetDefaultPedStats() != PEDSTAT_SKATER ||
                pFemaleModelInfo->GetDefaultPedStats() != PEDSTAT_SKATER)
            {
                iPedFemaleOccupation = -1;
                iPedMaleOccupation = -1;
            }
        }
    }
}

Int32 CPopulation::ChooseCivilianOccupationForVehicle(bool bMustBeMale, CVehicle *pVeh)
{
    Int32 Usage, i;
    Int32 MI;

    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(pVeh->GetModelIndex());
    Int32 VehicleList = pModelInfo->GetVehicleList();

    // PC has no test of VehicleList against -1 here
    for (Int32 Pass = 0; Pass < 2; Pass++)
    {
        for (Usage = 0; Usage <= 4; Usage++)
        {
            for (i = 0; i < 8; i++)
            {
                MI = CStreaming::ms_pedsLoaded[i];
                if (MI >= 0 && CStreaming::HasModelLoaded(MI) &&
                    (Usage == 4 || CModelInfo::GetModelInfo(MI)->GetNumRefs() == Usage))
                {
                    if (CCheat::IsPopulationCheatActive() ||
                        (CPopCycle::PedIsAcceptableInCurrentZone(MI) &&
                         ((CPedModelInfo *)CModelInfo::GetModelInfo(MI))->CanPedDriveCars(VehicleList)))
                    {
                        if (bMustBeMale && !IsMale(MI))
                            continue;

                        if (Pass == 1)
                            return MI;

                        bool bIdenticalPedInCar = false;
                        if (pVeh->pDriver && pVeh->pDriver->GetModelIndex() == MI)
                            bIdenticalPedInCar = true;

                        for (Int32 P = 0; P < 3; P++)
                        {
                            if (pVeh->pPassengers[P] && pVeh->pPassengers[P]->GetModelIndex() == MI)
                                bIdenticalPedInCar = true;
                        }

                        if (!bIdenticalPedInCar)
                            return MI;
                    }
                }
            }
        }
    }

    return 7;
}

float CPopulation::FindDistanceToNearestPedOfType(ePedType PedType, CVector TestCoors)
{
    CPedPool &pool = CPools::GetPedPool();
    float NearestDist, Dist;
    CPed *pPed, *pNearestPed;

    NearestDist = 10000000.0f;
    pNearestPed = NULL;
    int32 i = pool.GetSize();
    while (i--)
    {
        pPed = pool.GetSlot(i);
        if (pPed && pPed->GetPedType() == PedType)
        {
            Dist = (TestCoors - pPed->GetPosition()).Magnitude();
            if (Dist < NearestDist)
            {
                NearestDist = Dist;
                pNearestPed = pPed;
            }
        }
    }

    return NearestDist;
}

Int32 CPopulation::PickRiotRoadBlockCar()
{
    Int32 StartGang = CGeneral::GetRandomNumberInRange(0, 10);

    for (Int32 C = 0; C < 10; C++)
    {
        Int32 GangToTry = (StartGang + C) % 10;

        Int32 MI = m_LoadedGangCars[GangToTry].PickRandomCar(false, false);
        if (MI >= 0)
            return MI;
    }

    // The vehicle lists are literals: the DWARF has no enum for them. Each loop's test is one `if` on the inlined
    // GetVehicleList (one row, at the first `&&`'s column, three lines after MI's), where Android has a switch
    for (Int32 C = 0; C < 23; C++)
    {
        Int32 MI = m_AppropriateLoadedCars.GetMember(C);
        // FAKEMATCH (#1082): the original tests the index's sign before the list. Two lines without rows sit between MI's
        // and the test's in its line table, room for this (clang drops it, as C is never negative), but its text is
        // a guess
        if (C < 0)
            continue;
        if (((CVehicleModelInfo *)CModelInfo::GetModelInfo(MI))->GetVehicleList() != 5 &&
            ((CVehicleModelInfo *)CModelInfo::GetModelInfo(MI))->GetVehicleList() != 7 &&
            ((CVehicleModelInfo *)CModelInfo::GetModelInfo(MI))->GetVehicleList() != 8)
            return MI;
    }

    for (Int32 C = 0; C < 23; C++)
    {
        Int32 MI = m_InAppropriateLoadedCars.GetMember(C);
        // FAKEMATCH (#1082): the original tests the index's sign before the list. Two lines without rows sit between MI's
        // and the test's in its line table, room for this (clang drops it, as C is never negative), but its text is
        // a guess
        if (C < 0)
            continue;
        if (((CVehicleModelInfo *)CModelInfo::GetModelInfo(MI))->GetVehicleList() != 5 &&
            ((CVehicleModelInfo *)CModelInfo::GetModelInfo(MI))->GetVehicleList() != 7 &&
            ((CVehicleModelInfo *)CModelInfo::GetModelInfo(MI))->GetVehicleList() != 8)
            return MI;
    }

    return CStreaming::GetDefaultCopCarModel(true);
}

// Android's nNoOfCollisions isn't kept (the asm never stores it): with it, nRight's first evaluation loads the
// position's x before the bound radius
bool CPopulation::TestSafeForRealObject(CDummyObject *pDummy)
{
    CColModel &cCol = CModelInfo::GetColModel(pDummy->GetModelIndex());
    int32 nLeft = MAX((Int32)CMaths::Floor((pDummy->GetPosition().x - cCol.GetBoundRadius()) / 50.0f + 60.0f), 0);
    int32 nBottom = MAX((Int32)CMaths::Floor((pDummy->GetPosition().y - cCol.GetBoundRadius()) / 50.0f + 60.0f), 0);
    int32 nRight = MIN((Int32)CMaths::Floor((pDummy->GetPosition().x + cCol.GetBoundRadius()) / 50.0f + 60.0f), 120);
    int32 nTop = MIN((Int32)CMaths::Floor((pDummy->GetPosition().y + cCol.GetBoundRadius()) / 50.0f + 60.0f), 120);

    CVector centre;
    float radius = pDummy->GetBoundRadius();
    pDummy->GetBoundCentre(centre);

    static CColPoint aTempColPoints[32];

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            // the original's DWARF has the sector as rsector (Population.cpp:1128) and the head on the next line
            CRepeatSector &rsector = CWorld::GetRepeatSector(x, y);
            CPtrNode *pNode = rsector.GetOverlapVehiclePtrList().GetHeadPtr();
            while (pNode)
            {
                CEntity *pEntity = (CEntity *)pNode->GetPtr();
                pNode = pNode->GetNextPtr();

                if (pEntity->GetScanCode() != CWorld::GetCurrentScanCode() && pEntity->GetIsTouching(centre, radius))
                {
                    pEntity->SetScanCode(CWorld::GetCurrentScanCode());
                    if (CCollision::ProcessColModels(pDummy->GetMatrix(), cCol, pEntity->GetMatrix(),
                                                     pEntity->GetColModel(), aTempColPoints, NULL, NULL, false) > 0)
                        return false;
                }
            }
        }
    }

    return true;
}

Int32 CPopulation::GeneratePedsAtAttractors(CVector Coors, float minRad, float maxRad, float minRadClose,
                                            float maxRadClose, int32 decisionMaker, Int32 NumToCreate)
{
    Int32 PedsCreated = 0;
    Int32 Tries = 0;

    if (NumToCreate == 0)
        return 0;

    int16 numNearEntities = -1;
    CEntity *pNearEntities[512];

    CWorld::FindObjectsInRange(Coors, maxRad, false, &numNearEntities, 512, pNearEntities, true, false, false, true,
                               false);

    // PC tests the count first: NumToCreate stays in a register and is tested once ahead of the loop
    while (NumToCreate > 0 && Tries < 12)
    {
        Tries++;

        for (int32 i = 0; i < numNearEntities; i++)
        {
            if (NumToCreate == 0)
                return PedsCreated;

            uint32 modelIndex = pNearEntities[i]->GetModelIndex();
            CBaseModelInfo *pBaseModel = CModelInfo::GetModelInfo(modelIndex);

            if (!pNearEntities[i]->GetRwObject())
                continue;

            if (CGame::currArea != pNearEntities[i]->GetAreaCode())
                continue;

            C2dEffect *pEffect = pNearEntities[i]->GetRandom2dEffect(3, true);
            if (pEffect && IsCorrectTimeOfDayForEffect(pEffect))
            {
                if (!(pEffect->attr.q.m_flags & 1) ||
                    (pNearEntities[i]->GetIsTypeObject() &&
                     ((CObject *)pNearEntities[i])->m_nObjectFlags.bEnableDisabledAttractors))
                {
                    CVector effectPos = pEffect->m_posn;
                    effectPos = pNearEntities[i]->GetMatrix() * effectPos;
                    CVector vec = Coors - effectPos;
                    float dist = vec.Magnitude();

                    float minDist, maxDist;
                    if (TheCamera.IsSphereVisible(effectPos, 2.0f))
                    {
                        minDist = minRad;
                        maxDist = maxRad;
                    }
                    else
                    {
                        minDist = minRadClose;
                        maxDist = maxRadClose;
                    }

                    if (dist > minDist && dist < maxDist)
                    {
                        Int32 MI;
                        if (!bInPoliceStation || CGeneral::GetRandomNumberInRange(0, 100) > 70 ||
                            !PedMICanBeCreatedAtThisAttractor(CStreaming::GetDefaultCopModel(),
                                                              pEffect->attr.q.m_scriptName))
                        {
                            MI = ChooseCivilianOccupation(false, false, -1, -1, -1, true, true, true,
                                                          pEffect->attr.q.m_scriptName);
                        }
                        else
                        {
                            MI = CStreaming::GetDefaultCopModel();
                            decisionMaker = 1;
                        }

                        if (MI > 0 && MI != 7)
                        {
                            if (AddPedAtAttractor(MI, pEffect, effectPos, pNearEntities[i], decisionMaker))
                            {
                                PedsCreated++;
                                if (decisionMaker == -1)
                                    return PedsCreated;
                                NumToCreate--;
                                Tries = 0;
                            }
                        }
                    }
                }
            }
        }
    }

    return PedsCreated;
}

// PC has FromSubtract where Android has `effectPos - pPed->GetPosition()`, which subtracts y before x
bool8 CPopulation::AddPedAtAttractor(int32 pedModelIndex, C2dEffect *pEffect, CVector effectPos, CEntity *pEntity,
                                     int32 decisionMaker)
{
    CPed *pClosestPed = NULL;
    float fClosest2 = FLT_MAX;
    CPedPool &pool = CPools::GetPedPool();
    CPed *pPed;
    int32 i = pool.GetSize();
    while (i--)
    {
        pPed = pool.GetSlot(i);
        if (pPed)
        {
            CVector vDiff;
            vDiff.FromSubtract(effectPos, pPed->GetPosition());
            vDiff.z = 0.0f;
            const float f2 = vDiff.MagnitudeSqr();
            if (f2 < fClosest2)
                fClosest2 = f2;
        }
    }

    if (fClosest2 > 0.35f * 0.35f)
    {
        if (GetPedAttractorManager()->HasQueueTailArrivedAtSlot(pEffect, pEntity))
        {
            pPed = AddPed(((CPedModelInfo *)CModelInfo::GetModelInfo(pedModelIndex))->GetDefaultPedType(),
                          pedModelIndex, effectPos, false);
            if (pPed)
            {
                pPed->SetCharCreatedBy(RANDOM_CHAR);
                if (decisionMaker == -1)
                    decisionMaker = 2;
                pPed->GetPedIntelligence()->SetPedDecisionMakerType(decisionMaker);
                pPed->GetPedIntelligence()->AddTaskDefault(CTaskComplexWander::GetWanderTaskByPedType(*pPed), false);
                CPedAttractorPedPlacer::PlacePedAtEffect(*pEffect, pEntity, pPed, 0.02f);
                pPed->m_nPedFlags.bUseAttractorInstantly = true;

                CEventAttractor event(pEffect, pEntity, true);
                event.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_USE_EFFECT);
                pPed->GetPedIntelligence()->AddEvent(event, false);
                pPed->GetPedIntelligence()->ProcessEventHandler();
                pPed->GetPedIntelligence()->Process();
                return true;
            }
        }
    }

    return false;
}

void CPopulation::PopulateInterior(Int32 NumPeds, CVector Coors)
{
    float PedMult;

    if (Coors.z < 900.0f)
        return;

    RemoveAllRandomPeds();

    CColStore::LoadCollision(Coors, true);
    CStreaming::LoadAllRequestedModels(false);

    if (NumPeds > 0)
    {
        NumPeds -= GeneratePedsAtAttractors(Coors, 0.0f, 150.0f, 0.0f, 150.0f, 7, NumPeds * 0.95f);

        // the count is incremented at the top of the loop (after the locals), where Android has a for
        Int32 Tries = 0;
        while (NumPeds > 0 && Tries < 25)
        {
            CVector PedCoors;
            CNodeAddress Node1, Node2;
            float Fraction;

            Tries++;

            if (ThePaths.GeneratePedCreationCoors_Interior(Coors.x, Coors.y, &PedCoors, &Node1, &Node2,
                                                           &Fraction))
            {
                ePedType NewPedType;
                Int32 NewPedOccupation;
                if (CPopCycle::FindNewPedType(&NewPedType, &NewPedOccupation, true, true))
                {
                    PedCoors.z += 0.9f;
                    CPed *pNewPed = AddPed(NewPedType, NewPedOccupation, PedCoors, true);
                    NumPeds--;
                    pNewPed->GetPedIntelligence()->SetPedDecisionMakerType(7);

                    Int32 Loop = 0;
                    bool bFound = false;
                    while (Loop < CAnimManager::GetNumAnimAssocDefinitions() && !bFound)
                    {
                        if (!strcasecmp("jogger", CAnimManager::GetAnimGroupName((AssocGroupId)Loop)))
                            bFound = true;
                        else
                            Loop++;
                    }

                    if (pNewPed->m_motionAnimGroup == Loop)
                    {
                        Loop = 0;
                        bFound = false;
                        while (Loop < CAnimManager::GetNumAnimAssocDefinitions() && !bFound)
                        {
                            if (!strcasecmp("man", CAnimManager::GetAnimGroupName((AssocGroupId)Loop)))
                                bFound = true;
                            else
                                Loop++;
                        }

                        if (bFound)
                            pNewPed->m_motionAnimGroup = (AssocGroupId)Loop;
                    }
                }
            }
        }
    }
}

CPed *CPopulation::AddPed(ePedType PedType, UInt32 PedOcc, const CVector &vecPosition, bool bGiveDefaultTask)
{
    CPed *pPed;
    eWeaponType weaponType;
    Int32 RandomInt;

    switch (PedType)
    {
    case PEDTYPE_CIVMALE:
    case PEDTYPE_CIVFEMALE:
        pPed = new CCivilianPed(PedType, PedOcc);
        if (CCheat::IsCheatActive(CCheat::WEAPONSFORALL_CHEAT) || CCheat::IsCheatActive(CCheat::MAYHEM_CHEAT))
        {
            // PC has a case for each remainder and tests the weapon as the gangs' code does, where Android's
            // default is the pistol
            switch (CGeneral::GetRandomNumber() % 5)
            {
            case 0:
                weaponType = WEAPONTYPE_PISTOL;
                break;
            case 1:
                weaponType = WEAPONTYPE_BASEBALLBAT;
                break;
            case 2:
                weaponType = WEAPONTYPE_SHOTGUN;
                break;
            case 3:
                weaponType = WEAPONTYPE_M4;
                break;
            case 4:
                weaponType = WEAPONTYPE_ROCKETLAUNCHER;
                break;
            }
            if (weaponType)
            {
                pPed->GiveDelayedWeapon(weaponType, 25001);
                pPed->SetCurrentWeapon(CWeaponInfo::GetWeaponInfo(weaponType, 1)->m_nWeaponSlot);
            }
        }
        break;
    case PEDTYPE_COP:
        pPed = new CCopPed((eCopType)PedOcc);
        break;
    case PEDTYPE_MEDIC:
        pPed = new CEmergencyPed(PEDTYPE_MEDIC, PedOcc);
        break;
    case PEDTYPE_FIRE:
        pPed = new CEmergencyPed(PEDTYPE_FIRE, PedOcc);
        break;
    case PEDTYPE_GANG1:
    case PEDTYPE_GANG2:
    case PEDTYPE_GANG3:
    case PEDTYPE_GANG4:
    case PEDTYPE_GANG5:
    case PEDTYPE_GANG6:
    case PEDTYPE_GANG7:
    case PEDTYPE_GANG8:
    case PEDTYPE_GANG9:
    case PEDTYPE_GANG10:
    {
        pPed = new CCivilianPed(PedType, PedOcc);
        if (CCheat::IsCheatActive(CCheat::NINJA_CHEAT) && PedType == PEDTYPE_GANG7)
        {
            weaponType = (eWeaponType)8;
        }
        else
        {
            if (CGeneral::GetRandomNumberInRange(0, 100) >= 33)
                break;

            RandomInt = CGeneral::GetRandomNumberInRange(0, 100);
            if (CGangs::Gang[PedType - PEDTYPE_GANG1].ThirdWeapon)
            {
                if (RandomInt < 33)
                    weaponType = CGangs::Gang[PedType - PEDTYPE_GANG1].FirstWeapon;
                else if (RandomInt < 66)
                    weaponType = CGangs::Gang[PedType - PEDTYPE_GANG1].SecondWeapon;
                else
                    weaponType = CGangs::Gang[PedType - PEDTYPE_GANG1].ThirdWeapon;
            }
            else if (CGangs::Gang[PedType - PEDTYPE_GANG1].SecondWeapon)
            {
                if (RandomInt < 50)
                    weaponType = CGangs::Gang[PedType - PEDTYPE_GANG1].FirstWeapon;
                else
                    weaponType = CGangs::Gang[PedType - PEDTYPE_GANG1].SecondWeapon;
            }
            else
            {
                weaponType = CGangs::Gang[PedType - PEDTYPE_GANG1].FirstWeapon;
            }
        }

        if (weaponType)
        {
            pPed->GiveDelayedWeapon(weaponType, 25001);
            pPed->SetCurrentWeapon(CWeaponInfo::GetWeaponInfo(weaponType, 1)->m_nWeaponSlot);
        }
        break;
    }
    case PEDTYPE_DEALER:
    case PEDTYPE_CRIMINAL:
    case PEDTYPE_PROSTITUTE:
    case PEDTYPE_SPECIAL:
    case PEDTYPE_MISSION1:
    case PEDTYPE_MISSION2:
    case PEDTYPE_MISSION3:
    case PEDTYPE_MISSION4:
    case PEDTYPE_MISSION5:
    case PEDTYPE_MISSION6:
    case PEDTYPE_MISSION7:
    case PEDTYPE_MISSION8:
        pPed = new CCivilianPed(PedType, PedOcc);
        break;
    }

    pPed->SetPosition(vecPosition);
    pPed->SetOrientation(0.0f, 0.0f, 0.0f);
    CWorld::Add(pPed);

    if (bGiveDefaultTask)
    {
        if (pPed->GetPedType() == PEDTYPE_COP)
        {
            pPed->GetPedIntelligence()->AddTaskPrimary(
                new CTaskComplexWanderCop(4, CGeneral::GetRandomNumberInRange(0, 8)), false);
            pPed->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleStandStill(0, true, false, 8.0f), false);
        }
        else
        {
            pPed->GetPedIntelligence()->AddTaskDefault(CTaskComplexWander::GetWanderTaskByPedType(*pPed), false);
        }

        if (CCheat::IsCheatActive(CCheat::LOVECONQUERSALL_CHEAT) && PedType == PEDTYPE_PROSTITUTE)
        {
            CEventSexyPed event(FindPlayerPed(-1));
            event.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_GANG_HASSLE_PED);
            pPed->GetPedIntelligence()->AddEvent(event, false);
            eWeaponType sexToy = (eWeaponType)CGeneral::GetRandomNumberInRange(10, 14);
            pPed->GiveDelayedWeapon(sexToy, 0);
            pPed->SetCurrentWeapon(sexToy);
        }

        if (CCheat::IsCheatActive(CCheat::MAYHEM_CHEAT))
        {
            CPed *pClosest = NULL;
            float closestDist;

            CPedPool &pool = CPools::GetPedPool();
            CPed *pTestPed;
            int i;
            CVector dir;
            float dist;
            i = pool.GetSize();
            while (i--)
            {
                pTestPed = pool.GetSlot(i);
                if (pTestPed && pTestPed != pPed)
                {
                    dir = pPed->GetPosition() - pTestPed->GetPosition();
                    dist = dir.MagnitudeSqr();
                    if (!pClosest || dist < closestDist)
                    {
                        closestDist = dist;
                        pClosest = pTestPed;
                    }
                }
            }

            if (pClosest)
            {
                CEventAcquaintancePedHate eventHate(pClosest);
                eventHate.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT);
                pPed->GetPedIntelligence()->AddEvent(eventHate, false);
            }
        }
    }

    return pPed;
}

// AddToPopulation inlines it, which cl 13 does at this size (cost78=1190, turned down before scoring) only for a
// __forceinline, and still emits this out-of-line copy that nothing calls, as the original has (613d60)
// FAKEMATCH (#2536): Android has no inline keyword here and the DWARF can't show one; it's there so cl inlines it
__forceinline
void CPopulation::PlaceCouple(const ePedType malePedType, const Int32 iMaleOccupation, const ePedType femalePedType,
                              const Int32 iFemaleOccupation, const CVector vManPos)
{
    if (malePedType == PEDTYPE_CIVMALE && femalePedType == PEDTYPE_CIVFEMALE)
    {
        if (CGameLogic::LaRiotsActiveHere())
            return;

        const float fRadius = 1.5f;
        if (TheCamera.IsSphereVisible(vManPos, fRadius))
        {
            if ((vManPos - FindPlayerPed(-1)->GetPosition()).Magnitude2D() < 42.5f * PedCreationDistMultiplier())
                return;
        }

        if (!CPedPlacement::IsPositionClearForPed(vManPos, CModelInfo::GetColModel(iMaleOccupation).GetBoundRadius(), -1,
                                                  NULL, true, true, true))
            return;

        bool bFoundGround;
        const float fGroundZ =
            1.0f + CWorld::FindGroundZFor3DCoord(vManPos.x, vManPos.y, vManPos.z + 1.0f, &bFoundGround, NULL);
        if (!bFoundGround)
            return;

        const float z = MAX(vManPos.z, fGroundZ);

        if (!CModelInfo::GetModelInfo(iMaleOccupation)->GetRwObject())
            return;

        CPed *pManPed = AddPed(malePedType, iMaleOccupation, CVector(vManPos.x, vManPos.y, z), true);
        if (!pManPed)
            return;

        CVisibilityPlugins::SetClumpAlpha((RpClump *)pManPed->GetRwObject(), 0);

        if (!CModelInfo::GetModelInfo(iFemaleOccupation)->GetRwObject())
            return;

        CPed *pWomanPed = AddPed(femalePedType, iFemaleOccupation, CVector(vManPos.x, vManPos.y, z), true);
        if (!pWomanPed)
            return;

        {
            const CVector2D &vOffset2D = CTaskComplexFollowLeaderInFormation::ms_offsets.GetOffSet(1, 0);

            float fWomanWalkSpeed = pWomanPed->GetWalkAnimSpeed();
            float fManWalkSpeed = pManPed->GetWalkAnimSpeed();
            if (fWomanWalkSpeed < 0.75f || fManWalkSpeed < 0.75f ||
                CMaths::Abs(fWomanWalkSpeed - fManWalkSpeed) > 0.45f)
                return;

            if (fWomanWalkSpeed > fManWalkSpeed)
            {
                pManPed->GetPedIntelligence()->AddTaskPrimary(
                    new CTaskComplexBeInCouple(pWomanPed, false, true, true, 10.0f), false);
                pWomanPed->GetPedIntelligence()->AddTaskPrimary(
                    new CTaskComplexBeInCouple(pManPed, true, true, true, 10.0f), false);
            }
            else
            {
                pWomanPed->GetPedIntelligence()->AddTaskPrimary(
                    new CTaskComplexBeInCouple(pManPed, false, true, true, 10.0f), false);
                pManPed->GetPedIntelligence()->AddTaskPrimary(
                    new CTaskComplexBeInCouple(pWomanPed, true, true, true, 10.0f), false);
            }

            CVector vWomanPos = pManPed->GetPosition() + CVector(vOffset2D.x, vOffset2D.y, 0.0f);
            bool bFoundGround;
            const float fGroundZ =
                1.0f + CWorld::FindGroundZFor3DCoord(vWomanPos.x, vWomanPos.y, vWomanPos.z + 1.0f, &bFoundGround, NULL);
            // PC tests for no ground first
            if (!bFoundGround)
            {
                RemovePed(pManPed);
                RemovePed(pWomanPed);
                return;
            }

            {
                const float z = MAX(vWomanPos.z, fGroundZ);
                pWomanPed->SetPosition(vWomanPos.x, vWomanPos.y, z);

                CEntity *pHitObjects[3] = {NULL, NULL, NULL};
                CPedPlacement::IsPositionClearForPed(vWomanPos,
                                                     CModelInfo::GetColModel(iFemaleOccupation).GetBoundRadius(), 3,
                                                     pHitObjects, true, true, true);
                for (int k = 0; k < 3; k++)
                {
                    CEntity *pHitEntity = pHitObjects[k];
                    if (pHitEntity && pHitEntity != pManPed && pHitEntity != pWomanPed)
                    {
                        RemovePed(pManPed);
                        RemovePed(pWomanPed);
                        return;
                    }
                }

                CVisibilityPlugins::SetClumpAlpha((RpClump *)pWomanPed->GetRwObject(), 0);
            }
        }
    }
}

void CPopulation::CreateWaitingCoppers(CVector SpawnCoors, float SpawnOrientation)
{
    Int32 NumberCopPeds = 0;
    Int32 NumberCopCars = 0;
    float Distance, Random, Angle, PedOrientation;
    CVector PedCoors;

    SpawnCoors.z += 1.0f;

    switch (FindPlayerPed(-1)->GetWantedLevel())
    {
    case WANTED_LEVEL1:
        NumberCopPeds = 1;
        NumberCopCars = 0;
        break;
    case WANTED_LEVEL2:
        NumberCopPeds = 2;
        NumberCopCars = 0;
        break;
    case WANTED_LEVEL3:
        NumberCopPeds = 4;
        NumberCopCars = 1;
        break;
    case WANTED_LEVEL4:
        NumberCopPeds = 5;
        NumberCopCars = 1;
        break;
    case WANTED_LEVEL5:
        NumberCopPeds = 6;
        NumberCopCars = 2;
        break;
    case WANTED_LEVEL6:
        NumberCopPeds = 7;
        NumberCopCars = 2;
        break;
    }

    if (NumberCopCars > 0)
    {
        Int32 ModelIndex = CStreaming::GetDefaultCopCarModel(true);

        if (ModelIndex > 0)
        {
            CNodeAddress Nodes[3];
            Nodes[0] =
                ThePaths.FindNthNodeClosestToCoors(SpawnCoors, 0, 30.0f, false, false, 3, false, true, &Nodes[1]);

            for (Int32 Attempts = 0; Attempts < 3; Attempts++)
            {
                if (NumberCopCars != 0 && !Nodes[Attempts].IsEmpty())
                {
                    CAutomobile *pNewCar = new CAutomobile(ModelIndex, 1, true);
                    pNewCar->SetStatus(STATUS_ABANDONED);
                    pNewCar->SetPosition(ThePaths.FindNodePointer(Nodes[Attempts])->GetCoors());

                    CVector Facing = SpawnCoors - pNewCar->GetPosition();
                    Facing.z = 0.0f;
                    Facing.Normalise();
                    pNewCar->GetMatrix().GetForward() = Facing;
                    pNewCar->GetMatrix().GetRight() = CVector(-Facing.y, Facing.x, 0.0f);
                    pNewCar->PlaceOnRoadProperly();
                    pNewCar->SetIsStatic(false);
                    pNewCar->UpdateRwMatrix();
                    CCarCtrl::JoinCarWithRoadSystem(pNewCar);
                    if (pNewCar->UsesSiren())
                    {
                        if (CGeneral::GetRandomNumber() & 1)
                            pNewCar->m_nVehicleFlags.bSirenOrAlarm = true;
                    }
                    CWorld::Add(pNewCar);
                    NumberCopCars--;
                }
            }
        }
    }

    for (Int32 Attempts = 0; Attempts < 20; Attempts++)
    {
        if (NumberCopPeds != 0)
        {
            Distance = CGeneral::GetRandomNumberInRange(8.0f, 10.0f);
            Angle = CGeneral::GetRandomNumberInRange(-Attempts * 0.2f, Attempts * 0.2f);
            Angle += SpawnOrientation;

            PedCoors = SpawnCoors;
            PedCoors.x += CMaths::Sin(Angle) * Distance;
            PedCoors.y += Distance * CMaths::Cos(Angle);

            if (CWorld::GetIsLineOfSightClear(SpawnCoors, PedCoors, true, true, false, true, false, false, false))
            {
                Int16 Num;
                CEntity *pDummy;
                CWorld::FindObjectsInRange(PedCoors, 1.0f, true, &Num, 1, &pDummy, false, true, true, false, false);
                if (Num == 0)
                {
                    bool bGround;
                    PedCoors.z =
                        1.0f + CWorld::FindGroundZFor3DCoord(PedCoors.x, PedCoors.y, PedCoors.z, &bGround, NULL);
                    if (bGround)
                    {
                        CCopPed *pPed = new CCopPed(COPTYPE_NORMAL);
                        pPed->SetPosition(PedCoors);

                        CVector Temp = SpawnCoors - PedCoors;
                        Temp.Normalise();
                        // the angle goes into the headings first and the local is read back from them (fst to both)
                        pPed->m_fCurrentHeading = pPed->m_fDesiredHeading = CMaths::ATan2(-Temp.x, Temp.y);
                        PedOrientation = pPed->m_fCurrentHeading;
                        pPed->SetHeading(PedOrientation);
                        CWorld::Add(pPed);

                        if (FindPlayerPed(-1)->GetWantedLevel() > 1)
                        {
                            pPed->GiveWeapon(WEAPONTYPE_PISTOL, 30000, true);
                            pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
                        }

                        CPed *pTargetPed = FindPlayerPed(-1);
                        CTaskComplexKillPedOnFoot *pTask = new CTaskComplexKillPedOnFoot(pTargetPed, -1, 0, 0, 0, 2);
                        pTask->SetAimImmediate(true);
                        pTask->SetWaitForPlayerToBeSafe(true);
                        CEventScriptCommand event(TASK_PRIMARY_PRIMARY, pTask, false);
                        pPed->GetPedIntelligence()->AddEvent(event, false);
                        pPed->GetPedIntelligence()->Process();
                        NumberCopPeds--;
                    }
                }
            }
        }
    }
}

CPed *CPopulation::AddPedInCar(CVehicle *pVehicle, bool bDriver, Int32 CarRating, int32 seat_num, bool bMustBeMale,
                               bool bCriminal)
{
    ePedType NewPedType;
    Int32 NewPedOccupation;
    bool assumePedIsAvailable = true;
    CVector vecDriverPosition;
    int32 defaultPed = 7;
    int door = -1;
    CVector posn = FindPlayerCoors(-1);

    vecDriverPosition = pVehicle->GetPosition();

    Int32 DriverMI = FindSpecificDriverModelForCar_ToUse(pVehicle->GetModelIndex());

    if (bDriver && DriverMI >= 0 && CStreaming::HasModelLoaded(DriverMI))
    {
        NewPedOccupation = DriverMI;
        NewPedType = ((CPedModelInfo *)CModelInfo::GetModelInfo(DriverMI))->GetDefaultPedType();
    }
    else
    {
        // the vehicle model IDs are literals: there's no enum for them in the DWARF
        switch (pVehicle->GetModelIndex())
        {
        case 430:  // predator
        case 497:  // polmav
        case 596:  // copcarla
        case 597:  // copcarsf
        case 598:  // copcarvg
        case 599:  // copcarru
            NewPedType = PEDTYPE_COP;
            NewPedOccupation = COPTYPE_NORMAL;
            break;
        // the copbike's case comes first: the case blocks follow the cop types' order
        case 523:  // copbike
            NewPedType = PEDTYPE_COP;
            NewPedOccupation = COPTYPE_MOTORCYCLE;
            break;
        case 427:  // enforcer
            NewPedType = PEDTYPE_COP;
            NewPedOccupation = COPTYPE_SWAT;
            break;
        case 490:  // fbiranch
            NewPedType = PEDTYPE_COP;
            NewPedOccupation = COPTYPE_FBI;
            break;
        case 432:  // rhino
        case 433:  // barracks
            NewPedType = PEDTYPE_COP;
            NewPedOccupation = COPTYPE_ARMY;
            break;
        case 416:  // ambulan
            NewPedType = PEDTYPE_MEDIC;
            NewPedOccupation = CStreaming::GetDefaultMedicModel();
            break;
        case 407:  // firetruk
            NewPedType = PEDTYPE_FIRE;
            NewPedOccupation = CStreaming::GetDefaultFiremanModel();
            break;
        case 570:
            NewPedOccupation = ChooseCivilianOccupation(false, false, -1, -1, -1, false, true, false, NULL);
            if (NewPedOccupation == -1)
                NewPedOccupation = defaultPed;
            NewPedType = ((CPedModelInfo *)CModelInfo::GetModelInfo(NewPedOccupation))->GetDefaultPedType();
            break;
        default:
            assumePedIsAvailable = false;
            if (CarRating >= 14 && CarRating <= 23)
            {
                NewPedType = (ePedType)(CarRating - 7);
                NewPedOccupation = ChooseGangOccupation(CarRating - 14);
            }
            else
            {
                NewPedOccupation = ChooseCivilianOccupationForVehicle(bMustBeMale, pVehicle);
                if (NewPedOccupation < 0)
                    NewPedOccupation = defaultPed;
                NewPedType = ((CPedModelInfo *)CModelInfo::GetModelInfo(NewPedOccupation))->GetDefaultPedType();
            }
            break;
        }
    }

    if (NewPedOccupation < 0)
        NewPedOccupation = defaultPed;

    if (!assumePedIsAvailable && !CModelInfo::GetModelInfo(NewPedOccupation)->GetRwObject())
    {
        NewPedOccupation = defaultPed;
        NewPedType = ((CPedModelInfo *)CModelInfo::GetModelInfo(NewPedOccupation))->GetDefaultPedType();
    }

    CPed *pPed = AddPed(NewPedType, NewPedOccupation, vecDriverPosition, false);

    if (seat_num < 0)
        door = 0;
    else
        door = CCarEnterExit::ComputeTargetDoorToEnterAsPassenger(*pVehicle, seat_num);

    CCarEnterExit::SetPedInCarDirect(pPed, pVehicle, door, bDriver);

    if (bCriminal)
    {
        UpdatePedCount(pPed, 1);
        pPed->SetPedType(PEDTYPE_CRIMINAL);
        UpdatePedCount(pPed, 0);
    }

    return pPed;
}

CPed *CPopulation::AddDeadPedInFrontOfCar(const CVector &vPedPos, CVehicle *pVehicle)
{
    const float fRadius = 2.0f;
    if (TheCamera.IsSphereVisible(vPedPos, fRadius))
    {
        if ((vPedPos - FindPlayerPed(-1)->GetPosition()).Magnitude2D() < 42.5f * PedCreationDistMultiplier())
            return NULL;
    }

    bool bFoundGround;
    const float fGroundZ =
        1.0f + CWorld::FindGroundZFor3DCoord(vPedPos.x, vPedPos.y, vPedPos.z + 1.0f, &bFoundGround, NULL);
    if (!bFoundGround)
        return NULL;

    const float z = MAX(vPedPos.z, fGroundZ);

    const int iOccupation = 7;
    if (!CModelInfo::GetModelInfo(iOccupation)->GetRwObject())
        return NULL;

    CPed *pPed = AddPed(PEDTYPE_CIVMALE, iOccupation, CVector(vPedPos.x, vPedPos.y, z), false);
    CTask *pTask =
        new CTaskComplexDie(WEAPONTYPE_UNARMED, ANIM_STD_PED, (AnimationId)15, 4.0f, 0.0f, false, false, 0, false);
    CEventScriptCommand event(TASK_PRIMARY_DEFAULT, pTask, false);
    pPed->GetPedIntelligence()->AddEvent(event, false);
    pPed->m_MoneyCarried = 0;
    pPed->m_nPedFlags.bDeadPedInFrontOfCar = true;
    pPed->m_pMyAccidentVehicle = pVehicle;
    pVehicle->RegisterReference((CEntity **)&pPed->m_pMyAccidentVehicle);

    CEntity *pCollidingObjects[3] = {NULL, NULL, NULL};
    if (!CPedPlacement::IsPositionClearForPed(vPedPos, fRadius, 3, pCollidingObjects, true, true, true))
    {
        for (int i = 0; i < 3; i++)
        {
            CEntity *pHit = pCollidingObjects[i];
            if (pHit && pHit != pVehicle && pHit != pPed)
            {
                RemovePed(pPed);
                return NULL;
            }
        }
    }

    CColPoint colPoints[32];
    if (CCollision::ProcessColModels(pVehicle->GetMatrix(), pVehicle->GetColModel(), pPed->GetMatrix(),
                                     CModelInfo::GetColModel(pPed->GetModelIndex()), colPoints, NULL, NULL, false))
    {
        RemovePed(pPed);
        return NULL;
    }

    CVisibilityPlugins::SetClumpAlpha((RpClump *)pPed->GetRwObject(), 0);
    return pPed;
}

#include "../Vehicles/WaterLevel.h"

// Android's, with PC's differences read off the asm: no look-ahead along the player's car's speed, the wanted test as
// > 2, both flags and pFirstPed set at their declarations, no mobile visuals setting or hospital multiplier, and a
// sunbather out of hours stops the ped being placed rather than returning. Also PC's (solo92): PlaceCouple inlined,
// the two early `return false`s as two ifs (one `||` moves the return to the end), the bool tests without `== true`
// (cl gives `cmp al, 1` for those), the rest under the libGTASA DWARF's lexical block (`if (... || bMoreCopsNeeded)`),
// whose first test is the comparison again (the original's second `fcomp`), the cop types as an if chain (cmp 4, 2,
// 5), bGoAhead true by default and bCreateBeachToys set in an if.
bool CPopulation::AddToPopulation(float fMinRad, float fMaxRad, float fMinRadClose, float fMaxRadClose)
{
    ePedType NewPedType;
    Int32 NewPedOccupation;
    Int32 NewPedMaleOccupation = -1;
    Int32 NewPedFemaleOccupation = -1;
    CVector PlayerPos;
    CVector vecResult;
    bool bResult;
    bool bMoreCopsNeeded = false;
    CNodeAddress FromNode, ToNode;
    float fFraction;
    float GroundZ, RandomFraction;
    Int32 NumPedsInGroup, PedInGroup;
    float MaxNumPeds;
    CPed *pFirstPed = NULL, *pThisPed;
    bool FoundGround;
    Int32 PlayerForGeneration = CWorld::PlayerInFocus;
    bool bIsSecurityGuard = false;
    UInt8 MaxCopsInPursuit;
    // FAKEMATCH (#2529): Android indexes with PlayerForGeneration, which makes cl copy the address in from eax
    CPlayerInfo *pPlayer = &CWorld::Players[CWorld::PlayerInFocus];
    bool bMorePedsNeeded = false;  // the DWARF has const_value 0 for both flags

    if (CGangWars::DontCreateCivilians())
        return false;
    if (CCheat::IsCheatActive(CCheat::WASTELAND_CHEAT))
        return false;

    PlayerPos = FindPlayerCentreOfWorld(CWorld::PlayerInFocus);

    CVector vecPedSpawnOrigin, vecPedSpawnLookahead;

    if (pPlayer->pPed->GetPlayerWanted()->GetWantedLevel() > 2 &&
        ms_nNumCop < pPlayer->pPed->GetPlayerWanted()->m_nMaxCopsInPursuit && !CGangWars::GangWarFightingGoingOn() &&
        !pPlayer->pPed->m_nPedFlags.bInVehicle &&
        (CCarCtrl::NumLawEnforcerCars >= pPlayer->pPed->GetPlayerWanted()->m_nMaxCopCarsInPursuit ||
         CCarCtrl::NumRandomCars >=
             pPlayer->CarDensityForCurrentZone * CCarCtrl::CarDensityMultiplier ||
         CCarCtrl::NumLawEnforcerCars + CCarCtrl::NumRandomCars + CCarCtrl::NumMissionCars + CCarCtrl::NumParkedCars +
                 CCarCtrl::NumAmbulancesOnDuty + CCarCtrl::NumFireTrucksOnDuty >=
             CCarCtrl::MaxNumberOfCarsInUse))
    {
        bMoreCopsNeeded = true;
        fMinRad = 42.5f * PedCreationDistMultiplier();
        fMaxRad = 50.5f * PedCreationDistMultiplier();
    }

    if (CGameLogic::LaRiotsActiveHere() && PedDensityMultiplier > 0.1f && ms_nNumCop < 1)
        bMoreCopsNeeded = true;

    MaxNumPeds = MaxNumberOfPedsInUse;
    {
        // the frenzy multiplier is 1, so only the call is left: the original doesn't multiply by it either (cl copies
        // MaxNumPeds onto itself for `MaxNumPeds *= Mult;`)
        float Mult = 1.0f;
        if (CDarkel::FrenzyOnGoing())
            Mult = 1.0f;
    }

    MaxNumPeds = MIN(MaxNumPeds, CPopCycle::m_NumDealers_Peds + CPopCycle::m_NumGangs_Peds + CPopCycle::m_NumCops_Peds +
                                     CPopCycle::m_NumOther_Peds);

    if (CGame::currArea)
        MaxNumPeds = NumberOfPedsInUseInterior;

    MaxNumPeds *= PedDensityMultiplier * FindPedDensityMultiplierCullZone();

    if (ms_nTotalPeds < MaxNumPeds)
        bMorePedsNeeded = true;

    if (ms_nTotalPeds < MaxNumPeds || bMoreCopsNeeded)
    {
        if (bMoreCopsNeeded)
        {
            NewPedType = PEDTYPE_COP;
            NewPedOccupation = ChoosePolicePedOccupation();
        }
        else
        {
            if (!CPopCycle::FindNewPedType(&NewPedType, &NewPedOccupation, PlayerPos.z > 950.0f, PlayerPos.z > 950.0f))
                return bMorePedsNeeded;

            if (NewPedType == PEDTYPE_CIVMALE || NewPedType == PEDTYPE_CIVFEMALE)
            {
                if (CGeneral::GetRandomNumberInRange(0.0f, 1.0f) > 0.9f)
                {
                    ChooseCivilianCoupleOccupations(NewPedMaleOccupation, NewPedFemaleOccupation);
                    if (NewPedMaleOccupation == -1 || NewPedFemaleOccupation == -1)
                        return bMorePedsNeeded;
                    NewPedType = ((CPedModelInfo *)CModelInfo::GetModelInfo(NewPedMaleOccupation))->GetDefaultPedType();
                }
            }

            if (m_AllRandomPedsThisType > 0)
                NewPedType = (ePedType)m_AllRandomPedsThisType;
        }

        if (NewPedType >= PEDTYPE_GANG1 && NewPedType <= PEDTYPE_GANG10)
            NumPedsInGroup = CPedGroupPlacer::ComputeRandomisedGangSize();
        else
            NumPedsInGroup = 1;

        float fMinR = fMinRad;
        float fMaxR = fMaxRad;
        float fMinRClose = fMinRadClose;
        float fMaxRClose = fMaxRadClose;
        if (NewPedType >= PEDTYPE_GANG1 && NewPedType <= PEDTYPE_GANG10)
        {
            fMinR += 30.0f;
            fMaxR += 30.0f;
            fMinRClose += 0.0f;
            fMaxRClose += 0.0f;
        }

        bResult = ThePaths.GeneratePedCreationCoors(
            PlayerPos.x, PlayerPos.y, fMinR, fMaxR, fMinRClose, fMaxRClose, &vecResult, &FromNode, &ToNode, &fFraction,
            NewPedType == PEDTYPE_COP && FindPlayerWanted(-1)->m_WantedLevel > 0, NULL);

        if (!bResult)
            return bMorePedsNeeded;

        {
            Int32 Density = MIN(ThePaths.FindNodePointer(FromNode)->Density, ThePaths.FindNodePointer(ToNode)->Density);
            if ((CGeneral::GetRandomNumber() & 15) > Density)
                return bMorePedsNeeded;

            ThePaths.TakeWidthIntoAccountForCoors(FromNode, ToNode, CGeneral::GetRandomNumber(), &vecResult.x,
                                                  &vecResult.y);

            if (NewPedType >= PEDTYPE_GANG1 && NewPedType <= PEDTYPE_GANG10)
            {
                PlaceGangMembers(NewPedType, NumPedsInGroup, vecResult);
                return bMorePedsNeeded;
            }

            if (NewPedMaleOccupation >= 0 && NewPedFemaleOccupation >= 0)
            {
                PlaceCouple(PEDTYPE_CIVMALE, NewPedMaleOccupation, PEDTYPE_CIVFEMALE, NewPedFemaleOccupation, vecResult);
                return bMorePedsNeeded;
            }

            // the model IDs are literals: there's no enum for them in the DWARF
            for (PedInGroup = 0; PedInGroup < NumPedsInGroup; PedInGroup++)
            {
                if (NewPedType == PEDTYPE_COP)
                {
                    // an if chain in the original (cmp 4, 2, 5), where Android has a switch
                    if (NewPedOccupation == COPTYPE_FBI)
                    {
                        if (!CStreaming::HasModelLoaded(286))  // fbi
                            return bMorePedsNeeded;
                        if (!CStreaming::HasModelLoaded(CWeaponInfo::GetWeaponInfo(WEAPONTYPE_MP5, 1)->GetModelId()))
                            return bMorePedsNeeded;
                    }
                    else if (NewPedOccupation == COPTYPE_SWAT)
                    {
                        if (!CStreaming::HasModelLoaded(285))  // swat
                            return bMorePedsNeeded;
                        if (!CStreaming::HasModelLoaded(CWeaponInfo::GetWeaponInfo(WEAPONTYPE_MICRO_UZI, 1)->GetModelId()))
                            return bMorePedsNeeded;
                    }
                    else if (NewPedOccupation == COPTYPE_ARMY)
                    {
                        if (!CStreaming::HasModelLoaded(287))  // army
                            return bMorePedsNeeded;
                        if (!CStreaming::HasModelLoaded(CWeaponInfo::GetWeaponInfo(WEAPONTYPE_MP5, 1)->GetModelId()))
                            return bMorePedsNeeded;
                        if (!CStreaming::HasModelLoaded(CWeaponInfo::GetWeaponInfo(WEAPONTYPE_GRENADE, 1)->GetModelId()))
                            return bMorePedsNeeded;
                    }
                }
                else if (!CModelInfo::GetModelInfo(NewPedOccupation)->GetRwObject())
                {
                    return bMorePedsNeeded;
                }

                vecResult.z += 0.7f;
                // the original tests this again here (cmp/jge round the random number); libGTASA has dropped it
                if (PedInGroup < NumPedsInGroup)
                {
                    RandomFraction = CGeneral::GetRandomNumber();

                    if (pFirstPed)
                    {
                        float fx = CGeneral::GetRandomNumberInRange(PedInGroup * 0.75f, (PedInGroup + 1.0f) * 0.75f);
                        float fy = CGeneral::GetRandomNumberInRange(PedInGroup * 0.75f, (PedInGroup + 1.0f) * 0.75f);
                        if (CGeneral::GetRandomNumber() & 1)
                            fx = -fx;
                        if (CGeneral::GetRandomNumber() & 1)
                            fy = -fy;
                        vecResult.x = pFirstPed->GetPosition().x + fx;
                        vecResult.y = fy + pFirstPed->GetPosition().y;
                    }
                }

                if (!CPedPlacement::IsPositionClearForPed(vecResult, -1.0f, -1, NULL, true, true, true))
                    return bMorePedsNeeded;

                if (PedInGroup + 1 < NumPedsInGroup)
                {
                    GroundZ =
                        0.7f +
                        CWorld::FindGroundZFor3DCoord(vecResult.x, vecResult.y, vecResult.z + 2.0f, &FoundGround, NULL);
                    if (!FoundGround)
                        return bMorePedsNeeded;
                    vecResult.z = MAX(vecResult.z, GroundZ);
                }

                bool bGoAhead = true;
                if (TheCamera.IsSphereVisible(vecResult, 2.0f) &&
                    (vecResult - PlayerPos).Magnitude2D() < 42.5f * PedCreationDistMultiplier())
                    bGoAhead = false;
                else if (((CPedModelInfo *)CModelInfo::GetModelInfo(NewPedOccupation))->GetDefaultPedStats() ==
                         PEDSTAT_SKATER)
                    bGoAhead = IsSkateable(vecResult);

                if (IsSunbather(NewPedOccupation) && (CClock::GetGameClockHours() < 8 || CClock::GetGameClockHours() > 19))
                    bGoAhead = false;

                if (NewPedType == PEDTYPE_DEALER && bGoAhead &&
                    FindDistanceToNearestPedOfType(PEDTYPE_DEALER, vecResult) < 20.0f)
                    bGoAhead = false;

                if (bGoAhead && NewPedType >= PEDTYPE_GANG1 && NewPedType <= PEDTYPE_GANG10 && NewPedType != PEDTYPE_GANG2)
                {
                    if (vecResult.x > 2400.0f && vecResult.x < 2540.0f && vecResult.y > -1730.0f && vecResult.y < -1625.0f)
                        bGoAhead = false;
                }

                if (!bGoAhead)
                    return bMorePedsNeeded;

                pThisPed = AddPed(NewPedType, NewPedOccupation, vecResult, true);

                {
                    bool bIsSunbather = false;
                    bool bCreateBeachToys = false;

                    if (IsSunbather(NewPedOccupation) && (CGeneral::GetRandomNumber() & 3))
                    {
                        CColPoint colPoint;
                        CEntity *pColEntity = NULL;
                        CWorld::ProcessVerticalLine(vecResult + CVector(0.0f, 0.0f, 2.0f), vecResult.z - 2.0f, colPoint,
                                                    pColEntity, true, false, false, false, false, false, NULL);
                        if (pColEntity)
                        {
                            if (g_surfaceInfos.IsBeach(colPoint.GetSurfaceTypeB()) ||
                                colPoint.GetSurfaceTypeB() == SURFACE_TYPE_CONCRETE_BEACH ||
                                colPoint.GetSurfaceTypeB() == SURFACE_TYPE_PARKGRASS ||
                                CCheat::IsCheatActive(CCheat::BEACHPARTY_CHEAT))
                            {
                                if (CTaskComplexSunbathe::CanSunbathe() || CCheat::IsCheatActive(CCheat::BEACHPARTY_CHEAT))
                                {
                                    bIsSunbather = true;
                                    CEntity *hitPeds[2] = {NULL, NULL};
                                    int NumHitPeds = 2;
                                    if (CPedPlacement::IsPositionClearForPed(vecResult, 3.0f, NumHitPeds, hitPeds, true,
                                                                             true, true))
                                    {
                                        bool bHit;  // in the DWARF, unused
                                        for (int k = 0; k < NumHitPeds; k++)
                                        {
                                            if (hitPeds[k] && hitPeds[k] != pThisPed)
                                                bIsSunbather = false;
                                        }
                                    }
                                    // the original reads this surface here (line 1698) and tests it at the towel; which
                                    // outer local holds it is a guess
                                    if (colPoint.GetSurfaceTypeB() != SURFACE_TYPE_PARKGRASS)
                                        bCreateBeachToys = true;
                                }
                            }
                        }
                    }

                    if (bIsSunbather)
                    {
                        CVector pos = pThisPed->GetPosition();
                        CColPoint TestColPoint;
                        CEntity *TestEntity;
                        if (CWorld::ProcessVerticalLine(pos + CVector(0.0f, 0.0f, 10.0f), -10.0f, TestColPoint, TestEntity,
                                                        true, false, false, false, true, false, NULL))
                            if (DotProduct(TestColPoint.GetNormal(), CVector(0.0f, 0.0f, 1.0f)) > 0.95f)
                            {
                                const float fHeading = CGeneral::GetRandomNumberInRange(0.0f, 1.0f) * (2.0f * PI);
                                pThisPed->m_fDesiredHeading = fHeading;
                                pThisPed->m_fCurrentHeading = fHeading;
                                pThisPed->SetHeading(fHeading);

                                CObject *pTowel = NULL;
                                if (bCreateBeachToys)
                                {
                                    pos.z = TestColPoint.GetPosition().z + 0.04f;
                                    pTowel = CWaterLevel::CreateBeachToy(pos, BEACHTOY_BEACHTOWEL_ANY);
                                    if (pTowel)
                                    {
                                        float heading = fHeading;
                                        pTowel->SetHeading(heading);
                                        pTowel->GetMatrix().GetUp() = TestColPoint.GetNormal();
                                        pTowel->GetMatrix().GetRight() =
                                            CrossProduct(pTowel->GetMatrix().GetUp(), pTowel->GetMatrix().GetForward());
                                        pTowel->GetMatrix().GetForward() =
                                            CrossProduct(pTowel->GetMatrix().GetUp(), pTowel->GetMatrix().GetRight());
                                        pTowel->UpdateRwMatrix();
                                        pTowel->UpdateRwFrame();

                                        if (!(CGeneral::GetRandomNumber() & 3))
                                        {
                                            CVector toyPos = pos;
                                            toyPos += pTowel->GetMatrix().GetRight() *
                                                      CGeneral::GetRandomNumberInRange(-0.5f, 0.5f);
                                            toyPos += pTowel->GetMatrix().GetForward() *
                                                      CGeneral::GetRandomNumberInRange(-1.0f, 1.0f);
                                            CWaterLevel::CreateBeachToy(toyPos, BEACHTOY_LOTION);
                                        }
                                    }
                                }

                                if (CGeneral::GetRandomNumber() & 3)
                                    pThisPed->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexSunbathe(pTowel, false),
                                                                                   false);
                                else
                                    pThisPed->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexSunbathe(pTowel, true),
                                                                                   false);
                            }
                    }
                    else if (CGameLogic::LaRiotsActiveHere())
                    {
                        if (CGeneral::GetRandomNumber() & 3)
                        {
                            CTaskComplexWander *pTaskWander =
                                new CTaskComplexWanderCriminal(6, CGeneral::GetRandomNumberInRange(0, 8), true);
                            pThisPed->GetPedIntelligence()->AddTaskDefault(pTaskWander, false);
                        }
                        else if (NewPedType != PEDTYPE_COP)
                        {
                            CObject *pNewTelly = new CObject(MI_TELLY, true);
                            CWorld::Add(pNewTelly);
                            pThisPed->GetPedIntelligence()->AddTaskDefault(
                                CTaskComplexWander::GetWanderTaskByPedType(*pThisPed), false);
                            CVector HoldOffset(0.0f, 0.45f, 0.35f);
                            CTask *pTaskSecond = new CTaskSimpleHoldEntity(pNewTelly, &HoldOffset, 1, 1, (AnimationId)318,
                                                                           (AssocGroupId)81, false);
                            pThisPed->GetPedIntelligence()->AddTaskSecondaryPartialAnim(pTaskSecond);
                        }
                    }
                    else
                    {
                        CTheScripts::ScriptsForBrains.CheckIfNewEntityNeedsScript(pThisPed, 0, NULL);
                    }
                }

                if (PedInGroup == 0)
                    pFirstPed = pThisPed;

                CVisibilityPlugins::SetClumpAlpha((RpClump *)pThisPed->GetRwObject(), 0);
                // FAKEMATCH (#2529): the original's latch tests these two (libGTASA's has NumPedsInGroup > 1, at line 0)
                // before the loop condition; no line of the source is left for them
                if (PedInGroup + 1 > NumPedsInGroup || NumPedsInGroup <= 1)
                    return bMorePedsNeeded;
            }
        }
    }

    return bMorePedsNeeded;
}
