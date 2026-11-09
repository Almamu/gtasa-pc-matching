#include "Game.h"
#include "Camera.h"
#include "General.h"
#include "SurfaceTable.h"
#include "TimeCycle.h"
#include "Timer.h"
#include "../Audio/AudioEngine.h"
#include "../Collision/TempColModels.h"
#include "../Control/record.h"
#include "../FrontEnd/Frontend.h"
#include "../FrontEnd/hud.h"
#include "../Objects/BreakObject.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PedType.h"
#include "../Peds/PopCycle.h"
#include "../Pipes/CarFXRenderer.h"
#include "../Pipes/CustomBuildingRenderer.h"
#include "../Pipes/PC_GrassRenderer.h"
#include "../Ragdoll/BoneNode.h"
#include "../Ragdoll/IKChain.h"
#include "../Renderer/font.h"
#include "../Renderer/PlayerSkin.h"
#include "../Renderer/PostEffects.h"
#include "../RwStuff/lights.h"
#include "../RwStuff/setup.h"
#include "../RwStuff/TxdStore.h"
#include "../RwStuff/VisibilityPlugins.h"
#include "../skeleton/skeleton.h"
#include "../Text/text.h"
#include "../Vehicles/handlingMgr.h"
#include "../Vehicles/VehicleAnimGroupData.h"
#include "inifile.h"
#include "ModelIndices.h"
#include "Pad.h"
#include "Placeable.h"
#include "Pools.h"
#include "QuadTree.h"
#include "references.h"
#include "Debug.h"
#include "World.h"
#include "player.h"
#include "FileLoader.h"
#include "Stats.h"
#include "Clock.h"
#include "ropes.h"
#include "zones.h"
#include "user.h"
#include "Renderer.h"
#include "../Animation/AnimManager.h"
#include "../Animation/CutsceneMgr.h"
#include "../Audio/audiozones.h"
#include "../Clothes/clothes.h"
#include "../Collision/Collision.h"
#include "../Control/bridge.h"
#include "../Control/carctrl.h"
#include "../Control/cheat.h"
#include "../Control/conversations.h"
#include "../Control/darkel.h"
#include "../Control/entryexits.h"
#include "../Control/gamelogic.h"
#include "../Control/gangwars.h"
#include "../Control/garages.h"
#include "../Control/pathfind.h"
#include "../Control/pickups.h"
#include "../Control/restart.h"
#include "../Control/roadblocks.h"
#include "../Control/script.h"
#include "../Control/setpieces.h"
#include "../Control/shopping.h"
#include "../Control/stuntjump.h"
#include "../Control/tag.h"
#include "../Effects/fx.h"
#include "../Event/Events.h"
#include "../FrontEnd/Radar.h"
#include "../Interiors/InteriorManager.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/ProcObjects.h"
#include "../Peds/Gangs.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/population.h"
#include "../Pipes/PC_PlantsMgr.h"
#include "../Renderer/birds.h"
#include "../Renderer/clouds.h"
#include "../Renderer/Coronas.h"
#include "../Renderer/credits.h"
#include "../Renderer/CustomCarPlateMgr.h"
#include "../Renderer/CustomRoadsignMgr.h"
#include "../Renderer/Draw.h"
#include "../Renderer/fluff.h"
#include "../Renderer/glass.h"
#include "../Renderer/gridref.h"
#include "../Renderer/occlusion.h"
#include "../Renderer/RealTimeShadow.h"
#include "../Renderer/Shadows.h"
#include "../Renderer/skidmarks.h"
#include "../Renderer/specialfx.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/watercannon.h"
#include "../Renderer/weather.h"
#include "../Renderer/zonecull.h"
#include "../Task/TaskAttack.h"
#include "../Text/messages.h"
#include "../Vehicles/cargen.h"
#include "../Vehicles/cranes.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/WaterCreatures.h"
#include "../Vehicles/WaterLevel.h"
#include "../Weapons/Weapon.h"
#include "../Weapons/WeaponInfo.h"
#include "../Audio/PC/GameAudioEvents.h"
#include "../Weapons/WeaponEffects.h"
#include "../Maths/Maths.h"
#include "FileMgr.h"
#include "../Renderer/sprite2d.h"
#include "../Peds/PlayerPed.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// PC names the distances CCamera::Init (still asm) sets Cams[0]'s ground zooms from, where Android has literals: it reads
// the first (1.85f, m_fMinRealGroundDist) and works m_fTargetCloseInDist out from it. Two more distances measured from it
// are worked out at startup (850440, 850460) and never read. The names are unknown, so they keep their addresses.
static const float unk_86a468 = 1.85f;
static const float unk_86ab80 = 3.35f;
static const float unk_86ab84 = 5.85f;
static const float unk_bd0130 = unk_86ab80 - unk_86a468;
static const float unk_bd0134 = unk_86ab84 - unk_86a468;

