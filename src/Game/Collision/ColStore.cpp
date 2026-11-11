#include <new>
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
#ifdef NONMATCHING
// only the CColTrianglePlane::Set draft needs these
#include "ColTriangle.h"
#include "../Maths/Maths.h"
#endif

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

// Equivalent: the crack moved it, and only the forms it reassembled differ
int32 CColStore::AddColSlot(const char *pName)
{
    ColDef *pColDef = ms_pColPool->New();

    pColDef->loaded = false;
    pColDef->required = false;
    pColDef->inMemoryAlways = false;
    pColDef->interior = false;
    pColDef->bb.Init();
    pColDef->firstModel = 32767;
    pColDef->lastModel = -32768;
    pColDef->refCount = 0;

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

// Equivalent: 4 bytes: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
void CColStore::RemoveColSlot(int32 index)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    if (pColDef->loaded)
        RemoveCol(index);

    ms_pQuadTree->DeleteItem(ms_pColPool->GetSlot(index));
    ms_pColPool->Delete(ms_pColPool->GetSlot(index));
}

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

// Equivalent: 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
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

// Equivalent: 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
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

// Equivalent: 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
void CColStore::AddRef(int32 index)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    pColDef->refCount++;
}

// Equivalent: 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
void CColStore::RemoveRef(int32 index)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    pColDef->refCount--;
}

#ifdef NONMATCHING
// 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
CRect &CColStore::GetBoundingBox(int32 index)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);
    return pColDef->bb;
}
#endif

// Equivalent: 1 byte: GetSlot gives cmp byte ptr [index + flags], where the original has [flags + index], a single byte of the SIB.
void CColStore::IncludeModelIndex(int32 index, int32 modelIndex)
{
    ColDef *pColDef = ms_pColPool->GetSlot(index);

    if (modelIndex < pColDef->firstModel)
        pColDef->firstModel = modelIndex;
    if (modelIndex > pColDef->lastModel)
        pColDef->lastModel = modelIndex;
}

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

void SetIfCollisionIsRequiredReducedBB(const CVector2D &posn, void *data)
{
    ColDef *pColDef = (ColDef *)data;

    if (pColDef->bb.DoesIntersect(posn, -80.0f))
    {
        if (entityAreaCode != 0 && pColDef->interior || entityAreaCode == 0 && !pColDef->interior)
            pColDef->required = true;
    }
}

// the crack moved it: the original reaches the CVector2D at esp + 0 with no displacement, cl with a zero one, so it's
// recorded as equivalent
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

void CColStore::LoadCollision(CVector posn, bool bLoadScene)
{
    if (CStreaming::IsStreamingDisabled())
        return;

    CEntity *pPlayer = FindPlayerPed(-1);
    if (pPlayer && !bLoadScene)
    {
        CVehicle *pVehicle = FindPlayerVehicle(-1, false);
        if (pVehicle)
        {
            CVector vel = pVehicle->GetMoveSpeed();
            posn.x += vel.x * 20.0f;
            posn.y += vel.y * 20.0f;
        }
    }

    SetCollisionRequired(posn, -1);

    if (gCheckCollisionPosn)
        SetCollisionRequired(gCollisionPosn, CGame::currArea);

    cleanup_entity_struct *pMissionEntities = CTheScripts::MissionCleanUp.GetMissionEntities();

    for (int32 j = 0; j < 75; j++)
    {
        CPhysical *pEntity = NULL;

        if (pMissionEntities[j].Type == CLEANUP_CAR)
        {
            pEntity = CPools::GetVehiclePool().GetAt(pMissionEntities[j].Id);
            if (pEntity && pEntity->GetStatus() == STATUS_WRECKED)
                continue;
        }
        else if (pMissionEntities[j].Type == CLEANUP_CHAR)
        {
            CPed *pPed = CPools::GetPedPool().GetAt(pMissionEntities[j].Id);
            if (pPed && (pPed->GetPedState() == PED_DIE || pPed->GetPedState() == PED_DEAD))
                continue;
            pEntity = pPed;
        }
        else
            continue;

        if (pEntity && !pEntity->m_nPhysicalFlags.bCoorsFrozenByScript && !pEntity->m_nPhysicalFlags.bDontLoadCollision)
        {
            entityAreaCode = pEntity->GetAreaCode();
            ms_pQuadTree->ForAllMatching(CVector2D(pEntity->GetPosition()), SetIfCollisionIsRequiredReducedBB);
        }
    }

    for (int32 i = 1; i < 255; i++)
    {
        if (IsValidSlot(i))
        {
            ColDef *pColDef = ms_pColPool->GetSlot(i);
            if (pColDef->required || pColDef->inMemoryAlways || pColDef->refCount > 0)
            {
                if (!pColDef->loaded)
                    CStreaming::RequestCollisionModels(i, STREAMING_KEEP_IN_MEMORY | STREAMING_PRIORITY_REQUEST);
                pColDef->required = false;
            }
            else if (pColDef->loaded)
            {
                CStreaming::RemoveCollisionModels(i);
            }
        }
    }

    if (!bLoadScene)
        gCheckCollisionPosn = false;
}

