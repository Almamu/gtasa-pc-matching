#include "script.h"
#include "../Animation/CutsceneMgr.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../FrontEnd/hud.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/copped.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedType.h"
#include "../Task/TaskBasic.h"
#include "../Vehicles/Vehicle.h"
#include <string.h>

typedef Int8 (CRunningScript::*ScriptFunction)(Int32);

static ScriptFunction processCommandFuncs[] = {
    &CRunningScript::ProcessCommands0To99,      &CRunningScript::ProcessCommands100To199,
    &CRunningScript::ProcessCommands200To299,   &CRunningScript::ProcessCommands300To399,
    &CRunningScript::ProcessCommands400To499,   &CRunningScript::ProcessCommands500To599,
    &CRunningScript::ProcessCommands600To699,   &CRunningScript::ProcessCommands700To799,
    &CRunningScript::ProcessCommands800To899,   &CRunningScript::ProcessCommands900To999,
    &CRunningScript::ProcessCommands1000To1099, &CRunningScript::ProcessCommands1100To1199,
    &CRunningScript::ProcessCommands1200To1299, &CRunningScript::ProcessCommands1300To1399,
    &CRunningScript::ProcessCommands1400To1499, &CRunningScript::ProcessCommands1500To1599,
    &CRunningScript::ProcessCommands1600To1699, &CRunningScript::ProcessCommands1700To1799,
    &CRunningScript::ProcessCommands1800To1899, &CRunningScript::ProcessCommands1900To1999,
    &CRunningScript::ProcessCommands2000To2099, &CRunningScript::ProcessCommands2100To2199,
    &CRunningScript::ProcessCommands2200To2299, &CRunningScript::ProcessCommands2300To2399,
    &CRunningScript::ProcessCommands2400To2499, &CRunningScript::ProcessCommands2500To2599,
    &CRunningScript::ProcessCommands2600To2699,
};

Int32 *CRunningScript::GetPointerToLocalVariable(UInt32 VarIndex)
{
    if (ThisMustBeTheOnlyMissionRunning)
    {
        return &CTheScripts::LocalVariablesForCurrentMission[VarIndex];
    }
    else
    {
        return &Locals[VarIndex];
    }
}

Int32 *CRunningScript::GetPointerToLocalArrayElement(UInt32 BaseAddress, UInt16 ElementNumber, UInt8 SizeOfEachElement)
{
    UInt32 VarIndex = BaseAddress + ElementNumber * SizeOfEachElement;

    if (ThisMustBeTheOnlyMissionRunning)
    {
        return &CTheScripts::LocalVariablesForCurrentMission[VarIndex];
    }
    else
    {
        return &Locals[VarIndex];
    }
}

void CRunningScript::ReadArrayInformation(Int32 bUpdatePC, UInt16 *pReturnArrayBaseAddress, Int32 *pReturnArrayIndex)
{
    UInt8 *TempPCPointer = PCPointer;
    UInt16 VarIndex;
    UInt16 ArrayInfo;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;

    *pReturnArrayBaseAddress = CTheScripts::ReadUInt16FromScript(TempPCPointer);
    VarIndex = CTheScripts::ReadUInt16FromScript(TempPCPointer);
    ArrayInfo = CTheScripts::ReadUInt16FromScript(TempPCPointer);
    if (ArrayInfo & 0x8000)
    {
        ArrayIndex = *(Int32 *)&CTheScripts::ScriptSpace[VarIndex];
    }
    else
    {
        pLocalVariable = GetPointerToLocalVariable(VarIndex);
        ArrayIndex = *pLocalVariable;
    }
    *pReturnArrayIndex = ArrayIndex;

    if (bUpdatePC)
    {
        PCPointer = TempPCPointer;
    }
}

