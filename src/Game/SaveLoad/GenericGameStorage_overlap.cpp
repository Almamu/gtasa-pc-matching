// the original's file works out Camera.h and handlingMgr.h's constants at startup (850620-8506c0, #383)
#include "../Core/Camera.h"
#include <new>
#include "GenericGameStorage.h"
#include "pcsave.h"
#include "../Audio/AERadioTrackManager.h"
#include "../Buildings/IplStore.h"
#include "../Control/cheat.h"
#include "../Control/entryexits.h"
#include "../Control/gamelogic.h"
#include "../Control/gangwars.h"
#include "../Control/garages.h"
#include "../Control/pathfind.h"
#include "../Control/pickups.h"
#include "../Control/restart.h"
#include "../Control/script.h"
#include "../Control/setpieces.h"
#include "../Control/shopping.h"
#include "../Control/stuntjump.h"
#include "../Control/tag.h"
#include "../Core/FileMgr.h"
#include "../Core/General.h"
#include "../Core/KeyGen.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/Stats.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Core/zones.h"
#include "../FrontEnd/Radar.h"
#include "../Peds/Gangs.h"
#include "../Peds/PedType.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/specialfx.h"
#include "../Vehicles/cargen.h"
#include <stdio.h>
#include <string.h>

// PC's save is always this long (198 KB), the checksum in its last 4 bytes. Our name, not the original's
#define SAVE_FILE_SIZE 0x31800

static void MakeSaveNameSave(char *pName);