// defined in Main.cpp
extern char version_name[64];
void LoadingScreen(const char *pMsg, const char *pMsg2, const char *pSplashName);
void CameraDestroy(RwCamera *camera);
int RsRwInitialize(void *param);
void dummy_730AC0(int);  // no references say what it is
// CAnimManager's ms_numAnimBlocks and ms_numAnimAssocDefinitions: these are their labels, and try-func.py checks a reference to
// another file by name
extern int32 ifpFilesAllocated;
extern int32 animationStyleCount;

class CDecisionMakerTypes
{
public:
    void LoadEventIndices(int *pMap, const char *pName);
};

class CDecisionMakerTypesFileLoader
{
public:
    static void LoadDefaultDecisionMaker();
};

void ValidateVersion()
{
    char buffer[128];
    int32 id = CFileMgr::OpenFile("models\\coll\\peds.col", "rb");
    int32 i = 0;

    if (id != -1)
    {
        CFileMgr::Seek(id, 100, 0);

        while (i < 128)
        {
            CFileMgr::Read(id, &buffer[i], 1);
            buffer[i] -= 23;
            if (buffer[i] == 0)
                break;
            i++;
            CFileMgr::Seek(id, 99, 1);
        }

        if (strncmp(buffer, "grandtheftauto3", 15) == 0)
        {
            strncpy(version_name, &buffer[15], 64);
            CFileMgr::CloseFile(id);
            return;
        }
    }

    LoadingScreen("Invalid version", NULL, NULL);
    while (true)
        ;
}

bool CGame::InitialiseEssentialsAfterRW()
{
    TheText.Load(false);

    if (!CCarFXRenderer::Initialise())
        return false;
    if (!CGrassRenderer::Initialise())
        return false;
    if (!CCustomBuildingRenderer::Initialise())
        return false;

    CTimer::Initialise();
    return true;
}

bool CGame::Init3(const char *pDatFile)
{
    LoadingScreen("Loading the Game", "Load scene", NULL);

    CPad::GetPad(0)->Clear(true, true);
    CPad::GetPad(1)->Clear(true, true);

    dummy_730AC0(1);

    LoadingScreen("Loading the Game", "Procedural Interiors", NULL);
    g_interiorMan.Init();

    g_procObjMan.Init();

    g_waterCreatureMan.Init();

    g_realTimeShadowMan.Init();

    return true;
}

RwCamera *CameraCreate(RwInt32 width, RwInt32 height, RwBool zBuffer)
{
    RwCamera *camera;
    RwRect rect;

    camera = RwCameraCreate();
    if (camera)
    {
        RwCameraSetFrame(camera, RwFrameCreate());
        RwCameraSetRaster(camera, RwRasterCreate(width, height, 0, rwRASTERTYPECAMERA));
        if (zBuffer)
            RwCameraSetZRaster(camera, RwRasterCreate(width, height, 0, rwRASTERTYPEZBUFFER));

        if (RwCameraGetFrame(camera) && RwCameraGetRaster(camera) && RwCameraGetRaster(camera)->parent &&
            (!zBuffer || (RwCameraGetZRaster(camera) && RwCameraGetZRaster(camera)->parent)))
        {
            return camera;
        }
    }
    CameraDestroy(camera);
    return NULL;
}

