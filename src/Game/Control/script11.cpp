#include <new>
#include <string.h>
#include "script.h"
#include "carai.h"
#include "carctrl.h"
#include "darkel.h"
#include "entryexits.h"
#include "gamelogic.h"
#include "gangwars.h"
#include "onsctime.h"
#include "record.h"
#include "shopping.h"
#include "stuntjump.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/RpAnimBlend.h"
#include "../Clothes/clothes.h"
#include "../Core/Camera.h"
#include "../Core/Clock.h"
#include "../Core/Fire.h"
#include "../Core/KeyGen.h"
#include "../Core/ModelIndices.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/TimeCycle.h"
#include "../Core/World.h"
#include "../Core/ropes.h"
#include "../Core/player.h"
#include "../Core/user.h"
#include "../Core/zones.h"
#include "../Effects/fxSystem.h"
#include "../Event/EventGroup.h"
#include "../Event/Events.h"
#include "../FrontEnd/Radar.h"
#include "../Interiors/InteriorManager.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/copped.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/Shadows.h"
#include "../Renderer/birds.h"
#include "../Renderer/specialfx.h"
#include "../Task/TaskAnims.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskGoTo.h"
#include "../Task/TaskPartner.h"
#include "../Task/TaskPlayer.h"
#include "../Task/TaskSecondary.h"
#include "../Task/TaskSeekEntity.h"
#include "../Text/text.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Planes.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/WaterLevel.h"
#include "../Vehicles/handlingMgr.h"
#include "../Vehicles/train.h"

#define strcasecmp _stricmp

// Android's macro (Camera.cpp, Ped.cpp, PedIK.cpp...): its outer brackets change how cl schedules the product, and
// the original's conversions in this file need them
#define DEGTORAD(x) ((x) * PI / 180.0f)

// Android declares it in PedIntelligence.h with GetDecisionMakerTypes inline; PC calls it out of line (004684f0)
class CDecisionMakerTypes
{
public:
    static CDecisionMakerTypes *GetDecisionMakerTypes();
    int CopyDecisionMaker(const int index, const int iType, const Bool8 bDecisionMakerForMission);
};

// handlingMgr.h's in Android; handlingMgr.cpp has its own
static const float GAME_AIR_RESISTANCE_MASS = 1000.0f;

// From Android's source. PC's TASK_PLAY_ANIM and TASK_PLAY_ANIM_SECONDARY only collect their parameters,
// NON_INTERRUPTABLE clears its flag first, and the sequence test is >= 0. SecuROM moved it, hence equivalent.
void CRunningScript::PlayAnimScriptCommand(Int32 CurrCommand)
{
    Char AnimName[24], AnimGroupName[16];
    CTask *pTask;
    Bool8 bRepositionWhenFinished = FALSE;
    Bool8 bInterruptable = TRUE;

    CollectParameters(1);
    const int iPedID = ScriptParams[0];
    ReadTextLabelFromScript(AnimName, 24);
    ReadTextLabelFromScript(AnimGroupName, 16);

    switch (CurrCommand)
    {
    case 1541:  // COMMAND_TASK_PLAY_ANIM
    case 2586:  // COMMAND_TASK_PLAY_ANIM_SECONDARY
        CollectParameters(6);
        break;
    case 2066:  // COMMAND_TASK_PLAY_ANIM_NON_INTERRUPTABLE
        bInterruptable = FALSE;
        CollectParameters(6);
        break;
    case 2186:  // COMMAND_TASK_PLAY_ANIM_WITH_FLAGS
        CollectParameters(8);
        bInterruptable = (ScriptParams[6] != 0);
        bRepositionWhenFinished = (ScriptParams[7] != 0);
        break;
    }

    // ScriptParams: blend delta, loop, lock x, lock y, hold the last frame, time
    const float fBlendDelta = *(float *)&ScriptParams[0];
    const int iTime = ScriptParams[5];

    Int32 flags = ABA_FLAG_ISPARTIAL;
    if (ScriptParams[1] || (iTime > 0 && ScriptParams[4] == 0))
    {
        flags |= ABA_FLAG_ISLOOPED;
    }
    if (ScriptParams[2])
    {
        flags |= ABA_FLAG_CANEXTRACTVELOCITY;
    }
    if (ScriptParams[3])
    {
        flags |= ABA_FLAG_CANEXTRACTXVELOCITY;
    }
    if (ScriptParams[4] == 0)
    {
        flags |= ABA_FLAG_ISFINISHAUTOREMOVE;
    }
    if (CurrCommand == 2586)  // COMMAND_TASK_PLAY_ANIM_SECONDARY
    {
        flags |= ABA_FLAG_USER3;
    }

    bool bRunInSequence = false;
    if (CTaskSequences::ms_iActiveSequence >= 0)
    {
        bRunInSequence = true;
    }

    if (iTime > 0)
    {
        pTask = new CTaskSimpleRunNamedAnim(AnimName, AnimGroupName, flags, fBlendDelta, iTime, !bInterruptable,
                                            bRunInSequence, bRepositionWhenFinished, false);
    }
    else
    {
        pTask = new CTaskSimpleRunNamedAnim(AnimName, AnimGroupName, flags, fBlendDelta, -1, !bInterruptable,
                                            bRunInSequence, bRepositionWhenFinished, false);
    }

    if (CurrCommand == 2586)  // COMMAND_TASK_PLAY_ANIM_SECONDARY
    {
        // run the anim as the ped's secondary partial anim task
        CTask *pTaskSecond =
            new CTaskSimpleAffectSecondaryBehaviour(true, TASK_SECONDARY_PARTIAL_ANIM, pTask);
        pTask = pTaskSecond;
    }

    GivePedScriptedTask(iPedID, pTask, CurrCommand);
}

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
    int32 loop = 0, free_index = -1;

    while (loop < 75)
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
        loop++;
    }

    if (free_index != -1)
    {
        ScriptResources[free_index].ResourceIndex = Index;
        ScriptResources[free_index].ResourceType = Type;
        ScriptResources[free_index].pUsedBy = pScriptUsingThisResource;
    }
}

