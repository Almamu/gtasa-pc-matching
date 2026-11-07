#include "Fire.h"
#include "Crime.h"
#include "General.h"
#include "Timer.h"
#include "World.h"
#include "player.h"
#include "../Effects/fxManager.h"
#include "../Effects/fxSystem.h"
#include "../Maths/Vector2D.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/PedType.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/WaterLevel.h"
#include <float.h>
#include <string.h>

CFireManager gFireManager;

CFire::CFire()
{
    Initialise();
}

void CFire::Initialise()
{
    m_bActive = false;
    m_bCreatedByScript = false;
    m_bMakesNoise = true;
    m_bBeingExtinguished = false;
    ScriptReferenceIndex = 1;
    m_vLocation = CVector(0.0f, 0.0f, 0.0f);
    m_nTimeToBurn = 0;
    m_pEntityOnFire = NULL;
    m_pEntityStartedFire = NULL;
    m_Strength = 1.0f;
    m_bFirstGeneration = true;
    m_fxSysPtr = NULL;
    m_nNumGenerationsAllowed = 100;
    m_RemovalDist = 60;
}

CFire::~CFire()
{
}

CFireManager::CFireManager()
{
    Init();
}

CFireManager::~CFireManager()
{
}

void CFireManager::Init()
{
    for (int32 i = 0; i < 60; i++)
        m_Fires[i].Initialise();

    m_nMaxGenerationsAllowed = 999999;
}

void CFireManager::Shutdown()
{
    for (int32 i = 0; i < 60; i++)
    {
        m_Fires[i].m_bCreatedByScript = false;
        m_Fires[i].Extinguish();
    }
}

CFire *CFireManager::GetNextFreeFire(Bool8 bCanOverwriteAnExistingFire)
{
    int32 i;

    for (i = 0; i < 60; i++)
    {
        if (!m_Fires[i].m_bActive && !m_Fires[i].m_bCreatedByScript)
            return &m_Fires[i];
    }

    if (bCanOverwriteAnExistingFire)
    {
        for (i = 0; i < 60; i++)
        {
            if (!m_Fires[i].m_bCreatedByScript || !m_Fires[i].m_bFirstGeneration)
            {
                m_Fires[i].m_bCreatedByScript = false;
                m_Fires[i].Extinguish();
                return &m_Fires[i];
            }
        }
    }

    return NULL;
}

UInt16 CFireManager::GetNumOfNonScriptFires()
{
    UInt16 numFires = 0;
    CFire *pFire = m_Fires;

    for (UInt16 i = 0; i < 60; i++)
    {
        if (pFire->m_bActive && !pFire->m_bCreatedByScript)
            numFires++;
        pFire++;
    }

    return numFires;
}

CFire *CFireManager::FindNearestFire(const CVector &vSearchPosition, const bool bRequireUnattendedFire,
                                     const bool bRequireNonScriptFire)
{
    float fMinDistSquared = FLT_MAX;
    CFire *pNearestFire = NULL;

    for (int i = 0; i < 60; i++)
    {
        CFire &fire = m_Fires[i];

        if (fire.m_bActive && (!bRequireNonScriptFire || !fire.m_bCreatedByScript))
        {
            if (!bRequireUnattendedFire || !fire.m_bBeingExtinguished)
            {
                if (fire.m_pEntityOnFire && fire.m_pEntityOnFire->GetType() == ENTITY_TYPE_PED)
                    continue;

                CVector vDiff;
                vDiff.FromSubtract(fire.m_vLocation, vSearchPosition);
                vDiff.z = 0.0f;

                const float fDistSquared = vDiff.MagnitudeSqr();
                if (fDistSquared < fMinDistSquared)
                {
                    fMinDistSquared = fDistSquared;
                    pNearestFire = &fire;
                }
            }
        }
    }

    return pNearestFire;
}