void CRunningScript::ReadTextLabelFromScript(Char *pStringToFill, UInt8 MaxStringLength)
{
    Int8 ArgType;
    UInt16 VarIndex;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int16 LengthOfString;
    UInt8 CharLoop;
    Int32 *pLocalVariable;

    ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    switch (ArgType)
    {
    case 9:
        for (CharLoop = 0; CharLoop < 8; CharLoop++)
        {
            pStringToFill[CharLoop] = CTheScripts::ReadInt8FromScript(PCPointer);
        }
        break;
    case 10:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[VarIndex], 8);
        break;
    case 11:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        strncpy(pStringToFill, (Char *)GetPointerToLocalVariable(VarIndex), 8);
        break;
    case 12:
    case 18:
        ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
        if (ArgType == 12)
        {
            strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 8 * ArrayIndex], 8);
        }
        else
        {
            if (MaxStringLength < 16)
            {
                strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 16 * ArrayIndex],
                        MaxStringLength);
            }
            else
            {
                strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 16 * ArrayIndex], 16);
            }
        }
        break;
    case 13:
    case 19:
        ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
        if (ArgType == 13)
        {
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 2);
            strncpy(pStringToFill, (Char *)pLocalVariable, 8);
        }
        else
        {
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 4);
            if (MaxStringLength < 16)
            {
                strncpy(pStringToFill, (Char *)pLocalVariable, MaxStringLength);
            }
            else
            {
                strncpy(pStringToFill, (Char *)pLocalVariable, 16);
            }
        }
        break;
    case 14:
        LengthOfString = CTheScripts::ReadInt8FromScript(PCPointer);
        for (CharLoop = 0; CharLoop < LengthOfString; CharLoop++)
        {
            pStringToFill[CharLoop] = CTheScripts::ReadInt8FromScript(PCPointer);
        }
        for (CharLoop = LengthOfString; CharLoop < MaxStringLength; CharLoop++)
        {
            pStringToFill[CharLoop] = 0;
        }
        break;
    case 15:
        if (MaxStringLength < 16)
        {
            for (CharLoop = 0; CharLoop < MaxStringLength; CharLoop++)
            {
                pStringToFill[CharLoop] = CTheScripts::ReadInt8FromScript(PCPointer);
            }
            for (; CharLoop < 16; CharLoop++)
            {
                PCPointer++;
            }
        }
        else
        {
            for (CharLoop = 0; CharLoop < 16; CharLoop++)
            {
                pStringToFill[CharLoop] = CTheScripts::ReadInt8FromScript(PCPointer);
            }
        }
        break;
    case 16:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        if (MaxStringLength < 16)
        {
            strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[VarIndex], MaxStringLength);
        }
        else
        {
            strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[VarIndex], 16);
        }
        break;
    case 17:
        pLocalVariable = GetPointerToLocalVariable(CTheScripts::ReadUInt16FromScript(PCPointer));
        if (MaxStringLength < 16)
        {
            strncpy(pStringToFill, (Char *)pLocalVariable, MaxStringLength);
        }
        else
        {
            strncpy(pStringToFill, (Char *)pLocalVariable, 16);
        }
        break;
    }
}

void CRunningScript::CollectParameters(Int16 Number)
{
    Int8 ArgType;
    UInt16 VarIndex;
    Int32 *pScriptParams = ScriptParams;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;

    while (Number--)
    {
        ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
        switch (ArgType)
        {
        case 1:
            *pScriptParams = CTheScripts::ReadInt32FromScript(PCPointer);
            break;
        case 2:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            *pScriptParams = *(Int32 *)&CTheScripts::ScriptSpace[VarIndex];
            break;
        case 3:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            pLocalVariable = GetPointerToLocalVariable(VarIndex);
            *pScriptParams = *pLocalVariable;
            break;
        case 4:
            *pScriptParams = CTheScripts::ReadInt8FromScript(PCPointer);
            break;
        case 5:
            *pScriptParams = CTheScripts::ReadInt16FromScript(PCPointer);
            break;
        case 6:
            *pScriptParams = CTheScripts::ReadInt32FromScript(PCPointer);
            break;
        case 7:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            *pScriptParams = *(Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 4 * ArrayIndex];
            break;
        case 8:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 1);
            *pScriptParams = *pLocalVariable;
            break;
        }
        pScriptParams++;
    }
}

