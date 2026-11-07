#include "ColStore.h"
#include "ColAccel.h"
#include "ColModel.h"
#include "../Control/script.h"
#include "../Core/Camera.h"
#include "../Core/Entity.h"
#include "../Core/FileLoader.h"
#include "../Core/Game.h"
#include "../Core/Pools.h"
#include "../Core/QuadTree.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../FrontEnd/Frontend.h"
#include "../Maths/Vector2D.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/copped.h"
#include "../Renderer/Streaming.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"

#include <string.h>

#define strcasecmp _stricmp
#define strncasecmp _strnicmp

CPool<ColDef, ColDef> *CColStore::ms_pColPool;
bool CColStore::m_onlyBB;
CQuadTreeNode *CColStore::ms_pQuadTree;

bool displayCollisionInMemory;
static CVector gCollisionPosn;
static bool gCheckCollisionPosn;
static int32 entityAreaCode;

void CColStore::Initialise()
{
    CRect worldBB(-3000.0f, -3000.0f, 3000.0f, 3000.0f);

    gCheckCollisionPosn = false;
    if (ms_pColPool == NULL)
        ms_pColPool = new CPool<ColDef, ColDef>(255, "CollisionFiles");

    AddColSlot("generic");

    ms_pQuadTree = new CQuadTreeNode(worldBB, 3);
}

#ifdef NONMATCHING
// 0xa3 bytes against 0xb0, the loop over the slots differs
void CColStore::Shutdown()
{
    for (int32 i = 0; i < 255; i++)
    {
        if (IsValidSlot(i))
            RemoveColSlot(i);
    }

    delete ms_pColPool;
    ms_pColPool = NULL;

    delete ms_pQuadTree;
    ms_pQuadTree = NULL;
}
#endif

#ifdef NONMATCHING
// the original inlines CPool::New differently, 0x217 bytes against 0x1f0
int32 CColStore::AddColSlot(const char *pName)
{
    ColDef *pColDef = ms_pColPool->New();

    pColDef->loaded = false;
    pColDef->required = false;
    pColDef->inMemoryAlways = false;
    pColDef->interior = false;
    pColDef->firstModel = 32767;
    pColDef->lastModel = -32768;
    pColDef->refCount = 0;
    pColDef->bb = CRect();

    if (!strcasecmp(pName, "procobj") || !strcasecmp(pName, "proc_int") || !strcasecmp(pName, "proc_int2"))
        pColDef->inMemoryAlways = true;

    if (!strncasecmp(pName, "int_la", 6) || !strncasecmp(pName, "int_sf", 6) || !strncasecmp(pName, "int_veg", 7) ||
        !strncasecmp(pName, "int_cont", 8) || !strncasecmp(pName, "gen_int1", 8) ||
        !strncasecmp(pName, "gen_int2", 8) || !strncasecmp(pName, "gen_int3", 8) ||
        !strncasecmp(pName, "gen_int4", 8) || !strncasecmp(pName, "gen_int5", 8) ||
        !strncasecmp(pName, "gen_intb", 8) || !strncasecmp(pName, "savehous", 8) || !strcasecmp(pName, "props") ||
        !strcasecmp(pName, "props2") || !strncasecmp(pName, "levelmap", 8) || !strncasecmp(pName, "stadint", 7))
        pColDef->interior = true;

    return ms_pColPool->GetJustIndex(pColDef);
}
#endif

#ifdef NONMATCHING
// 4 bytes: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
void CColStore::RemoveColSlot(int32 index)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    if (pColDef->loaded)
        RemoveCol(index);

    ms_pQuadTree->DeleteItem(ms_pColPool->GetSlot(index));
    ms_pColPool->Delete(ms_pColPool->GetSlot(index));
}
#endif

int32 CColStore::FindColSlot(const char *pName)
{
    return -1;
}

void CColStore::LoadCol(int32 index, const char *pFilename)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    CFileLoader::LoadCollisionFile(pFilename, index);
    pColDef->loaded = true;
}