#ifdef NONMATCHING
// (s24, 2026-11-13) S5's always-deleted rule explains the merge: in the `regs` block order the ms_bFailed exit's copy
// (L75528@170) sits right after the tag save's failure copy (L75493@78), whose last instruction is its jump to the
// epilogue, so the ms_bFailed copy is always the one deleted. The original keeps it whole (5d1660, after the tag/padding
// copy's ret at 5d165f), so something else must have stood between those two blocks, or the tag failure wasn't a copy
// of its own there. No change (30 instructions of the sequence diff, 200 bytes) from: `if (!ms_bFailed) continue;`
// before the exit, `else continue;`, the tag save tested positively round the switch with the failure in an `else` (or
// shared with the ms_bFailed exit after the if, 28), and the final SaveWorkBuffer(true) tail in an `else` or tested
// positively (79).
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: xjump. `merge tail n=8 lines 165-165 at@166
// -> L75539@192 kept jmp@193`: the block loop's ms_bFailed exit (line 165) is deleted and jumps into the final
// SaveWorkBuffer(true) failure's copy (192); the original keeps 165's whole and cross-jumps 192's into it at its
// CloseFile call. The pair's order in the label's jump list must turn round (#2120: a separate if/return keeps the last
// copy when the function ends in a top-level return, the first when the tail is in an else) [81/200]
// 0x38c bytes against the original's 0x3d0, all from one tail merge: the original keeps a whole copy of the failure exit of
// the block loop's `if (ms_bFailed)` (CloseFile inlined and its own epilogue, at 5d1660), where cl here makes it a
// `mov eax, ms_WorkBuffer; jmp` into the final SaveWorkBuffer(true) failure's copy, which moves everything after it.
// The rest, layout included, is the original's. Tried: the failure check as a `break` and a test after the loop, the
// final test as `!`, `== false` and `!= true`, the padding's sums in either order, a signed diff, bCloseSuccess declared
// first, the tag save's test as `!= true`
// (na13, 2026-11-12) In the original the final failure's copy is cross-jumped into the loop's shared one at its CloseFile
// call (`push edx; jmp 5d164b`), and the ms_bFailed copy is left whole; here ms_bFailed's is jumped into the final one's
// after its hoisted `mov eax, ms_WorkBuffer`. `!ms_bFailed` in the for's condition (either order) with the test after
// the loop is 382 to 393 bytes off, a do-while ending in `block < BLOCK_NUMBLOCKS && !ms_bFailed` 163 but with CloseFile
// no longer inlined in the failure exits, so not the original's either
// Can't be dual: Steam's 5ece00 is another source. Its switch has two calls more (one case calls a function, tests
// its bool and calls another, and a case empty here calls one), which 1.0's bytes don't have (du4, 2026-11-12).
bool CGenericGameStorage::GenericSave(int SlotNum)
{
    CSimpleVariablesSaveStructure simpleVars;

    ms_bFailed = false;

    if (!OpenFileForWriting())
        return false;

    ms_CheckSum = 0;

    for (int32 block = 0; block < BLOCK_NUMBLOCKS; block++)
    {
        if (!SaveDataToWorkBuffer(ms_BlockTagName, 5))
        {
            CloseFile();
            return false;
        }

        switch (block)
        {
        case BLOCK_SIMPLE_VARIABLES:
            simpleVars.Construct();
            ms_bFailed = !SaveDataToWorkBuffer(&simpleVars, sizeof(simpleVars));
            break;
        case BLOCK_SCRIPTS:
            CTheScripts::Save();
            break;
        case BLOCK_POOLS:
            CPools::Save();
            break;
        case BLOCK_GARAGES:
            CGarages::Save();
            break;
        case BLOCK_GAMELOGIC:
            CGameLogic::Save();
            break;
        case BLOCK_PATHS:
            ThePaths.Save();
            break;
        case BLOCK_PICKUPS:
            CPickups::Save();
            break;
        case BLOCK_PHONEINFO:
            break;
        case BLOCK_RESTART:
            CRestart::Save();
            break;
        case BLOCK_RADAR:
            CRadar::Save();
            break;
        case BLOCK_ZONES:
            CTheZones::Save();
            break;
        case BLOCK_GANGS:
            CGangs::Save();
            break;
        case BLOCK_CARGENERATORS:
            CTheCarGenerators::Save();
            break;
        case BLOCK_PEDGENERATORS:
            break;
        case BLOCK_AUDIOSCRIPTOBJECT:
            break;
        case BLOCK_PLAYERINFO:
            CWorld::Players[CWorld::PlayerInFocus].Save();
            break;
        case BLOCK_STATS:
            CStats::Save();
            break;
        case BLOCK_SETPIECES:
            CSetPieces::Save();
            break;
        case BLOCK_STREAMING:
            CStreaming::Save();
            break;
        case BLOCK_PEDTYPE:
            CPedType::Save();
            break;
        case BLOCK_TAGS:
            CTagManager::Save();
            break;
        case BLOCK_IPLS:
            CIplStore::Save();
            break;
        case BLOCK_SHOPPING:
            CShopping::Save();
            break;
        case BLOCK_GANGWARS:
            CGangWars::Save();
            break;
        case BLOCK_STUNTJUMPS:
            CStuntJumpManager::Save();
            break;
        case BLOCK_ENTRYEXIT:
            CEntryExitManager::Save();
            break;
        case BLOCK_RADIO:
            CAERadioTrackManager::Save();
            break;
        case BLOCK_USER_3DMARKERS:
            C3dMarkers::SaveUser3dMarkers();
            break;
        }

        if (ms_bFailed)
        {
            CloseFile();
            return false;
        }
    }

    // PC pads a save to SAVE_FILE_SIZE, writing out whole work buffers until the rest fits in this one
    while (ms_FilePos + ms_WorkBufferPos < SAVE_FILE_SIZE - 4)
    {
        uint32 diff = SAVE_FILE_SIZE - 4 - (ms_FilePos + ms_WorkBufferPos);
        if (ms_WorkBufferPos + diff >= SAVE_WORK_BUFFER_SIZE)
        {
            ms_WorkBufferPos = SAVE_WORK_BUFFER_SIZE;
            if (!SaveWorkBuffer(false))
            {
                CloseFile();
                return false;
            }
        }
        else
        {
            ms_WorkBufferPos += diff;
            break;
        }
    }

    if (!SaveWorkBuffer(true))
    {
        CloseFile();
        return false;
    }

    bool bCloseSuccess = CloseFile();

    strncpy(ms_SaveFileNameJustSaved, ms_ValidSaveName, 259);

    if (bCloseSuccess)
    {
        CPad::FixPadsAfterSave();
        return true;
    }
    return false;
}
#endif