#ifdef NONMATCHING
// (free1, 2026-11-13) The end was NOT crack bytes: the original's `xor ecx, ecx; cmp ecx, edx; sbb al, al; inc al` (also
// in the cracked exe's .HOODLUM copy at 156b31d) is cl's code for the count tested as `<= 0` (or `> 0` with the returns
// the other way round); Android's `== 0` gives `test eax, eax; sete al`. With that, everything but the found_index test
// is the original's byte for byte. What's left is only SecuROM's `push eax; mov eax, -1; cmp esi, eax; lea ecx, [ecx];
// pop eax` for cl's `cmp esi, -1`, which `--equivalent` still refuses (`+ce: cmp esi, -1 against the original's push
// eax`): this is a tools case now, ready for `--equivalent` once it takes that sequence.
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: crack bytes only (rewritten.csv: moved), but
// `--equivalent` refuses the rewritten `push eax; mov eax, -1; cmp esi, eax; lea ecx, [ecx]; pop eax` (`+ce: cmp esi,
// -1 against the original's push eax`): a tools-level case, not a source one.
// (swp, 2026-11-12) Also tried: gp3b's gen.py with every adjacent swap and every move of a statement within its block
// (up to 8 places), with its other generators: nothing closer.
// (gp3a, 2026-11-12) Also tried: statement-level batch variants (adjacent swaps, sinks/hoists, tail-merge shapes,
// if/else arm swaps, call brackets per callee, accessor subsets, 1-7 valued-local probes): none closer.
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

    if (number_of_other_scripts_using_this_resource <= 0)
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
// (free2, 2026-11-13) Allocator log: the ReadInt32FromScript NewVar ranges of the three jumps and the size (ids 9-12)
// tie at prio 32 and are coloured in order, each preferring its predecessor's register (`prefer: eax:1`), so all take
// eax; the original's eax, ecx, esi, edx is the scratch rotation with no such preference. Reading straight into the
// program counter (`&ScriptSpace[ReadInt32FromScript(pc)]`) and `ScriptSpace + JumpTo` change nothing.
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: allocation of the jump chain (cl follows all
// three in eax before saving esi/edi); VC10 gives Steam's bytes, so the source is right for VC10.
// (tiny4, 2026-11-12) VC10 gives Steam's bytes for this source exactly (`dual.py --nonmatching`, a certain pair), so
// only cl 13's register choice for the three jumps is off (it isn't dual while cl 13 differs). Not moved (all 12) by:
// 1-8 valued-locals probes, `T x; x = e;` splits and joins, a copy of `this` first, the jumps as `ScriptSpace + JumpTo
// + 3`, the program counter initialised at its declaration, JumpTo declared first or UInt32, the size read into a
// local, name and index at function scope, Android's unused locals, the num read as Pad16, FindStreamedScriptQuiet.
// Also tried (gp3b, 2026-11-12, batch variants, ~770 compiled): a 2-round greedy over every gen.py generator (each
// statement moved within 10 of its place, swaps, call brackets, loop forms): nothing below 12 normalised instructions
// that keeps the reads in stream order (moving the Pad32 read ahead of the name gives 6 but reads the file wrongly).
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

// Equivalent, and dual: [esi + eax + 1Ch] where cl has [eax + esi + 1Ch], a base and index the copy protection turned
// round. The new memory goes to RwStreamRead from a local, which is what puts the store after its arguments
bool CStreamedScripts::LoadStreamedScript(RwStream *pStream, int32 StreamedScriptIndex)
{
    if (!CTheScripts::CheckStreamedScriptVersion(pStream, "UnKown"))
    {
        return false;
    }

    UInt8 *pMemory = new UInt8[ScriptStructures[StreamedScriptIndex].SizeInBytes];
    ScriptStructures[StreamedScriptIndex].pStreamedScriptMemory = pMemory;
    RwStreamRead(pStream, pMemory, ScriptStructures[StreamedScriptIndex].SizeInBytes);
    return true;
}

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
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: allocator: the original keeps free_index in
// memory (weight 0 or less) and the loop in ebp; here the loop is coloured first, into ecx.
// (gp3e, 2026-11-12) Statement generators (swap, else, lone brackets) and hand variants with combinations: free_index
// initialised at its declaration (18 normalised against 21; free_index still in a register, not the original's stack
// slot), Android's two loops (62), else-if for the free-slot test, int16 free_index or loop, a reference to the entry,
// an early return when no slot is free, a while loop: none keeps free_index in memory.
// the original keeps free_index on the stack (push ecx) and the loop counter in ebp, reading each Object1ID into ecx,
// where cl keeps it in edx; its pool flag reads are [edi + edx] where cl's are [edx + edi], and its loop padding is a
// 2-byte lea ebx, [ebx], both protection-rewritten
// one loop on PC, where Android looks for the pair and for a free slot in two
// dual.py --nonmatching (n4b): Steam's copy keeps both loop and free_index in memory ([ebp - 4], [ebp - 8]) where VC10
// keeps them in registers, so something kept the two locals off registers in the original too
// (md1, 2026-11-12) The allocator log has loop coloured before the loaded Object1ID and given ecx, where the original's
// loop is in ebp with ecx, edx, esi and edi all taken; GetIndex read in the loop's tests (for cl to hoist) is 205 bytes.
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
        ClosestDist = (Radius * 2.0f);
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

// ADD_STUNT_JUMP's end box only sums in the original's order (radius copied, end added) with DISPLAY_TEXT_WITH_FLOAT
// reading its position into Android's x and y locals: valued locals the whole function counts (1 to 12 more work).
// Android's, with PC's differences: 2044 has no line limit or aspect correction and keeps the screen coordinates as
// they are; 2015 and 2064 swap their bounds in place (2064 with Z too, where Android uses MIN and MAX); the compare
// flags of 2007, 2014, 2045, 2048, 2072, 2078 to 2080 and 2099 are set and cleared around the test; 2024 goes through
// the flag; 2037 tests m_nSpecialColModel > -1; 2069 clamps each member with two ifs; 2085 is an if-else chain;
// 2021 and 2022 default the index to -1 first and read the next parameter into a local; 2065 sets the vehicle in ifs,
// the in-car one tested on its own (a test that only changes the code), which keeps it in edi for a test before
// the join.
Int8 CRunningScript::ProcessCommands2000To2099(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CPed *pPed, *pSecondPed;
    CVehicle *pVehicle;
    float NewX, NewY, NewZ;
    CVector TempCoors, vecDiff, TempVec;
    CVector VelocityVector;
    float fRadius;
    float XComponent, YComponent, ZComponent;
    float MinX, MaxX, MinY, MaxY, MinZ, MaxZ;
    Int32 ModelIndex;
    Int32 ActualIndex;
    CObject *pObj, *pSecondObj;
    CPlayerInfo *pPlayer;
    char *pString;
    Char TextLabel[10];
    Char ScriptBrainName[10];
    Char LongTextLabel[18];
    Int32 *pGlobalVar;
    Int32 *pLocalVar;
    float fraction, temp_float;
    Int32 temp_int, fraction_int;
    Char AnimName[24], AnimGroupName[16];
    CTask *pTask, *pTask2;
    CRGBA tempRGBA;

    switch (CurrCommand)
    {
    case 2000:  // COMMAND_GET_CURRENT_DAY_OF_WEEK
        ScriptParams[0] = CClock::CurrentDay;
        StoreParameters(1);
        return 0;
    case 2001:  // COMMAND_SET_CURRENT_DAY_OF_WEEK
        return 0;
    case 2002:  // COMMAND_ACTIVATE_INTERIORS
        return 0;
    case 2003:  // COMMAND_REGISTER_SCRIPT_BRAIN_FOR_CODE_USE
        CollectParameters(1);
        ScriptParams[0] = CTheScripts::StreamedScripts.GetProperIndexFromIndexUsedByScript(ScriptParams[0]);
        ReadTextLabelFromScript(ScriptBrainName, 8);
        CTheScripts::ScriptsForBrains.AddNewStreamedScriptBrainForCodeUse(ScriptParams[0], ScriptBrainName,
                                                                          CScriptsForBrains::CODE_PED);
        return 0;
    case 2004:  // COMMAND_REGISTER_OBJECT_SCRIPT_BRAIN_FOR_CODE_USE
        return 0;
    case 2005:  // COMMAND_APPLY_FORCE_TO_CAR
        CollectParameters(7);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        TempVec.x = *(float *)&ScriptParams[1];
        TempVec.y = *(float *)&ScriptParams[2];
        TempVec.z = *(float *)&ScriptParams[3];
        TempCoors.x = *(float *)&ScriptParams[4];
        TempCoors.y = *(float *)&ScriptParams[5];
        TempCoors.z = *(float *)&ScriptParams[6];
        TempCoors += Multiply3x3(pVehicle->GetMatrix(), pVehicle->m_vecCOM);
        vecDiff = TempVec;
        vecDiff.Normalise();
        fRadius =
            1.0f /
            (1.0f / pVehicle->m_fMass +
             CrossProduct(TempCoors - Multiply3x3(pVehicle->GetMatrix(), pVehicle->m_vecCOM), vecDiff).MagnitudeSqr() /
                 pVehicle->m_fTurnMass);
        TempVec *= fRadius;
        pVehicle->ApplyForce(TempVec, TempCoors, true);
        return 0;
    case 2006:  // COMMAND_IS_INT_LVAR_EQUAL_TO_INT_VAR
        // the locals' names are the DWARF's, the other way round: pGlobalVar holds the LVAR operand
        pGlobalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        UpdateCompareFlag(*pLocalVar == *pGlobalVar);
        return 0;
    case 2007:  // COMMAND_IS_FLOAT_LVAR_EQUAL_TO_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        LatestCmpFlagResult = TRUE;
        if (*(float *)pLocalVar != *(float *)pGlobalVar)
        {
            LatestCmpFlagResult = FALSE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2010:  // COMMAND_ADD_TO_CAR_ROTATION_VELOCITY
        CollectParameters(4);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        TempVec = pVehicle->m_vecTurnSpeed;
        XComponent = *(float *)&ScriptParams[1];
        YComponent = *(float *)&ScriptParams[2];
        ZComponent = *(float *)&ScriptParams[3];
        XComponent /= 50.0f;
        YComponent /= 50.0f;
        ZComponent /= 50.0f;
        VelocityVector = CVector(XComponent, YComponent, ZComponent);
        VelocityVector = Multiply3x3(pVehicle->GetMatrix(), VelocityVector);
        TempVec.x += VelocityVector.x;
        TempVec.y += VelocityVector.y;
        TempVec.z += VelocityVector.z;
        if (pVehicle->m_nFlags.bIsStatic)
        {
            pVehicle->SetIsStatic(false);
            pVehicle->AddToMovingList();
        }
        pVehicle->SetTurnSpeed(TempVec);
        return 0;
    case 2011:  // COMMAND_SET_CAR_ROTATION_VELOCITY
        CollectParameters(4);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        XComponent = *(float *)&ScriptParams[1];
        YComponent = *(float *)&ScriptParams[2];
        ZComponent = *(float *)&ScriptParams[3];
        XComponent *= CTimer::GetTimeStep();
        YComponent *= CTimer::GetTimeStep();
        ZComponent *= CTimer::GetTimeStep();
        VelocityVector = CVector(XComponent, YComponent, ZComponent);
        VelocityVector = Multiply3x3(pVehicle->GetMatrix(), VelocityVector);
        if (pVehicle->m_nFlags.bIsStatic)
        {
            pVehicle->SetIsStatic(false);
            pVehicle->AddToMovingList();
        }
        pVehicle->SetTurnSpeed(VelocityVector.x / 50.0f, VelocityVector.y / 50.0f, VelocityVector.z / 50.0f);
        return 0;
    case 2012:  // COMMAND_GET_CAR_ROTATION_VELOCITY
        return 0;
    case 2013:  // COMMAND_SET_CHAR_SHOOT_RATE
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pPed->m_nShootRate = ScriptParams[1];
        return 0;
    case 2014:  // COMMAND_IS_MODEL_IN_CDIMAGE
        CollectParameters(1);
        ModelIndex = ScriptParams[0];
        if (ModelIndex < 0)
        {
            ModelIndex = -ModelIndex;
            ModelIndex = CTheScripts::UsedObjectArray[ModelIndex].Index;
        }
        LatestCmpFlagResult = FALSE;
        if (CStreaming::IsObjectInCdImage(ModelIndex))
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2015:  // COMMAND_REMOVE_OIL_PUDDLES_IN_AREA
        CollectParameters(4);
        MinX = *(float *)&ScriptParams[0];
        MinY = *(float *)&ScriptParams[1];
        MaxX = *(float *)&ScriptParams[2];
        MaxY = *(float *)&ScriptParams[3];
        if (MinX > MaxX)
        {
            temp_float = MinX;
            MinX = MaxX;
            MaxX = temp_float;
        }
        if (MinY > MaxY)
        {
            temp_float = MinY;
            MinY = MaxY;
            MaxY = temp_float;
        }
        CShadows::RemoveOilInArea(MinX, MaxX, MinY, MaxY);
        return 0;
    case 2016:  // COMMAND_SET_BLIP_AS_FRIENDLY
        CollectParameters(2);
        CRadar::SetBlipFriendly(ScriptParams[0], ScriptParams[1]);
        return 0;
    case 2017:  // COMMAND_TASK_SWIM_TO_COORD
    {
        CollectParameters(4);
        const int iPedID = ScriptParams[0];
        const float x = *(float *)&ScriptParams[1];
        const float y = *(float *)&ScriptParams[2];
        const float z = *(float *)&ScriptParams[3];
        CVector vTarget(x, y, z);

        pPed = NULL;
        if (iPedID != -1)
        {
            pPed = CPools::GetPedPool().GetAt(iPedID);
        }

        if (pPed && pPed->GetPedIntelligence()->GetTaskSwim())
        {
            pPed->GetPedIntelligence()->GetTaskSwim()->SetTargetPos(vTarget);
        }
        else
        {
            pTask = new CTaskSimpleSwim(&vTarget, NULL);
            GivePedScriptedTask(iPedID, pTask, CurrCommand);
        }
        return 0;
    }
    case 2018:  // COMMAND_TASK_GO_STRAIGHT_TO_COORD_WITHOUT_STOPPING
        return 0;
    case 2019:  // COMMAND_GET_BEAT_INFO_FOR_CURRENT_TRACK
        return 0;
    case 2020:  // COMMAND_GET_MODEL_DIMENSIONS
    {
        CollectParameters(1);
        ModelIndex = ScriptParams[0];
        if (ModelIndex < 0)
        {
            ModelIndex = -ModelIndex;
            ModelIndex = CTheScripts::UsedObjectArray[ModelIndex].Index;
        }
        CColModel &ColMod = CModelInfo::GetColModel(ModelIndex);
        TempVec = ColMod.GetBoundBox().m_vecMin;
        ScriptParams[0] = *(Int32 *)&TempVec.x;
        ScriptParams[1] = *(Int32 *)&TempVec.y;
        ScriptParams[2] = *(Int32 *)&TempVec.z;
        TempVec = ColMod.GetBoundBox().m_vecMax;
        ScriptParams[3] = *(Int32 *)&TempVec.x;
        ScriptParams[4] = *(Int32 *)&TempVec.y;
        ScriptParams[5] = *(Int32 *)&TempVec.z;
        StoreParameters(6);
        return 0;
    }
    case 2021:  // COMMAND_COPY_CHAR_DECISION_MAKER
    {
        CollectParameters(1);
        int iDecisionMakerIndex = -1;
        if (ScriptParams[0] != -1)
        {
            iDecisionMakerIndex = CTheScripts::GetActualScriptThingIndex(ScriptParams[0], SCRIPT_THING_DECISION_MAKER);
        }
        ActualIndex = CollectNextParameterWithoutIncreasingPC();
        CTheScripts::GetActualScriptThingIndex(ActualIndex, SCRIPT_THING_DECISION_MAKER);
        const int iCopy = CDecisionMakerTypes::GetDecisionMakerTypes()->CopyDecisionMaker(iDecisionMakerIndex, 0,
                                                                                          IsThisAMissionScript);
        ScriptParams[0] = CTheScripts::GetNewUniqueScriptThingIndex(iCopy, SCRIPT_THING_DECISION_MAKER);
        StoreParameters(1);
        if (IsThisAMissionScript)
        {
            CTheScripts::MissionCleanUp.AddEntityToList(ScriptParams[0], CLEANUP_DECISION_MAKER);
        }
        return 0;
    }
    case 2022:  // COMMAND_COPY_GROUP_DECISION_MAKER
    {
        CollectParameters(1);
        int iDecisionMakerIndex = -1;
        if (ScriptParams[0] != -1)
        {
            iDecisionMakerIndex = CTheScripts::GetActualScriptThingIndex(ScriptParams[0], SCRIPT_THING_DECISION_MAKER);
        }
        ActualIndex = CollectNextParameterWithoutIncreasingPC();
        CTheScripts::GetActualScriptThingIndex(ActualIndex, SCRIPT_THING_DECISION_MAKER);
        const int iCopy = CDecisionMakerTypes::GetDecisionMakerTypes()->CopyDecisionMaker(iDecisionMakerIndex, 1,
                                                                                          IsThisAMissionScript);
        ScriptParams[0] = CTheScripts::GetNewUniqueScriptThingIndex(iCopy, SCRIPT_THING_DECISION_MAKER);
        StoreParameters(1);
        if (IsThisAMissionScript)
        {
            CTheScripts::MissionCleanUp.AddEntityToList(ScriptParams[0], CLEANUP_DECISION_MAKER);
        }
        return 0;
    }
    case 2023:  // COMMAND_TASK_DRIVE_POINT_ROUTE_ADVANCED
    {
        CollectParameters(6);
        const int iPedID = ScriptParams[0];
        const int iVehicleID = ScriptParams[1];
        CVehicle *pVehicle = NULL;
        if (iVehicleID >= 0)
        {
            pVehicle = CPools::GetVehiclePool().GetAt(iVehicleID);
        }
        const float fCruiseSpeed = *(float *)&ScriptParams[2];
        const int iMode = ScriptParams[3];
        int iDesiredCarModel = ScriptParams[4];
        if (iDesiredCarModel == 0)
        {
            iDesiredCarModel = -1;
        }
        else if (iDesiredCarModel == 1)
        {
            iDesiredCarModel = 415;
        }
        const int iDrivingStyle = ScriptParams[5];
        CTask *pTask = new CTaskComplexDrivePointRoute(pVehicle, CTaskComplexFollowPointRoute::ms_pointRoute,
                                                       fCruiseSpeed, iMode, iDesiredCarModel, -1.0f, iDrivingStyle);
        GivePedScriptedTask(iPedID, pTask, CurrCommand);
        return 0;
    }
    case 2024:  // COMMAND_IS_RELATIONSHIP_SET
    {
        CollectParameters(3);
        const int iRelationshipType = ScriptParams[0];
        const int iPedType = ScriptParams[1];
        const int iAcquaintancePedType = ScriptParams[2];
        const uint32 nFlags = CPedType::GetPedTypeAcquaintances(iRelationshipType, iPedType);
        LatestCmpFlagResult = (nFlags & CPedType::GetPedFlag(iAcquaintancePedType)) != 0;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    }
    case 2025:  // COMMAND_HAS_CHAR_SPOTTED_CAR
        return 0;
    case 2026:  // COMMAND_SET_ROPE_HEIGHT_FOR_HELI
        return 0;
    case 2027:  // COMMAND_GET_ROPE_HEIGHT_FOR_HELI
        return 0;
    case 2028:  // COMMAND_IS_CAR_LOWRIDER
        return 0;
    case 2029:  // COMMAND_IS_PERFORMANCE_CAR
        return 0;
    case 2030:  // COMMAND_SET_CAR_ALWAYS_CREATE_SKIDS
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            pVehicle->m_nVehicleFlags.bAlwaysSkidMarks = true;
        }
        else
        {
            pVehicle->m_nVehicleFlags.bAlwaysSkidMarks = false;
        }
        return 0;
    case 2031:  // COMMAND_GET_CITY_FROM_COORDS
    {
        CollectParameters(3);
        const CVector tempVec(*(float *)&ScriptParams[0], *(float *)&ScriptParams[1], *(float *)&ScriptParams[2]);
        ScriptParams[0] = CTheZones::GetLevelFromPosition(&tempVec);
        StoreParameters(1);
        return 0;
    }
    case 2032:  // COMMAND_HAS_OBJECT_OF_TYPE_BEEN_SMASHED
    {
        int32 i;
        CollectParameters(5);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ <= -100.0f)
        {
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        }
        TempCoors = CVector(NewX, NewY, NewZ);
        fRadius = *(float *)&ScriptParams[3];
        ModelIndex = ScriptParams[4];
        if (ModelIndex < 0)
        {
            ModelIndex = -ModelIndex;
            ModelIndex = CTheScripts::UsedObjectArray[ModelIndex].Index;
        }
        LatestCmpFlagResult = FALSE;
        CObjectPool &ObjPool = CPools::GetObjectPool();
        CObject *pObject;
        i = ObjPool.GetSize();
        while ((i--) && !LatestCmpFlagResult)
        {
            pObject = ObjPool.GetSlot(i);
            if (pObject && pObject->m_nObjectFlags.bHasBeenShattered && pObject->GetModelIndex() == ModelIndex)
            {
                vecDiff = TempCoors - pObject->GetPosition();
                if (vecDiff.Magnitude() <= fRadius)
                {
                    LatestCmpFlagResult = TRUE;
                }
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    }
    case 2033:  // COMMAND_IS_PLAYER_PERFORMING_WHEELIE
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        pPlayer = &CWorld::Players[ScriptParams[0]];
        if (pPlayer->pPed->m_nPedFlags.bInVehicle)
        {
            if (pPlayer->pPed->m_pMyVehicle->GetVehicleAppearance() == APR_BIKE)
            {
                if (pPlayer->nBikeRearWheelCounter > 0)
                {
                    LatestCmpFlagResult = TRUE;
                }
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2034:  // COMMAND_IS_PLAYER_PERFORMING_STOPPIE
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        pPlayer = &CWorld::Players[ScriptParams[0]];
        if (pPlayer->pPed->m_nPedFlags.bInVehicle)
        {
            if (pPlayer->pPed->m_pMyVehicle->GetVehicleAppearance() == APR_BIKE)
            {
                if (pPlayer->nBikeFrontWheelCounter > 0)
                {
                    LatestCmpFlagResult = TRUE;
                }
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2035:  // COMMAND_SET_CHECKPOINT_COORDS
        CollectParameters(4);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        TempCoors = CVector(NewX, NewY, NewZ);
        ActualIndex = CTheScripts::GetActualScriptThingIndex(ScriptParams[0], SCRIPT_THING_CHECKPOINT);
        if (ActualIndex >= 0)
        {
            if (CTheScripts::ScriptCheckpointArray[ActualIndex].pCheckpoint)
            {
                CCheckpoints::UpdatePos(CTheScripts::ScriptCheckpointArray[ActualIndex].pCheckpoint->m_nIdentifier,
                                        TempCoors);
            }
        }
        return 0;
    case 2036:  // COMMAND_SET_ONSCREEN_TIMER_DISPLAY
        return 0;
    case 2037:  // COMMAND_CONTROL_CAR_HYDRAULICS
        CollectParameters(5);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (pVehicle->m_nSpecialColModel < 0)
        {
            pVehicle->GetSpecialColModel();
        }
        if (pVehicle->m_nSpecialColModel > -1)
        {
            CVehicle::m_aSpecialHydraulicData[pVehicle->m_nSpecialColModel].aScriptControl[0] =
                *(float *)&ScriptParams[1];
            CVehicle::m_aSpecialHydraulicData[pVehicle->m_nSpecialColModel].aScriptControl[1] =
                *(float *)&ScriptParams[2];
            CVehicle::m_aSpecialHydraulicData[pVehicle->m_nSpecialColModel].aScriptControl[2] =
                *(float *)&ScriptParams[3];
            CVehicle::m_aSpecialHydraulicData[pVehicle->m_nSpecialColModel].aScriptControl[3] =
                *(float *)&ScriptParams[4];
        }
        return 0;
    case 2038:  // COMMAND_GET_GROUP_SIZE
    {
        CollectParameters(1);
        const int iGroupID = CTheScripts::GetActualScriptThingIndex(ScriptParams[0], SCRIPT_THING_PED_GROUP);
        if (iGroupID >= 0 && iGroupID < CPedGroups::MAX_NUM_GROUPS)
        {
            const int iHasLeader = CPedGroups::ms_groups[iGroupID].GetGroupMembership()->GetLeader() ? 1 : 0;
            const int iNoOfFollowers =
                CPedGroups::ms_groups[iGroupID].GetGroupMembership()->CountMembersExcludingLeader();
            ScriptParams[0] = iHasLeader;
            ScriptParams[1] = iNoOfFollowers;
        }
        else
        {
            ScriptParams[0] = 0;
            ScriptParams[1] = 0;
        }
        StoreParameters(2);
        return 0;
    }
    case 2039:  // COMMAND_SET_OBJECT_COLLISION_DAMAGE_EFFECT
        CollectParameters(2);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            if (pObj->m_nStoredCollisionDamageEffect)
            {
                pObj->m_nCollisionDamageEffect = pObj->m_nStoredCollisionDamageEffect;
                pObj->m_nStoredCollisionDamageEffect = 0;
            }
        }
        else
        {
            if (pObj->m_nCollisionDamageEffect)
            {
                pObj->m_nStoredCollisionDamageEffect = pObj->m_nCollisionDamageEffect;
                pObj->m_nCollisionDamageEffect = 0;
            }
        }
        return 0;
    case 2040:  // COMMAND_SET_CAR_FOLLOW_CAR
        CollectParameters(3);
        CCarAI::TellCarToFollowOtherCar(CPools::GetVehiclePool().GetAt(ScriptParams[0]),
                                        CPools::GetVehiclePool().GetAt(ScriptParams[1]), *(float *)&ScriptParams[2]);
        return 0;
    case 2041:  // COMMAND_PLAYER_ENTERED_QUARRY_CRANE
        CRopes::GetPlayerToControlQuarryCrane();
        return 0;
    case 2042:  // COMMAND_PLAYER_ENTERED_LAS_VEGAS_CRANE
        CRopes::GetPlayerToControlLasVegasCrane();
        CWaterLevel::ScriptWaterFogToggle(false);
        return 0;
    case 2043:  // COMMAND_SWITCH_ENTRY_EXIT
        ReadTextLabelFromScript(TextLabel, 8);
        CollectParameters(1);
        if (ScriptParams[0])
        {
            CEntryExitManager::SetEnabledByName(TextLabel, true);
        }
        else
        {
            CEntryExitManager::SetEnabledByName(TextLabel, false);
        }
        return 0;
    case 2044:  // COMMAND_DISPLAY_TEXT_WITH_FLOAT
        CollectParameters(2);
        ReadTextLabelFromScript(TextLabel, 8);
        pString = TheText.Get(TextLabel);
        {
            // Android's locals, without its aspect correction
            float x = *(float *)&ScriptParams[0];
            float y = *(float *)&ScriptParams[1];
            CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextAtX = x;
            CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextAtY = y;
        }
        CollectParameters(2);
        temp_float = *(float *)&ScriptParams[0];
        temp_int = (Int32)temp_float;
        fraction = temp_float - temp_int;
        fraction_int = (Int32)(fraction * CMaths::Pow(10.0f, ScriptParams[1]));
        strncpy(CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextLabel, TextLabel,
                8);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].NumberToInsert1 = temp_int;
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].NumberToInsert2 = fraction_int;
        CTheScripts::NumberOfIntroTextLinesThisFrame++;
        return 0;
    case 2045:  // COMMAND_DOES_GROUP_EXIST
    {
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        const int iGroupID = CTheScripts::GetActualScriptThingIndex(ScriptParams[0], SCRIPT_THING_PED_GROUP);
        if (iGroupID >= 0 && iGroupID < CPedGroups::MAX_NUM_GROUPS)
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    }
    case 2046:  // COMMAND_GIVE_MELEE_ATTACK_TO_CHAR
        CollectParameters(3);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed->m_nExtraMeleeCombo != ScriptParams[1])
        {
            pPed->m_nExtraMeleeCombo = ScriptParams[1];
            pPed->m_nExtraMeleeComboFlags = 0;
        }
        switch (ScriptParams[2])
        {
        case 1:
            pPed->m_nExtraMeleeComboFlags = 0;
            break;
        case 2:
            pPed->m_nExtraMeleeComboFlags |= 0x1;
            break;
        case 3:
            pPed->m_nExtraMeleeComboFlags |= 0x2;
            break;
        case 4:
            pPed->m_nExtraMeleeComboFlags |= 0x4;
            break;
        case 5:
            pPed->m_nExtraMeleeComboFlags |= 0x8;
            break;
        case 6:
            pPed->m_nExtraMeleeComboFlags |= 0xf;
            break;
        }
        return 0;
    case 2047:  // COMMAND_SET_CAR_HYDRAULICS
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            pVehicle->AddVehicleUpgrade(MI_HYDRAULICS);
        }
        else
        {
            pVehicle->RemoveVehicleUpgrade(MI_HYDRAULICS);
        }
        return 0;
    case 2048:  // COMMAND_IS_2PLAYER_GAME_GOING_ON
        LatestCmpFlagResult = FALSE;
        if (CGameLogic::IsCoopGameGoingOn())
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2049:  // COMMAND_GET_CAMERA_FOV
        *(float *)&ScriptParams[0] = TheCamera.Cams[TheCamera.ActiveCam].FOV;
        StoreParameters(1);
        return 0;
    case 2051:  // COMMAND_DOES_CAR_HAVE_HYDRAULICS
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        if (pVehicle->GetVehicleType() == VEHICLE_TYPE_CAR)
        {
            if (pVehicle->hFlagsLocal & HF_HYDRAULICS_INSTALLED)
            {
                LatestCmpFlagResult = TRUE;
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2052:  // COMMAND_TASK_CHAR_SLIDE_TO_COORD_AND_PLAY_ANIM
    {
        CollectParameters(6);
        const int iPedID = ScriptParams[0];
        const float x = *(float *)&ScriptParams[1];
        const float y = *(float *)&ScriptParams[2];
        const float z = *(float *)&ScriptParams[3];
        const float heading = DEGTORAD(*(float *)&ScriptParams[4]);
        float speed = *(float *)&ScriptParams[5];
        if (speed < 0.0f)
        {
            speed = 0.1f;
        }
        ReadTextLabelFromScript(AnimName, 24);
        ReadTextLabelFromScript(AnimGroupName, 16);
        CollectParameters(6);
        const float fBlendDelta = *(float *)&ScriptParams[0];
        const int iTime = ScriptParams[5];
        Int32 flags = ABA_FLAG_ISPARTIAL;
        if (ScriptParams[1] || iTime > 0)
        {
            flags |= ABA_FLAG_ISLOOPED;
        }
        if (ScriptParams[2])
        {
            flags |= ABA_FLAG_CANEXTRACTVELOCITY;
        }
        if (ScriptParams[3])
        {
            flags |= ABA_FLAG_CANEXTRACTXVELOCITY;
        }
        if (ScriptParams[4] == 0)
        {
            flags |= ABA_FLAG_ISFINISHAUTOREMOVE;
        }
        bool bRunInSequence = false;
        if (CTaskSequences::ms_iActiveSequence >= 0)
        {
            bRunInSequence = true;
        }
        CVector v(x, y, z);
        CTaskComplexSequence *pTask = new CTaskComplexSequence;
        pTask->AddTask(new CTaskComplexGoToPointAndStandStill(
            PEDMOVE_WALK, v, CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
            CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, false, false));
        if (iTime > 0)
        {
            pTask->AddTask(new CTaskSimpleSlideToCoord(v, heading, speed, AnimName, AnimGroupName, flags, fBlendDelta,
                                                       bRunInSequence, iTime));
        }
        else
        {
            pTask->AddTask(new CTaskSimpleSlideToCoord(v, heading, speed, AnimName, AnimGroupName, flags, fBlendDelta,
                                                       bRunInSequence, -1));
        }
        GivePedScriptedTask(iPedID, pTask, CurrCommand);
        return 0;
    }
    case 2053:  // COMMAND_ALLOCATE_SCRIPT_TO_OBJECT
        return 0;
    case 2054:  // COMMAND_GET_TOTAL_NUMBER_OF_PEDS_KILLED_BY_PLAYER
        CollectParameters(1);
        ScriptParams[0] = CDarkel::FindTotalPedsKilledByPlayer(ScriptParams[0]);
        StoreParameters(1);
        return 0;
    case 2055:  // COMMAND_SET_TWO_PLAYER_CAM_MODE_SAME_CAR_SHOOTING
        return 0;
    case 2056:  // COMMAND_SET_TWO_PLAYER_CAM_MODE_SAME_CAR_NO_SHOOTING
        return 0;
    case 2057:  // COMMAND_SET_TWO_PLAYER_CAM_MODE_NOT_BOTH_IN_CAR
        return 0;
    case 2058:  // COMMAND_GET_LEVEL_DESIGN_COORDS_FOR_OBJECT
        CollectParameters(2);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        TempCoors = pObj->FindTriggerPointCoors(ScriptParams[1]);
        ScriptParams[0] = *(Int32 *)&TempCoors.x;
        ScriptParams[1] = *(Int32 *)&TempCoors.y;
        ScriptParams[2] = *(Int32 *)&TempCoors.z;
        StoreParameters(3);
        return 0;
    case 2059:  // COMMAND_SAVE_TEXT_LABEL_TO_DEBUG_FILE
        ReadTextLabelFromScript(LongTextLabel, 16);
        return 0;
    case 2060:  // COMMAND_GET_CHAR_BREATH
        return 0;
    case 2061:  // COMMAND_SET_CHAR_BREATH
        return 0;
    case 2062:  // COMMAND_GET_CHAR_HIGHEST_PRIORITY_EVENT
    {
        CollectParameters(1);
        const int iPedID = ScriptParams[0];
        pPed = CPools::GetPedPool().GetAt(iPedID);
        const int iEventType = pPed->GetPedIntelligence()->m_iHighestPriorityEventType;
        ScriptParams[0] = iEventType;
        StoreParameters(1);
        return 0;
    }
    case 2063:  // COMMAND_ARE_PATHS_LOADED_FOR_CAR
        return 0;
    case 2064:  // COMMAND_GET_PARKING_NODE_IN_AREA
        CollectParameters(6);
        MinX = *(float *)&ScriptParams[0];
        MinY = *(float *)&ScriptParams[1];
        MinZ = *(float *)&ScriptParams[2];
        MaxX = *(float *)&ScriptParams[3];
        MaxY = *(float *)&ScriptParams[4];
        MaxZ = *(float *)&ScriptParams[5];
        if (MinX > MaxX)
        {
            temp_float = MinX;
            MinX = MaxX;
            MaxX = temp_float;
        }
        if (MinY > MaxY)
        {
            temp_float = MinY;
            MinY = MaxY;
            MaxY = temp_float;
        }
        if (MinZ > MaxZ)
        {
            temp_float = MinZ;
            MinZ = MaxZ;
            MaxZ = temp_float;
        }
        TempVec = ThePaths.FindParkingNodeInArea(MinX, MaxX, MinY, MaxY, MinZ, MaxZ);
        ScriptParams[0] = *(Int32 *)&TempVec.x;
        ScriptParams[1] = *(Int32 *)&TempVec.y;
        ScriptParams[2] = *(Int32 *)&TempVec.z;
        StoreParameters(3);
        return 0;
    case 2065:  // COMMAND_GET_CAR_CHAR_IS_USING
    {
        CVehicle *pVehicle;
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed->m_nPedFlags.bInVehicle)
        {
            if (pPed->m_pMyVehicle)
            {
                pVehicle = pPed->m_pMyVehicle;
            }
            else
            {
                pVehicle = NULL;
            }
        }
        else
        {
            pTask = pPed->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER);
            if (pTask == NULL)
            {
                pTask =
                    pPed->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER);
            }
            if (pTask)
            {
                pVehicle = ((CTaskComplexEnterCar *)pTask)->GetTargetVehicle();
            }
            else
            {
                pVehicle = NULL;
            }
        }
        if (pVehicle)
        {
            ScriptParams[0] = CPools::GetVehiclePool().GetIndex(pVehicle);
        }
        else
        {
            ScriptParams[0] = -1;
        }
        StoreParameters(1);
    }
        return 0;
    case 2066:  // COMMAND_TASK_PLAY_ANIM_NON_INTERRUPTABLE
        PlayAnimScriptCommand(CurrCommand);
        return 0;
    case 2067:  // COMMAND_FORCE_NEXT_DIE_ANIM
        return 0;
    case 2068:  // COMMAND_ADD_STUNT_JUMP
    {
        CollectParameters(16);
        CVector vStart(*(float *)&ScriptParams[0], *(float *)&ScriptParams[1], *(float *)&ScriptParams[2]);
        CVector vStartRadius(*(float *)&ScriptParams[3], *(float *)&ScriptParams[4], *(float *)&ScriptParams[5]);
        CBoundBox bbStartBox(vStart - vStartRadius, vStart + vStartRadius);
        CVector vEnd(*(float *)&ScriptParams[6], *(float *)&ScriptParams[7], *(float *)&ScriptParams[8]);
        CVector vEndRadius(*(float *)&ScriptParams[9], *(float *)&ScriptParams[10], *(float *)&ScriptParams[11]);
        CBoundBox bbEndBox(vEnd - vEndRadius, vEnd + vEndRadius);
        NewX = *(float *)&ScriptParams[12];
        NewY = *(float *)&ScriptParams[13];
        NewZ = *(float *)&ScriptParams[14];
        CStuntJumpManager::AddOne(bbStartBox, bbEndBox, CVector(NewX, NewY, NewZ), ScriptParams[15]);
        return 0;
    }
    case 2069:  // COMMAND_SET_OBJECT_COORDINATES_AND_VELOCITY
        CollectParameters(4);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        if (NewZ <= -100.0f)
        {
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        }
        pObj->SetMoveSpeed((CVector(NewX, NewY, NewZ) - pObj->GetPosition()) / CTimer::GetTimeStep());
        if (pObj->m_vecMoveSpeed.x < -1.0f)
        {
            pObj->m_vecMoveSpeed.x = -1.0f;
        }
        if (pObj->m_vecMoveSpeed.x > 1.0f)
        {
            pObj->m_vecMoveSpeed.x = 1.0f;
        }
        if (pObj->m_vecMoveSpeed.y < -1.0f)
        {
            pObj->m_vecMoveSpeed.y = -1.0f;
        }
        if (pObj->m_vecMoveSpeed.y > 1.0f)
        {
            pObj->m_vecMoveSpeed.y = 1.0f;
        }
        if (pObj->m_vecMoveSpeed.z < -1.0f)
        {
            pObj->m_vecMoveSpeed.z = -1.0f;
        }
        if (pObj->m_vecMoveSpeed.z > 1.0f)
        {
            pObj->m_vecMoveSpeed.z = 1.0f;
        }
        MarkSurroundingEntitiesForCollisionWithTrain(CVector(NewX, NewY, NewZ), 25.0f, pObj, false);
        pObj->Teleport(CVector(NewX, NewY, NewZ), false);
        CTheScripts::ClearSpaceForMissionEntity(CVector(NewX, NewY, NewZ), pObj);
        return 0;
    case 2070:  // COMMAND_SET_CHAR_KINDA_STAY_IN_SAME_PLACE
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            pPed->SetKindaStayInSamePlaceFlag(true);
        }
        else
        {
            pPed->SetKindaStayInSamePlaceFlag(false);
        }
        return 0;
    case 2071:  // COMMAND_TASK_FOLLOW_PATROL_ROUTE
    {
        CollectParameters(3);
        const int iPedID = ScriptParams[0];
        const int iMoveState = ScriptParams[1];
        const int iMode = ScriptParams[2];
        CTask *pTask = new CTaskComplexFollowPatrolRoute(iMoveState, CTaskComplexFollowPatrolRoute::ms_patrolRoute,
                                                         iMode, CTaskComplexFollowPatrolRoute::ms_fTargetRadius,
                                                         CTaskComplexFollowPatrolRoute::ms_fSlowDownDistance);
        GivePedScriptedTask(iPedID, pTask, CurrCommand);
        return 0;
    }
    case 2072:  // COMMAND_IS_CHAR_IN_AIR
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        if (pPed->m_nPedFlags.bIsInTheAir)
        {
            LatestCmpFlagResult = TRUE;
        }
        else if (!pPed->m_nPedFlags.bIsStanding &&
                 (pPed->m_nPedFlags.bKnockedUpIntoAir || pPed->m_nPedFlags.bKnockedOffBike))
        {
            if (pPed->GetPedIntelligence()->GetTaskActiveSimplest() &&
                pPed->GetPedIntelligence()->GetTaskActiveSimplest()->GetTaskType() == CTaskTypes::TASK_SIMPLE_FALL)
            {
                LatestCmpFlagResult = TRUE;
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2073:  // COMMAND_GET_CHAR_HEIGHT_ABOVE_GROUND
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        TempCoors = pPed->GetPosition();
        temp_float = CWorld::FindGroundZFor3DCoord(TempCoors.x, TempCoors.y, TempCoors.z, NULL, NULL);
        temp_float = TempCoors.z - temp_float;
        *(float *)&ScriptParams[0] = temp_float;
        StoreParameters(1);
        return 0;
    case 2074:  // COMMAND_SET_CHAR_WEAPON_SKILL
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pPed->m_nWeaponSkill = ScriptParams[1];
        return 0;
    case 2075:  // COMMAND_ARE_PATHS_LOADED_IN_AREA
        return 0;
    case 2076:  // COMMAND_SET_TEXT_EDGE
        CollectParameters(5);
        tempRGBA = CRGBA(ScriptParams[1], ScriptParams[2], ScriptParams[3], ScriptParams[4]);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextDropShadowColour = tempRGBA;
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextEdge = ScriptParams[0];
        return 0;
    case 2077:  // COMMAND_SET_CAR_ENGINE_BROKEN
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            pVehicle->m_nVehicleFlags.bEngineBroken = TRUE;
            pVehicle->m_nVehicleFlags.bEngineOn = FALSE;
        }
        else
        {
            pVehicle->m_nVehicleFlags.bEngineBroken = FALSE;
        }
        return 0;
    case 2078:  // COMMAND_IS_THIS_MODEL_A_BOAT
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        if (CModelInfo::IsBoatModel(ScriptParams[0]))
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2079:  // COMMAND_IS_THIS_MODEL_A_PLANE
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        if (CModelInfo::IsPlaneModel(ScriptParams[0]))
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2080:  // COMMAND_IS_THIS_MODEL_A_HELI
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        if (CModelInfo::IsHeliModel(ScriptParams[0]))
        {
            LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2081:  // COMMAND_IS_3D_COORD_IN_ZONE
        return 0;
    case 2082:  // COMMAND_SET_FIRST_PERSON_IN_CAR_CAMERA_MODE
        CollectParameters(1);
        if (ScriptParams[0])
        {
            TheCamera.m_bDisableFirstPersonInCar = FALSE;
        }
        else
        {
            TheCamera.m_bDisableFirstPersonInCar = TRUE;
            TheCamera.m_nCarZoom = ZOOM_TWO;
        }
        return 0;
    case 2083:  // COMMAND_TASK_GREET_PARTNER
        CollectParameters(4);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pSecondPed = CPools::GetPedPool().GetAt(ScriptParams[1]);
        temp_float = *(float *)&ScriptParams[2];
        pTask = new CTaskComplexPartnerGreet((char *)"COMMAND_TASK_GREET_PARTNER", pSecondPed, true, temp_float,
                                             ScriptParams[3], CVector(0.0f, 0.0f, 0.0f));
        GivePedScriptedTask(ScriptParams[0], pTask, CurrCommand);
        pTask2 = new CTaskComplexPartnerGreet((char *)"COMMAND_TASK_GREET_PARTNER", pPed, false, temp_float,
                                              ScriptParams[3], CVector(0.0f, 0.0f, 0.0f));
        GivePedScriptedTask(ScriptParams[1], pTask2, CurrCommand);
        return 0;
    case 2084:  // COMMAND_GET_CLOSEST_PICKUP_COORDS_TO_COORD
        return 0;
    case 2085:  // COMMAND_SET_HELI_BLADES_FULL_SPEED
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (pVehicle->GetVehicleType() == VEHICLE_TYPE_HELI)
        {
            // a heli keeps its rotor speed in m_aWheelAngularVelocity[1]
            ((CAutomobile *)pVehicle)->m_aWheelAngularVelocity[1] = 0.22f;
        }
        else if (pVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE)
        {
            ((CPlane *)pVehicle)->m_fEngineSpeed = 0.18f;
        }
        return 0;
    case 2086:  // COMMAND_DISPLAY_HUD
        CollectParameters(1);
        CTheScripts::bDisplayHud = (ScriptParams[0] != 0);
        return 0;
    case 2087:  // COMMAND_CONNECT_LODS
        CollectParameters(2);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        pSecondObj = CPools::GetObjectPool().GetAt(ScriptParams[1]);
        CTheScripts::ScriptConnectLodsFunction(ScriptParams[0], ScriptParams[1]);
        CTheScripts::AddToListOfConnectedLodObjects(pObj, pSecondObj);
        return 0;
    case 2088:  // COMMAND_SET_MAX_FIRE_GENERATIONS
        CollectParameters(1);
        gFireManager.m_nMaxGenerationsAllowed = ScriptParams[0];
        return 0;
    case 2089:  // COMMAND_TASK_DIE_NAMED_ANIM
    {
        CollectParameters(1);
        const int iPedID = ScriptParams[0];
        ReadTextLabelFromScript(AnimName, 24);
        ReadTextLabelFromScript(AnimGroupName, 16);
        CollectParameters(2);
        const float fBlendDelta = *(float *)&ScriptParams[0];
        Int32 flags = ABA_FLAG_ISPARTIAL;
        if (ScriptParams[1])
        {
            flags |= ABA_FLAG_CANEXTRACTVELOCITY | ABA_FLAG_CANEXTRACTXVELOCITY;
        }
        pTask = new CTaskSimpleDie(AnimName, AnimGroupName, flags, fBlendDelta, 1.0f);
        GivePedScriptedTask(iPedID, pTask, CurrCommand);
        return 0;
    }
    case 2090:  // COMMAND_SET_PLAYER_DUCK_BUTTON
        CollectParameters(2);
        if (ScriptParams[1])
        {
            CPad::GetPad(ScriptParams[0])->bDisablePlayerDuck = FALSE;
        }
        else
        {
            CPad::GetPad(ScriptParams[0])->bDisablePlayerDuck = TRUE;
        }
        return 0;
    case 2096:  // COMMAND_SET_POOL_TABLE_COORDS
        CollectParameters(6);
        MinX = *(float *)&ScriptParams[0];
        MinY = *(float *)&ScriptParams[1];
        MinZ = *(float *)&ScriptParams[2];
        MaxX = *(float *)&ScriptParams[3];
        MaxY = *(float *)&ScriptParams[4];
        MaxZ = *(float *)&ScriptParams[5];
        CWorld::SnookerTableMax = CVector(MaxX, MaxY, MaxZ);
        CWorld::SnookerTableMin = CVector(MinX, MinY, MinZ);
        return 0;
    case 2097:  // COMMAND_IS_AUDIO_BUILD
        UpdateCompareFlag(FALSE);
        return 0;
    case 2098:  // COMMAND_CLEAR_QUEUED_DIALOGUE
        return 0;
    case 2099:  // COMMAND_HAS_OBJECT_BEEN_PHOTOGRAPHED
        CollectParameters(1);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        if (pObj)
        {
            if (pObj->m_nObjectFlags.bHasBeenPhotographed)
            {
                LatestCmpFlagResult = TRUE;
                pObj->m_nObjectFlags.bHasBeenPhotographed = FALSE;
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    }
    return -1;
}
