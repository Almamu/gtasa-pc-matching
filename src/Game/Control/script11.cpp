#include <new>
#include <string.h>
#include "script.h"
#include "carctrl.h"
#include "entryexits.h"
#include "gangwars.h"
#include "onsctime.h"
#include "record.h"
#include "shopping.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/RpAnimBlend.h"
#include "../Clothes/clothes.h"
#include "../Core/Camera.h"
#include "../Core/Clock.h"
#include "../Core/KeyGen.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/TimeCycle.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Core/user.h"
#include "../Core/zones.h"
#include "../Effects/fxSystem.h"
#include "../Event/EventGroup.h"
#include "../Event/Events.h"
#include "../FrontEnd/Radar.h"
#include "../Interiors/InteriorManager.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/copped.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/birds.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskPartner.h"
#include "../Task/TaskSeekEntity.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/handlingMgr.h"

#define strcasecmp _stricmp

// handlingMgr.h's in Android; handlingMgr.cpp has its own
static const float GAME_AIR_RESISTANCE_MASS = 1000.0f;

void CTheScripts::ReinitialiseSwitchStatementData()
{
    NumberOfEntriesStillToReadForSwitch = 0;
    ValueToCheckInSwitchStatement = 0;
    SwitchDefaultExists = FALSE;
    SwitchDefaultAddress = 0;
    NumberOfEntriesInSwitchTable = 0;
}

void CTheScripts::AddToSwitchJumpTable(Int32 NewValue, Int32 NewAddress)
{
    SwitchJumpTable[NumberOfEntriesInSwitchTable].Value = NewValue;
    SwitchJumpTable[NumberOfEntriesInSwitchTable].Address = NewAddress;
    NumberOfEntriesInSwitchTable++;
}

// cl puts a nop before the loop's head to align it, where the original goes straight in and leaves a stray 0xFF after its
// ret: bytes the copy protection put back (docs/symptoms/*the-protected-code-was-rewritten*), and otherwise the same
void CTheScripts::UseSwitchJumpTable(Int32 *pJumpAddress)
{
    Bool8 bFound;
    UInt8 Lowest, Highest, CurrentCheckIndex;

    *pJumpAddress = 0;

    Lowest = 0;
    Highest = NumberOfEntriesInSwitchTable - 1;
    bFound = FALSE;

    while (!bFound && Highest - Lowest > 1)
    {
        CurrentCheckIndex = (Lowest + Highest) / 2;
        if (ValueToCheckInSwitchStatement == SwitchJumpTable[CurrentCheckIndex].Value)
        {
            *pJumpAddress = SwitchJumpTable[CurrentCheckIndex].Address;
            bFound = TRUE;
        }
        else if (ValueToCheckInSwitchStatement > SwitchJumpTable[CurrentCheckIndex].Value)
        {
            Lowest = CurrentCheckIndex;
        }
        else
        {
            Highest = CurrentCheckIndex;
        }
    }

    if (!bFound)
    {
        if (ValueToCheckInSwitchStatement == SwitchJumpTable[Highest].Value)
        {
            *pJumpAddress = SwitchJumpTable[Highest].Address;
        }
        else if (ValueToCheckInSwitchStatement == SwitchJumpTable[Lowest].Value)
        {
            *pJumpAddress = SwitchJumpTable[Lowest].Address;
        }
        else
        {
            *pJumpAddress = SwitchDefaultAddress;
        }
    }

    ReinitialiseSwitchStatementData();
}

// the loop's padding is a 2-byte lea ebx, [ebx] where cl's is 6 bytes, with junk after the ret: protection-rewritten
void CScriptResourceManager::Initialise()
{
    int32 loop;

    for (loop = 0; loop < 75; loop++)
    {
        ScriptResources[loop].ResourceIndex = -1;
        ScriptResources[loop].ResourceType = SCRIPT_RESOURCE_NONE;
        ScriptResources[loop].pUsedBy = NULL;
    }
}

void CScriptResourceManager::AddToResourceManager(Int32 Index, UInt32 Type, CRunningScript *pScriptUsingThisResource)
{
    // FAKEMATCH (#901): loop is set before free_index, which Android's `for (loop = 0; ...)` reverses: the original
    // zeroes the counter first
    int32 loop = 0, free_index = -1;

    for (; loop < 75; loop++)
    {
        if (ScriptResources[loop].ResourceIndex == Index && ScriptResources[loop].ResourceType == Type &&
            ScriptResources[loop].pUsedBy == pScriptUsingThisResource)
        {
            return;
        }

        if (ScriptResources[loop].ResourceType == SCRIPT_RESOURCE_NONE)
        {
            free_index = loop;
        }
    }

    if (free_index != -1)
    {
        ScriptResources[free_index].ResourceIndex = Index;
        ScriptResources[free_index].ResourceType = Type;
        ScriptResources[free_index].pUsedBy = pScriptUsingThisResource;
    }
}

#ifdef NONMATCHING
// the original tests found_index with push eax / mov eax, -1 / cmp esi, eax / lea ecx, [ecx] / pop eax where cl has
// cmp esi, -1: protection-rewritten, and the rest (the loop unrolled five times) is the same
Bool8 CScriptResourceManager::RemoveFromResourceManager(Int32 Index, UInt32 Type,
                                                        CRunningScript *pScriptFreeingThisResource)
{
    UInt32 loop;
    Int32 found_index = -1;
    UInt32 number_of_other_scripts_using_this_resource = 0;

    for (loop = 0; loop < 75; loop++)
    {
        if (ScriptResources[loop].ResourceIndex == Index && ScriptResources[loop].ResourceType == Type)
        {
            if (ScriptResources[loop].pUsedBy == pScriptFreeingThisResource)
            {
                found_index = loop;
            }
            else
            {
                number_of_other_scripts_using_this_resource++;
            }
        }
    }

    if (found_index != -1)
    {
        ScriptResources[found_index].ResourceIndex = -1;
        ScriptResources[found_index].ResourceType = SCRIPT_RESOURCE_NONE;
        ScriptResources[found_index].pUsedBy = NULL;
    }

    if (number_of_other_scripts_using_this_resource == 0)
    {
        return TRUE;
    }
    return FALSE;
}
#endif