CFire *CFireManager::StartFire(CVector vecLocation, float fFireSize, bool8 bExtinguishEnabled,
                               CEntity *pStartedFireEntity, UInt32 ArgBurnTime, Int8 NumGenerationsAllowed,
                               Bool8 bReportFire)
{
    float WaterZ;

    if (CWaterLevel::GetWaterLevelNoWaves(vecLocation.x, vecLocation.y, vecLocation.z, &WaterZ, NULL, NULL))
    {
        if (WaterZ > vecLocation.z)
            return NULL;
    }

    CFire *pNewFire = GetNextFreeFire(false);
    if (pNewFire)
    {
        pNewFire->m_bActive = true;
        pNewFire->m_bCreatedByScript = false;
        pNewFire->m_bMakesNoise = true;
        pNewFire->m_bFirstGeneration = true;
        pNewFire->m_vLocation = vecLocation;
        pNewFire->m_nTimeToBurn =
            CTimer::GetTimeInMilliseconds() + ArgBurnTime * CGeneral::GetRandomNumberInRange(1.0f, 1.3f);
        if (pNewFire->m_pEntityOnFire)
            pNewFire->m_pEntityOnFire->CleanUpOldReference(&pNewFire->m_pEntityOnFire);
        pNewFire->m_pEntityOnFire = NULL;
        pNewFire->m_bBeingExtinguished = false;
        if (pNewFire->m_pEntityStartedFire)
            pNewFire->m_pEntityStartedFire->CleanUpOldReference(&pNewFire->m_pEntityStartedFire);
        pNewFire->m_pEntityStartedFire = pStartedFireEntity;
        pNewFire->m_nNumGenerationsAllowed = NumGenerationsAllowed < gFireManager.m_nMaxGenerationsAllowed
                                                 ? NumGenerationsAllowed
                                                 : gFireManager.m_nMaxGenerationsAllowed;
        pNewFire->m_Strength = 1.0f;

        if (pStartedFireEntity)
            pStartedFireEntity->RegisterReference(&pNewFire->m_pEntityStartedFire);

        pNewFire->CreateFxSysForStrength(&pNewFire->m_vLocation, NULL);
    }

    return pNewFire;
}

