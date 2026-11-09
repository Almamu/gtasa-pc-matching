#include "WaterCreatures.h"
#include "../Core/Camera.h"
#include "../Core/General.h"
#include "../Core/World.h"
#include "../Objects/Object.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (853e50-853ef0, #383)
#include "handlingMgr.h"

WaterCreatureManager_c g_waterCreatureMan;

WaterCreature_c::WaterCreature_c()
{
    m_pObject = NULL;
}

WaterCreature_c::~WaterCreature_c()
{
}

void WaterCreature_c::Exit()
{
    g_waterCreatureMan.m_waterCreatureList.RemoveItem(this);
    g_waterCreatureMan.m_waterCreaturePool.AddItem(this);

    CWorld::Remove(m_pObject);
    delete m_pObject;
    m_pObject = NULL;

    CObject::nNoTempObjects--;
}

WaterCreatureManager_c::WaterCreatureManager_c()
{
}

WaterCreatureManager_c::~WaterCreatureManager_c()
{
}

bool8 WaterCreatureManager_c::Init()
{
    for (int32 i = 0; i < 128; i++)
        m_waterCreaturePool.AddItem(&m_waterCreatureItems[i]);

    m_lastUpdateTime = 0;

    return true;
}

void WaterCreatureManager_c::Exit()
{
    WaterCreature_c *pCreature = (WaterCreature_c *)m_waterCreatureList.GetHead();

    while (pCreature)
    {
        WaterCreature_c *pNextCreature = (WaterCreature_c *)m_waterCreatureList.GetNext(pCreature);
        pCreature->Exit();
        pCreature = pNextCreature;
    }

    m_waterCreaturePool.RemoveAll();
}

int32 WaterCreatureManager_c::GetRandomWaterCreatureId()
{
    int32 randNum = CGeneral::GetRandomNumberInRange(0, 100);

    if (randNum < 80)
        return CGeneral::GetRandomNumberInRange(0, 3);

    if (randNum < 90)
        return CGeneral::GetRandomNumberInRange(3, 5);

    if (randNum < 97)
        return 5;

    return 6;
}

bool8 WaterCreatureManager_c::CanAddWaterCreatureAtPos(int32 id, CVector pos)
{
    WaterCreatureInfo_t creatureInfo = ms_waterCreatureInfos[id];
    WaterCreature_c *pCreature = (WaterCreature_c *)m_waterCreatureList.GetHead();

    while (pCreature)
    {
        WaterCreature_c *pNextCreature = (WaterCreature_c *)m_waterCreatureList.GetNext(pCreature);

        if (pCreature->m_id == id && pCreature->m_pLeader == NULL)
        {
            CVector vec = pos - pCreature->m_pObject->GetPosition();
            vec.z = 0.0f;
            float distSqr = vec.MagnitudeSqr();
            if (distSqr < creatureInfo.minSpacing * creatureInfo.minSpacing)
                return false;
        }

        pCreature = pNextCreature;
    }

    return true;
}

void WaterCreatureManager_c::TryToExitGroup(WaterCreature_c *pWaterCreature)
{
    WaterCreature_c *pCreaturesInGroup[32];
    int32 numCreaturesInGroup = 0;

    WaterCreature_c *pLeader = pWaterCreature->m_pLeader ? pWaterCreature->m_pLeader : pWaterCreature;

    WaterCreature_c *pCreature = (WaterCreature_c *)m_waterCreatureList.GetHead();

    while (pCreature)
    {
        WaterCreature_c *pNextCreature = (WaterCreature_c *)m_waterCreatureList.GetNext(pCreature);

        if (pCreature == pLeader || pCreature->m_pLeader == pLeader)
        {
            pCreaturesInGroup[numCreaturesInGroup] = pCreature;
            numCreaturesInGroup++;
        }

        pCreature = pNextCreature;
    }

    for (int32 i = 0; i < numCreaturesInGroup; i++)
    {
        CVector vec = pCreaturesInGroup[i]->m_pObject->GetPosition() - TheCamera.GetPosition();
        float distToPlayerSqr = vec.MagnitudeSqr();
        if (distToPlayerSqr <= 3600.0f)
            return;
    }

    for (int32 i = 0; i < numCreaturesInGroup; i++)
        pCreaturesInGroup[i]->m_delete = true;
}

int32 WaterCreatureManager_c::TryToFreeUpWaterCreatures(int32 numToFree)
{
    int32 numFreed = 0;

    WaterCreature_c *pCreature = (WaterCreature_c *)m_waterCreatureList.GetHead();

    while (pCreature)
    {
        WaterCreature_c *pNextCreature = (WaterCreature_c *)m_waterCreatureList.GetNext(pCreature);

        if (pCreature->m_pObject->m_nFlags.bOffscreen && pCreature->m_pLeader)
        {
            pCreature->Exit();
            numFreed++;
            if (numFreed >= numToFree)
                return numFreed;
        }

        pCreature = pNextCreature;
    }

    return numFreed;
}
