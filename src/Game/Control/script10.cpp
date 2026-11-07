#include "script.h"
#include "../Core/Entity.h"

// PC's has no IsMissionLoad test, and clears the reference through the array's entity
void CTheScripts::RemoveFromWaitingForScriptBrainArray(CEntity *pEntity, Int16 ScriptBrainIndex)
{
    for (Int16 loop = 0; loop < 150; loop++)
    {
        if (EntitiesWaitingForScriptBrain[loop].pEntity == pEntity)
        {
            if (EntitiesWaitingForScriptBrain[loop].ScriptBrainIndex == ScriptBrainIndex)
            {
                if (EntitiesWaitingForScriptBrain[loop].pEntity)
                    EntitiesWaitingForScriptBrain[loop].pEntity->CleanUpOldReference(
                        &EntitiesWaitingForScriptBrain[loop].pEntity);
                EntitiesWaitingForScriptBrain[loop].pEntity = NULL;
                EntitiesWaitingForScriptBrain[loop].ScriptBrainIndex = -1;
            }
        }
    }
}
