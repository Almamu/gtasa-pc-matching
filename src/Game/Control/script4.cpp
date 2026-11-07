#include "script.h"
#include "../Buildings/Building.h"
#include "../Core/Entity.h"
#include "../Core/Fire.h"
#include "../Peds/PedGroup.h"
#include "../Renderer/2DEffect.h"
#include "../Renderer/specialfx.h"

// Android declares it in PedIntelligence.h with GetDecisionMakerTypes inline; PC calls it out of line (004684f0)
class CDecisionMakerTypes
{
public:
    enum
    {
        MAX_NUM_DECISION_MAKER_TYPES = 20,
    };
    static bool m_bIsActive[MAX_NUM_DECISION_MAKER_TYPES];
    static UInt16 ScriptReferenceIndex[MAX_NUM_DECISION_MAKER_TYPES];
    static CDecisionMakerTypes *GetDecisionMakerTypes();
};

void CTheScripts::DrawScriptSpheres()
{
    UInt32 loop;

    for (loop = 0; loop < 16; loop++)
    {
        if (ScriptSphereArray[loop].bUsed)
        {
            // COLMISSIONMARKER's red, green and blue
            C3dMarkers::PlaceMarkerSet(ScriptSphereArray[loop].UniqueId, MARKER3D_CYLINDER2,
                                       ScriptSphereArray[loop].Centre, ScriptSphereArray[loop].Radius, 255, 0, 0, 228,
                                       2048, 0.1f, 0);
        }
    }
}

#ifdef NONMATCHING
// The same instructions as the original's, but its loop padding before the second loop is a 2-byte `lea ebx, [ebx]` where
// cl emits a 6-byte one, so everything after it sits 4 bytes later here. The original's fill after its `ret` isn't padding
// (docs/symptoms/*some-of-the-original-isnt-what-cl-emits*): the bytes look rewritten after compiling.
void CTheScripts::AddToBuildingSwapArray(CBuilding *pBildng, Int32 OldModIndx, Int32 NewModIndx)
{
    Bool8 Found;
    UInt16 loop;

    if (pBildng->GetIplIndex() != 0)
        return;

    loop = 0;
    Found = FALSE;
    while (loop < 25 && !Found)
    {
        if (BuildingSwapArray[loop].pBuilding == pBildng)
            Found = TRUE;
        else
            loop++;
    }

    if (Found)
    {
        if (NewModIndx == BuildingSwapArray[loop].OldModelIndex)
        {
            BuildingSwapArray[loop].pBuilding = NULL;
            BuildingSwapArray[loop].NewModelIndex = -1;
            BuildingSwapArray[loop].OldModelIndex = -1;
        }
        else
        {
            BuildingSwapArray[loop].NewModelIndex = NewModIndx;
        }
    }
    else
    {
        loop = 0;
        while (loop < 25 && !Found)
        {
            if (BuildingSwapArray[loop].pBuilding == NULL)
                Found = TRUE;
            else
                loop++;
        }

        if (Found)
        {
            BuildingSwapArray[loop].pBuilding = pBildng;
            BuildingSwapArray[loop].NewModelIndex = NewModIndx;
            BuildingSwapArray[loop].OldModelIndex = OldModIndx;
        }
    }
}
#endif

void CTheScripts::AddToInvisibilitySwapArray(CEntity *pEnt, bool bVisible)
{
    Bool8 Found;
    UInt16 loop;

    // PC clears both before the IPL check: the original's xors come before its test
    loop = 0;
    Found = FALSE;
    if (pEnt->GetIplIndex() != 0)
        return;

    while (loop < 20 && !Found)
    {
        if (InvisibilitySettingArray[loop].pEntity == pEnt)
            Found = TRUE;
        else
            loop++;
    }

    if (Found)
    {
        if (bVisible)
            InvisibilitySettingArray[loop].pEntity = NULL;
    }
    else
    {
        if (bVisible == false)
        {
            loop = 0;
            while (loop < 20 && !Found)
            {
                if (InvisibilitySettingArray[loop].pEntity == NULL)
                    Found = TRUE;
                else
                    loop++;
            }

            if (Found)
                InvisibilitySettingArray[loop].pEntity = pEnt;
        }
    }
}

void CTheScripts::UndoBuildingSwaps()
{
    UInt16 loop;

    for (loop = 0; loop < 25; loop++)
    {
        if (BuildingSwapArray[loop].pBuilding)
        {
            BuildingSwapArray[loop].pBuilding->ReplaceWithNewModel(BuildingSwapArray[loop].OldModelIndex);
            BuildingSwapArray[loop].pBuilding = NULL;
            BuildingSwapArray[loop].NewModelIndex = -1;
            BuildingSwapArray[loop].OldModelIndex = -1;
        }
    }
}