Int32 CRunningScript::CollectNextParameterWithoutIncreasingPC()
{
    Int8 ArgType;
    UInt16 VarIndex;
    Int32 ArgValue = -1;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;
    UInt8 *TempPCPointer = PCPointer;

    ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    switch (ArgType)
    {
    case 1:
    case 6:
        ArgValue = CTheScripts::ReadInt32FromScript(PCPointer);
        break;
    case 2:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        ArgValue = *(Int32 *)&CTheScripts::ScriptSpace[VarIndex];
        break;
    case 3:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        pLocalVariable = GetPointerToLocalVariable(VarIndex);
        ArgValue = *pLocalVariable;
        break;
    case 4:
        ArgValue = CTheScripts::ReadInt8FromScript(PCPointer);
        break;
    case 5:
        ArgValue = CTheScripts::ReadInt16FromScript(PCPointer);
        break;
    case 7:
        ReadArrayInformation(false, &ArrayBaseAddress, &ArrayIndex);
        ArgValue = *(Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 4 * ArrayIndex];
        break;
    case 8:
        ReadArrayInformation(false, &ArrayBaseAddress, &ArrayIndex);
        pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 1);
        ArgValue = *pLocalVariable;
        break;
    }

    PCPointer = TempPCPointer;

    return ArgValue;
}

void CRunningScript::StoreParameters(Int16 Number)
{
    Int16 C;
    Int8 ArgType;
    UInt16 VarIndex;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;

    for (C = 0; C < Number; C++)
    {
        ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
        switch (ArgType)
        {
        case 1:
        case 4:
        case 5:
        case 6:
            break;
        case 2:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            *(Int32 *)&CTheScripts::ScriptSpace[VarIndex] = ScriptParams[C];
            break;
        case 3:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            pLocalVariable = GetPointerToLocalVariable(VarIndex);
            *pLocalVariable = ScriptParams[C];
            break;
        case 7:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            *(Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 4 * ArrayIndex] = ScriptParams[C];
            break;
        case 8:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 1);
            *pLocalVariable = ScriptParams[C];
            break;
        }
    }
}

void CRunningScript::ReadParametersForNewlyStartedScript(CRunningScript *pNewScript)
{
    Int32 *pLocals = pNewScript->Locals;
    Int8 ArgType;
    UInt16 VarIndex;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;

    ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    while (ArgType != 0)
    {
        switch (ArgType)
        {
        case 1:
            *pLocals = CTheScripts::ReadInt32FromScript(PCPointer);
            break;
        case 2:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            *pLocals = *(Int32 *)&CTheScripts::ScriptSpace[VarIndex];
            break;
        case 3:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            pLocalVariable = GetPointerToLocalVariable(VarIndex);
            *pLocals = *pLocalVariable;
            break;
        case 4:
            *pLocals = CTheScripts::ReadInt8FromScript(PCPointer);
            break;
        case 5:
            *pLocals = CTheScripts::ReadInt16FromScript(PCPointer);
            break;
        case 6:
            *pLocals = CTheScripts::ReadInt32FromScript(PCPointer);
            break;
        case 7:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            *pLocals = *(Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 4 * ArrayIndex];
            break;
        case 8:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 1);
            *pLocals = *pLocalVariable;
            break;
        }
        pLocals++;
        ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    }
}

void CTheScripts::PrintListSizes()
{
    Int16 Actives = 0;
    Int16 Idles = 0;
    CRunningScript *pNode;

    pNode = pActiveScripts;
    while (pNode)
    {
        Actives++;
        pNode = pNode->pNext;
    }

    pNode = pIdleScripts;
    while (pNode)
    {
        Idles++;
        pNode = pNode->pNext;
    }
}