#ifdef NONMATCHING
// the original saves ebx after the first block, where this saves it with ebp, and two registers swap from there
CFire *CFireManager::StartFire(CEntity *pBurningEntity, CEntity *pStartedFireEntity, float fFireSize,
                               bool8 bExtinguishEnabled, UInt32 ArgBurnTime, Int8 NumGenerationsAllowed)
{
    CFire *pNewFire;
    CPed *pBurningPed;
    CVehicle *pBurningVehicle;
    CObject *pBurningObject;

    if (pBurningEntity->GetIsTypePed())
    {
        pBurningPed = (CPed *)pBurningEntity;
        if (pBurningPed->m_pFire)
            return NULL;
        if (!pBurningPed->IsPedInControl())
            return NULL;
        if (pBurningPed->m_nPhysicalFlags.bNotDamagedByFlames)
            return NULL;
    }
    else if (pBurningEntity->GetIsTypeVehicle())
    {
        pBurningVehicle = (CVehicle *)pBurningEntity;
        if (pBurningVehicle->m_pFire)
            return NULL;
        if (pBurningVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR &&
            ((CAutomobile *)pBurningVehicle)->Damage.GetEngineStatus() >= 225)
            return NULL;
        if (pBurningVehicle->m_nPhysicalFlags.bNotDamagedByFlames)
            return NULL;
    }
    else if (pBurningEntity->GetType() == ENTITY_TYPE_OBJECT)
    {
        pBurningObject = (CObject *)pBurningEntity;
        if (pBurningObject->m_pFire)
            return NULL;
    }

    pNewFire = GetNextFreeFire(false);
    if (pNewFire)
    {
        if (pBurningEntity->GetIsTypePed())
        {
            pBurningPed = (CPed *)pBurningEntity;
            pBurningPed->m_pFire = pNewFire;
            if (pBurningPed == FindPlayerPed(-1))
            {
            }

            if (pStartedFireEntity)
            {
                if (pBurningPed->m_nPedType == PEDTYPE_COP)
                    CCrime::ReportCrime(CRIME_COP_SET_ON_FIRE, pBurningPed, (CPed *)pStartedFireEntity);
                else
                    CCrime::ReportCrime(CRIME_PED_SET_ON_FIRE, pBurningPed, (CPed *)pStartedFireEntity);
            }
        }
        else if (pBurningEntity->GetIsTypeVehicle())
        {
            CVehicle *pVehicle = (CVehicle *)pBurningEntity;
            pVehicle->m_pFire = pNewFire;
            if (pStartedFireEntity)
                CCrime::ReportCrime(CRIME_CAR_SET_ON_FIRE, pVehicle, (CPed *)pStartedFireEntity);
        }
        else if (pBurningEntity->GetType() == ENTITY_TYPE_OBJECT)
        {
            CObject *pObject = (CObject *)pBurningEntity;
            pObject->m_pFire = pNewFire;
        }

        CVector vecLocation = pBurningEntity->GetPosition();
        pNewFire->m_bActive = true;
        pNewFire->m_bCreatedByScript = false;
        pNewFire->m_bBeingExtinguished = false;
        pNewFire->m_bFirstGeneration = true;
        pNewFire->m_vLocation = vecLocation;
        pNewFire->m_Strength = 1.0f;

        if (pBurningEntity->GetIsTypePed() && ((CPed *)pBurningEntity)->IsPlayer())
            pNewFire->m_nTimeToBurn = CTimer::GetTimeInMilliseconds() + 2333;
        else if (pBurningEntity->GetType() == ENTITY_TYPE_VEHICLE)
            pNewFire->m_nTimeToBurn =
                CTimer::GetTimeInMilliseconds() + CGeneral::GetRandomNumberInRange(0, 1000) + 3000;
        else
            pNewFire->m_nTimeToBurn =
                CTimer::GetTimeInMilliseconds() + ArgBurnTime + CGeneral::GetRandomNumberInRange(0, 1000);

        if (pNewFire->m_pEntityOnFire)
            pNewFire->m_pEntityOnFire->CleanUpOldReference(&pNewFire->m_pEntityOnFire);
        pNewFire->m_pEntityOnFire = pBurningEntity;
        pBurningEntity->RegisterReference(&pNewFire->m_pEntityOnFire);

        if (pNewFire->m_pEntityStartedFire)
            pNewFire->m_pEntityStartedFire->CleanUpOldReference(&pNewFire->m_pEntityStartedFire);
        pNewFire->m_pEntityStartedFire = pStartedFireEntity;
        if (pStartedFireEntity)
            pStartedFireEntity->RegisterReference(&pNewFire->m_pEntityStartedFire);

        pNewFire->m_bMakesNoise = true;
        pNewFire->m_nNumGenerationsAllowed = NumGenerationsAllowed < gFireManager.m_nMaxGenerationsAllowed
                                                 ? NumGenerationsAllowed
                                                 : gFireManager.m_nMaxGenerationsAllowed;

        pNewFire->CreateFxSysForStrength(&pNewFire->m_vLocation, NULL);
    }

    return pNewFire;
}
#endif

bool CFireManager::PlentyFiresAvailable()
{
    Int32 FreeFires = 0;

    for (Int32 C = 0; C < 60; C++)
    {
        if (!m_Fires[C].m_bActive)
        {
            FreeFires++;
            if (FreeFires >= 6)
                return true;
        }
    }

    return false;
}

void CFire::CreateFxSysForStrength(RwV3d *vecPosition, RwMatrix *parentMat)
{
    if (m_fxSysPtr)
    {
        m_fxSysPtr->Kill();
        m_fxSysPtr = NULL;
    }

    if (m_Strength <= 1.0f)
        m_fxSysPtr = g_fxMan.CreateFxSystem("fire", vecPosition, parentMat, true);
    else if (m_Strength <= 2.0f)
        m_fxSysPtr = g_fxMan.CreateFxSystem("fire_med", vecPosition, parentMat, true);
    else
        m_fxSysPtr = g_fxMan.CreateFxSystem("fire_large", vecPosition, parentMat, true);

    if (m_fxSysPtr)
        m_fxSysPtr->Play();
}