Bool8 CScriptResourceManager::HasResourceBeenRequested(Int32 Index, UInt32 Type)
{
    UInt32 loop;

    for (loop = 0; loop < 75; loop++)
    {
        if (ScriptResources[loop].ResourceIndex == Index && ScriptResources[loop].ResourceType == Type)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// the loop's padding is three nops where cl has lea ecx, [ecx]: protection-rewritten
void CStreamedScripts::Initialise()
{
    int32 i;

    for (i = 0; i < 82; i++)
    {
        ScriptStructures[i].pStreamedScriptMemory = NULL;
        ScriptStructures[i].NumberOfUsers = 0;
        ScriptStructures[i].IndexUsedByScriptFile = -1;
        ScriptStructures[i].Filename[0] = '\0';
        ScriptStructures[i].SizeInBytes = 0;
    }

    SizeOfLargestStreamedScript = 0;
    NumberOfStreamedScripts = 0;
}

void CStreamedScripts::ReInitialise()
{
    int32 i;

    for (i = 0; i < 82; i++)
    {
        ScriptStructures[i].NumberOfUsers = 0;
    }
}

// lea esi, [ecx + eax + 8] where cl has [eax + ecx + 8]: a base and index the copy protection turned round
int32 CStreamedScripts::RegisterScript(const char *pName)
{
    strcpy(ScriptStructures[NumberOfStreamedScripts].Filename, pName);
    NumberOfStreamedScripts++;
    return NumberOfStreamedScripts - 1;
}

int32 CStreamedScripts::FindStreamedScriptQuiet(const char *pName)
{
    for (int32 i = 0; i < NumberOfStreamedScripts; i++)
    {
        if (!strcasecmp(ScriptStructures[i].Filename, pName))
        {
            return i;
        }
    }
    return -1;
}

int32 CStreamedScripts::FindStreamedScript(const char *pName)
{
    int32 i = FindStreamedScriptQuiet(pName);
    return i;
}

#ifdef NONMATCHING
// the original's loop padding is lea ecx, [ecx] and lea esp, [esp] in 2 and 3 bytes (protection-rewritten), and it saves
// esi and edi and copies this before following the three jumps, in eax, ecx and esi, where cl follows them all in eax
// first. With the FindStreamedScript inlined, the rest is the same
void CStreamedScripts::ReadStreamedScriptData()
{
    UInt8 *pCurrentProgramCounter;
    Int16 Pad16;
    Int32 Pad32;
    Int32 JumpTo;
    UInt16 loop, loop2;

    pCurrentProgramCounter = CTheScripts::ScriptSpace;
    pCurrentProgramCounter += 3;
    JumpTo = CTheScripts::ReadInt32FromScript(pCurrentProgramCounter);
    pCurrentProgramCounter = &CTheScripts::ScriptSpace[JumpTo];

    pCurrentProgramCounter += 3;
    JumpTo = CTheScripts::ReadInt32FromScript(pCurrentProgramCounter);
    pCurrentProgramCounter = &CTheScripts::ScriptSpace[JumpTo];

    pCurrentProgramCounter += 3;
    JumpTo = CTheScripts::ReadInt32FromScript(pCurrentProgramCounter);
    pCurrentProgramCounter = &CTheScripts::ScriptSpace[JumpTo];

    pCurrentProgramCounter += 3;
    JumpTo = CTheScripts::ReadInt32FromScript(pCurrentProgramCounter);
    pCurrentProgramCounter++;
    SizeOfLargestStreamedScript = CTheScripts::ReadInt32FromScript(pCurrentProgramCounter);

    int32 num = CTheScripts::ReadInt16FromScript(pCurrentProgramCounter);
    Pad16 = CTheScripts::ReadInt16FromScript(pCurrentProgramCounter);

    for (loop = 0; loop < NumberOfStreamedScripts; loop++)
    {
        char name[20];
        int32 index;

        for (loop2 = 0; loop2 < 20; loop2++)
        {
            name[loop2] = CTheScripts::ReadInt8FromScript(pCurrentProgramCounter);
        }

        index = FindStreamedScript(name);
        Pad32 = CTheScripts::ReadInt32FromScript(pCurrentProgramCounter);
        ScriptStructures[index].SizeInBytes = CTheScripts::ReadInt32FromScript(pCurrentProgramCounter);
        ScriptStructures[index].IndexUsedByScriptFile = loop;
    }
}
#endif

Int16 CStreamedScripts::GetProperIndexFromIndexUsedByScript(Int16 IndexFromScriptFile)
{
    Int16 streamed_index;

    for (streamed_index = 0; streamed_index < 82; streamed_index++)
    {
        if (ScriptStructures[streamed_index].IndexUsedByScriptFile == IndexFromScriptFile)
        {
            return streamed_index;
        }
    }
    return -1;
}

#ifdef NONMATCHING
// [esi + eax + 1Ch] where cl has [eax + esi + 1Ch]: a base and index the copy protection turned round
bool CStreamedScripts::LoadStreamedScript(RwStream *pStream, int32 StreamedScriptIndex)
{
    if (!CTheScripts::CheckStreamedScriptVersion(pStream, "UnKown"))
    {
        return false;
    }

    streamed_script_struct *pScript = &ScriptStructures[StreamedScriptIndex];
    ScriptStructures[StreamedScriptIndex].pStreamedScriptMemory = new UInt8[pScript->SizeInBytes];
    RwStreamRead(pStream, pScript->pStreamedScriptMemory, pScript->SizeInBytes);
    return true;
}
#endif

// lea esi, [ecx + edx] where cl has [edx + ecx]: a base and index the copy protection turned round
// PC has no IsMissionSave path, which Android's requests and loads the script by
CRunningScript *CStreamedScripts::StartNewStreamedScript(int32 StreamedScriptIndex)
{
    CRunningScript *pNewOne = NULL;
    UInt8 *pStartOfStreamedScript = GetPointerToStreamedScriptMemory(StreamedScriptIndex);

    if (pStartOfStreamedScript)
    {
        pNewOne = CTheScripts::StartNewScript(pStartOfStreamedScript);
        pNewOne->BaseAddressOfThisScript = pStartOfStreamedScript;
        pNewOne->bIsThisAStreamedScript = TRUE;
        SetNumUsersOfStreamedScript(StreamedScriptIndex, GetNumUsersOfStreamedScript(StreamedScriptIndex) + 1);
        CStreaming::SetMissionDoesntRequireScript(StreamedScriptIndex);
    }
    return pNewOne;
}

// [ecx + esi] where cl has [esi + ecx]: a base and index the copy protection turned round
void CStreamedScripts::RemoveStreamedScriptFromMemory(int32 StreamedScriptIndex)
{
    streamed_script_struct *pScript = &ScriptStructures[StreamedScriptIndex];

    delete[] pScript->pStreamedScriptMemory;
    pScript->pStreamedScriptMemory = NULL;
}

const char *CStreamedScripts::GetStreamedScriptFilename(UInt16 StreamedScriptIndex)
{
    return ScriptStructures[StreamedScriptIndex].Filename;
}

Int32 CStreamedScripts::GetStreamedScriptWithThisStartAddress(UInt8 *pStartAddress)
{
    Bool8 bFound = FALSE;
    UInt16 streamed_script_loop = 0;

    while (!bFound && streamed_script_loop < 82)
    {
        if (ScriptStructures[streamed_script_loop].pStreamedScriptMemory == pStartAddress)
        {
            bFound = TRUE;
        }
        else
        {
            streamed_script_loop++;
        }
    }
    return streamed_script_loop;
}

void CTheScripts::InitialiseConnectLodObjects(UInt16 ArrayIndex)
{
    ScriptConnectLodsObjects[ArrayIndex].Object1ID = -1;
    ScriptConnectLodsObjects[ArrayIndex].Object2ID = -1;
}

// the loop's padding is a 2-byte lea ecx, [ecx] where cl's is 3 bytes, and a second ret follows: protection-rewritten
void CTheScripts::InitialiseAllConnectLodObjects()
{
    UInt16 loop;

    for (loop = 0; loop < 10; loop++)
    {
        InitialiseConnectLodObjects(loop);
    }
}

#ifdef NONMATCHING
// the original keeps free_index on the stack (push ecx) and the loop counter in ebp, reading each Object1ID into ecx,
// where cl keeps it in edx; its pool flag reads are [edi + edx] where cl's are [edx + edi], and its loop padding is a
// 2-byte lea ebx, [ebx], both protection-rewritten
// one loop on PC, where Android looks for the pair and for a free slot in two
void CTheScripts::AddToListOfConnectedLodObjects(CObject *pObject1, CObject *pObject2)
{
    int32 free_index, loop;

    Int32 Obj1Id = CPools::GetObjectPool().GetIndex(pObject1);
    Int32 Obj2Id = CPools::GetObjectPool().GetIndex(pObject2);

    free_index = -1;
    for (loop = 0; loop < 10; loop++)
    {
        if (ScriptConnectLodsObjects[loop].Object1ID == Obj1Id && ScriptConnectLodsObjects[loop].Object2ID == Obj2Id)
        {
            return;
        }
        if (ScriptConnectLodsObjects[loop].Object1ID == -1)
        {
            free_index = loop;
        }
    }

    if (free_index != -1)
    {
        ScriptConnectLodsObjects[free_index].Object1ID = Obj1Id;
        ScriptConnectLodsObjects[free_index].Object2ID = Obj2Id;
    }
}
#endif

// cmp [edx + eax], cl where cl has [eax + edx]: a base and index the copy protection turned round
// PC tests neither object and returns nothing, where Android returns whether both exist
void CTheScripts::ScriptConnectLodsFunction(Int32 ObjectId1, Int32 ObjectId2)
{
    CObject *pObj = CPools::GetObjectPool().GetAt(ObjectId1);
    CObject *pSecondObj = CPools::GetObjectPool().GetAt(ObjectId2);

    pObj->SetLod(pSecondObj);
    pSecondObj->AddLodChild();
    CWorld::Remove(pSecondObj);
    pSecondObj->SetupBigBuilding();
    CWorld::Add(pSecondObj);
}

#ifdef NONMATCHING
// Only GET_CLOSEST_STEALABLE_OBJECT's setup differs (52 bytes): the original stores and reloads Radius, and stores
// ClosestDist and the search centre's first two members, two instructions earlier among the call's pushes. The same
// instructions and frame slots otherwise; statement and declaration orders, initialised declarations, 2.0f * Radius and
// a named centre changed nothing or moved the frame.
// Android's, with PC's differences: the compare flags of 2116 to 2119, 2138, 2145, 2151, 2170 and 2199 are cleared
// first and set when true; 2161 and 2162 leave the parameter count alone for any other command; 2111 copies the up
// vector, 2115 reads the variable's address before the copy, 2173's sequence defaults to -1, and 2187 divides by a
// constant variable (cl turns a division by a literal into a product)
Int8 CRunningScript::ProcessCommands2100To2199(Int32 CurrCommand)
{
    Int16 ZoneIndex;
    Char ZoneLabel[10];
    CPed *pPed, *pSecondPed;
    CVehicle *pVehicle, *pTrailer;
    CObject *pObj;
    CPlayerInfo *pPlayer;
    float NewX, NewY, NewZ;
    float XComponent, YComponent, ZComponent;
    Bool8 LatestCmpFlagResult;
    CVector TempVec, vecTarget;
    Int32 *pGlobalVar;
    CZone *pZone;
    CTask *pTask;
    float FloatDamage;
    float fRadius;
    UInt8 MaxPossibleParametersForThisCommand;
    UInt32 loop;
    Int32 JumpAddress;
    Int32 ModelIndex;
    Int32 EntryExitID;
    CEntryExit *pEntryExit;
    UInt16 GlobalVarIndex;
    CVector TempCoors;
    Char ScriptBrainName[10];
    Char AnimName[24];
    CAnimBlendAssociation *pAnim;
    Char ClothesTextureName[16];
    Char ClothesModelName[16];
    float temp_float;
    Int32 FXSystemIndex, ActualIndex;

    switch (CurrCommand)
    {
    case 2100:  // COMMAND_DO_CAMERA_BUMP
        CollectParameters(2);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        TheCamera.Cams[TheCamera.ActiveCam].DoCamBump(NewX, NewY);
        return 0;
    case 2101:  // COMMAND_GET_CURRENT_DATE
        ScriptParams[0] = CClock::ms_nGameClockDays;
        ScriptParams[1] = CClock::ms_nGameClockMonths;
        StoreParameters(2);
        return 0;
    case 2102:  // COMMAND_SET_OBJECT_ANIM_SPEED
        CollectParameters(1);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        ReadTextLabelFromScript(AnimName, 24);
        pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pObj->m_pRwObject, AnimName);
        CollectParameters(1);
        if (pAnim)
        {
            pAnim->SetSpeed(*(float *)&ScriptParams[0]);
        }
        return 0;
    case 2103:  // COMMAND_IS_OBJECT_PLAYING_ANIM
        CollectParameters(1);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        ReadTextLabelFromScript(AnimName, 24);
        LatestCmpFlagResult = FALSE;
        if (pObj->m_pRwObject && RwObjectGetType(pObj->m_pRwObject) == rpCLUMP &&
            RpAnimBlendClumpIsInitialized((RpClump *)pObj->m_pRwObject))
        {
            if (RpAnimBlendClumpGetAssociation((RpClump *)pObj->m_pRwObject, AnimName))
            {
                LatestCmpFlagResult = TRUE;
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2104:  // COMMAND_SET_OBJECT_ANIM_PLAYING_FLAG
        return 0;
    case 2105:  // COMMAND_GET_OBJECT_ANIM_CURRENT_TIME
        CollectParameters(1);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        ReadTextLabelFromScript(AnimName, 24);
        pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pObj->m_pRwObject, AnimName);
        temp_float = 0.0f;
        if (pAnim)
        {
            temp_float = pAnim->GetCurrentTime();
            temp_float = temp_float / pAnim->GetTotalTime();
        }
        ScriptParams[0] = *(Int32 *)&temp_float;
        StoreParameters(1);
        return 0;
    case 2106:  // COMMAND_SET_OBJECT_ANIM_CURRENT_TIME
        CollectParameters(1);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        ReadTextLabelFromScript(AnimName, 24);
        pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pObj->m_pRwObject, AnimName);
        CollectParameters(1);
        if (pAnim)
        {
            pAnim->SetCurrentTime(*(float *)&ScriptParams[0] * pAnim->GetTotalTime());
        }
        return 0;
    case 2107:  // COMMAND_GET_OBJECT_ANIM_TOTAL_TIME
        return 0;
    case 2108:  // COMMAND_SET_CHAR_VELOCITY
        CollectParameters(4);
        CPools::GetPedPool().GetAt(ScriptParams[0])->SetMoveSpeed(*(float *)&ScriptParams[1] / 50.0f,
                                                                  *(float *)&ScriptParams[2] / 50.0f,
                                                                  *(float *)&ScriptParams[3] / 50.0f);
        return 0;
    case 2109:  // COMMAND_GET_CHAR_VELOCITY
    {
        CollectParameters(1);
        const CVector &TempVel = CPools::GetPedPool().GetAt(ScriptParams[0])->GetMoveSpeed();
        *(float *)&ScriptParams[0] = TempVel.x * 50.0f;
        *(float *)&ScriptParams[1] = TempVel.y * 50.0f;
        *(float *)&ScriptParams[2] = TempVel.z * 50.0f;
        StoreParameters(3);
    }
        return 0;
    case 2110:  // COMMAND_SET_CHAR_ROTATION
        CollectParameters(4);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        CWorld::Remove(pPed);
        pPed->SetOrientation(*(float *)&ScriptParams[1] * (PI / 180.0f), *(float *)&ScriptParams[2] * (PI / 180.0f),
                             *(float *)&ScriptParams[3] * (PI / 180.0f));
        CWorld::Add(pPed);
        return 0;
    case 2111:  // COMMAND_GET_CAR_UPRIGHT_VALUE
    {
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        CVector vCarUp = pVehicle->GetMatrix().GetUp();
        ScriptParams[0] = *(Int32 *)&vCarUp.z;
        StoreParameters(1);
    }
        return 0;
    case 2112:  // COMMAND_SET_VEHICLE_AREA_VISIBLE
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->SetAreaCode(ScriptParams[1]);
        return 0;
    case 2113:  // COMMAND_SELECT_WEAPONS_FOR_VEHICLE
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->m_SelectedWeapon = ScriptParams[1];
        return 0;
    case 2114:  // COMMAND_GET_CITY_PLAYER_IS_IN
        CollectParameters(1);
        ScriptParams[0] = CTheZones::GetLevelPlayerIsIn();
        StoreParameters(1);
        return 0;
    case 2115:  // COMMAND_GET_NAME_OF_ZONE
        CollectParameters(3);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        TempVec = CVector(NewX, NewY, NewZ);
        pZone = CTheZones::FindSmallestZoneForPosition(&TempVec, TRUE);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        strncpy((Char *)pGlobalVar, (Char *)&pZone->TextLabel, 8);
        return 0;
    case 2116:  // COMMAND_IS_VAR_TEXT_LABEL_EMPTY
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        LatestCmpFlagResult = FALSE;
        if (strcmp((Char *)pGlobalVar, "") == 0)
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2117:  // COMMAND_IS_LVAR_TEXT_LABEL_EMPTY
        pGlobalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        LatestCmpFlagResult = FALSE;
        if (strcmp((Char *)pGlobalVar, "") == 0)
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2118:  // COMMAND_IS_VAR_TEXT_LABEL16_EMPTY
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        LatestCmpFlagResult = FALSE;
        if (strcmp((Char *)pGlobalVar, "") == 0)
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2119:  // COMMAND_IS_LVAR_TEXT_LABEL16_EMPTY
        pGlobalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        LatestCmpFlagResult = FALSE;
        if (strcmp((Char *)pGlobalVar, "") == 0)
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2120:  // COMMAND_SWITCH
        return 0;
    case 2121:  // COMMAND_ENDSWITCH
        return 0;
    case 2122:  // COMMAND_CASE
        return 0;
    case 2123:  // COMMAND_DEFAULT
        return 0;
    case 2124:  // COMMAND_BREAK
        return 0;
    case 2125:  // COMMAND_ACTIVATE_INTERIOR_PEDS
        CollectParameters(1);
        if (ScriptParams[0])
        {
            g_interiorMan.ActivatePeds(TRUE);
        }
        else
        {
            g_interiorMan.ActivatePeds(FALSE);
        }
        return 0;
    case 2126:  // COMMAND_SET_VEHICLE_CAN_BE_TARGETTED
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            pVehicle->m_nVehicleFlags.bVehicleCanBeTargetted = TRUE;
        }
        else
        {
            pVehicle->m_nVehicleFlags.bVehicleCanBeTargetted = FALSE;
        }
        return 0;
    case 2127:  // COMMAND_GET_GROUP_LEADER
        return 0;
    case 2128:  // COMMAND_TASK_FOLLOW_FOOTSTEPS
        CollectParameters(2);
        pSecondPed = CPools::GetPedPool().GetAt(ScriptParams[1]);
        pTask = new CTaskComplexFollowPedFootsteps(pSecondPed);
        GivePedScriptedTask(ScriptParams[0], pTask, CurrCommand);
        return 0;
    case 2129:  // COMMAND_DAMAGE_CHAR
        CollectParameters(3);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        FloatDamage = (float)ScriptParams[1];
        if (ScriptParams[2])
        {
            if (FloatDamage <= pPed->m_nArmour)
            {
                pPed->m_nArmour -= FloatDamage;
                FloatDamage = 0.0f;
            }
            else
            {
                FloatDamage -= pPed->m_nArmour;
                pPed->m_nArmour = 0.0f;
            }
        }
        pPed->m_nHealth -= FloatDamage;
        if (pPed->m_nHealth <= 0.0f)
        {
            pPed->m_nHealth = 0.0f;
            CTask *pTask = new CTaskComplexDie(WEAPONTYPE_UNARMED, (AssocGroupId)0, ANIM_STD_KO_FRONT, 4.0f, 0.0f,
                                               false, false, 0, false);
            CEventScriptCommand event(TASK_PRIMARY_PRIMARY, pTask, false);
            pPed->GetPedIntelligence()->AddEvent(event, false);
        }
        return 0;
    case 2130:  // COMMAND_SET_CAR_CAN_BE_VISIBLY_DAMAGED
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            ((CAutomobile *)pVehicle)->m_nAutomobileFlags.bCanBeVisiblyDamaged = TRUE;
        }
        else
        {
            ((CAutomobile *)pVehicle)->m_nAutomobileFlags.bCanBeVisiblyDamaged = FALSE;
        }
        return 0;
    case 2131:  // COMMAND_SET_HELI_REACHED_TARGET_DISTANCE
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->AutoPilot.TargetReachedDist = ScriptParams[1];
        return 0;
    case 2133:  // COMMAND_GET_SOUND_LEVEL_AT_COORDS
        CollectParameters(4);
        if (ScriptParams[0] == -1)
        {
            pPed = NULL;
        }
        else
        {
            pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        }
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        TempVec = CVector(NewX, NewY, NewZ);
        *(float *)&ScriptParams[0] = GetEventGlobalGroup()->GetSoundLevel(pPed, TempVec);
        StoreParameters(1);
        return 0;
    case 2134:  // COMMAND_SET_CHAR_ALLOWED_TO_DUCK
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            pPed->m_nPedFlags.bNotAllowedToDuck = FALSE;
        }
        else
        {
            pPed->m_nPedFlags.bNotAllowedToDuck = TRUE;
        }
        return 0;
    case 2135:  // COMMAND_SET_WATER_CONFIGURATION
        return 0;
    case 2136:  // COMMAND_SET_HEADING_FOR_ATTACHED_PLAYER
        CollectParameters(3);
        CTheScripts::fCameraHeadingWhenPlayerIsAttached = *(float *)&ScriptParams[1] * (PI / 180.0f);
        CTheScripts::fCameraHeadingStepWhenPlayerIsAttached = *(float *)&ScriptParams[2] * (PI / 180.0f);
        return 0;
    case 2137:  // COMMAND_TASK_WALK_ALONGSIDE_CHAR
        CollectParameters(2);
        pSecondPed = CPools::GetPedPool().GetAt(ScriptParams[1]);
        pTask = new CTaskComplexWalkAlongsidePed(pSecondPed, 10.0f);
        GivePedScriptedTask(ScriptParams[0], pTask, CurrCommand);
        return 0;
    case 2138:  // COMMAND_CREATE_EMERGENCY_SERVICES_CAR
        CollectParameters(4);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        TempVec = CVector(NewX, NewY, NewZ);
        LatestCmpFlagResult = FALSE;
        if (CCarCtrl::ScriptGenerateOneEmergencyServicesCar(ScriptParams[0], TempVec))
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2139:  // COMMAND_TASK_KINDA_STAY_IN_SAME_PLACE
    {
        CollectParameters(2);
        const int iPedID = ScriptParams[0];

        if (-1 != iPedID)
        {
            pPed = CPools::GetPedPool().GetAt(iPedID);
            CTaskSimpleSetKindaStayInSamePlace task(ScriptParams[1] != 0);
            task.ProcessPed(pPed);
        }
        else
        {
            pTask = new CTaskSimpleSetKindaStayInSamePlace(ScriptParams[1] != 0);
            CTaskSequences::ms_taskSequence[CTaskSequences::ms_iActiveSequence].AddTask(pTask);
        }
    }
        return 0;
    case 2140:  // COMMAND_TASK_USE_ATTRACTOR_ADVANCED
        return 0;
    case 2141:  // COMMAND_TASK_FOLLOW_PATH_NODES_TO_COORD_SHOOTING
        return 0;
    case 2142:  // COMMAND_START_PLAYBACK_RECORDED_CAR_LOOPED
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        CVehicleRecording::StartPlaybackRecordedCar(pVehicle, ScriptParams[1], false, true);
        return 0;
    case 2143:  // COMMAND_START_PLAYBACK_RECORDED_CAR_USING_AI_LOOPED
        return 0;
    case 2144:  // COMMAND_SET_CHAR_AREA_VISIBLE
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pPed->SetAreaCode(ScriptParams[1]);
        // back outside: the ped no longer came in through an entry exit
        if (ScriptParams[1] == AREA_MAIN_MAP)
        {
            pPed->m_pLastEntryExit = NULL;
            if (pPed->IsPlayer())
            {
                CEntryExitManager::ClearEntryExitStack();
                CTimeCycle::StopExtraColour(false);
            }
        }
        return 0;
    case 2145:  // COMMAND_IS_ATTACHED_PLAYER_HEADING_ACHIEVED
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        if (CTheScripts::fCameraHeadingStepWhenPlayerIsAttached == 0.0f)
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2146:  // COMMAND_GET_MODEL_NAME_FOR_DEBUG_ONLY
        return 0;
    case 2147:  // COMMAND_TASK_USE_NEARBY_ENTRY_EXIT
        return 0;
    case 2148:  // COMMAND_ENABLE_ENTRY_EXIT_PLAYER_GROUP_WARPING
        CollectParameters(4);
        fRadius = *(float *)&ScriptParams[2];
        EntryExitID = CEntryExitManager::FindNearestEntryExit(
            CVector2D(*(float *)&ScriptParams[0], *(float *)&ScriptParams[1]), fRadius, -1);
        pEntryExit = CEntryExitManager::GetEntryExit(EntryExitID);
        if (ScriptParams[3])
        {
            pEntryExit->flags |= EEFLAG_WARP_GANG;
            if (pEntryExit->pLink)
            {
                pEntryExit->pLink->flags |= EEFLAG_WARP_GANG;
            }
        }
        else
        {
            pEntryExit->flags &= ~EEFLAG_WARP_GANG;
            if (pEntryExit->pLink)
            {
                pEntryExit->pLink->flags &= ~EEFLAG_WARP_GANG;
            }
        }
        return 0;
    case 2150:  // COMMAND_GET_CLOSEST_STEALABLE_OBJECT
    {
        Int16 NumOfEntities;
        CEntity *pEntityArray[16];
        CEntity *pClosestObj;
        float ClosestDist;
        CVector ObjPos, DiffVector;
        float Radius;
        float ObjDistance;

        CollectParameters(4);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        Radius = *(float *)&ScriptParams[3];
        pClosestObj = NULL;
        ClosestDist = Radius * 2.0f;
        CWorld::FindObjectsInRange(CVector(NewX, NewY, NewZ), Radius, true, &NumOfEntities, 16, pEntityArray, false,
                                   false, false, true, false);
        for (loop = 0; loop < NumOfEntities; loop++)
        {
            pObj = (CObject *)pEntityArray[loop];
            if (pObj->GetIsTypeObject() && pObj->m_nObjectFlags.bIsStealable)
            {
                ObjPos = pObj->GetPosition();
                DiffVector = ObjPos - CVector(NewX, NewY, NewZ);
                ObjDistance = DiffVector.Magnitude();
                if (ObjDistance < ClosestDist)
                {
                    pClosestObj = pObj;
                    ClosestDist = ObjDistance;
                }
            }
        }
        if (pClosestObj)
        {
            ScriptParams[0] = CPools::GetObjectPool().GetIndex((CObject *)pClosestObj);
        }
        else
        {
            ScriptParams[0] = -1;
        }
        StoreParameters(1);
    }
        return 0;
    case 2151:  // COMMAND_IS_PROCEDURAL_INTERIOR_ACTIVE
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        if (g_interiorMan.IsGroupActive(ScriptParams[0]))
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2152:  // COMMAND_CLEAR_THIS_VIEW_INTEGER_VARIABLE
        GlobalVarIndex = GetIndexOfGlobalVariable();
        return 0;
    case 2153:  // COMMAND_CLEAR_THIS_VIEW_FLOAT_VARIABLE
        GlobalVarIndex = GetIndexOfGlobalVariable();
        return 0;
    case 2154:  // COMMAND_CLEAR_ALL_VIEW_VARIABLES
        return 0;
    case 2155:  // COMMAND_CLEAR_THIS_INTEGER_WATCHPOINT
        GlobalVarIndex = GetIndexOfGlobalVariable();
        return 0;
    case 2156:  // COMMAND_CLEAR_THIS_FLOAT_WATCHPOINT
        GlobalVarIndex = GetIndexOfGlobalVariable();
        return 0;
    case 2157:  // COMMAND_CLEAR_ALL_BREAKPOINTS
        return 0;
    case 2158:  // COMMAND_CLEAR_ALL_WATCHPOINTS
        return 0;
    case 2159:  // COMMAND_IS_THIS_MODEL_A_TRAIN
        return 0;
    case 2160:  // COMMAND_GET_VEHICLE_CHAR_IS_STANDING_ON
        return 0;
    case 2161:  // COMMAND_SWITCH_START
    case 2162:  // COMMAND_SWITCH_CONTINUED
        // a script switch: SWITCH_START gives the value, the number of cases, whether there's a default and its
        // address, then up to 7 (value, address) pairs; each SWITCH_CONTINUED up to 9 more. Once all are read, jump
        // to the matching case's address
        if (CurrCommand == 2161)
        {
            CollectParameters(4);
            CTheScripts::ValueToCheckInSwitchStatement = ScriptParams[0];
            CTheScripts::NumberOfEntriesStillToReadForSwitch = ScriptParams[1] * 2;
            if (ScriptParams[2])
            {
                CTheScripts::SwitchDefaultExists = TRUE;
            }
            else
            {
                CTheScripts::SwitchDefaultExists = FALSE;
            }
            CTheScripts::SwitchDefaultAddress = ScriptParams[3];
            MaxPossibleParametersForThisCommand = 14;
        }
        else if (CurrCommand == 2162)
        {
            MaxPossibleParametersForThisCommand = 18;
        }
        CollectParameters(MaxPossibleParametersForThisCommand);
        if (CTheScripts::NumberOfEntriesStillToReadForSwitch > MaxPossibleParametersForThisCommand)
        {
            for (loop = 0; loop < MaxPossibleParametersForThisCommand; loop += 2)
            {
                CTheScripts::AddToSwitchJumpTable(ScriptParams[loop], ScriptParams[loop + 1]);
            }
            CTheScripts::NumberOfEntriesStillToReadForSwitch -= MaxPossibleParametersForThisCommand;
        }
        else
        {
            for (loop = 0; loop < CTheScripts::NumberOfEntriesStillToReadForSwitch; loop += 2)
            {
                CTheScripts::AddToSwitchJumpTable(ScriptParams[loop], ScriptParams[loop + 1]);
            }
            CTheScripts::NumberOfEntriesStillToReadForSwitch = 0;
        }
        if (CTheScripts::NumberOfEntriesStillToReadForSwitch == 0)
        {
            CTheScripts::UseSwitchJumpTable(&JumpAddress);
            UpdatePC(JumpAddress);
        }
        return 0;
    case 2163:  // COMMAND_REMOVE_CAR_RECORDING
        CollectParameters(1);
        CVehicleRecording::RemoveRecordingFile(ScriptParams[0]);
        return 0;
    case 2164:  // COMMAND_SET_ZONE_POPULATION_RACE
        ReadTextLabelFromScript(ZoneLabel, 8);
        CollectParameters(1);
        ZoneIndex = CTheZones::FindZoneByLabelAndReturnIndex(ZoneLabel, ZONE_INFORMATION);
        if (0 > ZoneIndex)
        {
            return 0;
        }
        CTheZones::ZoneInfoArray[CTheZones::NavigationZoneArray[ZoneIndex].ZoneInfoIndex].ZonePopulationRace =
            ScriptParams[0];
        return 0;
    case 2165:  // COMMAND_SET_OBJECT_ONLY_DAMAGED_BY_PLAYER
        CollectParameters(2);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            pObj->m_nPhysicalFlags.bOnlyDamagedByPlayer = TRUE;
        }
        else
        {
            pObj->m_nPhysicalFlags.bOnlyDamagedByPlayer = FALSE;
        }
        return 0;
    case 2166:  // COMMAND_CREATE_BIRDS
        CollectParameters(8);
        NewX = (float)ScriptParams[0];
        NewY = (float)ScriptParams[1];
        NewZ = (float)ScriptParams[2];
        XComponent = (float)ScriptParams[3];
        YComponent = (float)ScriptParams[4];
        ZComponent = (float)ScriptParams[5];
        TempVec = CVector(NewX, NewY, NewZ);
        vecTarget = CVector(XComponent, YComponent, ZComponent);
        CBirds::CreateNumberOfBirds(TempVec, vecTarget, ScriptParams[6], ScriptParams[7], false);
        return 0;
    case 2167:  // COMMAND_GET_VEHICLE_DIRT_LEVEL
        return 0;
    case 2168:  // COMMAND_SET_VEHICLE_DIRT_LEVEL
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->SetBodyDirtLevel(*(float *)&ScriptParams[1]);
        return 0;
    case 2169:  // COMMAND_SET_GANG_WARS_ACTIVE
        CollectParameters(1);
        if (ScriptParams[0])
        {
            CGangWars::SetGangWarsActive(true);
        }
        else
        {
            CGangWars::SetGangWarsActive(false);
        }
        return 0;
    case 2170:  // COMMAND_IS_GANG_WAR_GOING_ON
        LatestCmpFlagResult = FALSE;
        if (CGangWars::GangWarGoingOn())
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2171:  // COMMAND_GIVE_PLAYER_CLOTHES_OUTSIDE_SHOP
        CollectParameters(1);
        pPlayer = &CWorld::Players[ScriptParams[0]];
        ReadTextLabelFromScript(ClothesTextureName, 16);
        ReadTextLabelFromScript(ClothesModelName, 16);
        CollectParameters(1);
        pPlayer->PlayerPedData.m_pClothes->SetTextureAndModel(ClothesTextureName, ClothesModelName, ScriptParams[0]);
        CShopping::SetPlayerHasBought(CKeyGen::GetUppercaseKey(ClothesTextureName));
        return 0;
    case 2172:  // COMMAND_CLEAR_LOADED_SHOP
        CShopping::RemoveLoadedShop();
        return 0;
    case 2173:  // COMMAND_SET_GROUP_SEQUENCE
    {
        CollectParameters(2);
        const int iGroupID = CTheScripts::GetActualScriptThingIndex(ScriptParams[0], SCRIPT_THING_PED_GROUP);

        if (iGroupID >= 0 && iGroupID < CPedGroups::MAX_NUM_GROUPS)
        {
            int iSequenceID = -1;
            if (ScriptParams[1] != -1)
            {
                iSequenceID = CTheScripts::GetActualScriptThingIndex(ScriptParams[1], SCRIPT_THING_SEQUENCE_TASK);
            }
            CPedGroups::ms_groups[iGroupID].GetGroupIntelligence()->SetGroupSequenceTaskID(iSequenceID);
        }
    }
        return 0;
    case 2174:  // COMMAND_SET_CHAR_DROPS_WEAPONS_WHEN_DEAD
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            pPed->m_nPedFlags.bDoesntDropWeaponsWhenDead = FALSE;
        }
        else
        {
            pPed->m_nPedFlags.bDoesntDropWeaponsWhenDead = TRUE;
        }
        return 0;
    case 2175:  // COMMAND_SET_CHAR_NEVER_LEAVES_GROUP
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            pPed->m_nPedFlags.bNeverLeavesGroup = TRUE;
        }
        else
        {
            pPed->m_nPedFlags.bNeverLeavesGroup = FALSE;
        }
        return 0;
    case 2176:  // COMMAND_DRAW_RECT_WITH_TITLE
        return 0;
    case 2177:  // COMMAND_SET_PLAYER_FIRE_BUTTON
        CollectParameters(2);
        if (ScriptParams[1])
        {
            CPad::GetPad(ScriptParams[0])->bDisablePlayerFireWeapon = FALSE;
        }
        else
        {
            CPad::GetPad(ScriptParams[0])->bDisablePlayerFireWeapon = TRUE;
        }
        return 0;
    case 2178:  // COMMAND_SET_ATTRACTOR_RADIUS
        return 0;
    case 2179:  // COMMAND_ATTACH_FX_SYSTEM_TO_CHAR_BONE
        CollectParameters(3);
        FXSystemIndex = ScriptParams[0];
        pPed = CPools::GetPedPool().GetAt(ScriptParams[1]);
        ActualIndex = CTheScripts::GetActualScriptThingIndex(FXSystemIndex, SCRIPT_THING_EFFECT_SYSTEM);
        if (ActualIndex >= 0)
        {
            if (CTheScripts::ScriptEffectSystemArray[ActualIndex].pFXSystem)
            {
                CTheScripts::ScriptEffectSystemArray[ActualIndex].pFXSystem->AttachToBone(pPed, ScriptParams[2]);
            }
        }
        return 0;
    case 2180:  // COMMAND_REGISTER_ATTRACTOR_SCRIPT_BRAIN_FOR_CODE_USE
        CollectParameters(1);
        ScriptParams[0] = CTheScripts::StreamedScripts.GetProperIndexFromIndexUsedByScript(ScriptParams[0]);
        ReadTextLabelFromScript(ScriptBrainName, 8);
        CTheScripts::ScriptsForBrains.AddNewStreamedScriptBrainForCodeUse(ScriptParams[0], ScriptBrainName,
                                                                          CScriptsForBrains::CODE_ATTRACTOR_PED);
        return 0;
    case 2181:  // COMMAND_CONST_INT
        return 0;
    case 2182:  // COMMAND_CONST_FLOAT
        return 0;
    case 2183:  // COMMAND_SET_HEADING_LIMIT_FOR_ATTACHED_CHAR
        CollectParameters(3);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        temp_float = *(float *)&ScriptParams[2];
        pPed->m_nAttachLookDirn = ScriptParams[1];
        pPed->m_fAttachHeadingLimit = temp_float * (PI / 180.0f);
        return 0;
    case 2184:  // COMMAND_ADD_BLIP_FOR_DEAD_CHAR
    {
        int32 BlipIndex;

        CollectParameters(1);
        BlipIndex = CRadar::GetActualBlipArrayIndex(CollectNextParameterWithoutIncreasingPC());
        BlipIndex = CRadar::SetEntityBlip(BLIPTYPE_CHAR, ScriptParams[0], 1, BLIPDISPLAY_BOTH, ScriptName);
        CRadar::ChangeBlipScale(BlipIndex, 3);
        ScriptParams[0] = BlipIndex;
        StoreParameters(1);
    }
        return 0;
    case 2185:  // COMMAND_GET_DEAD_CHAR_COORDINATES
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pVehicle = NULL;
        if (pPed->m_nPedFlags.bInVehicle)
        {
            pVehicle = pPed->m_pMyVehicle;
        }
        if (pVehicle)
        {
            TempCoors = pVehicle->GetPosition();
        }
        else
        {
            pPed->GetBonePosition(TempCoors, BONETAG_PELVIS, false);
        }
        ScriptParams[0] = *(Int32 *)&TempCoors.x;
        ScriptParams[1] = *(Int32 *)&TempCoors.y;
        ScriptParams[2] = *(Int32 *)&TempCoors.z;
        StoreParameters(3);
        return 0;
    case 2186:  // COMMAND_TASK_PLAY_ANIM_WITH_FLAGS
        PlayAnimScriptCommand(CurrCommand);
        return 0;
    case 2187:  // COMMAND_SET_VEHICLE_AIR_RESISTANCE_MULTIPLIER
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        temp_float = *(float *)&ScriptParams[1];
        if (pVehicle->pHandling)
        {
            if (pVehicle->pHandling->fDragCoeff > 0.01f)
            {
                pVehicle->m_fAirResistance = pVehicle->pHandling->fDragCoeff / GAME_AIR_RESISTANCE_MASS * 0.5f;
            }
            else
            {
                pVehicle->m_fAirResistance = pVehicle->pHandling->fDragCoeff;
            }
            pVehicle->m_fAirResistance *= temp_float;
        }
        return 0;
    case 2188:  // COMMAND_SET_CAR_COORDINATES_NO_OFFSET
        CollectParameters(4);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        CCarCtrl::SetCoordsOfScriptCar(pVehicle, *(float *)&ScriptParams[1], *(float *)&ScriptParams[2],
                                       *(float *)&ScriptParams[3], FALSE, FALSE);
        return 0;
    case 2189:  // COMMAND_SET_USES_COLLISION_OF_CLOSEST_OBJECT_OF_TYPE
    {
        Int16 NumOfEntities;
        CEntity *pEntityArray[16];
        CEntity *pClosestObj;
        float ClosestDist;
        CVector ObjPos, DiffVector;
        float Radius;
        UInt16 loop;
        float ObjDistance;

        CollectParameters(6);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ <= -100.0f)
        {
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        }
        Radius = *(float *)&ScriptParams[3];
        pClosestObj = NULL;
        ClosestDist = Radius * 2.0f;
        ModelIndex = ScriptParams[4];
        if (ModelIndex < 0)
        {
            ModelIndex = -ModelIndex;
            ModelIndex = CTheScripts::UsedObjectArray[ModelIndex].Index;
        }
        CWorld::FindObjectsOfTypeInRange(ModelIndex, CVector(NewX, NewY, NewZ), Radius, true, &NumOfEntities, 16,
                                         pEntityArray, true, false, false, true, true);
        for (loop = 0; loop < NumOfEntities; loop++)
        {
            ObjPos = pEntityArray[loop]->GetPosition();
            DiffVector = ObjPos - CVector(NewX, NewY, NewZ);
            ObjDistance = DiffVector.Magnitude();
            if (ObjDistance < ClosestDist)
            {
                pClosestObj = pEntityArray[loop];
                ClosestDist = ObjDistance;
            }
        }
        if (pClosestObj)
        {
            if (ScriptParams[5])
            {
                pClosestObj->m_nFlags.bUsesCollision = TRUE;
            }
            else
            {
                pClosestObj->m_nFlags.bUsesCollision = FALSE;
            }
        }
    }
        return 0;
    case 2190:  // COMMAND_SET_TIME_ONE_DAY_FORWARD
        CClock::OffsetClockByADay(TRUE);
        return 0;
    case 2191:  // COMMAND_SET_TIME_ONE_DAY_BACK
        return 0;
    case 2192:  // COMMAND_SET_TIMER_BEEP_COUNTDOWN_TIME
    {
        UInt16 VarIndex = GetIndexOfGlobalVariable();
        CollectParameters(1);
        CUserDisplay::OnscnTimer.SetClockBeepCountdownSecs(VarIndex, ScriptParams[0]);
    }
        return 0;
    case 2193:  // COMMAND_TASK_SIT_IN_RESTAURANT
        return 0;
    case 2194:  // COMMAND_GET_RANDOM_ATTRACTOR_ON_CLOSEST_OBJECT_OF_TYPE
        return 0;
    case 2195:  // COMMAND_ATTACH_TRAILER_TO_CAB
        CollectParameters(2);
        pTrailer = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[1]);
        if (pTrailer && pVehicle)
        {
            pTrailer->SetTowLink(pVehicle, true);
        }
        return 0;
    case 2196:  // COMMAND_ADD_INTERESTING_ENTITY_FOR_CHAR
        return 0;
    case 2197:  // COMMAND_CLEAR_INTERESTING_ENTITIES_FOR_CHAR
        return 0;
    case 2198:  // COMMAND_GET_CLOSEST_ATTRACTOR
        return 0;
    case 2199:  // COMMAND_IS_VEHICLE_TOUCHING_OBJECT
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[1]);
        LatestCmpFlagResult = FALSE;
        if (pVehicle)
        {
            if (pVehicle->GetHasCollidedWith(pObj))
            {
                LatestCmpFlagResult = TRUE;
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    }
    return -1;
}
#endif
