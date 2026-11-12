#include "PC_PlantsMgr.h"
#include "PC_GrassRenderer.h"
#include "../Core/FileLoader.h"
#include "../Core/FileMgr.h"
#include "../Core/SurfaceTable.h"
#include "../Renderer/color.h"
#include "../VU/CustomGrassPipe/PlantSurfPropMgr.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// the original's file works out Camera.h's constants at startup (8509a0, #383)
#include "../Core/Camera.h"

CPlantSurfProp *CPlantSurfPropMgr::AllocSurfProperties(uint16 nSurfaceType, bool8 restartAlloc)
{
    if (restartAlloc)
    {
        m_countSurfPropsAllocated = 0;
        return NULL;
    }

    if (m_countSurfPropsAllocated >= PLANTSURFPROP_MAX_PROPS)
    {
        return NULL;
    }

    CPlantSurfProp *pSurfProp = &m_SurfPropTab[m_countSurfPropsAllocated];
    m_countSurfPropsAllocated++;

    m_SurfPropPtrTab[nSurfaceType] = pSurfProp;

    return pSurfProp;
}

// Android's is empty. PC's reads data\plants.dat: one surface's plant per line, as 18 fields
bool8 CPlantSurfPropMgr::LoadPlantsDat(const char *pFilename)
{
    CFileMgr::SetDir("DATA");
    int32 fd = CFileMgr::OpenFile(pFilename, "r");
    CFileMgr::SetDir("");

    int32 lineNum = 0;
    char *pLine;
    while ((pLine = CFileLoader::LoadLine(fd)) != NULL)
    {
        lineNum++;

        if (!strcmp(pLine, ";the end"))
            break;

        if (pLine[0] == ';')
            continue;

        uint32 field = 0;
        char delimiters[] = " \t";
        char *pToken = strtok(pLine, delimiters);
        CPlantSurfProp *pSurfProp = NULL;
        CPlantSurfPropPlantData *pPlantData = NULL;
        do
        {
            switch (field)
            {
            case 0:
            {
                uint16 nSurfaceType = g_surfaceInfos.GetSurfaceIdFromName(pToken);
                if (nSurfaceType == 0)
                {
                    char errorMsg[128];
                    sprintf(errorMsg, "Unknown surface name '%s' in 'Plants.dat' (line %d)! See Andrzej to fix this.", pToken, lineNum);
                    return false;
                }

                pSurfProp = GetSurfProperties(nSurfaceType);
                if (pSurfProp == NULL)
                {
                    pSurfProp = AllocSurfProperties(nSurfaceType, false);
                    if (pSurfProp == NULL)
                        return false;
                }
                break;
            }
            case 1:
            {
                uint16 nPlant = atoi(pToken);
                if (nPlant > 2)
                    nPlant = 0;
                pPlantData = &pSurfProp->m_PlantData[nPlant];
                break;
            }
            case 2:
                pSurfProp->m_nPlantSlotID = atoi(pToken);
                break;
            case 3:
                pPlantData->m_nModelID = atoi(pToken);
                break;
            case 4:
                pPlantData->m_nTextureID = atoi(pToken);
                break;
            case 5:
                pPlantData->m_rgbaColor.red = atoi(pToken);
                break;
            case 6:
                pPlantData->m_rgbaColor.green = atoi(pToken);
                break;
            case 7:
                pPlantData->m_rgbaColor.blue = atoi(pToken);
                break;
            case 8:
                pPlantData->m_nIntensity = atoi(pToken);
                break;
            case 9:
                pPlantData->m_nIntensityVar = atoi(pToken);
                break;
            case 10:
                pPlantData->m_rgbaColor.alpha = atoi(pToken);
                break;
            case 11:
                pPlantData->m_fScaleXY = atof(pToken);
                break;
            case 12:
                pPlantData->m_fScaleZ = atof(pToken);
                break;
            case 13:
                pPlantData->m_fScaleVarXY = atof(pToken);
                break;
            case 14:
                pPlantData->m_fScaleVarZ = atof(pToken);
                break;
            case 15:
                pPlantData->m_fWindBendScale = atof(pToken);
                break;
            case 16:
                pPlantData->m_fWindBendVar = atof(pToken);
                break;
            case 17:
                pPlantData->m_fDensity = atof(pToken);
                break;
            }

            pToken = strtok(NULL, delimiters);
            field++;
        } while (pToken);

        if (field < 18)
            return false;
    }

    CFileMgr::CloseFile(fd);
    return true;
}

bool CGrassRenderer::Initialise()
{
    return true;
}

