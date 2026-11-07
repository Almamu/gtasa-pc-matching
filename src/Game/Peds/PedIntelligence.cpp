#include <stdio.h>

#include "PedIntelligence.h"
#include "Ped.h"
#include "PedAttractor.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/Vehicle.h"

// These belong in PedIntelligence.h, but Events.cpp, Init_overlay.cpp, script4.cpp and Game.cpp declare their own
// CDecisionMakerTypes and CDecisionMakerTypesFileLoader and include it
class CDecision
{
    friend class CDecisionMaker;
public:
    // the responses one decision chooses among (the DWARF's anonymous enum, PedIntelligence.h:894)
    enum
    {
        MAX_NUM_CHOICES = 6
    };
private:
    int m_tasks[MAX_NUM_CHOICES];  // 0x00
    uint8 m_probs[MAX_NUM_CHOICES][4];  // 0x18: per event source (CEventSource's EVENT_SOURCE_*)
    bool m_bools[MAX_NUM_CHOICES][2];  // 0x30: whether the response applies on foot, in a vehicle
public:
    void Set(int *pTasks, float (*probs)[4], int (*bools)[2], float (*facialProbs)[6]);
    void Add(const int iTaskType, float *pProbs, int *pBools);
    void SetDefault();
    bool HasResponse() const;
private:
    void From(const CDecision &src);
};

class CDecisionSimple
{
    int m_tasks[6];  // 0x00
    float m_probs[6];  // 0x18
    int m_iSize;  // 0x30
public:
    void Set(int *pTasks, uint8 *pProbs, const int iSize);
    void MakeDecision(const int iTaskTypeToSeek, int16 &iTaskType, int &index) const;
};

class CDecisionMaker
{
    friend class CDecisionMakerTypes;
public:
    // one decision per event the decision makers respond to (m_eventIndices' values; the DWARF's anonymous enum,
    // PedIntelligence.h:1008)
    enum
    {
        MAX_NUM_DECISIONS = 41
    };
private:
    CDecision m_decisions[MAX_NUM_DECISIONS];
};

class CDecisionMakerTypes
{
public:
    enum
    {
        DECISION_MAKER_PED_GROUPMEMBER,
        DECISION_MAKER_PED_COP,
        DECISION_MAKER_PED_RANDOM1,
        DECISION_MAKER_PED_RANDOM2,
        DECISION_MAKER_PED_RANDOM3,
        DECISION_MAKER_PED_FIREMAN,
        DECISION_MAKER_PED_EMPTY,
        DECISION_MAKER_PED_INDOORS,
        DECISION_MAKER_GROUP_RANDOM_AGGRESSIVE,
        DECISION_MAKER_GROUP_RANDOM_PASSIVE,
        DECISION_MAKER_MISSION0,
        DECISION_MAKER_MISSION1,
        DECISION_MAKER_MISSION2,
        DECISION_MAKER_MISSION3,
        DECISION_MAKER_MISSION4,
        DECISION_MAKER_MISSION5,
        DECISION_MAKER_MISSION6,
        DECISION_MAKER_MISSION7,
        DECISION_MAKER_MISSION8,
        DECISION_MAKER_MISSION9,
        MAX_NUM_DECISION_MAKER_TYPES
    };
    int m_iNoOfDecisionMakers;  // 0x0000
    CDecisionMaker m_decisionMakers[MAX_NUM_DECISION_MAKER_TYPES];  // 0x0004
private:
    int m_eventIndices[96];  // 0xc034
public:
    void LoadEventIndices();
    // public, as Init_overlay.cpp (which defines it) declares it
    void LoadEventIndices(int *pMap, const char *pName);
};

class CDecisionMakerTypesFileLoader
{
public:
    static char *ms_ped_DM_Names[];
    static char *ms_grp_DM_Names[];
    static void GetPedDMName(const int index, char *pName);
    static void GetGrpDMName(const int index, char *pName);
};