#ifdef NONMATCHING
// The protection rewrote the original: reading the uninitialised VarIndex is `mov ax, [esp]` with no displacement there,
// where cl writes [esp+0], and the byte it saved is filled with junk after the `ret`. Everything else is the same.
UInt16 CRunningScript::GetIndexOfGlobalVariable()
{
    Int8 ArgType;
    UInt16 VarIndex;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;

    ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    switch (ArgType)
    {
    case 2:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        break;
    case 7:
        ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
        VarIndex = ArrayBaseAddress + 4 * ArrayIndex;
        break;
    }

    return VarIndex;
}
#endif

Int32 *CRunningScript::GetPointerToScriptVariable(UInt8 VariableScope)
{
    Int8 ArgType;
    UInt16 VarIndex;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;

    ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    switch (ArgType)
    {
    case 2:
    case 10:
    case 16:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        return (Int32 *)&CTheScripts::ScriptSpace[VarIndex];
    case 3:
    case 11:
    case 17:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        pLocalVariable = GetPointerToLocalVariable(VarIndex);
        return pLocalVariable;
    case 7:
    case 12:
    case 18:
        ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
        if (ArgType == 18)
        {
            return (Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 16 * ArrayIndex];
        }
        else if (ArgType == 12)
        {
            return (Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 8 * ArrayIndex];
        }
        else
        {
            return (Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 4 * ArrayIndex];
        }
    case 8:
    case 13:
    case 19:
        ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
        if (ArgType == 19)
        {
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 4);
        }
        else if (ArgType == 13)
        {
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 2);
        }
        else
        {
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 1);
        }
        return pLocalVariable;
    }

    return NULL;
}

void CRunningScript::Init()
{
    UInt16 loop;

    strcpy(ScriptName, "noname");

    BaseAddressOfThisScript = NULL;

    pNext = pPrevious = NULL;
    PCPointer = NULL;
    for (loop = 0; loop < 8; loop++)
    {
        PCStack[loop] = NULL;
    }
    StackDepth = 0;

    ActivateTime = 0;

    bActive = false;
    CmpFlag = false;
    IsThisAMissionScript = false;
    bIsThisAStreamedScript = false;
    bIsThisAMiniGameScript = false;

    ScriptBrainType = -1;

    for (loop = 0; loop < 34; loop++)
    {
        Locals[loop] = 0;
    }

    AndOrState = 0;
    NotForLatestExpression = false;
    DeatharrestCheckEnabled = true;
    DoneDeatharrest = false;
    EndOfScriptedCutscenePC = 0;

    ThisMustBeTheOnlyMissionRunning = false;
}

void CTheScripts::WipeLocalVariableMemoryForMissionScript()
{
    UInt32 loop;

    for (loop = 0; loop < 1024; loop++)
    {
        LocalVariablesForCurrentMission[loop] = 0;
    }
}

void CRunningScript::RemoveScriptFromList(CRunningScript **ppList)
{
    if (pPrevious)
        pPrevious->pNext = pNext;
    else
        *ppList = pNext;

    if (pNext)
        pNext->pPrevious = pPrevious;
}

void CRunningScript::AddScriptToList(CRunningScript **ppList)
{
    pNext = *ppList;
    pPrevious = NULL;

    if (*ppList)
        (*ppList)->pPrevious = this;

    *ppList = this;
}

CRunningScript *CTheScripts::StartNewScript(UInt8 *pStartPC)
{
    CRunningScript *pNewOne;

    pNewOne = pIdleScripts;
    pNewOne->RemoveScriptFromList(&pIdleScripts);
    pNewOne->Init();
    pNewOne->PCPointer = pStartPC;
    pNewOne->AddScriptToList(&pActiveScripts);
    pNewOne->bActive = TRUE;
    return pNewOne;
}

