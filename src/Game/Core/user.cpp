#include "user.h"
#include <stddef.h>

#include "Game.h"
#include "World.h"
#include "player.h"
#include "zones.h"
#include "../Control/entryexits.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Vehicle.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../FrontEnd/hud.h"
#include "../Text/text.h"

// Android's definitions. CPlaceName's and CCurrentVehicle's constructors, defined below, only store zeros, and cl gives
// them no dynamic initialiser: the .CRT$XCU has only the six header constants', as the original's does (8a4bb8)
CPlaceName CUserDisplay::PlaceName;
COnscreenTimer CUserDisplay::OnscnTimer;
CCurrentVehicle CUserDisplay::CurrentVehicle;

void CPlaceName::Init()
{
    pNavZone = NULL;
    Timer = 0;
}

GxtChar *CPlaceName::GetForMap(float x, float y)
{
    CVector PlayerPos;

    // libGTASA's DWARF has pPlayerPed in a block of its own (48), PlayerPos at function level
    {
        CPed *pPlayerPed = CWorld::Players[CWorld::PlayerInFocus].pPed;

        if (pPlayerPed->m_nPedFlags.bInVehicle)
            PlayerPos = pPlayerPed->m_pMyVehicle->GetPosition();
        else
        {
            PlayerPos = pPlayerPed->GetPosition();
            CEntryExitManager::GetPositionRelativeToOutsideWorld(PlayerPos);
        }
    }

    CVector CursorPos(x, y, PlayerPos.z);
    CZone *CurrNavZone = CTheZones::FindSmallestZoneForPosition(&CursorPos, false);
    return CurrNavZone->GetTranslatedName();
}

void CPlaceName::ProcessAfterFrontEndShutDown()
{
    CHud::m_ZoneState = CHud::ZONE_OFF;
    CHud::m_pLastZoneName = NULL;
    Timer = 250;
}

void CPlaceName::Display()
{
    // the original's bug: with no zone this passes an uninitialised pointer on, which Android fixed
    GxtChar *DisplayName;
    if (pNavZone)
        DisplayName = pNavZone->GetTranslatedName();
    CHud::SetZoneName((char *)DisplayName, false);
}

void CCurrentVehicle::Init()
{
    pCurrentVehicle = NULL;
}

void CCurrentVehicle::Display()
{
    if (pCurrentVehicle)
    {
        const char *AsciiDisplayName = ((CVehicleModelInfo *)CModelInfo::GetModelInfo(pCurrentVehicle->GetModelIndex()))->GetGameName();
        GxtChar *DisplayName = (GxtChar *)TheText.Get(AsciiDisplayName);
        CHud::SetVehicleName((char *)DisplayName);
    }
    else
        CHud::SetVehicleName(NULL);
}

void CUserDisplay::Init()
{
    PlaceName.Init();
    OnscnTimer.Init();
    CurrentVehicle.Init();
}

CPlaceName::CPlaceName()
{
    pNavZone = NULL;
    Timer = 0;
}

void CPlaceName::Process()
{
    CPed *pPlayerPed;
    CVector PlayerPos;
    CZone *CurrNavZone;
    Bool8 bNewZone;  // only ever stored: libGTASA's DWARF declares it, its location list 0 then 1 (the stores below)

    pPlayerPed = CWorld::Players[CWorld::PlayerInFocus].pPed;
    if (pPlayerPed->m_nPedFlags.bInVehicle)
        PlayerPos = pPlayerPed->m_pMyVehicle->GetPosition();
    else
    {
        PlayerPos = pPlayerPed->GetPosition();
        CEntryExitManager::GetPositionRelativeToOutsideWorld(PlayerPos);
    }

    CurrNavZone = CTheZones::FindSmallestZoneForPosition(&PlayerPos, false);

    if (!CurrNavZone)
        Init();

    bNewZone = FALSE;
    if (((CurrNavZone == pNavZone || CGame::currArea != AREA_MAIN_MAP) && pNavZone) ||
        (CurrNavZone && pNavZone && CurrNavZone->TextLabel == pNavZone->TextLabel))
    {
        if (Timer > 0)
            Timer--;
    }
    else
    {
        pNavZone = CurrNavZone;
        Timer = 250;
        bNewZone = TRUE;
    }

    Display();
}

CCurrentVehicle::CCurrentVehicle()
{
    pCurrentVehicle = NULL;
}

void CCurrentVehicle::Process()
{
    CPlayerInfo *pLocalPlayer = &CWorld::Players[CWorld::PlayerInFocus];
    if (pLocalPlayer->pPed->m_nPedFlags.bInVehicle)
        pCurrentVehicle = pLocalPlayer->pPed->m_pMyVehicle;
    else
        pCurrentVehicle = NULL;
    Display();
}

void CUserDisplay::Process()
{
    PlaceName.Process();
    OnscnTimer.Process();
    CurrentVehicle.Process();
}