void CEntityScanner::Clear()
{
    int i;
    for (i = 0; i < MAX_NUM_ENTITIES; i++)
    {
        if (m_entities[i])
        {
            m_entities[i]->CleanUpOldReference(&m_entities[i]);
            m_entities[i] = NULL;
        }
    }

    if (m_pClosestEntity)
    {
        m_pClosestEntity->CleanUpOldReference(&m_pClosestEntity);
        m_pClosestEntity = NULL;
    }
}

void CVehicleScanner::ScanForVehiclesInRange(const CPed &ped)
{
    if (ped.IsAlive())
    {
        if (ped.m_pMyVehicle && ped.m_nPedFlags.bInVehicle)
        {
            if (ped.GetCharCreatedBy() == MISSION_CHAR)
            {
                CEntityScanner::ScanForEntitiesInRange(VEHICLE_SCAN, ped);
            }

            if (m_pClosestEntity)
                m_pClosestEntity->CleanUpOldReference(&m_pClosestEntity);
            m_pClosestEntity = ped.m_pMyVehicle;
            if (m_pClosestEntity)
                m_pClosestEntity->RegisterReference(&m_pClosestEntity);
        }
        else
        {
            CEntityScanner::ScanForEntitiesInRange(VEHICLE_SCAN, ped);
        }
    }
}

CVehicle *CVehicleScanner::GetClosestVehicleInRange() const
{
    CEntity *p = GetClosestEntity();
    return (CVehicle *)p;
}

void CPedScanner::ScanForPedsInRange(const CPed &ped)
{
    if (ped.IsAlive())
    {
        CEntityScanner::ScanForEntitiesInRange(PED_SCAN, ped);
    }
}

CPed *CPedScanner::GetClosestPedInRange() const
{
    CEntity *p = GetClosestEntity();
    return (CPed *)p;
}

void CObjectScanner::ScanForObjectsInRange(const CPed &ped)
{
    if (ped.m_pMyVehicle && ped.m_nPedFlags.bInVehicle)
        return;

    if (ped.IsAlive())
    {
        CEntityScanner::ScanForEntitiesInRange(OBJECT_SCAN, ped);
    }
}

CObject *CObjectScanner::GetClosestObjectInRange() const
{
    CEntity *p = GetClosestEntity();
    return (CObject *)p;
}

CAttractorScanner::~CAttractorScanner()
{
}

void CAttractorScanner::Clear()
{
    int i;
    for (i = 0; i < 10; i++)
    {
        m_entities[i] = NULL;
        m_effects[i] = NULL;
        // 4 and 7 are QT_SHELTER and QT_SCRIPTED (Android's ePedQueueType). Android has a ?: here, but PC stores the
        // search distance and then overwrites it
        m_minDistanceSquared[i] = CPedAttractorManager::ms_fSearchDistance * CPedAttractorManager::ms_fSearchDistance;
        if (i != 4 && i != 7)
            m_minDistanceSquared[i] = 5.0f * 5.0f;
    }
}

void CBuildingPotentialCollisionScanner::ScanForBuildingPotentialCollisionEvents(const CPed &ped)
{
}

void CPedAcquaintanceScanner::SetTimer(int32 msTime)
{
    m_timer.Set(CTimer::GetTimeInMilliseconds(), msTime);
}

bool CSexyPedScanner::IsScanPermitted(const CPed &ped) const
{
    bool bIsPermitted = true;

    if (ped.GetCharCreatedBy() != MISSION_CHAR && ped.m_nPedFlags.bInVehicle)
        bIsPermitted = false;

    return bIsPermitted;
}

void CVehicleThreatScanner::ScanForVehicleThreatEvents(const CPed &ped, const CVehicleThreats &vehicleThreats,
                                                       CEntity **ppNearbyVehicles, const int iMaxNumVehicles,
                                                       CEventGroup *pEventGroup) const
{
}

void CDecision::SetDefault()
{
    int i;
    for (i = 0; i < MAX_NUM_CHOICES; i++)
    {
        m_tasks[i] = -1;

        int j;
        for (j = 0; j < 4; j++)
            m_probs[i][j] = 0;

        for (j = 0; j < 2; j++)
            m_bools[i][j] = false;
    }
}