RpWorld *LightsCreate(RpWorld *world)
{
    RwFrame *frame;
    Int16 ExtraDirNum;

    if (world)
    {
        RwRGBAReal color;
        RwV3d axis;

        pAmbient = RpLightCreate(rpLIGHTAMBIENT);
        RpLightSetFlags(pAmbient, rpLIGHTLIGHTATOMICS);
        color.red = 0.25f;
        color.green = 0.25f;
        color.blue = 0.2f;
        RpLightSetColor(pAmbient, &color);

        pDirect = RpLightCreate(rpLIGHTDIRECTIONAL);
        RpLightSetFlags(pDirect, rpLIGHTLIGHTATOMICS);
        color.red = 1.0f;
        color.green = 0.85f;
        color.blue = 0.45f;
        RpLightSetColor(pDirect, &color);
        RpLightSetRadius(pDirect, 2.0f);
        frame = RwFrameCreate();
        RpLightSetFrame(pDirect, frame);
        axis.x = 1.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
        RwFrameRotate(frame, &axis, 160.0f, rwCOMBINEPRECONCAT);

        RpWorldAddLight(world, pAmbient);
        RpWorldAddLight(world, pDirect);

        for (ExtraDirNum = 0; ExtraDirNum < 6; ExtraDirNum++)
        {
            pExtraDirectionals[ExtraDirNum] = RpLightCreate(rpLIGHTDIRECTIONAL);
            RpLightSetFlags(pExtraDirectionals[ExtraDirNum], 0);
            color.red = 1.0f;
            color.green = 0.5f;
            color.blue = 0.0f;
            RpLightSetColor(pExtraDirectionals[ExtraDirNum], &color);
            RpLightSetRadius(pExtraDirectionals[ExtraDirNum], 2.0f);
            frame = RwFrameCreate();
            RpLightSetFrame(pExtraDirectionals[ExtraDirNum], frame);
            RpWorldAddLight(world, pExtraDirectionals[ExtraDirNum]);
        }
        return world;
    }

    return NULL;
}

void CFont::Initialise()
{
    int32 fontTxdId = CTxdStore::AddTxdSlot("fonts");
    CTxdStore::LoadTxd(fontTxdId, "MODELS\\FONTS.TXD");
    CTxdStore::AddRef(fontTxdId);
    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(fontTxdId);

    Sprite[0].SetTexture((char *)"font2", (char *)"font2m");
    Sprite[1].SetTexture((char *)"font1", (char *)"font1m");

    LoadFontValues();

    SetScale(1.0f, 1.0f);
    SetSlantRefPoint(RsGlobal.screenWidth, 0.0f);
    SetSlant(0.0f);
    SetColor(CRGBA(255, 255, 255, 0));
    SetOrientation(1);
    SetJustify(false);
    SetWrapx(RsGlobal.screenWidth);
    SetCentreSize(RsGlobal.screenWidth);
    SetBackground(false, false);
    SetBackgroundColor(CRGBA(128, 128, 128, 128));
    SetProportional(true);
    SetFontStyle(0);
    SetRightJustifyWrap(0.0f);
    SetAlphaFade(255.0f);
    SetDropShadowPosition(0);

    CTxdStore::PopCurrentTxd();

    fontTxdId = CTxdStore::AddTxdSlot("ps2btns");
    CTxdStore::LoadTxd(fontTxdId, "MODELS\\PCBTNS.TXD");
    CTxdStore::AddRef(fontTxdId);
    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(fontTxdId);
    PS2Sprite[1].SetTexture((char *)"up", (char *)"upA");
    PS2Sprite[2].SetTexture((char *)"down", (char *)"downA");
    PS2Sprite[3].SetTexture((char *)"left", (char *)"leftA");
    PS2Sprite[4].SetTexture((char *)"right", (char *)"rightA");
    CTxdStore::PopCurrentTxd();
}

