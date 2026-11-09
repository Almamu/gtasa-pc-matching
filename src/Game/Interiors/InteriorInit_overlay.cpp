#include "InteriorManager.h"
#include "FurnitureManager.h"
#include "../Core/FileLoader.h"
#include "../Core/FileMgr.h"
#include "../ModelInfo/ModelInfo.h"
#include <stdio.h>
#include <string.h>
// the original's file works out Camera.h and handlingMgr.h's constants at startup (850480-850520, #383)
#include "../Vehicles/handlingMgr.h"

bool8 InteriorManager_c::Init()
{
    m_freeze = false;
    m_active = true;
    m_activePeds = true;

    for (int32 i = 0; i < 8; i++)
    {
        g_interiorMan.ReturnInteriorToPool(&m_interiors[i]);
    }

    for (int32 i = 0; i < 8; i++)
    {
        m_interiorGroups[i].m_id = i;
        m_interiorGroupPool.AddItem(&m_interiorGroups[i]);
    }

    g_furnitureMan.Init();

    m_pEntryExit = NULL;

    m_numStealInfosIds = 0;
    m_numStealableObjects = 0;

    for (int32 i = 0; i < 16; i++)
    {
        m_pedsAlive[i] = true;
    }

    m_timeLastPickupsGenerated = -180000;

    return true;
}

int32 FurnitureManager_c::Init()
{
    g_currSubGroupId = 0;
    g_currFurnitureId = 0;

    for (int32 i = 0; i < 512; i++)
    {
        m_furnitureEntityPool.AddItem(&m_furnitureEntities[i]);
    }

    for (int32 i = 0; i < 9; i++)
    {
        m_groups[i].Init();
    }

    LoadFurniture();

    return true;
}

void FurnitureManager_c::LoadFurniture()
{
    int32 fileId = CFileMgr::OpenFile("data\\furnitur.dat", "rb");

    char *pLine;
    int32 groupId = -1;
    int32 subGroupId = -1;

    while ((pLine = CFileLoader::LoadLine(fileId)) != NULL)
    {
        if (*pLine == '#' || *pLine == '\0')
            continue;

        char tag[32];
        sscanf(pLine, "%s", tag);

        if (strcmp(tag, "GROUP:") == 0)
        {
            char groupString[64];
            sscanf(pLine, "%s %s", tag, groupString);
            groupId = GetGroupId(groupString);
        }
        else if (strcmp(tag, "SUBGROUP:") == 0)
        {
            char subGroupString[64];
            int32 minW, maxW, minD, maxD, onWindow, isTall, isStealable;
            sscanf(pLine, "%s %s %d %d %d %d %d %d %d", tag, subGroupString, &minW, &minD, &maxW, &maxD, &onWindow,
                   &isTall, &isStealable);
            subGroupId = GetSubGroupId(subGroupString);
            m_groups[groupId].AddSubGroup(subGroupId, minW, minD, maxW, maxD, onWindow, isTall, isStealable);
        }
        else if (strcmp(tag, "ITEM:") == 0)
        {
            char filename[64];
            int32 id;
            int32 statusMin, statusMax, maxAngle;
            sscanf(pLine, "%s %s %d %d %d %d", tag, filename, &id, &statusMin, &statusMax, &maxAngle);

            int32 modelIndex;
            if (CModelInfo::GetModelInfo(filename, &modelIndex))
            {
                m_groups[groupId].AddFurniture(subGroupId, modelIndex, id, statusMin, statusMax, maxAngle);
            }
            else
            {
                char txt[128];
                sprintf(txt, "Cannot find model %s", filename);
            }
        }
    }

    CFileMgr::CloseFile(fileId);
}