bool CGenericGameStorage::GenericLoad(bool &bWrongVersion)
{
    CSimpleVariablesSaveStructure simpleVarsCurrent, simpleVarsToLoad;
    uint32 versionNum;

    bWrongVersion = false;
    ms_bFailed = false;

    ms_CheckSum = 0;

    CCheat::ResetCheats();

    if (!OpenFileForReading(NULL, 0))
        return false;

    ms_bLoading = true;

    char tag[5];

    for (int32 block = 0; block < BLOCK_NUMBLOCKS; block++)
    {
        if (!LoadDataFromWorkBuffer(tag, 5))
        {
            CloseFile();
            return false;
        }

        if (CGeneral::faststrncmp(tag, ms_BlockTagName, 5) != 0)
        {
            if (block > 0)
                ReportError((eBlocks)(block - 1), SLERROR_SYNC);
            // the simple variables are already applied: put the running game's back
            if (block == BLOCK_SIMPLE_VARIABLES + 1)
                simpleVarsCurrent.Extract(versionNum);
            CloseFile();
            ms_bLoading = false;
            return false;
        }

        switch (block)
        {
        case BLOCK_SIMPLE_VARIABLES:
            simpleVarsCurrent.Construct();
            ms_bFailed = !LoadDataFromWorkBuffer(&simpleVarsToLoad, sizeof(simpleVarsToLoad));
            if (!ms_bFailed)
            {
                simpleVarsToLoad.Extract(versionNum);
                // PC checks no version: the key is made and thrown away, and bWrongVersion stays false
                GetCurrentVersionNumber();
            }
            break;
        case BLOCK_SCRIPTS:
            CTheScripts::Load();
            break;
        case BLOCK_POOLS:
            if (CPools::Load())
                CTheScripts::DoScriptSetupAfterPoolsHaveLoaded();
            break;
        case BLOCK_GARAGES:
            CGarages::Load();
            break;
        case BLOCK_GAMELOGIC:
            CGameLogic::Load();
            break;
        case BLOCK_PATHS:
            ThePaths.Load();
            break;
        case BLOCK_PICKUPS:
            CPickups::Load();
            break;
        case BLOCK_PHONEINFO:
            break;
        case BLOCK_RESTART:
            CRestart::Load();
            break;
        case BLOCK_RADAR:
            CRadar::Load();
            break;
        case BLOCK_ZONES:
            CTheZones::Load();
            break;
        case BLOCK_GANGS:
            CGangs::Load();
            break;
        case BLOCK_CARGENERATORS:
            CTheCarGenerators::Load();
            break;
        case BLOCK_PEDGENERATORS:
            break;
        case BLOCK_AUDIOSCRIPTOBJECT:
            break;
        case BLOCK_PLAYERINFO:
            CWorld::Players[CWorld::PlayerInFocus].Load();
            break;
        case BLOCK_STATS:
            CStats::Load();
            break;
        case BLOCK_SETPIECES:
            CSetPieces::Load();
            break;
        case BLOCK_STREAMING:
            CStreaming::Load();
            break;
        case BLOCK_PEDTYPE:
            CPedType::Load();
            break;
        case BLOCK_TAGS:
            CTagManager::Load();
            break;
        case BLOCK_IPLS:
            CIplStore::Load();
            break;
        case BLOCK_SHOPPING:
            CShopping::Load();
            break;
        case BLOCK_GANGWARS:
            CGangWars::Load();
            break;
        case BLOCK_STUNTJUMPS:
            CStuntJumpManager::Load();
            break;
        case BLOCK_ENTRYEXIT:
            CEntryExitManager::Load();
            break;
        case BLOCK_RADIO:
            CAERadioTrackManager::Load();
            break;
        case BLOCK_USER_3DMARKERS:
            C3dMarkers::LoadUser3dMarkers();
            break;
        }

        if (ms_bFailed)
        {
            ReportError((eBlocks)block, SLERROR_LOAD);
            CloseFile();
            ms_bLoading = false;
            return false;
        }
    }

    ms_bLoading = false;

    if (!CloseFile())
        return false;

    DoGameSpecificStuffAfterSucessLoad();

    return true;
}

