#include "CutsceneMgr.h"
#include "../Clothes/clothes.h"
#include "../Core/Directory.h"
#include "../Core/Pad.h"
#include "../Core/player.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/Streaming.h"
#include "../win/osw.h"
#include <string.h>

int32 CCutsceneMgr::ms_cutsceneLoadStatus;
bool CCutsceneMgr::ms_animLoaded;
bool CCutsceneMgr::ms_running;
bool CCutsceneMgr::ms_cutsceneProcessing;
bool CCutsceneMgr::ms_useLodMultiplier;
bool CCutsceneMgr::ms_wasCutsceneSkipped;
bool CCutsceneMgr::ms_hasFileInfo;
CDirectory *CCutsceneMgr::ms_pCutsceneDir;
int32 CCutsceneMgr::ms_numAppendObjectNames;
char CCutsceneMgr::ms_cAppendObjectName[50][32];
char CCutsceneMgr::ms_cAppendAnimName[50][32];

static bool bEverythingRemoved;

void CCutsceneMgr::Initialise()
{
    ms_cutsceneLoadStatus = CUTS_NOTLOADED;
    ms_running = false;
    ms_animLoaded = false;
    ms_cutsceneProcessing = false;
    ms_useLodMultiplier = false;
    ms_wasCutsceneSkipped = false;
    ms_hasFileInfo = false;

    ms_pCutsceneDir = new CDirectory(512);
}

void CCutsceneMgr::LoadAnimationUncompressed(const char *pAnimName)
{
    strcpy(ms_aUncompressedCutsceneAnims[ms_numUncompressedCutsceneAnims], pAnimName);
    ms_numUncompressedCutsceneAnims++;

    ms_aUncompressedCutsceneAnims[ms_numUncompressedCutsceneAnims][0] = '\0';
}

void CCutsceneMgr::Update()
{
    if (ms_cutsceneLoadStatus != CUTS_NOTLOADED)
        Update_overlay();
}

bool CCutsceneMgr::IsCutsceneSkipButtonBeingPressed()
{
    if (CPad::GetPad(0)->ButtonCrossJustDown() || CPad::GetPad(0)->GetLeftMouseButtonJustDown() ||
        CPad::GetPad(0)->GetReturnJustDown() || CPad::GetPad(0)->GetKeyJustDown(' ') || !isForegroundWindow())
        return true;

    return false;
}

void CCutsceneMgr::AppendToNextCutscene(const char *pModelName, const char *pAnimName)
{
    strcpy(ms_cAppendObjectName[ms_numAppendObjectNames], pModelName);
    _strlwr(ms_cAppendObjectName[ms_numAppendObjectNames]);

    strcpy(ms_cAppendAnimName[ms_numAppendObjectNames], pAnimName);
    _strlwr(ms_cAppendAnimName[ms_numAppendObjectNames]);

    ms_numAppendObjectNames++;
}

void CCutsceneMgr::BuildCutscenePlayer()
{
    CPlayerPed *pPed = FindPlayerPed(-1);

    CClothes::RebuildPlayerIfNeeded(pPed);

    CStreaming::RequestModel(1, STRFLAG_MISSION_REQUIRED | STRFLAG_FORCE_LOAD | STRFLAG_PRIORITY_LOAD);
    CStreaming::LoadAllRequestedModels(true);
    CClothes::RebuildCutscenePlayer(pPed, 1);
}

void CCutsceneMgr::RemoveCutscenePlayer()
{
    CStreaming::SetMissionDoesntRequireModel(1);
}

void CCutsceneMgr::Shutdown()
{
    delete ms_pCutsceneDir;
}

void CCutsceneMgr::LoadCutsceneData(const char *pName)
{
    BuildCutscenePlayer();

    if (ms_pCutsceneDir->IsEmpty())
        ms_pCutsceneDir->ReadDirFile("ANIM\\CUTS.IMG");

    LoadCutsceneData_overlay(pName);
}

void CCutsceneMgr::DeleteCutsceneData()
{
    DeleteCutsceneData_overlay();

    RemoveCutscenePlayer();

    if (bEverythingRemoved)
        LoadEverythingBecauseCutsceneDeletedAllOfIt();
}