// the HUD's sprites and their masks; the name of the table is unconfirmed
static const char *WeaponFilenames[][2] = {
    {"fist", "fistm"},
    {"siteM16", "siteM16m"},
    {"siterocket", "siterocketm"},
    {"radardisc", "radardiscA"},
    {"radarRingPlane", "radarRingPlaneA"},
    {"SkipIcon", "SkipIconA"},
};

void CHud::Initialise()
{
    int32 hudTxdId = CTxdStore::AddTxdSlot("hud");
    CTxdStore::LoadTxd(hudTxdId, "MODELS\\HUD.TXD");
    CTxdStore::AddRef(hudTxdId);
    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(hudTxdId);

    for (uint8 Counter = 0; Counter < 6; Counter++)
    {
        Sprites[Counter].SetTexture((char *)WeaponFilenames[Counter][0], (char *)WeaponFilenames[Counter][1]);
    }

    CTxdStore::PopCurrentTxd();
    ReInitialise();
}

void CAnimManager::Initialise()
{
    ms_numAnimations = 0;
    ifpFilesAllocated = 0;
    animationStyleCount = 118;
    ms_animCache.Init(50);
    ReadAnimAssociationDefinitions();
    RegisterAnimBlock("ped");
}


void cHandlingDataMgr::Initialise()
{
    LoadHandlingData();
    m_fCoefficientOfRestitution = 0.1f;
    m_fWheelFriction = 0.9f;
    m_aResistanceTable[0] = 1.0f;
    m_aResistanceTable[1] = 0.8f;
    m_aResistanceTable[2] = 0.98f;
}

void CPedStats::Initialise()
{
    ms_apPedStats = new CPedStats[PEDSTAT_NUM];

    for (uint16 i = 0; i < PEDSTAT_NUM; i++)
    {
        ms_apPedStats[i].m_ePedStatType = PEDSTAT_PLAYER;
        ms_apPedStats[i].m_fFleeDistance = 20.0f;
        ms_apPedStats[i].m_fMaxHeadingChange = 15.0f;
        ms_apPedStats[i].m_nFear = 50;
        ms_apPedStats[i].m_nTemper = 50;
        ms_apPedStats[i].m_nLawfulness = 50;
        ms_apPedStats[i].m_nSexiness = 50;
        ms_apPedStats[i].m_fAttackMult = 1.0f;
        ms_apPedStats[i].m_fDefendMult = 1.0f;
        ms_apPedStats[i].m_nStatFlags = 0;
        ms_apPedStats[i].m_iDefaultDecisionMaker = 0;
    }

    LoadPedStats();
    CDecisionMakerTypesFileLoader::LoadDefaultDecisionMaker();
}

RwBool Initialise3D(void *param)
{
    if (RsRwInitialize(param))
    {
        return CGame::InitialiseRenderWare();
    }
    return FALSE;
}

void GameInit()
{
    Initialise3D(NULL);
    CGeneral::SetRandomSeed(RsTimer());
}

void ReadPlayerCoordsFile()
{
    char *pLine;
    CVector posn;
    int32 fid = CFileMgr::OpenFile("playercoords.txt", "r");

    if (fid > 0)
    {
        pLine = CFileLoader::LoadLine(fid);
        if (sscanf(pLine, "%f%f%f", &posn.x, &posn.y, &posn.z) == 3)
        {
            CPlayerPed *pPlayer = CWorld::Players[0].pPed;
            if (pPlayer)
            {
                CStreaming::LoadScene(posn);
                pPlayer->SetPosition(posn);
            }
        }
        CFileMgr::CloseFile(fid);
    }
}