void CGenericGameStorage::ReportError(eBlocks block, eSaveLoadError error)
{
    char blockName[40];
    char message[100];

    switch (block)
    {
    case BLOCK_SIMPLE_VARIABLES:
        strcpy(blockName, "SIMPLE_VARIABLES");
        break;
    case BLOCK_SCRIPTS:
        strcpy(blockName, "SCRIPTS");
        break;
    case BLOCK_POOLS:
        strcpy(blockName, "POOLS");
        break;
    case BLOCK_GARAGES:
        strcpy(blockName, "GARAGES");
        break;
    case BLOCK_GAMELOGIC:
        strcpy(blockName, "GAMELOGIC");
        break;
    case BLOCK_PATHS:
        strcpy(blockName, "PATHS");
        break;
    case BLOCK_PICKUPS:
        strcpy(blockName, "PICKUPS");
        break;
    case BLOCK_PHONEINFO:
        strcpy(blockName, "PHONEINFO");
        break;
    case BLOCK_RESTART:
        strcpy(blockName, "RESTART");
        break;
    case BLOCK_RADAR:
        strcpy(blockName, "RADAR");
        break;
    case BLOCK_ZONES:
        strcpy(blockName, "ZONES");
        break;
    case BLOCK_GANGS:
        strcpy(blockName, "GANGS");
        break;
    case BLOCK_CARGENERATORS:
        strcpy(blockName, "CAR GENERATORS");
        break;
    case BLOCK_PEDGENERATORS:
        strcpy(blockName, "PED GENERATORS");
        break;
    case BLOCK_AUDIOSCRIPTOBJECT:
        strcpy(blockName, "AUDIO SCRIPT OBJECT");
        break;
    case BLOCK_PLAYERINFO:
        strcpy(blockName, "PLAYERINFO");
        break;
    case BLOCK_STATS:
        strcpy(blockName, "STATS");
        break;
    case BLOCK_SETPIECES:
        strcpy(blockName, "SET PIECES");
        break;
    case BLOCK_STREAMING:
        strcpy(blockName, "STREAMING");
        break;
    case BLOCK_PEDTYPE:
        strcpy(blockName, "PED TYPES");
        break;
    case BLOCK_TAGS:
        strcpy(blockName, "TAGS");
        break;
    case BLOCK_IPLS:
        strcpy(blockName, "IPLS");
        break;
    case BLOCK_SHOPPING:
        strcpy(blockName, "SHOPPING");
        break;
    case BLOCK_GANGWARS:
        strcpy(blockName, "GANGWARS");
        break;
    case BLOCK_STUNTJUMPS:
        strcpy(blockName, "STUNTJUMPS");
        break;
    case BLOCK_USER_3DMARKERS:
        strcpy(blockName, "USER3DMARKERS");
        break;
    }

    // the message is built but never shown; BLOCK_ENTRYEXIT and BLOCK_RADIO have no case, so blockName stays
    // uninitialised for them
    // the original's: saving errors say "Loading sync error" and sync errors "Saving error"
    switch (error)
    {
    case SLERROR_SAVE:
        sprintf(message, "Loading sync error: %s", blockName);
        break;
    case SLERROR_LOAD:
        sprintf(message, "Loading error: %s", blockName);
        break;
    case SLERROR_SYNC:
        sprintf(message, "Saving error: %s", blockName);
        break;
    }
}

bool CGenericGameStorage::SaveDataToWorkBuffer(void *pData, int32 SizeOfData)
{
    if (ms_bFailed)
        return false;

    if (SizeOfData <= 0)
        return true;

    if (ms_WorkBufferPos + SizeOfData > SAVE_WORK_BUFFER_SIZE)
    {
        int32 bufferSpaceLeft = SAVE_WORK_BUFFER_SIZE - ms_WorkBufferPos;

        if (!SaveDataToWorkBuffer(pData, bufferSpaceLeft))
            return false;

        SizeOfData -= bufferSpaceLeft;
        pData = (uint8 *)pData + bufferSpaceLeft;

        if (!SaveWorkBuffer(false))
            return false;
    }

    memcpy(&ms_WorkBuffer[ms_WorkBufferPos], pData, SizeOfData);
    ms_WorkBufferPos += SizeOfData;

    return true;
}