#ifdef NONMATCHING
// The protection rewrote the original: the 3-byte padding before the loop is gone, leaving its `jmp` going nowhere, and
// the 3 bytes saved are junk after the `ret`. Everything else is the same, 3 bytes earlier.
CRunningScript *CTheScripts::StartNewScript(UInt8 *pStartPC, UInt16 ScriptIndex)
{
    CRunningScript *pNewOne, *pScriptToUse;

    pScriptToUse = &ScriptsArray[ScriptIndex];
    pNewOne = pIdleScripts;
    while (pNewOne && pNewOne != pScriptToUse)
        pNewOne = pNewOne->pNext;

    if (pNewOne)
    {
        pNewOne->RemoveScriptFromList(&pIdleScripts);
        pNewOne->Init();
        pNewOne->PCPointer = pStartPC;
        pNewOne->AddScriptToList(&pActiveScripts);
        pNewOne->bActive = TRUE;
    }
    return pNewOne;
}
#endif

void CTheScripts::StartTestScript()
{
    StartNewScript(ScriptSpace);
}

bool CTheScripts::IsPlayerOnAMission()
{
    if (OnAMissionFlag && *(Int32 *)&ScriptSpace[OnAMissionFlag] == 1)
        return TRUE;

    return FALSE;
}

void CRunningScript::UpdatePC(Int32 NewPCValue)
{
    if (NewPCValue < 0)
        PCPointer = BaseAddressOfThisScript - NewPCValue;
    else
        PCPointer = &CTheScripts::ScriptSpace[NewPCValue];
}

bool CTheScripts::CheckStreamedScriptVersion(RwStream *pStream, char *strFileName)
{
    return true;
}

Bool8 CRunningScript::IsPedDead(CPed *pPed)
{
    if (pPed->GetPedState() == PED_DEAD || pPed->GetPedState() == PED_DIE || pPed->GetPedState() == PED_DIE_BY_STEALTH)
        return TRUE;

    return FALSE;
}

void CRunningScript::ShutdownThisScript()
{
    Int32 StreamedScriptIndex;
    UInt8 CurrentNumberOfUsers;
    int32 *pLocalVariable;

    bActive = FALSE;
    if (bIsThisAStreamedScript)
    {
        StreamedScriptIndex =
            CTheScripts::StreamedScripts.GetStreamedScriptWithThisStartAddress(BaseAddressOfThisScript);
        CurrentNumberOfUsers = CTheScripts::StreamedScripts.GetNumUsersOfStreamedScript(StreamedScriptIndex);
        CTheScripts::StreamedScripts.SetNumUsersOfStreamedScript(StreamedScriptIndex, CurrentNumberOfUsers - 1);
    }

    switch (ScriptBrainType)
    {
    case 0:
    case 2:
    case 3:
    case 5:
    {
        CPed *pPed;

        pLocalVariable = GetPointerToLocalVariable(0);
        pPed = CPools::GetPedPool().GetAt(*pLocalVariable);
        if (pPed)
        {
            pPed->m_nPedFlags.bHasAScriptBrain = false;
            if (ScriptBrainType == 5)
                CScriptedBrainTaskStore::SetTask(pPed, new CTaskSimpleFinishBrain());
        }
        break;
    }
    case 1:
    case 4:
    {
        CObject *pObject;

        pLocalVariable = GetPointerToLocalVariable(0);
        pObject = CPools::GetObjectPool().GetAt(*pLocalVariable);
        if (pObject)
            pObject->m_nObjectFlags.ScriptBrainStatus = CObject::OBJECT_SCRIPT_BRAIN_NOT_LOADED;
        break;
    }
    }
}

