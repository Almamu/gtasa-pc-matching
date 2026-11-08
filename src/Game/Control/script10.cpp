#include <string.h>
#include "script.h"
#include "../Core/Entity.h"
#include "../Core/General.h"
#include "../Core/Pools.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Peds/copped.h"
#include "../Renderer/Streaming.h"

#define strcasecmp _stricmp

void CTheScripts::ClearAllSuppressedCarModels()
{
    for (UInt8 loop = 0; loop < 40; loop++)
        SuppressedVehicleModels[loop] = -1;
}

void CTheScripts::AddToSuppressedCarModelArray(Int32 NewCarModel)
{
    UInt8 loop;
    Bool8 bFound;
    if (HasCarModelBeenSuppressed(NewCarModel))
        return;

    loop = 0;
    bFound = false;

    while ((loop < 40) && (!bFound))
    {
        if (SuppressedVehicleModels[loop] == -1)
        {
            bFound = true;
        }
        else
        {
            loop++;
        }
    }

    // no check of bFound: a full array writes past its end
    SuppressedVehicleModels[loop] = NewCarModel;
}

void CTheScripts::RemoveFromSuppressedCarModelArray(Int32 CarModelToRemove)
{
    for (UInt8 loop = 0; loop < 40; loop++)
    {
        if (SuppressedVehicleModels[loop] == CarModelToRemove)
            SuppressedVehicleModels[loop] = -1;
    }
}

Bool8 CTheScripts::HasCarModelBeenSuppressed(Int32 CarModel)
{
    for (UInt8 loop = 0; loop < 40; loop++)
    {
        if (SuppressedVehicleModels[loop] == CarModel)
            return true;
    }
    return false;
}

void CTheScripts::ClearAllVehicleModelsBlockedByScript()
{
    for (UInt8 loop = 0; loop < 20; loop++)
        VehicleModelsBlockedByScript[loop] = -1;
}

void CTheScripts::AddToVehicleModelsBlockedByScript(Int32 NewVehicleModel)
{
    UInt8 loop;
    Bool8 bFound;
    if (HasVehicleModelBeenBlockedByScript(NewVehicleModel))
        return;

    loop = 0;
    bFound = false;

    while ((loop < 20) && (!bFound))
    {
        if (VehicleModelsBlockedByScript[loop] == -1)
        {
            bFound = true;
        }
        else
        {
            loop++;
        }
    }

    // no check of bFound: a full array writes past its end
    VehicleModelsBlockedByScript[loop] = NewVehicleModel;
}

void CTheScripts::RemoveFromVehicleModelsBlockedByScript(Int32 VehicleModelToRemove)
{
    for (UInt8 loop = 0; loop < 20; loop++)
    {
        if (VehicleModelsBlockedByScript[loop] == VehicleModelToRemove)
            VehicleModelsBlockedByScript[loop] = -1;
    }
}

Bool8 CTheScripts::HasVehicleModelBeenBlockedByScript(Int32 VehicleModel)
{
    for (UInt8 loop = 0; loop < 20; loop++)
    {
        if (VehicleModelsBlockedByScript[loop] == VehicleModel)
            return true;
    }
    return false;
}

CScriptsForBrains::CScriptsForBrains()
{
    Init();
}

const float default_object_activation_range = 5.0f;

void CScriptsForBrains::Init()
{
    UInt8 loop;

    for (loop = 0; loop < 70; loop++)
    {
        ScriptBrainArray[loop].StreamedScriptIndex = -1;

        // PC clears RandomPedData field by field, where Android memsets ScriptName
        ScriptBrainArray[loop].RandomPedData.PedModelOrPedGeneratorIndex = 0;
        ScriptBrainArray[loop].RandomPedData.PercentageChance = 0;
        ScriptBrainArray[loop].RandomPedData.Pad = 0;

        ScriptBrainArray[loop].TypeOfBrain = -1;
        ScriptBrainArray[loop].ObjectGroupingID = -1;
        ScriptBrainArray[loop].bBrainActive = true;
        ScriptBrainArray[loop].ObjectBrainActivationRange = default_object_activation_range;
    }
}

void CScriptsForBrains::SwitchAllObjectBrainsWithThisID(Int8 object_grouping_id, bool bBrainOn)
{
    if (object_grouping_id < 0)
        return;

    for (UInt8 loop = 0; loop < 70; loop++)
    {
        if (ScriptBrainArray[loop].ObjectGroupingID == object_grouping_id)
            ScriptBrainArray[loop].bBrainActive = bBrainOn;
    }
}

