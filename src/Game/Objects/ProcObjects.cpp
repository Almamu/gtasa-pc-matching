#include <stdio.h>
#include "ProcObjects.h"
#include "Object.h"
#include "../Core/FileLoader.h"
#include "../Core/FileMgr.h"
#include "../Core/SurfaceTable.h"
#include "../Core/World.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84fd00-84fda0, #383)
#include "../Vehicles/handlingMgr.h"

// Partial: only what's read here
class CPlantLocTri
{
public:
    uint8 _pad0[0x46];
    uint8 m_nSurfaceType;
};

ProcObjectMan_c g_procObjMan;

ProcSurfaceInfo_c::ProcSurfaceInfo_c()
{
}

ProcSurfaceInfo_c::~ProcSurfaceInfo_c()
{
}

bool8 ProcSurfaceInfo_c::Init(char *surfaceName, char *objName, float spacing, float minDist, int32 minRot,
                              int32 maxRot, float minScale, float maxScale, float minScaleZ, float maxScaleZ,
                              float zOffMin, float zOffMax, bool8 alignObj, bool8 useGrid)
{
    m_surfaceId = g_surfaceInfos.GetSurfaceIdFromName(surfaceName);

    if (CModelInfo::GetModelInfo(objName, &m_modelIndex) == NULL)
        return false;

    if (minDist > 80.0f)
        minDist = 80.0f;

    m_spacing = spacing;
    m_density = 1.0f / (spacing * spacing);
    m_minDistSq = minDist * minDist;
    m_minRot = minRot / 180.0f * PI;
    m_maxRot = maxRot / 180.0f * PI;
    m_minScale = minScale;
    m_maxScale = maxScale;
    m_minScaleZ = minScaleZ;
    m_maxScaleZ = maxScaleZ;
    m_zOffMin = zOffMin;
    m_zOffMax = zOffMax;
    m_alignObj = alignObj;
    m_useGrid = useGrid;

    return true;
}

void ProcSurfaceInfo_c::Exit()
{
    EntityItem_c *pEntityItem = (EntityItem_c *)m_entityList.GetHead();

    while (pEntityItem)
    {
        EntityItem_c *pNextEntityItem = (EntityItem_c *)m_entityList.GetNext(pEntityItem);

        m_entityList.RemoveItem(pEntityItem);
        g_procObjMan.ReturnEntityToPool(pEntityItem);

        pEntityItem->pData->DeleteRwObject();
        CWorld::Remove(pEntityItem->pData);
        delete pEntityItem->pData;
        pEntityItem->pData = NULL;

        pEntityItem = pNextEntityItem;
    }
}

bool8 ProcSurfaceInfo_c::IsPtInTriangle2D(float x, float y, CVector v1, CVector v2, CVector v3, CVector normal,
                                          float *z)
{
    float dot1 = (v1.x - x) * (v2.y - v1.y) + (v1.y - y) * (v1.x - v2.x);
    float dot2 = (v2.x - x) * (v3.y - v2.y) + (v2.y - y) * (v2.x - v3.x);
    float dot3 = (v3.x - x) * (v1.y - v3.y) + (v3.y - y) * (v3.x - v1.x);

    if (dot1 <= 0.0f && dot2 <= 0.0f && dot3 <= 0.0f)
    {
        float d = -DotProduct(v1, normal);
        *z = (-normal.x * x - normal.y * y - d) / normal.z;
        return true;
    }

    return false;
}

ProcObjectMan_c::ProcObjectMan_c()
{
}

ProcObjectMan_c::~ProcObjectMan_c()
{
}

bool8 ProcObjectMan_c::Init()
{
    for (int32 i = 0; i < 512; i++)
        m_entityPool.AddItem(&m_entityItems[i]);

    m_numProcSurfaceInfos = 0;
    LoadDataFile();

    m_numAllocatedMatrices = 0;

    return true;
}

void ProcObjectMan_c::Exit()
{
    for (int32 i = 0; i < m_numProcSurfaceInfos; i++)
        m_procSurfaceInfos[i].Exit();

    m_entityPool.RemoveAll();
}

void ProcObjectMan_c::Update()
{
}

bool8 ProcObjectMan_c::ProcessTriangleAdded(CPlantLocTri *pLocTri)
{
    int32 numObjectsAdded = 0;

    for (int32 i = 0; i < m_numProcSurfaceInfos; i++)
    {
        if (m_procSurfaceInfos[i].m_surfaceId == pLocTri->m_nSurfaceType)
            numObjectsAdded += m_procSurfaceInfos[i].AddObjects(pLocTri);
    }

    return numObjectsAdded;
}

void ProcObjectMan_c::ProcessTriangleRemoved(CPlantLocTri *pLocTri)
{
    for (int32 i = 0; i < m_numProcSurfaceInfos; i++)
    {
        if (m_procSurfaceInfos[i].m_surfaceId == pLocTri->m_nSurfaceType)
        {
            EntityItem_c *pEntityItem = (EntityItem_c *)m_procSurfaceInfos[i].m_entityList.GetHead();

            while (pEntityItem)
            {
                EntityItem_c *pNextEntityItem = (EntityItem_c *)m_procSurfaceInfos[i].m_entityList.GetNext(pEntityItem);

                if (pEntityItem->pLocTri == pLocTri)
                {
                    if (pEntityItem->pData->GetType() == ENTITY_TYPE_OBJECT)
                        CObject::nNoTempObjects--;

                    m_procSurfaceInfos[i].m_entityList.RemoveItem(pEntityItem);
                    g_procObjMan.ReturnEntityToPool(pEntityItem);

                    pEntityItem->pData->DeleteRwObject();
                    CWorld::Remove(pEntityItem->pData);
                    delete pEntityItem->pData;
                    pEntityItem->pData = NULL;

                    if (pEntityItem->m_allocatedMatrix)
                    {
                        m_numAllocatedMatrices--;
                        pEntityItem->m_allocatedMatrix = false;
                    }
                }

                pEntityItem = pNextEntityItem;
            }
        }
    }
}

EntityItem_c *ProcObjectMan_c::GetEntityFromPool()
{
    return (EntityItem_c *)m_entityPool.RemoveHead();
}

void ProcObjectMan_c::ReturnEntityToPool(EntityItem_c *objItem)
{
    m_entityPool.AddItem(objItem);
}

void ProcObjectMan_c::LoadDataFile()
{
    int32 fileId = CFileMgr::OpenFile("data\\procobj.dat", "r");

    char *pLine;
    while ((pLine = CFileLoader::LoadLine(fileId)) != NULL)
    {
        if (*pLine == '#' || *pLine == '\0')
            continue;

        char surfaceName[64];
        char objName[64];
        float spacing, minDist;
        int32 minRot, maxRot;
        float minScale, maxScale;
        float minScaleZ, maxScaleZ;
        float zOffMin, zOffMax;
        int32 alignObj, useGrid;

        sscanf(pLine, "%s %s %f %f %d %d %f %f %f %f %f %f %d %d", surfaceName, objName, &spacing, &minDist, &minRot,
               &maxRot, &minScale, &maxScale, &minScaleZ, &maxScaleZ, &zOffMin, &zOffMax, &alignObj, &useGrid);

        m_procSurfaceInfos[m_numProcSurfaceInfos].Init(surfaceName, objName, spacing, minDist, minRot, maxRot, minScale,
                                                       maxScale, minScaleZ, maxScaleZ, zOffMin, zOffMax, alignObj,
                                                       useGrid);
        m_numProcSurfaceInfos++;
    }

    CFileMgr::CloseFile(fileId);
}
