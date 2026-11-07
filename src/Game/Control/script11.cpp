#include <new>
#include <string.h>
#include "script.h"
#include "../Core/Pools.h"
#include "../Core/World.h"
#include "../Objects/CutsceneObject.h"
#include "../Renderer/Streaming.h"

#define strcasecmp _stricmp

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

#ifdef NONMATCHING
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
#endif

#ifdef NONMATCHING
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
#endif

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

#ifdef NONMATCHING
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
#endif

void CStreamedScripts::ReInitialise()
{
    int32 i;

    for (i = 0; i < 82; i++)
    {
        ScriptStructures[i].NumberOfUsers = 0;
    }
}

#ifdef NONMATCHING
// lea esi, [ecx + eax + 8] where cl has [eax + ecx + 8]: a base and index the copy protection turned round
int32 CStreamedScripts::RegisterScript(const char *pName)
{
    strcpy(ScriptStructures[NumberOfStreamedScripts].Filename, pName);
    NumberOfStreamedScripts++;
    return NumberOfStreamedScripts - 1;
}
#endif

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

#ifdef NONMATCHING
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
#endif

#ifdef NONMATCHING
// [ecx + esi] where cl has [esi + ecx]: a base and index the copy protection turned round
void CStreamedScripts::RemoveStreamedScriptFromMemory(int32 StreamedScriptIndex)
{
    streamed_script_struct *pScript = &ScriptStructures[StreamedScriptIndex];

    delete[] pScript->pStreamedScriptMemory;
    pScript->pStreamedScriptMemory = NULL;
}
#endif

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

#ifdef NONMATCHING
// the loop's padding is a 2-byte lea ecx, [ecx] where cl's is 3 bytes, and a second ret follows: protection-rewritten
void CTheScripts::InitialiseAllConnectLodObjects()
{
    UInt16 loop;

    for (loop = 0; loop < 10; loop++)
    {
        InitialiseConnectLodObjects(loop);
    }
}
#endif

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

#ifdef NONMATCHING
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
#endif