void CScriptsForBrains::AddNewScriptBrain(Int16 StreamedScriptIndex, Int16 PedModelOrPedGeneratorIndex,
                                          UInt16 Percentage, Int8 BrainType, Int8 object_grouping_id,
                                          float ObjectActivationRange)
{
    Bool8 bFound;
    UInt8 loop;
    UInt8 TotalPercentage = 0;  // unused

    bFound = false;
    loop = 0;
    while (loop < 70 && !bFound)
    {
        if (ScriptBrainArray[loop].StreamedScriptIndex == -1)
            bFound = true;
        else
            loop++;
    }

    if (bFound)
    {
        ScriptBrainArray[loop].StreamedScriptIndex = StreamedScriptIndex;
        ScriptBrainArray[loop].RandomPedData.PedModelOrPedGeneratorIndex = PedModelOrPedGeneratorIndex;
        ScriptBrainArray[loop].RandomPedData.PercentageChance = Percentage;
        ScriptBrainArray[loop].TypeOfBrain = BrainType;

        ScriptBrainArray[loop].ObjectGroupingID = object_grouping_id;
        ScriptBrainArray[loop].bBrainActive = true;
        if (ObjectActivationRange <= 0.0f)
            ScriptBrainArray[loop].ObjectBrainActivationRange = default_object_activation_range;
        else
            ScriptBrainArray[loop].ObjectBrainActivationRange = ObjectActivationRange;
    }
}

#ifdef NONMATCHING
// the original swaps base and index in the strcpy's two addresses (lea ecx, [ecx + eax + 0xc] and mov [edx + ecx], al):
// bytes the copy protection rewrote (docs/symptoms/*the-protected-code-was-rewritten*), and otherwise the same
void CScriptsForBrains::AddNewStreamedScriptBrainForCodeUse(Int16 StreamedScriptIndex, Char *pScriptName,
                                                            Int8 BrainType)
{
    Bool8 bFound;
    UInt8 loop;

    bFound = false;
    loop = 0;
    while (loop < 70 && !bFound)
    {
        if (ScriptBrainArray[loop].StreamedScriptIndex == -1)
            bFound = true;
        else
            loop++;
    }

    if (bFound)
    {
        ScriptBrainArray[loop].StreamedScriptIndex = StreamedScriptIndex;
        strcpy(ScriptBrainArray[loop].ScriptName, pScriptName);
        ScriptBrainArray[loop].TypeOfBrain = BrainType;
        ScriptBrainArray[loop].ObjectGroupingID = -1;
        ScriptBrainArray[loop].bBrainActive = true;
        ScriptBrainArray[loop].ObjectBrainActivationRange = default_object_activation_range;
    }
}
#endif

#ifdef NONMATCHING
// the original encodes cmp cl, bl as 38 d9 and or ax, 0xffff as 66 83 c8 ff, where cl emits 3a cb and 66 0d ff ff: bytes
// the copy protection rewrote (docs/symptoms/*the-protected-code-was-rewritten*), and otherwise the same
Int16 CScriptsForBrains::GetIndexOfScriptBrainWithThisName(const Char *pScriptName, const Int8 BrainType)
{
    UInt16 loop;
    for (loop = 0; loop < 70; loop++)
    {
        if (ScriptBrainArray[loop].TypeOfBrain == BrainType &&
            strcasecmp(ScriptBrainArray[loop].ScriptName, pScriptName) == 0)
            return loop;
    }
    return -1;
}
#endif

#ifdef NONMATCHING
// the original pushes STRFLAG_PRIORITY_LOAD with the 5-byte push imm32, which cl never emits for a small constant: bytes the
// copy protection rewrote (docs/symptoms/*the-protected-code-was-rewritten*), and otherwise the same
void CScriptsForBrains::RequestAttractorScriptBrainWithThisName(const Char *pScriptName)
{
    Int16 ScriptBrainIndex;

    ScriptBrainIndex = GetIndexOfScriptBrainWithThisName(pScriptName, CODE_ATTRACTOR_PED);
    if (ScriptBrainIndex < 0)
        return;

    if (!CStreaming::HasScriptLoaded(ScriptBrainArray[ScriptBrainIndex].StreamedScriptIndex))
        CStreaming::RequestScript(ScriptBrainArray[ScriptBrainIndex].StreamedScriptIndex, STRFLAG_PRIORITY_LOAD);

    CTheScripts::StreamedScripts.SetNumUsersOfStreamedScript(
        ScriptBrainArray[ScriptBrainIndex].StreamedScriptIndex,
        CTheScripts::StreamedScripts.GetNumUsersOfStreamedScript(
            ScriptBrainArray[ScriptBrainIndex].StreamedScriptIndex) +
            1);
}
#endif