Bool8 CRunningScript::Process()
{
    if (EndOfScriptedCutscenePC)
    {
        if (CCutsceneMgr::IsCutsceneSkipButtonBeingPressed())
        {
            CHud::m_BigMessage[1][0] = 0;
            UpdatePC(EndOfScriptedCutscenePC);
            EndOfScriptedCutscenePC = 0;
            ActivateTime = 0;
        }
    }

    if (IsThisAMissionScript)
        DoDeatharrestCheck();

    if (ThisMustBeTheOnlyMissionRunning && CTheScripts::FailCurrentMission == 1)
    {
        while (StackDepth > 1)
            StackDepth--;

        if (StackDepth == 1)
        {
            StackDepth--;
            PCPointer = PCStack[StackDepth];
        }
    }

    CTheScripts::ReinitialiseSwitchStatementData();

    if (CTimer::GetTimeInMilliseconds() >= ActivateTime)
    {
        while (!ProcessOneCommand())
            ;
    }
    return FALSE;
}

Int8 CRunningScript::ProcessOneCommand()
{
    Int16 CurrentCommand;
    ScriptFunction fn;

    CTheScripts::CommandsExecuted++;
    CurrentCommand = CTheScripts::ReadInt16FromScript(PCPointer);
    NotForLatestExpression = (CurrentCommand & 0x8000) ? TRUE : FALSE;
    CurrentCommand &= 0x7FFF;

    fn = processCommandFuncs[CurrentCommand / 100];
    return (this->*fn)(CurrentCommand);
}

#ifdef NONMATCHING
// The original reads the vehicle's type before Teleport, with nothing using it, and has no compare at all. These identical
// cases are Android's, and leave two compares of it in. An `if` or two cases leave one, and a lone `default:` loses the
// read as well. Everything else is the same, registers included.
void CRunningScript::SetCharCoordinates(CPed *pPed, float NewX, float NewY, float NewZ, bool bWarpGang, bool bOffset)
{
    CVehicle *pVehicle;

    if (pPed->m_nPedFlags.bInVehicle)
        pVehicle = pPed->m_pMyVehicle;
    else
        pVehicle = NULL;

    if (NewZ <= -100.0f)
        NewZ = CWorld::FindGroundZForCoord(NewX, NewY);

    if (pVehicle)
    {
        NewZ += pVehicle->GetDistanceFromCentreOfMassToBaseOfModel();
        switch (pVehicle->GetBaseVehicleType())
        {
        case VEHICLE_TYPE_BOAT:
            pVehicle->Teleport(CVector(NewX, NewY, NewZ), false);
            break;
        case VEHICLE_TYPE_BIKE:
            pVehicle->Teleport(CVector(NewX, NewY, NewZ), false);
            break;
        default:
            pVehicle->Teleport(CVector(NewX, NewY, NewZ), false);
            break;
        }

        CTheScripts::ClearSpaceForMissionEntity(CVector(NewX, NewY, NewZ), pVehicle);
    }
    else
    {
        if (bOffset)
            NewZ += pPed->GetDistanceFromCentreOfMassToBaseOfModel();
        CTheScripts::ClearSpaceForMissionEntity(CVector(NewX, NewY, NewZ), pPed);

        CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
        if (pPedGroup && pPedGroup->GetGroupMembership()->IsLeader(pPed) && bWarpGang)
            pPedGroup->Teleport(CVector(NewX, NewY, NewZ));
        else
            pPed->Teleport(CVector(NewX, NewY, NewZ), false);
    }
}
#endif

void CRunningScript::GetCorrectPedModelIndexForEmergencyServiceType(Int32 PedType, Int32 *pPedModelIndex)
{
    switch (*pPedModelIndex)
    {
    case 280:
    case 281:
    case 282:
    case 284:
        if (PedType == PEDTYPE_COP)
            *pPedModelIndex = 0;
        break;
    case 285:
        if (PedType == PEDTYPE_COP)
            *pPedModelIndex = 2;
        break;
    case 286:
        if (PedType == PEDTYPE_COP)
            *pPedModelIndex = 4;
        break;
    case 287:
        if (PedType == PEDTYPE_COP)
            *pPedModelIndex = 5;
        break;
    case 283:
        if (PedType == PEDTYPE_COP)
            *pPedModelIndex = 7;
        break;
    }
}