bool8 CPlantSurfPropMgr::Initialise()
{
    AllocSurfProperties(0, true);

    for (int32 i = 0; i < PLANTSURFPROP_NUM_SURFACE_TYPES; i++)
        m_SurfPropPtrTab[i] = NULL;

    for (int32 i = 0; i < PLANTSURFPROP_MAX_PROPS; i++)
    {
        CPlantSurfProp *pSurfProp = &m_SurfPropTab[i];

        pSurfProp->m_nPlantSlotID = 0;

        for (int32 n = 0; n < 3; n++)
        {
            pSurfProp->m_PlantData[n].m_nModelID = 0xFFFF;

            pSurfProp->m_PlantData[n].m_nTextureID = 0;
            pSurfProp->m_PlantData[n].m_rgbaColor = CRGBA(255, 255, 255, 255);

            pSurfProp->m_PlantData[n].m_nIntensity = 255;
            pSurfProp->m_PlantData[n].m_nIntensityVar = 0;

            pSurfProp->m_PlantData[n].m_fScaleXY = 1.0f;
            pSurfProp->m_PlantData[n].m_fScaleZ = 1.0f;

            pSurfProp->m_PlantData[n].m_fScaleVarXY = 0.0f;
            pSurfProp->m_PlantData[n].m_fScaleVarZ = 0.0f;
            pSurfProp->m_PlantData[n].m_fWindBendScale = 0.0f;
            pSurfProp->m_PlantData[n].m_fWindBendVar = 0.0f;
            pSurfProp->m_PlantData[n].m_fDensity = 0.0f;
        }
    }

    // PC loads the plants here, where Android's Initialise ends with the defaults
    return LoadPlantsDat("PLANTS.DAT") != false;
}

bool8 CPlantMgr::ReloadConfig()
{
    // PC stops if the surface properties don't load
    if (!CPlantSurfPropMgr::Initialise())
        return false;

    for (int32 i = 0; i < 4; i++)
        m_CloseLocTriListHead[i] = NULL;

    m_UnusedLocTriListHead = &m_LocTrisTab[0];

    for (int32 i = 0; i < 256; i++)
    {
        CPlantLocTri *pLocTri = &m_LocTrisTab[i];

        // Android zeroes each coordinate; PC copies a zero vector, which cl builds once on the stack
        pLocTri->m_V1 = CVector(0.0f, 0.0f, 0.0f);
        pLocTri->m_V2 = CVector(0.0f, 0.0f, 0.0f);
        pLocTri->m_V3 = CVector(0.0f, 0.0f, 0.0f);
        pLocTri->m_Center = CVector(0.0f, 0.0f, 0.0f);

        pLocTri->m_nSurfaceType = 0;
        for (int32 n = 0; n < 3; n++)
            pLocTri->m_nMaxNumPlants[n] = 0;

        // The links are set through the array with an if each, where Android has ternaries through pLocTri: the
        // original stores the next link at [i * 54h + m_LocTrisTab + 4Ch] where pLocTri's fields above go through its
        // register, and the i == 0 arm stores straight to m_LocTrisTab[0].m_pPrevTri, which only a store of its own
        // in that arm, written through the array, gives (cl folds the index there)
        if (i == 0)
            m_LocTrisTab[i].m_pPrevTri = NULL;
        else
            m_LocTrisTab[i].m_pPrevTri = &m_LocTrisTab[i - 1];

        if (i == 255)
            m_LocTrisTab[i].m_pNextTri = NULL;
        else
            m_LocTrisTab[i].m_pNextTri = &m_LocTrisTab[i + 1];
    }

    m_CloseColEntListHead = NULL;
    m_UnusedColEntListHead = &m_ColEntCacheTab[0];

    for (int32 i = 0; i < 40; i++)
    {
        CPlantColEntEntry *pEntry = &m_ColEntCacheTab[i];

        pEntry->m_pEntity = NULL;
        pEntry->m_LocTriArray = NULL;
        pEntry->m_nNumTris = 0;

        // the links through the array with an if each, as above: the i == 0 arm stores straight to m_ColEntCacheTab[0]
        if (i == 0)
            m_ColEntCacheTab[i].m_pPrevEntry = NULL;
        else
            m_ColEntCacheTab[i].m_pPrevEntry = &m_ColEntCacheTab[i - 1];

        if (i == 39)
            m_ColEntCacheTab[i].m_pNextEntry = NULL;
        else
            m_ColEntCacheTab[i].m_pNextEntry = &m_ColEntCacheTab[i + 1];
    }

    return true;
}