void CScriptsForBrains::MarkAttractorScriptBrainWithThisNameAsNoLongerNeeded(const Char *pScriptName)
{
    UInt8 CurrentNumberOfUsers;

    Int16 ScriptBrainIndex;

    ScriptBrainIndex = GetIndexOfScriptBrainWithThisName(pScriptName, CODE_ATTRACTOR_PED);
    if (ScriptBrainIndex < 0)
        return;

    CurrentNumberOfUsers = CTheScripts::StreamedScripts.GetNumUsersOfStreamedScript(
        ScriptBrainArray[ScriptBrainIndex].StreamedScriptIndex);
    if (CurrentNumberOfUsers > 0)
        CTheScripts::StreamedScripts.SetNumUsersOfStreamedScript(ScriptBrainArray[ScriptBrainIndex].StreamedScriptIndex,
                                                                 CurrentNumberOfUsers - 1);
}

#ifdef NONMATCHING
// the original encodes cmp cl, al as 38 c1, where cl emits 3a c8: bytes the copy protection rewrote
// (docs/symptoms/*the-protected-code-was-rewritten*), and otherwise the same
Bool8 CScriptsForBrains::HasAttractorScriptBrainWithThisNameLoaded(const Char *pScriptName)
{
    Int16 ScriptBrainIndex;

    ScriptBrainIndex = GetIndexOfScriptBrainWithThisName(pScriptName, CODE_ATTRACTOR_PED);
    if (ScriptBrainIndex >= 0)
    {
        if (CStreaming::HasScriptLoaded(ScriptBrainArray[ScriptBrainIndex].StreamedScriptIndex))
            return true;
    }
    return false;
}
#endif

#ifdef NONMATCHING
// the original aligns the loop's head with a 2-byte lea ebx, [ebx] where cl uses the 6-byte form, so the rest sits 4 bytes
// earlier: bytes the copy protection rewrote (docs/symptoms/*the-protected-code-was-rewritten*), and otherwise the same.
// free_index >= 0 is PC's test (test si, si; jl), where Android has free_index > -1
void CTheScripts::AddToWaitingForScriptBrainArray(CEntity *pEntity, Int16 ScriptBrainToLoad)
{
    Int16 loop, free_index = -1;

    for (loop = 0; loop < 150; loop++)
    {
        if (EntitiesWaitingForScriptBrain[loop].pEntity == NULL)
            free_index = loop;
        else if (EntitiesWaitingForScriptBrain[loop].pEntity == pEntity)
            return;
    }

    if (free_index >= 0)
    {
        EntitiesWaitingForScriptBrain[free_index].pEntity = pEntity;
        pEntity->RegisterReference(&EntitiesWaitingForScriptBrain[free_index].pEntity);
        EntitiesWaitingForScriptBrain[free_index].ScriptBrainIndex = ScriptBrainToLoad;
    }
}
#endif

void CScriptsForBrains::CheckIfNewEntityNeedsScript(CEntity *pNewEntity, Int8 BrainType, CPedGenerator *pPedGen)
{
    UInt8 loop = 0;
    Bool8 bFound = false;
    Bool8 bMatch = false;
    int32 RandomInt;
    Int32 PedGeneratorIndex = -1;
    if (BrainType == PED_STREAMED)
    {
        if (((CPed *)pNewEntity)->m_nPedFlags.bHasAScriptBrain ||
            ((CPed *)pNewEntity)->m_nPedFlags.bWaitingForScriptBrainToLoad)
            return;
    }
    else
    {
        if (((CObject *)pNewEntity)->m_nObjectFlags.ScriptBrainStatus != CObject::OBJECT_DOESNT_USE_SCRIPT_BRAIN)
            return;
    }

    while ((loop < 70) && (!bFound))
    {
        bMatch = false;
        if ((ScriptBrainArray[loop].TypeOfBrain == BrainType) &&
            (ScriptBrainArray[loop].RandomPedData.PedModelOrPedGeneratorIndex == pNewEntity->m_nModelIndex))
        {
            bMatch = true;
        }

        if (bMatch)
        {
            RandomInt = CGeneral::GetRandomNumberInRange(0, 100);
            if (RandomInt < ScriptBrainArray[loop].RandomPedData.PercentageChance)
            {
                // PC sets bFound before the call, where Android sets it after
                bFound = true;
                StartOrRequestNewStreamedScriptBrain(loop, pNewEntity, BrainType, true);
            }
        }
        loop++;
    }
}

