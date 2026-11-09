#include "script.h"
#include "../Peds/PedType.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84ade0-84ae80, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"

// MiamiViceFlag is unused: San Andreas has no Miami Vice cops
bool CRunningScript::ThisIsAValidRandomCop(uint32 PedModelIndex, Int32 CopFlag, Int32 SwatFlag, Int32 FBIFlag,
                                           Int32 ArmyFlag, Int32 MiamiViceFlag)
{
    // ped model ids: 280-282 the city cops, 284 the bike cop, 285 SWAT, 286 FBI, 287 army (the rural cop, 283,
    // isn't a random cop)
    switch (PedModelIndex)
    {
    case 280:
    case 281:
    case 282:
    case 284:
        if (CopFlag)
            return true;
        break;
    case 285:
        if (SwatFlag)
            return true;
        break;
    case 286:
        if (FBIFlag)
            return true;
        break;
    case 287:
        if (ArmyFlag)
            return true;
        break;
    }
    return false;
}

bool CRunningScript::ThisIsAValidRandomPed(uint32 PedType, Int32 CivilianFlag, Int32 GangFlag, Int32 CriminalFlag)
{
    switch (PedType)
    {
    case PEDTYPE_CIVMALE:
    case PEDTYPE_CIVFEMALE:
        if (CivilianFlag)
            return true;
        break;
    case PEDTYPE_GANG1:
    case PEDTYPE_GANG2:
    case PEDTYPE_GANG3:
    case PEDTYPE_GANG4:
    case PEDTYPE_GANG5:
    case PEDTYPE_GANG6:
    case PEDTYPE_GANG7:
    case PEDTYPE_GANG8:
    case PEDTYPE_GANG9:
        if (GangFlag)
            return true;
        break;
    case PEDTYPE_CRIMINAL:
    case PEDTYPE_PROSTITUTE:
        if (CriminalFlag)
            return true;
        break;
    }
    return false;
}
