#include "InteriorManager.h"
#include "../Control/entryexits.h"
#include "FurnitureManager.h"
#include "../Animation/AnimManager.h"
#include "../Core/Entity.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Renderer/2DEffect.h"
#include "../Peds/Ped.h"
// for handling.cfg's units: the original's file works them out at startup after MIN_HORIZONTAL_ACCEL (84f6a0)
#include "../Vehicles/handlingMgr.h"

InteriorManager_c g_interiorMan;

void InteriorManager_c::Exit()
{
    InteriorGroup_c *pInteriorGroup = (InteriorGroup_c *)m_interiorGroupList.GetHead();

    while (pInteriorGroup)
    {
        pInteriorGroup->Exit();
        pInteriorGroup = (InteriorGroup_c *)m_interiorGroupList.GetNext(pInteriorGroup);
    }

    m_interiorGroupList.RemoveAll();
    m_interiorPool.RemoveAll();
    m_interiorGroupPool.RemoveAll();
    g_furnitureMan.Exit();
}

void InteriorManager_c::Freeze(bool8 freeze)
{
    m_freeze = freeze;
}

void InteriorManager_c::Activate(bool8 active)
{
    m_active = active;
}

void InteriorManager_c::ActivatePeds(bool8 active)
{
    m_activePeds = active;
}

bool8 InteriorManager_c::GetBoundingBox(CEntity *pEntity, CVector *pCorners)
{
    FurnitureEntity_c *pFurnEntity;
    InteriorGroup_c *pInteriorGroup = (InteriorGroup_c *)m_interiorGroupList.GetHead();

    while (pInteriorGroup)
    {
        for (int32 i = 0; i < 8; i++)
        {
            if (pInteriorGroup->m_pInteriors[i])
            {
                pFurnEntity = pInteriorGroup->m_pInteriors[i]->GetFurnitureEntity(pEntity);
                if (pFurnEntity)
                    return pInteriorGroup->m_pInteriors[i]->GetBoundingBox(pFurnEntity, pCorners);
            }
        }

        pInteriorGroup = (InteriorGroup_c *)m_interiorGroupList.GetNext(pInteriorGroup);
    }

    return false;
}

bool8 InteriorManager_c::AreAnimsLoaded(int32 groupType)
{
    int32 blockIndex;

    if (groupType == 0)
        blockIndex = CAnimManager::GetAnimationBlockIndex("int_house");
    else if (groupType == 1)
        blockIndex = CAnimManager::GetAnimationBlockIndex("int_shop");
    else if (groupType == 2)
        blockIndex = CAnimManager::GetAnimationBlockIndex("int_office");

    CAnimBlock *pAnimBlock = &CAnimManager::ms_aAnimBlocks[blockIndex];
    return pAnimBlock->m_loaded == true;
}

void InteriorManager_c::SetEntryExitPtr(CEntryExit *pEntryExit)
{
    int32 areaCode;

    if (pEntryExit->pLink)
        areaCode = pEntryExit->pLink->areacode;
    else
        areaCode = pEntryExit->areacode;

    if (areaCode == 0)
        return;

    if (!(pEntryExit->rect.top == m_entryExitRect.top && pEntryExit->rect.bottom == m_entryExitRect.bottom &&
          pEntryExit->rect.left == m_entryExitRect.left && pEntryExit->rect.right == m_entryExitRect.right))
    {
        m_numStealableObjects = 0;
        m_numStealInfosIds = 0;

        for (int32 i = 0; i < 16; i++)
            m_pedsAlive[i] = true;
    }

    m_pEntryExit = pEntryExit;
    m_entryExitRect = pEntryExit->rect;
}

InteriorGroup_c *InteriorManager_c::GetPedsInteriorGroup(CPed *pPed)
{
    InteriorGroup_c *pInteriorGroup = (InteriorGroup_c *)m_interiorGroupList.GetHead();

    while (pInteriorGroup)
    {
        for (int32 i = 0; i < pInteriorGroup->m_numPeds; i++)
        {
            if (pInteriorGroup->m_pPeds[i] == pPed)
                return pInteriorGroup;
        }

        pInteriorGroup = (InteriorGroup_c *)m_interiorGroupList.GetNext(pInteriorGroup);
    }

    return NULL;
}