void CScriptsForBrains::StartOrRequestNewStreamedScriptBrain(UInt8 ScriptBrainIndex, CEntity *pEntity, Int8 BrainType,
                                                             Bool8 bFirstTime)
{
    if (bFirstTime)
    {
        if (!ScriptBrainArray[ScriptBrainIndex].bBrainActive)
            return;

        switch (BrainType)
        {
        case PED_STREAMED:
        case CODE_PED:
            if (((CPed *)pEntity)->m_nPedFlags.bHasAScriptBrain ||
                ((CPed *)pEntity)->m_nPedFlags.bWaitingForScriptBrainToLoad)
                return;
            break;
        case OBJECT_STREAMED:
        case CODE_OBJECT:
            if (((CObject *)pEntity)->m_nObjectFlags.ScriptBrainStatus != CObject::OBJECT_DOESNT_USE_SCRIPT_BRAIN)
                return;
            break;
        }
    }

    if (BrainType == OBJECT_STREAMED)
    {
        if (bFirstTime)
        {
            ((CObject *)pEntity)->StreamedScriptBrainToLoad = ScriptBrainIndex;
            ((CObject *)pEntity)->m_nObjectFlags.ScriptBrainStatus = CObject::OBJECT_SCRIPT_BRAIN_NOT_LOADED;
            CTheScripts::AddToWaitingForScriptBrainArray(pEntity, ScriptBrainIndex);
        }
        else
        {
            ((CObject *)pEntity)->m_nObjectFlags.ScriptBrainStatus = CObject::OBJECT_WAITING_FOR_SCRIPT_BRAIN_TO_LOAD;
        }
    }

    if (CStreaming::HasScriptLoaded(ScriptBrainArray[ScriptBrainIndex].StreamedScriptIndex))
    {
        StartNewStreamedScriptBrain(ScriptBrainIndex, pEntity, false);
    }
    else
    {
        CStreaming::RequestScript(ScriptBrainArray[ScriptBrainIndex].StreamedScriptIndex, STRFLAG_MISSION_REQUIRED);

        switch (BrainType)
        {
        case PED_STREAMED:
        case CODE_PED:
        case CODE_OBJECT:  // original bug: an object brain written to as a ped (the switch above treats it as an object)
            if (bFirstTime)
            {
                ((CPed *)pEntity)->StreamedScriptBrainToLoad = ScriptBrainIndex;
                ((CPed *)pEntity)->m_nPedFlags.bWaitingForScriptBrainToLoad = true;
                CTheScripts::AddToWaitingForScriptBrainArray(pEntity, ScriptBrainIndex);
            }
            break;
        }
    }
}

void CScriptsForBrains::StartNewStreamedScriptBrain(UInt8 ScriptBrainIndex, CEntity *pEntity,
                                                    Bool8 bPedCreatedAtAttractor)
{
    CRunningScript *pNewOne =
        CTheScripts::StreamedScripts.StartNewStreamedScript(ScriptBrainArray[ScriptBrainIndex].StreamedScriptIndex);
    pNewOne->ScriptBrainType = ScriptBrainArray[ScriptBrainIndex].TypeOfBrain;

    switch (ScriptBrainArray[ScriptBrainIndex].TypeOfBrain)
    {
    case PED_STREAMED:
    case CODE_PED:
    case CODE_ATTRACTOR_PED:
        pNewOne->Locals[0] = CPools::GetPedPool().GetIndex((CPed *)pEntity);
        ((CPed *)pEntity)->m_nPedFlags.bHasAScriptBrain = true;
        if (ScriptBrainArray[ScriptBrainIndex].TypeOfBrain == CODE_ATTRACTOR_PED)
            pNewOne->Locals[1] = bPedCreatedAtAttractor;
        ((CPed *)pEntity)->m_nPedFlags.bWaitingForScriptBrainToLoad = false;
        CTheScripts::RemoveFromWaitingForScriptBrainArray(pEntity, ((CPed *)pEntity)->StreamedScriptBrainToLoad);
        ((CPed *)pEntity)->StreamedScriptBrainToLoad = -1;
        break;
    case OBJECT_STREAMED:
    case CODE_OBJECT:
        pNewOne->Locals[0] = CPools::GetObjectPool().GetIndex((CObject *)pEntity);
        ((CObject *)pEntity)->m_nObjectFlags.ScriptBrainStatus = CObject::OBJECT_RUNNING_SCRIPT_BRAIN;
        break;
    }
}