eFireType CWeaponInfo::FindWeaponFireType(const char *pString)
{
    if (!strcmp(pString, "MELEE"))
        return FIRETYPE_MELEE;
    else if (!strcmp(pString, "INSTANT_HIT"))
        return FIRETYPE_INSTANT_HIT;
    else if (!strcmp(pString, "PROJECTILE"))
        return FIRETYPE_PROJECTILE;
    else if (!strcmp(pString, "AREA_EFFECT"))
        return FIRETYPE_AREA_EFFECT;
    else if (!strcmp(pString, "CAMERA"))
        return FIRETYPE_CAMERA;
    else if (!strcmp(pString, "USE"))
        return FIRETYPE_USE;

    return FIRETYPE_INSTANT_HIT;
}

bool CGame::InitialiseCoreDataAfterRW()
{
    CTempColModels::Initialise();
    mod_HandlingManager.Initialise();
    g_surfaceInfos.Init();
    CPedStats::Initialise();
    CTimeCycle::Initialise(false);
    CPopCycle::Initialise();
    CVehicleRecording::InitAtStartOfGame();

    if (!AudioEngine.Initialise())
        return false;
    if (!g_breakMan.Init())
        return false;
    if (!g_boneNodeMan.Init())
        return false;
    // the original returns true only when the IK chain manager fails to initialise
    if (!g_ikChainMan.Init())
        return true;

    return false;
}




void CPedStats::LoadPedStats()
{
    char *pLine;
    int32 fid;
    char aString[32];
    int32 nFear, nTemper, nLawfulness, nSexiness, nFlags, nDefaultDecisionMaker;
    float fFleeDist, fHeadingRate, fAttackMult, fDefendMult;

    fid = CFileMgr::OpenFile("DATA\\PEDSTATS.DAT", "r");
    ePedStats CurrentPedStat = PEDSTAT_PLAYER;

    for (pLine = CFileLoader::LoadLine(fid); pLine; pLine = CFileLoader::LoadLine(fid))
    {
        if (*pLine == '#' || *pLine == '\0')
            continue;

        sscanf(pLine, "%s %f %f %d %d %d %d %f %f %d %d", aString, &fFleeDist, &fHeadingRate, &nFear, &nTemper,
               &nLawfulness, &nSexiness, &fAttackMult, &fDefendMult, &nFlags, &nDefaultDecisionMaker);

        ms_apPedStats[CurrentPedStat].m_ePedStatType = CurrentPedStat;
        strcpy(ms_apPedStats[CurrentPedStat].m_sPedStatName, aString);
        ms_apPedStats[CurrentPedStat].m_fFleeDistance = fFleeDist;
        ms_apPedStats[CurrentPedStat].m_fMaxHeadingChange = fHeadingRate;
        ms_apPedStats[CurrentPedStat].m_nFear = nFear;
        ms_apPedStats[CurrentPedStat].m_nTemper = nTemper;
        ms_apPedStats[CurrentPedStat].m_nLawfulness = nLawfulness;
        ms_apPedStats[CurrentPedStat].m_nSexiness = nSexiness;
        ms_apPedStats[CurrentPedStat].m_fAttackMult = fAttackMult;
        ms_apPedStats[CurrentPedStat].m_fDefendMult = fDefendMult;
        ms_apPedStats[CurrentPedStat].m_nStatFlags = nFlags;
        ms_apPedStats[CurrentPedStat].m_iDefaultDecisionMaker = nDefaultDecisionMaker;

        CurrentPedStat = (ePedStats)(CurrentPedStat + 1);
    }

    CFileMgr::CloseFile(fid);
}

void CDecisionMakerTypes::LoadEventIndices(int *pMap, const char *pName)
{
    int i;

    for (i = 0; i < 96; i++)
    {
        pMap[i] = 0;
    }

    CFileMgr::SetDir("");
    CFileMgr::SetDir("data\\decision\\");
    int32 fileID = CFileMgr::OpenFile(pName, "r");
    CFileMgr::SetDir("");

    int index = 0;
    char line[256];

    while (CFileMgr::ReadLine(fileID, line, 256))
    {
        if (line[0] != '\0' && line[0] != '\n')
        {
            int iEventType;
            char eventName[256];
            sscanf(line, "%s %d", eventName, &iEventType);
            pMap[iEventType] = index;
            index++;
        }
    }

    CFileMgr::CloseFile(fileID);
}