bool8 InteriorManager_c::IsGroupActive(int32 groupId)
{
    InteriorGroup_c *pInteriorGroup = (InteriorGroup_c *)m_interiorGroupList.GetHead();

    while (pInteriorGroup)
    {
        if (pInteriorGroup->m_groupType == groupId)
            return true;

        pInteriorGroup = (InteriorGroup_c *)m_interiorGroupList.GetNext(pInteriorGroup);
    }

    return false;
}

bool8 InteriorManager_c::HasInteriorHadStealDataSetup(Interior_c *pInterior)
{
    for (int32 i = 0; i < m_numStealInfosIds; i++)
    {
        if (m_stealInfoSetupIds[i] == pInterior->m_id)
            return true;
    }

    return false;
}

void InteriorManager_c::SetStealableObjectStolen(CEntity *pEntity, bool8 isStolen)
{
    for (int32 i = 0; i < m_numStealableObjects; i++)
    {
        if (m_stealableInfos[i].pEntity == pEntity)
        {
            m_stealableInfos[i].isStolen = isStolen;
            return;
        }
    }
}

Interior_c *InteriorManager_c::GetVectorsInterior(CVector *pVector)
{
    InteriorGroup_c *pInteriorGroup = (InteriorGroup_c *)m_interiorGroupList.GetHead();

    while (pInteriorGroup)
    {
        for (int32 i = 0; i < 8; i++)
        {
            if (pInteriorGroup->m_pInteriors[i])
            {
                if (pInteriorGroup->m_pInteriors[i]->IsPtInside((RwV3d *)pVector, 0.0f, 0.0f, 0.0f))
                    return pInteriorGroup->m_pInteriors[i];
            }
        }

        pInteriorGroup = (InteriorGroup_c *)m_interiorGroupList.GetNext(pInteriorGroup);
    }

    return NULL;
}

Interior_c *InteriorManager_c::GetPedsInterior(CPed *pPed)
{
    InteriorGroup_c *pInteriorGroup = GetPedsInteriorGroup(pPed);

    if (pInteriorGroup)
    {
        for (int32 i = 0; i < 8; i++)
        {
            if (pInteriorGroup->m_pInteriors[i])
            {
                if (pInteriorGroup->m_pInteriors[i]->IsPtInside((RwV3d *)&pPed->GetPosition(), 0.0f, 0.0f, 0.0f))
                    return pInteriorGroup->m_pInteriors[i];
            }
        }
    }

    return NULL;
}

int32 InteriorManager_c::FindStealableObjectId(int32 interiorId, int32 modelIndex, CVector pos)
{
    for (int32 i = 0; i < m_numStealableObjects; i++)
    {
        if (m_stealableInfos[i].interiorId == interiorId && m_stealableInfos[i].modelIndex == modelIndex &&
            m_stealableInfos[i].pos.x == pos.x && m_stealableInfos[i].pos.y == pos.y &&
            m_stealableInfos[i].pos.z == pos.z)
        {
            return i;
        }
    }

    return -1;
}

int32 InteriorManager_c::FindStealableObjectId(CEntity *pEntity)
{
    for (int32 i = 0; i < m_numStealableObjects; i++)
    {
        if (m_stealableInfos[i].pEntity == pEntity)
            return i;
    }

    return -1;
}

Interior_c *InteriorManager_c::GetInteriorFromPool()
{
    return (Interior_c *)m_interiorPool.RemoveHead();
}

void InteriorManager_c::ReturnInteriorToPool(Interior_c *pInterior)
{
    m_interiorPool.AddItem(pInterior);
}

void InteriorManager_c::AddSameGroupEffectInfos(InteriorEffectInfo_t *pInteriorEffectInfo, int32 maxSize)
{
    uint32 modelIndex = pInteriorEffectInfo->pEntity->GetModelIndex();
    CBaseModelInfo *pBaseModel = CModelInfo::GetModelInfo(modelIndex);

    for (int32 j = 0; j < pBaseModel->GetNum2dEffects(); j++)
    {
        if (j == pInteriorEffectInfo->effectIds[0])
            continue;

        C2dEffect *pEffect = pBaseModel->Get2dEffect(j);

        if (pEffect->m_type != ET_INTERIOR)
            continue;

        if (pInteriorEffectInfo->pEffects[0]->attr.i.m_group != pEffect->attr.i.m_group)
            continue;

        if (pInteriorEffectInfo->numEffects < 8)
        {
            pInteriorEffectInfo->pEffects[pInteriorEffectInfo->numEffects] = pEffect;
            pInteriorEffectInfo->effectIds[pInteriorEffectInfo->numEffects] = j;
            pInteriorEffectInfo->numEffects++;
        }
    }
}