void CScriptsForBrains::StartOrRequestNewStreamedScriptBrainWithThisName(const Char *pScriptName, CEntity *pEntity,
                                                                         Int8 BrainType)
{
    Int16 ScriptBrainIndex;

    ScriptBrainIndex = GetIndexOfScriptBrainWithThisName(pScriptName, BrainType);
    if (ScriptBrainIndex >= 0)
        StartOrRequestNewStreamedScriptBrain(ScriptBrainIndex, pEntity, BrainType, true);
}

void CScriptsForBrains::StartAttractorScriptBrainWithThisName(const Char *pScriptName, CEntity *pEntity,
                                                              Bool8 bPedCreatedAtAttractor)
{
    CPed *pPed = (CPed *)pEntity;
    if (pPed->m_nPedFlags.bHasAScriptBrain || pPed->m_nPedFlags.bWaitingForScriptBrainToLoad)
        return;

    Int16 Index = GetIndexOfScriptBrainWithThisName(pScriptName, CODE_ATTRACTOR_PED);
    if (Index >= 0)
        StartNewStreamedScriptBrain(Index, pEntity, bPedCreatedAtAttractor);
}

Bool8 CScriptsForBrains::IsObjectWithinBrainActivationRange(CObject *pObject, const CVector &vecCentrePoint)
{
    Int16 ScriptBrainIndex = pObject->StreamedScriptBrainToLoad;

    if (ScriptBrainArray[ScriptBrainIndex].TypeOfBrain == OBJECT_STREAMED)
    {
        const CVector ObjectPos = pObject->GetPosition();

        float distance_to_player = (vecCentrePoint - ObjectPos).Magnitude();

        if (distance_to_player < ScriptBrainArray[ScriptBrainIndex].ObjectBrainActivationRange)
        {
            return true;
        }
    }
    return false;
}

void CTheScripts::ProcessWaitingForScriptBrainArray()
{
    Int16 loop;
    Int8 BrainType;
    CEntity *pEntity;
    CPed *pPed;
    CObject *pObject;

    if (CWorld::Players[CWorld::PlayerInFocus].pPed == NULL)
        return;

    const CVector PlayerPos = FindPlayerCentreOfWorld(CWorld::PlayerInFocus);

    for (loop = 0; loop < 150; loop++)
    {
        // PC tests the entry before copying it out, where Android copies it first
        if (EntitiesWaitingForScriptBrain[loop].pEntity)
        {
            pEntity = EntitiesWaitingForScriptBrain[loop].pEntity;
            BrainType =
                ScriptsForBrains.ScriptBrainArray[EntitiesWaitingForScriptBrain[loop].ScriptBrainIndex].TypeOfBrain;
            switch (BrainType)
            {
            case 0:
            case 3:
                pPed = (CPed *)pEntity;
                ScriptsForBrains.StartOrRequestNewStreamedScriptBrain(pPed->StreamedScriptBrainToLoad, pEntity,
                                                                      BrainType, false);
                break;
            case 1:
            case 4:
                pObject = (CObject *)pEntity;
                // PC switches on ScriptBrainStatus, where Android has an if/else if
                switch (pObject->m_nObjectFlags.ScriptBrainStatus)
                {
                case CObject::OBJECT_SCRIPT_BRAIN_NOT_LOADED:
                    if (ScriptsForBrains.IsObjectWithinBrainActivationRange(pObject, PlayerPos))
                        ScriptsForBrains.StartOrRequestNewStreamedScriptBrain(pObject->StreamedScriptBrainToLoad,
                                                                              pEntity, BrainType, false);
                    break;
                case CObject::OBJECT_WAITING_FOR_SCRIPT_BRAIN_TO_LOAD:
                    ScriptsForBrains.StartOrRequestNewStreamedScriptBrain(pObject->StreamedScriptBrainToLoad, pEntity,
                                                                          BrainType, false);
                    break;
                }
                break;
            }
        }
    }
}