void CFire::Extinguish()
{
    if (m_bActive)
    {
        m_nTimeToBurn = 0;
        m_bActive = false;
        m_bBeingExtinguished = false;
        m_bFirstGeneration = true;

        if (m_fxSysPtr)
        {
            m_fxSysPtr->Kill();
            m_fxSysPtr = NULL;
        }

        if (m_pEntityOnFire)
        {
            if (m_pEntityOnFire->GetIsTypePed())
                ((CPed *)m_pEntityOnFire)->m_pFire = NULL;
            else if (m_pEntityOnFire->GetIsTypeVehicle())
                ((CVehicle *)m_pEntityOnFire)->m_pFire = NULL;

            if (m_pEntityOnFire)
                m_pEntityOnFire->CleanUpOldReference(&m_pEntityOnFire);
            m_pEntityOnFire = NULL;
        }
    }
}

void CFireManager::ExtinguishPoint(CVector Coors, float Radius)
{
    for (int32 FireIndex = 0; FireIndex < 60; FireIndex++)
    {
        if (m_Fires[FireIndex].m_bActive)
        {
            const float DistSqr =
                (Coors.x - m_Fires[FireIndex].m_vLocation.x) * (Coors.x - m_Fires[FireIndex].m_vLocation.x) +
                (Coors.y - m_Fires[FireIndex].m_vLocation.y) * (Coors.y - m_Fires[FireIndex].m_vLocation.y) +
                (Coors.z - m_Fires[FireIndex].m_vLocation.z) * (Coors.z - m_Fires[FireIndex].m_vLocation.z);

            if (DistSqr < Radius * Radius)
            {
                m_Fires[FireIndex].m_bCreatedByScript = false;
                m_Fires[FireIndex].Extinguish();
            }
        }
    }
}

bool8 CFireManager::IsScriptFireExtinguished(Int16 FireNum)
{
    return !m_Fires[FireNum].m_bActive;
}

void CFireManager::RemoveScriptFire(Int16 FireNum)
{
    if (m_Fires[FireNum].m_bCreatedByScript)
    {
        m_Fires[FireNum].m_bCreatedByScript = false;
        m_Fires[FireNum].Extinguish();
    }
}

void CFireManager::RemoveAllScriptFires()
{
    for (int32 i = 0; i < 60; i++)
    {
        if (m_Fires[i].m_bCreatedByScript)
        {
            m_Fires[i].m_bCreatedByScript = false;
            m_Fires[i].Extinguish();
        }
    }
}

void CFireManager::ClearAllScriptFireFlags()
{
    for (int32 i = 0; i < 60; i++)
        m_Fires[i].m_bCreatedByScript = false;
}

void CFireManager::SetScriptFireAudio(Int16 FireNum, bool bAudioFlag)
{
    if (bAudioFlag)
        m_Fires[FireNum].m_bMakesNoise = true;
    else
        m_Fires[FireNum].m_bMakesNoise = false;
}

CVector &CFireManager::GetScriptFireCoords(Int16 FireNum)
{
    return m_Fires[FireNum].m_vLocation;
}

#ifdef NONMATCHING
// the original copies each CVector2D's y through the x87 stack, where this copies it through eax
int32 CFireManager::GetNumFiresInRange(CVector *pos, float range)
{
    int32 numFires = 0;

    for (int32 i = 0; i < 60; i++)
    {
        if (m_Fires[i].m_bActive && !m_Fires[i].m_bCreatedByScript)
        {
            if ((CVector2D(m_Fires[i].m_vLocation) - CVector2D(*pos)).Magnitude() <= range)
                numFires++;
        }
    }

    return numFires;
}
#endif

void CCreepingFire::SetReadyToBurn()
{
    for (Int32 X = 0; X < 32; X++)
    {
        for (Int32 Y = 0; Y < 32; Y++)
            m_aFireStatus[X][Y] = 0;
    }
}

void CCreepingFire::Update()
{
    Int32 X, Y;

    X = CTimer::m_FrameCounter & 31;
    Y = (CTimer::m_FrameCounter >> 5) & 31;

    switch (m_aFireStatus[X][Y])
    {
    case 4:
        m_aFireStatus[X][Y] = 0;
        break;
    case 5:
    case 6:
        m_aFireStatus[X][Y]--;
        break;
    }
}