void CDecision::Set(int *pTasks, float (*probs)[4], int (*bools)[2], float (*facialProbs)[6])
{
    int i;
    for (i = 0; i < MAX_NUM_CHOICES; i++)
    {
        m_tasks[i] = pTasks[i];

        int j;
        for (j = 0; j < 4; j++)
            m_probs[i][j] = (uint8)probs[i][j];

        for (j = 0; j < 2; j++)
            m_bools[i][j] = bools[i][j] != 0;
    }
}

void CDecision::Add(const int iTaskType, float *pProbs, int *pBools)
{
    int iEmptySlot = -1;
    int i;
    for (i = 0; i < MAX_NUM_CHOICES; i++)
    {
        bool bIsEmpty = true;

        if (m_tasks[i] != -1)
            bIsEmpty = false;

        if (bIsEmpty)
        {
            for (int j = 0; j < 4; j++)
            {
                if (m_probs[i][j] > 0)
                {
                    bIsEmpty = false;
                    break;
                }
            }
        }

        if (bIsEmpty)
        {
            for (int j = 0; j < 2; j++)
            {
                if (m_bools[i][j])
                {
                    bIsEmpty = false;
                    break;
                }
            }
        }

        if (bIsEmpty)
        {
            iEmptySlot = i;
            break;
        }
    }

    if (iEmptySlot != -1)
    {
        m_tasks[iEmptySlot] = iTaskType;
        int j;
        for (j = 0; j < 4; j++)
            m_probs[iEmptySlot][j] = (uint8)pProbs[j];
        for (j = 0; j < 2; j++)
            m_bools[iEmptySlot][j] = pBools[j] != 0;
    }
}

void CDecision::From(const CDecision &src)
{
    int i;
    for (i = 0; i < MAX_NUM_CHOICES; i++)
    {
        m_tasks[i] = src.m_tasks[i];

        int j;
        for (j = 0; j < 4; j++)
            m_probs[i][j] = src.m_probs[i][j];

        for (j = 0; j < 2; j++)
            m_bools[i][j] = src.m_bools[i][j];
    }
}

bool CDecision::HasResponse() const
{
    bool bHasResponse = false;
    int i;
    for (i = 0; i < MAX_NUM_CHOICES; i++)
    {
        // original bug: SetDefault's empty choices hold -1, not TASK_NONE, so they count as responses here
        if (m_tasks[i] != CTaskTypes::TASK_NONE)
        {
            bHasResponse = true;
            break;
        }
    }
    return bHasResponse;
}

void CDecisionSimple::Set(int *pTasks, uint8 *pProbs, const int iSize)
{
    m_iSize = iSize;

    int i;
    float fSum = 0.0f;
    for (i = 0; i < m_iSize; i++)
    {
        m_tasks[i] = pTasks[i];
        fSum += pProbs[i];
        m_probs[i] = fSum;
    }

    for (i = 0; i < m_iSize; i++)
        m_probs[i] *= 1.0f / fSum;
}

void CDecisionSimple::MakeDecision(const int iTaskTypeToSeek, int16 &iTaskType, int &index) const
{
    iTaskType = CTaskTypes::TASK_NONE;
    index = -1;

    if (iTaskTypeToSeek != -1)
    {
        for (int i = 0; i < m_iSize; i++)
        {
            if (iTaskTypeToSeek == m_tasks[i])
            {
                iTaskType = m_tasks[i];
                index = i;
                break;
            }
        }
    }

    if (iTaskType == CTaskTypes::TASK_NONE)
    {
        const float fRandom = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
        int i;
        for (i = 0; i < m_iSize; i++)
        {
            if (fRandom <= m_probs[i])
            {
                iTaskType = m_tasks[i];
                index = i;
                break;
            }
        }
    }
}

void CDecisionMakerTypes::LoadEventIndices()
{
    LoadEventIndices(m_eventIndices, "PedEvent.txt");
}

void CDecisionMakerTypesFileLoader::GetPedDMName(const int index, char *pName)
{
    sprintf(pName, ms_ped_DM_Names[index]);
}

void CDecisionMakerTypesFileLoader::GetGrpDMName(const int index, char *pName)
{
    sprintf(pName, ms_grp_DM_Names[index]);
}