bool CGenericGameStorage::SaveWorkBuffer(bool bWithChecksum)
{
    if (ms_bFailed)
        return false;

    if (ms_WorkBufferPos > 0)
    {
        for (uint32 i = 0; i < ms_WorkBufferPos; i++)
            ms_CheckSum += ms_WorkBuffer[i];

        if (bWithChecksum)
        {
            // no room left for the checksum: write this buffer out first
            if (ms_WorkBufferPos > SAVE_WORK_BUFFER_SIZE - 4)
                SaveWorkBuffer(false);

            *(UInt32 *)&ms_WorkBuffer[ms_WorkBufferPos] = ms_CheckSum;
            ms_WorkBufferPos += 4;
        }

        int32 amountWritten = CFileMgr::Write(ms_FileHandle, (char *)ms_WorkBuffer, ms_WorkBufferPos);

        if (CFileMgr::GetErrorReadWrite(ms_FileHandle) || amountWritten != ms_WorkBufferPos)
        {
            // the load codes, on the save path too
            PcSaveHelper.SetErrorCode(LOAD_NOT_SUCCESS_WRITE_ERR);
            if (!CloseFile())
                PcSaveHelper.SetErrorCode(LOAD_NOT_SUCCESS_CLOSE_ERR);

            strncpy(ms_SaveFileNameJustSaved, ms_ValidSaveName, 259);
            ms_bFailed = true;
            return false;
        }

        ms_FilePos += ms_WorkBufferPos;
        ms_WorkBufferPos = 0;
    }

    return true;
}

bool CGenericGameStorage::_LoadDataFromWorkBuffer(void *pData, int32 SizeOfData)
{
    if (ms_bFailed)
        return false;

    if (SizeOfData <= 0)
        return true;

    if (ms_WorkBufferPos + SizeOfData > ms_WorkBufferSize)
    {
        int32 bufferSpaceLeft = SAVE_WORK_BUFFER_SIZE - ms_WorkBufferPos;

        if (!_LoadDataFromWorkBuffer(pData, bufferSpaceLeft))
            return false;

        SizeOfData -= bufferSpaceLeft;
        pData = (uint8 *)pData + bufferSpaceLeft;

        if (!LoadWorkBuffer())
            return false;
    }

    memcpy(pData, &ms_WorkBuffer[ms_WorkBufferPos], SizeOfData);
    ms_WorkBufferPos += SizeOfData;

    return true;
}

bool CGenericGameStorage::LoadWorkBuffer()
{
    if (ms_bFailed)
        return false;

    UInt32 SizeOfData;

    if (ms_FilePos + SAVE_WORK_BUFFER_SIZE > ms_FileSize)
        SizeOfData = ms_FileSize - ms_FilePos;
    else
        SizeOfData = SAVE_WORK_BUFFER_SIZE;

    if (SizeOfData <= 0)
        return false;

    // Android's align4bytes
    if (SizeOfData != ((SizeOfData + 3) & ~3))
        return false;

    {
        int32 AmountRead = CFileMgr::Read(ms_FileHandle, (char *)ms_WorkBuffer, SizeOfData);

        if (CFileMgr::GetErrorReadWrite(ms_FileHandle) || AmountRead != SizeOfData)
        {
            PcSaveHelper.SetErrorCode(LOAD_NOT_SUCCESS_READ_ERR);
            if (!CloseFile())
                PcSaveHelper.SetErrorCode(LOAD_NOT_SUCCESS_CLOSE_ERR);

            ms_bFailed = true;
            return false;
        }
    }

    ms_FilePos += SizeOfData;
    ms_WorkBufferSize = SizeOfData;
    ms_WorkBufferPos = 0;

    return true;
}

bool CGenericGameStorage::OpenFileForReading(char *FileName, UInt32 SlotNumber)
{
    if (FileName)
    {
        strcpy(ms_LoadFileName, FileName);
        sprintf(ms_LoadFileNameWithPath, "%s%i%s", DefaultPCSaveFileName, SlotNumber + 1, ".b");
    }

    ms_FileHandle = CFileMgr::OpenFile(ms_LoadFileName, "rb");

    if (ms_FileHandle == 0)
    {
        PcSaveHelper.SetErrorCode(LOAD_NOT_SUCCESS_OPEN_ERR);
        return false;
    }

    ms_FileSize = CFileMgr::GetTotalSize(ms_FileHandle);

    ms_FilePos = 0;
    ms_WorkBufferPos = ms_WorkBufferSize = SAVE_WORK_BUFFER_SIZE;

    if (ms_WorkBuffer == NULL)
        ms_WorkBuffer = new uint8[SAVE_WORK_BUFFER_SIZE + 1];

    return true;
}