void CPopulation::LoadPedGroups()
{
    int32 fd;
    UInt8 line[1024];  // FAKEMATCH (#1003): unsigned, for the original's ja and jbe on the characters
    char modelname[256];
    int32 start, end;
    int32 pedgrp, i, pedsingroup;
    CBaseModelInfo *pModelInfo;

    CFileMgr::ChangeDir("\\DATA\\");
    fd = CFileMgr::OpenFile("PEDGRP.DAT", "r");
    CFileMgr::ChangeDir("\\");

    pedgrp = 0;
    while (CFileMgr::ReadLine(fd, (char *)line, sizeof(line)))
    {
        pedsingroup = 0;
        bool bIsAGroup = false;

        for (i = 0; line[i] != '\n'; i++)
        {
            if (line[i] == ',' || line[i] == '\r')
                line[i] = ' ';
        }
        line[i] = '\0';

        start = 0;
        for (i = 0; i < 21; i++)
        {
            while (line[start] <= ' ' && line[start] != '\0')
                start++;

            if (line[start] == '#')
                break;

            end = start;
            while (line[end] > ' ')
                end++;

            if (start == end)
                break;

            strncpy(modelname, (char *)&line[start], end - start);
            modelname[end - start] = '\0';

            Int32 MI;
            pModelInfo = CModelInfo::GetModelInfo(modelname, &MI);
            if (pModelInfo)
            {
                SetPedGroupPed(pedgrp, pedsingroup, MI);
                pedsingroup++;
            }
            bIsAGroup = true;

            start = end;
        }

        if (bIsAGroup)
        {
            SetNumPedsInGroup(pedgrp, pedsingroup);
            for (i = pedsingroup; i < 21; i++)
                SetPedGroupPedIsEmpty(pedgrp, i);
            pedgrp++;
        }
    }

    CFileMgr::CloseFile(fd);
}

void CPopulation::LoadCarGroups()
{
    UInt8 line[1024];  // FAKEMATCH (#1003): unsigned, for the original's ja and jbe on the characters
    char modelname[256];
    int32 start, end;
    // i before carsingroup: mem2reg then promotes carsingroup first, and arm64 gets the original's loop phi order
    // (carsingroup zeroed before i ahead of the loop). The DWARF doesn't record the order within the line.
    int32 cargrp, i, carsingroup;
    CBaseModelInfo *pModelInfo;

    CFileMgr::ChangeDir("\\DATA\\");
    int32 fd = CFileMgr::OpenFile("CARGRP.DAT", "r");
    CFileMgr::ChangeDir("\\");

    cargrp = 0;
    while (CFileMgr::ReadLine(fd, (char *)line, sizeof(line)))
    {
        carsingroup = 0;
        for (i = 0; line[i] != '\n'; i++)
        {
            if (line[i] == ',' || line[i] == '\r')
                line[i] = ' ';
        }
        line[i] = '\0';

        start = 0;
        for (i = 0; i < 23; i++)
        {
            while (line[start] <= ' ' && line[start] != '\0')
                start++;

            if (line[start] == '#')
                break;

            end = start;
            while (line[end] > ' ')
                end++;

            if (start == end)
                break;

            strncpy(modelname, (char *)&line[start], end - start);
            modelname[end - start] = '\0';

            Int32 MI;
            pModelInfo = CModelInfo::GetModelInfo(modelname, &MI);
            if (pModelInfo)
            {
                SetCarGroupCar(cargrp, carsingroup, MI);
                carsingroup++;
            }

            start = end;
        }

        if (carsingroup > 0)
        {
            SetNumCarsInGroup(cargrp, carsingroup);
            for (; carsingroup < 23; carsingroup++)
                SetCarGroupCarIsEmpty(cargrp, carsingroup);
            cargrp++;
        }
    }

    CFileMgr::CloseFile(fd);
}