// with no player the area is the current one, where Android only tests the player's
void CColStore::EnsureCollisionIsInMemory(const CVector &posn)
{
    if (CStreaming::IsStreamingDisabled())
        return;

    int32 entityAreaCode;
    if (FindPlayerPed(-1))
        entityAreaCode = FindPlayerPed(-1)->GetAreaCode();
    else
        entityAreaCode = CGame::currArea;
    if (entityAreaCode != CGame::currArea)
        return;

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
                while (i < 255)
                {
                    pColDef = ms_pColPool->GetSlot(i++);
                    if (pColDef)
                        pColDef->required = false;
                }
                return false;
            }
        }
    }

    return true;
}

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

// requested with no flags, where Android asks for a priority request
void CColStore::LoadAllCollision()
{
    for (int32 i = 1; i < 255; i++)
    {
        if (IsValidSlot(i))
        {
            CStreaming::RequestCollisionModels(i, 0);
            CStreaming::LoadAllRequestedModels(false);
            CStreaming::RemoveCollisionModels(i);
        }
    }
}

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

// CColTrianglePlane, Android's ColTriangle.cpp: this binary has it here, after ColStore.cpp's inline copies
#ifdef NONMATCHING
// 37 bytes differ, all in when the two pushes for CrossProduct come: the original pushes &(vec2 - vec1) and &(vec3 - vec1)
// before working out (vec3 - vec1).z, and this pushes them after. With Android's DecompressTranslationVector for the
// vertices it's 96 bytes, as the loads are scheduled differently from the first vertex on; building each vertex with
// CVector's constructor gets them. Named temporaries for the two differences, in either order, and the order of the
// declarations don't help.
void CColTrianglePlane::Set(const CollisionVector *aVectors, CColTriangle &tri)
{
    CVector normal;
    float normalOffset;

    CVector vec1(aVectors[tri.m_nIndex1].x / 128.0f, aVectors[tri.m_nIndex1].y / 128.0f, aVectors[tri.m_nIndex1].z / 128.0f);
    CVector vec2(aVectors[tri.m_nIndex2].x / 128.0f, aVectors[tri.m_nIndex2].y / 128.0f, aVectors[tri.m_nIndex2].z / 128.0f);
    CVector vec3(aVectors[tri.m_nIndex3].x / 128.0f, aVectors[tri.m_nIndex3].y / 128.0f, aVectors[tri.m_nIndex3].z / 128.0f);

    normal = CrossProduct(vec3 - vec1, vec2 - vec1);
    normal.Normalise();

    // compressed, and the plane's offset worked out from the compressed normal, not from normal itself
    m_compressedNormal.x = CompressNormalFloat(normal.x);
    m_compressedNormal.y = CompressNormalFloat(normal.y);
    m_compressedNormal.z = CompressNormalFloat(normal.z);
    GetNormal(normal);
    normalOffset = DotProduct(vec1, normal);
    m_compressedNormalOffset = normalOffset * 128.0f;

    if (ABS(normal.x) > ABS(normal.y) && ABS(normal.x) > ABS(normal.z))
    {
        if (normal.x > 0.0f)
            m_nPrincipalAxis = PRINCIPAL_AXIS_POS_X;
        else
            m_nPrincipalAxis = PRINCIPAL_AXIS_NEG_X;
    }
    else if (ABS(normal.y) > ABS(normal.z))
    {
        if (normal.y > 0.0f)
            m_nPrincipalAxis = PRINCIPAL_AXIS_POS_Y;
        else
            m_nPrincipalAxis = PRINCIPAL_AXIS_NEG_Y;
    }
    else
    {
        if (normal.z > 0.0f)
            m_nPrincipalAxis = PRINCIPAL_AXIS_POS_Z;
        else
            m_nPrincipalAxis = PRINCIPAL_AXIS_NEG_Z;
    }
}
#endif