bool CGenericGameStorage::OpenFileForWriting()
{
    ms_FileHandle = CFileMgr::OpenFile(ms_ValidSaveName, "wb");
    if (ms_FileHandle == 0)
    {
        PcSaveHelper.SetErrorCode(LOAD_NOT_SUCCESS_OPEN_ERR);
        return false;
    }

    ms_FilePos = 0;
    ms_WorkBufferPos = 0;

    if (ms_WorkBuffer == NULL)
        ms_WorkBuffer = new uint8[SAVE_WORK_BUFFER_SIZE + 1];

    return true;
}

bool CGenericGameStorage::CloseFile()
{
    if (ms_WorkBuffer)
    {
        delete[] ms_WorkBuffer;
        ms_WorkBuffer = NULL;
    }

    if (CFileMgr::CloseFile(ms_FileHandle) != 0)
        return false;
    return true;
}

bool CGenericGameStorage::CheckSlotDataValid(int SlotNumber)
{
    char fileName[260];

    PcSaveHelper.GenerateGameFilename(SlotNumber, fileName);

    if (CheckDataNotCorrupt(SlotNumber, fileName))
    {
        CStreaming::DeleteAllRwObjects();
        return true;
    }

    PcSaveHelper.SetErrorCode(LOAD_NOT_SUCCESS_FILE_CORRUPT);
    return false;
}

static void MakeSaveNameSave(char *pName)
{
    while (*pName != '\0' && *pName != '\n')
    {
        if (*pName == '?')
            *pName = ' ';
        pName++;
    }
}

void CGenericGameStorage::MakeValidSaveName(int SlotNumber)
{
    char BuildSaveName[260];

    BuildSaveName[0] = '\0';

    sprintf(BuildSaveName, "%s%i", DefaultPCSaveFileName, SlotNumber + 1);

    if (strlen(BuildSaveName) >= 260 - 3)
        BuildSaveName[260 - 3] = '\0';

    strcat(BuildSaveName, ".b");

    strcpy(ms_ValidSaveName, BuildSaveName);

    MakeSaveNameSave(ms_ValidSaveName);
}

char *CGenericGameStorage::GetNameOfSavedGame(int SlotNumber)
{
    return ms_SlotFileName[SlotNumber];
}

uint32 CGenericGameStorage::GetCurrentVersionNumber()
{
    char versionStr[40];

    // PC's version is the key of the build's date and time: __DATE__ and __TIME__ when it was compiled
    // FAKEMATCH (#775): __DATE__ and __TIME__ written out, as a build today would give today's
    sprintf(versionStr, "%s%s", "Apr 28 2005", "10:28:55");

    return CKeyGen::GetKey(versionStr);
}

bool CGenericGameStorage::CheckDataNotCorrupt(int SlotNumber, char *FileName)
{
    int32 OurCheckSum = 0;
    int32 RealCheckSum;
    uint32 i;
    bool bFailed = false;

    ms_bFailed = false;

    if (!OpenFileForReading(FileName, SlotNumber))
        return false;

    while (LoadWorkBuffer())
    {
        for (i = 0; i < ms_WorkBufferSize; i++)
            OurCheckSum += ms_WorkBuffer[i];
    }

    if (PcSaveHelper.GetErrorCode() != NO_ERR_SUCCESS)
        bFailed = true;

    // the file's last four bytes are the checksum of all the bytes before them: take them out of the sum
    if (ms_WorkBufferSize < 4)
        bFailed = true;

    if (bFailed)
    {
        CloseFile();
        return false;
    }

    RealCheckSum = *(int32 *)&ms_WorkBuffer[ms_WorkBufferSize - 4];

    for (i = 1; i <= 4; i++)
        OurCheckSum -= ms_WorkBuffer[ms_WorkBufferSize - i];

    CloseFile();

    if (OurCheckSum == RealCheckSum)
        return true;
    return false;
}