void CTheScripts::UndoEntityInvisibilitySettings()
{
    UInt16 loop;

    for (loop = 0; loop < 20; loop++)
    {
        if (InvisibilitySettingArray[loop].pEntity)
        {
            InvisibilitySettingArray[loop].pEntity->m_nFlags.bIsVisible = true;
            InvisibilitySettingArray[loop].pEntity->m_nFlags.bUsesCollision = true;
            InvisibilitySettingArray[loop].pEntity = NULL;
        }
    }
}

int32 CTheScripts::GetNewUniqueScriptThingIndex(int32 ArrayIndex, UInt8 ArrayToUse)
{
    int32 UniqueId = -1;

    switch (ArrayToUse)
    {
    case SCRIPT_THING_SPHERE:
        if (ScriptSphereArray[ArrayIndex].ReferenceIndex < 0xFFFE)
            ScriptSphereArray[ArrayIndex].ReferenceIndex++;
        else
            ScriptSphereArray[ArrayIndex].ReferenceIndex = 1;
        UniqueId = (ScriptSphereArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_EFFECT_SYSTEM:
        if (ScriptEffectSystemArray[ArrayIndex].ReferenceIndex < 0xFFFE)
            ScriptEffectSystemArray[ArrayIndex].ReferenceIndex++;
        else
            ScriptEffectSystemArray[ArrayIndex].ReferenceIndex = 1;
        UniqueId = (ScriptEffectSystemArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_SEARCHLIGHT:
        if (ScriptSearchLightArray[ArrayIndex].ReferenceIndex < 0xFFFE)
            ScriptSearchLightArray[ArrayIndex].ReferenceIndex++;
        else
            ScriptSearchLightArray[ArrayIndex].ReferenceIndex = 1;
        UniqueId = (ScriptSearchLightArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_CHECKPOINT:
        if (ScriptCheckpointArray[ArrayIndex].ReferenceIndex < 0xFFFE)
            ScriptCheckpointArray[ArrayIndex].ReferenceIndex++;
        else
            ScriptCheckpointArray[ArrayIndex].ReferenceIndex = 1;
        UniqueId = (ScriptCheckpointArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_SEQUENCE_TASK:
        if (ScriptSequenceTaskArray[ArrayIndex].ReferenceIndex < 0xFFFE)
            ScriptSequenceTaskArray[ArrayIndex].ReferenceIndex++;
        else
            ScriptSequenceTaskArray[ArrayIndex].ReferenceIndex = 1;
        ScriptSequenceTaskArray[ArrayIndex].bUsed = TRUE;
        UniqueId = (ScriptSequenceTaskArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_FIRE:
        if (gFireManager.m_Fires[ArrayIndex].ScriptReferenceIndex < 0xFFFE)
            gFireManager.m_Fires[ArrayIndex].ScriptReferenceIndex++;
        else
            gFireManager.m_Fires[ArrayIndex].ScriptReferenceIndex = 1;
        UniqueId = (gFireManager.m_Fires[ArrayIndex].ScriptReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_2D_EFFECT:
        if (CScripted2dEffects::ScriptReferenceIndex[ArrayIndex] < 0xFFFE)
            CScripted2dEffects::ScriptReferenceIndex[ArrayIndex]++;
        else
            CScripted2dEffects::ScriptReferenceIndex[ArrayIndex] = 1;
        UniqueId = (CScripted2dEffects::ScriptReferenceIndex[ArrayIndex] << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_DECISION_MAKER:
        if (CDecisionMakerTypes::GetDecisionMakerTypes()->ScriptReferenceIndex[ArrayIndex] < 0xFFFE)
            CDecisionMakerTypes::GetDecisionMakerTypes()->ScriptReferenceIndex[ArrayIndex]++;
        else
            CDecisionMakerTypes::GetDecisionMakerTypes()->ScriptReferenceIndex[ArrayIndex] = 1;
        UniqueId = (CDecisionMakerTypes::GetDecisionMakerTypes()->ScriptReferenceIndex[ArrayIndex] << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_PED_GROUP:
        if (CPedGroups::ScriptReferenceIndex[ArrayIndex] < 0xFFFE)
            CPedGroups::ScriptReferenceIndex[ArrayIndex]++;
        else
            CPedGroups::ScriptReferenceIndex[ArrayIndex] = 1;
        UniqueId = (CPedGroups::ScriptReferenceIndex[ArrayIndex] << 16) | ArrayIndex;
        break;
    }
    return UniqueId;
}

int32 CTheScripts::GetActualScriptThingIndex(int32 Index, UInt8 ArrayToUse)
{
    UInt32 ReferenceIndexOfThisThing;
    int32 ArrayIndex;

    if (Index == -1)
        return -1;

    ArrayIndex = Index & 0xFFFF;
    ReferenceIndexOfThisThing = (UInt32)Index >> 16;

    // a miss breaks out to the one `return -1`: the original has a single exit for every miss, and its own return for each hit
    switch (ArrayToUse)
    {
    case SCRIPT_THING_SPHERE:
        if (ReferenceIndexOfThisThing != ScriptSphereArray[ArrayIndex].ReferenceIndex)
            break;
        if (ScriptSphereArray[ArrayIndex].bUsed == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_EFFECT_SYSTEM:
        if (ReferenceIndexOfThisThing != ScriptEffectSystemArray[ArrayIndex].ReferenceIndex)
            break;
        if (ScriptEffectSystemArray[ArrayIndex].bUsed == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_SEARCHLIGHT:
        if (ReferenceIndexOfThisThing != ScriptSearchLightArray[ArrayIndex].ReferenceIndex)
            break;
        if (ScriptSearchLightArray[ArrayIndex].bUsed == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_CHECKPOINT:
        if (ReferenceIndexOfThisThing != ScriptCheckpointArray[ArrayIndex].ReferenceIndex)
            break;
        if (ScriptCheckpointArray[ArrayIndex].bUsed == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_SEQUENCE_TASK:
        if (ReferenceIndexOfThisThing != ScriptSequenceTaskArray[ArrayIndex].ReferenceIndex)
            break;
        if (ScriptSequenceTaskArray[ArrayIndex].bUsed == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_FIRE:
        if (ReferenceIndexOfThisThing != gFireManager.m_Fires[ArrayIndex].ScriptReferenceIndex)
            break;
        if (gFireManager.m_Fires[ArrayIndex].m_bCreatedByScript == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_2D_EFFECT:
        if (ReferenceIndexOfThisThing != CScripted2dEffects::ScriptReferenceIndex[ArrayIndex])
            break;
        if (CScripted2dEffects::ms_activated[ArrayIndex] == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_DECISION_MAKER:
        if (ReferenceIndexOfThisThing != CDecisionMakerTypes::GetDecisionMakerTypes()->ScriptReferenceIndex[ArrayIndex])
            break;
        if (CDecisionMakerTypes::GetDecisionMakerTypes()->m_bIsActive[ArrayIndex] == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_PED_GROUP:
        if (ReferenceIndexOfThisThing != CPedGroups::ScriptReferenceIndex[ArrayIndex])
            break;
        if (CPedGroups::ms_activeGroups[ArrayIndex] == FALSE)
            break;
        return ArrayIndex;
    }
    return -1;
}

#ifdef NONMATCHING
// The same instructions as the original's, but its loop padding is a 2-byte `lea ecx, [ecx]` where cl emits a 3-byte one,
// so everything after it sits a byte later here; the original's stray 0x36 after its `ret` is that byte
// (docs/symptoms/*some-of-the-original-isnt-what-cl-emits*).
int32 CTheScripts::AddScriptSphere(UInt32 SphereId, CVector CentreCoords, float Radius)
{
    UInt32 Index = 0;

    // original bug: no check that a free slot was found (Index 16 writes past the array)
    while (ScriptSphereArray[Index].bUsed && Index < 16)
        Index++;
    ScriptSphereArray[Index].bUsed = TRUE;
    ScriptSphereArray[Index].UniqueId = SphereId + Index;
    ScriptSphereArray[Index].Centre = CentreCoords;
    ScriptSphereArray[Index].Radius = Radius;
    return GetNewUniqueScriptThingIndex(Index, SCRIPT_THING_SPHERE);
}
#endif

void CTheScripts::RemoveScriptSphere(int32 ScriptSphereIndex)
{
    int32 ActualIndex = GetActualScriptThingIndex(ScriptSphereIndex, SCRIPT_THING_SPHERE);
    if (ActualIndex != -1)
    {
        ScriptSphereArray[ActualIndex].bUsed = FALSE;
        ScriptSphereArray[ActualIndex].UniqueId = 0;
    }
}