#ifdef NONMATCHING
// 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
bool CColStore::LoadCol(int32 index, uint8 *pBuffer, int32 size)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    {
        bool rt;

        if (pColDef->firstModel > pColDef->lastModel)
            rt = CFileLoader::LoadCollisionFileFirstTime(pBuffer, size, index);
        else
            rt = CFileLoader::LoadCollisionFile(pBuffer, size, index);

        if (rt)
        {
            pColDef->loaded = true;
            return true;
        }
    }

    return false;
}
#endif

#ifdef NONMATCHING
// 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
void CColStore::RemoveCol(int32 index)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    pColDef->loaded = false;

    for (int32 i = pColDef->firstModel; i <= pColDef->lastModel; i++)
    {
        CBaseModelInfo *pModelInfo = CModelInfo::GetModelInfo(i);
        if (pModelInfo)
        {
            if (pModelInfo->HasColModel() && pModelInfo->DoesItOwnTheColModel())
            {
                CColModel &pColModel = pModelInfo->GetColModel();
                if (pColModel.m_level == index)
                    pColModel.RemoveCollisionVolumes();
            }
        }
    }
}
#endif

#ifdef NONMATCHING
// 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
void CColStore::AddRef(int32 index)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    pColDef->refCount++;
}
#endif

#ifdef NONMATCHING
// 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
void CColStore::RemoveRef(int32 index)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    pColDef->refCount--;
}
#endif

#ifdef NONMATCHING
// 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
CRect &CColStore::GetBoundingBox(int32 index)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);
    return pColDef->bb;
}
#endif

#ifdef NONMATCHING
// 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
void CColStore::IncludeModelIndex(int32 index, int32 modelIndex)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    if (modelIndex < pColDef->firstModel)
        pColDef->firstModel = modelIndex;
    if (modelIndex > pColDef->lastModel)
        pColDef->lastModel = modelIndex;
}
#endif

void CColStore::AddCollisionNeededAtPosn(const CVector &posn)
{
    gCheckCollisionPosn = true;
    gCollisionPosn = posn;
}

void SetIfCollisionIsRequired(const CVector2D &posn, void *data)
{
    ColDef *pColDef = (ColDef *)data;

    if ((entityAreaCode != 0 || !pColDef->interior) && pColDef->bb.IsInside(posn))
        pColDef->required = true;
}

void SetIfInteriorCollisionIsRequired(const CVector2D &posn, void *data)
{
    ColDef *pColDef = (ColDef *)data;

    if (pColDef->interior && pColDef->bb.IsInside(posn))
        pColDef->required = true;
}

#ifdef NONMATCHING
// the two early returns come out in the other order
void SetIfCollisionIsRequiredReducedBB(const CVector2D &posn, void *data)
{
    ColDef *pColDef = (ColDef *)data;

    if (pColDef->bb.DoesIntersect(posn, -80.0f))
    {
        if (entityAreaCode != 0)
        {
            if (!pColDef->interior)
                return;
        }
        else if (pColDef->interior)
        {
            return;
        }

        pColDef->required = true;
    }
}
#endif

#ifdef NONMATCHING
// 28 bytes differ, not gone through
void CColStore::SetCollisionRequired(const CVector &posn, int32 areaCode)
{
    if (areaCode == -1)
    {
        CPlayerPed *pPlayer = FindPlayerPed(-1);
        if (pPlayer)
            areaCode = pPlayer->GetAreaCode();
        else
            areaCode = CGame::currArea;
    }

    entityAreaCode = areaCode;

    if (areaCode == CGame::currArea)
        ms_pQuadTree->ForAllMatching(CVector2D(posn), SetIfCollisionIsRequired);
    else
        ms_pQuadTree->ForAllMatching(CVector2D(posn), SetIfCollisionIsRequiredReducedBB);
}
#endif

// LoadCollision is still in asm: it needs CMissionCleanup, which isn't declared yet

#ifdef NONMATCHING
// the original has a static or a member where this has the local entityAreaCode, not gone through
void CColStore::EnsureCollisionIsInMemory(const CVector &posn)
{
    if (CStreaming::IsStreamingDisabled())
        return;

    int32 entityAreaCode;
    CEntity *pPlayer = FindPlayerPed(-1);
    if (pPlayer)
    {
        entityAreaCode = FindPlayerPed(-1)->GetAreaCode();
        if (entityAreaCode != CGame::currArea)
            return;
    }

    SetCollisionRequired(posn, -1);

    for (int32 i = 1; i < 255; i++)
    {
        ColDef *pColDef = ms_pColPool->GetSlot(i);

        if (pColDef && pColDef->required)
        {
            if (pColDef->bb.DoesIntersect(CVector2D(posn), -110.0f) && !CStreaming::HasModelLoaded(i + RESOURCE_ID_COL))
            {
                CStreaming::RequestCollisionModels(i, STREAMING_KEEP_IN_MEMORY | STREAMING_PRIORITY_REQUEST);
                if (TheCamera.GetScreenFadeStatus() == 0)
                    FrontEndMenuManager.MessageScreen((char *)"LOADCOL", false, false);
                CTimer::Suspend();
                CStreaming::LoadAllRequestedModels(true);
                CTimer::Resume();
            }
            pColDef->required = false;
        }
    }
}
#endif

void CColStore::RequestCollision(const CVector &posn, int32 areaCode)
{
    SetCollisionRequired(posn, areaCode);

    for (int32 i = 1; i < 255; i++)
    {
        ColDef *pColDef = ms_pColPool->GetSlot(i);

        if (pColDef && pColDef->required)
        {
            if (pColDef->bb.DoesIntersect(CVector2D(posn), -110.0f))
                CStreaming::RequestCollisionModels(i, STREAMING_KEEP_IN_MEMORY | STREAMING_PRIORITY_REQUEST);
            pColDef->required = false;
        }
    }
}

#ifdef NONMATCHING
// the loop keeps a pool check where this folds it
bool CColStore::HasCollisionLoaded(const CVector &posn, int32 areaCode)
{
    SetCollisionRequired(posn, areaCode);

    for (int32 i = 1; i < 255; i++)
    {
        ColDef *pColDef = ms_pColPool->GetSlot(i);

        if (pColDef && pColDef->required)
        {
            pColDef->required = false;
            if (pColDef->bb.DoesIntersect(CVector2D(posn), -110.0f) && !pColDef->loaded)
            {
                for (; i < 255; i++)
                {
                    pColDef = ms_pColPool->GetSlot(i);
                    if (pColDef)
                        pColDef->required = false;
                }
                return false;
            }
        }
    }

    return true;
}
#endif

void CColStore::RemoveAllCollision()
{
    for (int32 i = 1; i < 255; i++)
    {
        if (IsValidSlot(i))
        {
            if (!(CStreaming::GetCollisionFlags(i) & (STREAMING_GAME_REQUIRED | STREAMING_MISSION_REQUIRED)))
                CStreaming::RemoveCollisionModels(i);
        }
    }
}

void CColStore::LoadAllBoundingBoxes()
{
    if (CColAccel::isCacheLoading())
        CColAccel::cacheLoadCol();
    else
        LoadAllCollision();
}

#ifdef NONMATCHING
// 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
void CColStore::LoadAllCollision()
{
    for (int32 i = 1; i < 255; i++)
    {
        if (IsValidSlot(i))
        {
            CStreaming::RequestCollisionModels(i, STREAMING_PRIORITY_REQUEST);
            CStreaming::LoadAllRequestedModels(false);
            CStreaming::RemoveCollisionModels(i);
        }
    }
}
#endif

void CColStore::BoundingBoxesPostProcess()
{
    for (int32 i = 1; i < 255; i++)
    {
        if (IsValidSlot(i))
        {
            ColDef *pColDef = ms_pColPool->GetSlot(i);

            if (CColAccel::isCacheLoading())
            {
                CColAccel::getColDef(*pColDef);
            }
            else
            {
                pColDef->bb.Grow(120.0f, 120.0f);
                CColAccel::addColDef(*pColDef);
            }

            ms_pQuadTree->AddItem(pColDef, pColDef->bb);
        }
    }
}
