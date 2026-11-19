#include "cheat.h"
#include "../Animation/CutsceneMgr.h"
#include "../Clothes/clothes.h"
#include "../Collision/ColModel.h"
#include "../Core/Clock.h"
#include "../Core/KeyGen.h"
#include "../Core/ModelIndices.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../FrontEnd/hud.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/population.h"
#include "../Renderer/PostEffects.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/weather.h"
#include "../Text/text.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Bmx.h"
#include "../Vehicles/Boat.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/MonsterTruck.h"
#include "../Vehicles/Planes.h"
#include "../Vehicles/QuadBike.h"
#include "../Vehicles/Trailer.h"
#include "../Event/Events.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/copped.h"
#include "../Task/TaskJumpFall.h"
#include "../Task/TaskTypes.h"
#include "pickups.h"
#include "script.h"
#include <string.h>
#include "../Core/ModelIds.h"

CheatFunction CCheat::m_aCheatFunctions[NUM_CHEATS] = {
    CCheat::WeaponCheat1,
    CCheat::WeaponCheat2,
    CCheat::WeaponCheat3,
    CCheat::MoneyArmourHealthCheat,
    CCheat::WantedLevelUpCheat,
    CCheat::WantedLevelDownCheat,
    CCheat::SunnyWeatherCheat,
    CCheat::ExtraSunnyWeatherCheat,
    CCheat::CloudyWeatherCheat,
    CCheat::RainyWeatherCheat,
    CCheat::FoggyWeatherCheat,
    NULL,
    CCheat::FastTimeCheat,
    CCheat::SlowTimeCheat,
    CCheat::MayhemCheat,
    CCheat::EverybodyAttacksPlayerCheat,
    NULL,
    CCheat::TankCheat,
    CCheat::StockCarCheat,
    CCheat::StockCar2Cheat,
    CCheat::StockCar3Cheat,
    CCheat::StockCar4Cheat,
    CCheat::HearseCheat,
    CCheat::LovefistCheat,
    CCheat::TrashmasterCheat,
    CCheat::GolfcartCheat,
    CCheat::BlowUpCarsCheat,
    NULL,
    NULL,
    CCheat::SuicideCheat,
    NULL,
    NULL,
    CCheat::PinkCarsCheat,
    CCheat::BlackCarsCheat,
    NULL,
    NULL,
    CCheat::FatCheat,
    CCheat::MuscleCheat,
    CCheat::SkinnyCheat,
    CCheat::ElvisLivesCheat,
    CCheat::VillagePeopleCheat,
    CCheat::BeachPartyCheat,
    CCheat::GangsCheat,
    CCheat::GangLandCheat,
    CCheat::NinjaCheat,
    CCheat::LoveConquersAllCheat,
    CCheat::AllCarsAreShitCheat,
    CCheat::AllCarsAreGreatCheat,
    NULL,
    NULL,
    CCheat::FlyboyCheat,
    CCheat::VortexCheat,
    NULL,
    NULL,
    NULL,
    CCheat::MidnightCheat,
    CCheat::DuskCheat,
    CCheat::StormCheat,
    CCheat::SandstormCheat,
    CCheat::PredatorCheat,
    NULL,
    NULL,
    NULL,
    CCheat::ParachuteCheat,
    CCheat::JetpackCheat,
    CCheat::NotWantedCheat,
    CCheat::WantedCheat,
    NULL,
    NULL,
    CCheat::RiotCheat,
    CCheat::FunhouseCheat,
    CCheat::AdrenalineCheat,
    NULL,
    CCheat::DrivebyCheat,
    NULL,
    CCheat::CountrysideInvasionCheat,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    CCheat::StaminaCheat,
    CCheat::WeaponSkillsCheat,
    CCheat::VehicleSkillsCheat,
    CCheat::ApacheCheat,
    CCheat::QuadCheat,
    CCheat::TankerCheat,
    CCheat::DozerCheat,
    CCheat::StuntPlaneCheat,
    CCheat::MonsterTruckCheat,
    NULL,
    NULL,
};

// Android's values, the first 92 of them (it has more cheats)
uint32 CCheat::m_aCheatHashKeys[NUM_CHEATS] = {
    0xde4b237d, 0xb22a28d1, 0x5a783fae, 0xeeccea2b, 0x42af1e28, 0x555fc201, 0x2a845345, 0xe1ef01ea, 0x771b83fc,
    0x5bf12848, 0x44453a17, 0xfcff1d08, 0xb69e8532, 0x8b828076, 0xdd6ed9e9, 0xa290fd8c, 0x3484b5a7, 0x43db914e,
    0xdbc0dd65, 0, 0xd08a30fe, 0x37bf1b4e, 0xb5d40866, 0xe63b0d99, 0x675b8945, 0x4987d5ee, 0x2e8f84e8,
    0x1a9aa3d6, 0xe842f3bc, 0xd5c6a4e, 0x74d4fcb1, 0xb01d13b8, 0x66516ebc, 0x4b137e45, 0, 0x78520e33,
    0x3a577325, 0xd4966d59, 0x5fd1b49d, 0xa7613f99, 0x1792d871, 0xcbc579df, 0x4fedccff, 0x44b34866, 0x2ef877db,
    0x2781e797, 0x2bc1a045, 0xb2afe368, 0xfa8dd45b, 0x8ded75bd, 0x1a5526bc, 0xa48a770b, 0xb07d3b32, 0x80c1e54b,
    0x5dad0087, 0x7f80b950, 0x6c0fa650, 0xf46f2fa4, 0x70164385, 0, 0x885d0b50, 0x151bdcb3, 0xadfa640a,
    0xe57f96ce, 0x40cf761, 0xe1b33eb9, 0xfeda77f7, 0x8ca870dd, 0x9a629401, 0xf53ef5a5, 0xf2aa0c1d, 0xf36345a8,
    0x8990d5e1, 0xb7013b1b, 0xcaec94ee, 0x31f0c3cc, 0xb3b3e72a, 0xc25cdbff, 0xd5cf4eff, 0x680416b1, 0xcf5fda18,
    0xf01286e9, 0xa841cc0a, 0x31ea09cf, 0xe958788a, 0x2c83a7c, 0xe49c3ed4, 0x171ba8cc, 0x86988dae, 0x2bdd2fa1,
    0, 0,
};

void CCheat::DoCheats()
{
    for (int32 i = 0; i < 256; i++)
    {
        if (CPad::NewKeyState.kAscii[i] && !CPad::OldKeyState.kAscii[i])
        {
            AddToCheatString(i);
        }
    }
}

void CCheat::ResetCheats()
{
    memset(m_aCheatsActive, 0, NUM_CHEATS);

    CWeather::ReleaseWeather();

    CTimer::SetTimeScale(1.0f);
    m_CheatString[0] = 0;
    m_bHasPlayerCheated = false;
}

void CCheat::AddToCheatString(char NewChar)
{
    int32 i, j;
    uint32 len, hashKey;
    char testStr[30];

    if (CCutsceneMgr::IsCutsceneRunning())
    {
        return;
    }

    for (i = 28; i >= 0; i--)
    {
        m_CheatString[i + 1] = m_CheatString[i];
    }

    m_CheatString[0] = NewChar;
    m_CheatString[29] = 0;

    len = strlen(m_CheatString);

    if (len >= 6)
    {
        strcpy(testStr, m_CheatString);

        for (j = len; j >= 6; j--)
        {
            hashKey = CKeyGen::GetKey(testStr);

            for (i = 0; i < NUM_CHEATS; i++)
            {
                if (m_aCheatHashKeys[i] == hashKey)
                {
                    if (m_aCheatsActive[i])
                        CHud::SetHelpMessage(TheText.Get("CHEAT8"), true, false, false);
                    else
                        CHud::SetHelpMessage(TheText.Get("CHEAT1"), true, false, false);

                    // the times cheated stat
                    CStats::IncrementStat(TIMES_CHEATED, 1.0f);

                    m_bHasPlayerCheated = true;
                    ActivateCheat(i);

                    m_CheatString[0] = 0;
                    return;
                }
            }

            testStr[j - 1] = 0;
        }
    }
}

void CCheat::WeaponCheat1()
{
    CStreaming::RequestModel(MODEL_BRASSKNUCKLE, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_BAT, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_MOLOTOV, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_COLT45, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_CHROMEGUN, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_MICRO_UZI, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_AK47, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_CUNTGUN, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_ROCKETLA, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_SPRAYCAN, STREAMING_GAME_REQUIRED);

    CStreaming::LoadAllRequestedModels(false);

    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_BRASSKNUCKLE, 1, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_BASEBALLBAT, 1, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_MOLOTOV, 10, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_PISTOL, 100, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_SHOTGUN, 50, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_MICRO_UZI, 150, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_AK47, 120, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_COUNTRYRIFLE, 25, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_ROCKETLAUNCHER, 200, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_SPRAYCAN, 200, true);

    if (FindPlayerPed(1))
    {
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_BRASSKNUCKLE, 1, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_BASEBALLBAT, 1, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_MOLOTOV, 10, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_PISTOL, 100, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_SHOTGUN, 50, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_MICRO_UZI, 150, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_AK47, 120, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_COUNTRYRIFLE, 25, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_ROCKETLAUNCHER, 200, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_SPRAYCAN, 200, true);
    }

    CStreaming::SetModelIsDeletable(MODEL_BRASSKNUCKLE);
    CStreaming::SetModelIsDeletable(MODEL_MICRO_UZI);
    CStreaming::SetModelIsDeletable(MODEL_BAT);
    CStreaming::SetModelIsDeletable(MODEL_MOLOTOV);
    CStreaming::SetModelIsDeletable(MODEL_CHROMEGUN);
    CStreaming::SetModelIsDeletable(MODEL_AK47);
    CStreaming::SetModelIsDeletable(MODEL_CUNTGUN);
    CStreaming::SetModelIsDeletable(MODEL_ROCKETLA);
    CStreaming::SetModelIsDeletable(MODEL_SPRAYCAN);
}

void CCheat::WeaponCheat2()
{
    CStreaming::RequestModel(MODEL_KNIFECUR, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_GRENADE, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_DESERT_EAGLE, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_SAWNOFF, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_TEC9, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_M4, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_SNIPER, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_FLAME, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_FIRE_EX, STREAMING_GAME_REQUIRED);

    CStreaming::LoadAllRequestedModels(false);

    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_KNIFE, 0, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_GRENADE, 10, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_DESERT_EAGLE, 40, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_SAWNOFF_SHOTGUN, 40, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_TEC9, 150, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_M4, 150, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_SNIPERRIFLE, 21, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_FLAMETHROWER, 500, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_EXTINGUISHER, 200, true);

    if (FindPlayerPed(1))
    {
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_KNIFE, 0, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_GRENADE, 10, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_DESERT_EAGLE, 40, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_SAWNOFF_SHOTGUN, 40, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_TEC9, 150, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_M4, 150, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_SNIPERRIFLE, 21, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_FLAMETHROWER, 500, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_EXTINGUISHER, 200, true);
    }

    CStreaming::SetModelIsDeletable(MODEL_KNIFECUR);
    CStreaming::SetModelIsDeletable(MODEL_GRENADE);
    CStreaming::SetModelIsDeletable(MODEL_DESERT_EAGLE);
    CStreaming::SetModelIsDeletable(MODEL_SAWNOFF);
    CStreaming::SetModelIsDeletable(MODEL_TEC9);
    CStreaming::SetModelIsDeletable(MODEL_M4);
    CStreaming::SetModelIsDeletable(MODEL_SNIPER);
    CStreaming::SetModelIsDeletable(MODEL_FLAME);
    CStreaming::SetModelIsDeletable(MODEL_FIRE_EX);
}

void CCheat::WeaponCheat3()
{
    CStreaming::RequestModel(MODEL_CHNSAW, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_SILENCED, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_SHOTGSPA, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_MP5LNG, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_M4, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_HEATSEEK, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_SATCHEL, STREAMING_GAME_REQUIRED);
    CStreaming::RequestModel(MODEL_BOMB, STREAMING_GAME_REQUIRED);

    CStreaming::LoadAllRequestedModels(false);

    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_CHAINSAW, 0, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_REMOTE_SATCHEL_CHARGE, 5, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_PISTOL_SILENCED, 40, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_SPAS12_SHOTGUN, 30, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_MP5, 100, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_M4, 150, true);
    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_ROCKETLAUNCHER_HS, 200, true);

    if (FindPlayerPed(1))
    {
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_CHAINSAW, 0, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_REMOTE_SATCHEL_CHARGE, 5, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_PISTOL_SILENCED, 40, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_SPAS12_SHOTGUN, 30, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_MP5, 100, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_M4, 150, true);
        FindPlayerPed(1)->GiveWeapon(WEAPONTYPE_ROCKETLAUNCHER_HS, 200, true);
    }

    CStreaming::SetModelIsDeletable(MODEL_CHNSAW);
    CStreaming::SetModelIsDeletable(MODEL_SILENCED);
    CStreaming::SetModelIsDeletable(MODEL_SHOTGSPA);
    CStreaming::SetModelIsDeletable(MODEL_MP5LNG);
    CStreaming::SetModelIsDeletable(MODEL_M4);
    CStreaming::SetModelIsDeletable(MODEL_HEATSEEK);
    CStreaming::SetModelIsDeletable(MODEL_SATCHEL);
    CStreaming::SetModelIsDeletable(MODEL_BOMB);
}

void CCheat::HealthCheat()
{
    FindPlayerPed(-1)->m_nHealth = CWorld::Players[0].MaxHealth;

    if (FindPlayerVehicle(-1, false))
    {
        FindPlayerVehicle(-1, false)->m_nHealth = 1000.0f;

        if (FindPlayerVehicle(-1, false)->GetBaseVehicleType() == VEHICLE_TYPE_CAR ||
            FindPlayerVehicle(-1, false)->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
        {
            if (FindPlayerVehicle(-1, false)->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
            {
                ((CAutomobile *)FindPlayerVehicle(-1, false))->m_BlowUpTimer = 0.0f;
                FindPlayerVehicle(-1, false)->Fix();
            }
            else
            {
                ((CBike *)FindPlayerVehicle(-1, false))->m_BlowUpTimer = 0.0f;
                FindPlayerVehicle(-1, false)->Fix();
            }
        }
    }
}

void CCheat::MoneyArmourHealthCheat()
{
    CWorld::Players[CWorld::PlayerInFocus].Score += 250000;
    FindPlayerPed(-1)->m_nArmour = CWorld::Players[0].MaxArmour;
    HealthCheat();
}

void CCheat::WantedLevelUpCheat()
{
    FindPlayerPed(-1)->CheatWantedLevel(MIN(FindPlayerPed(-1)->GetWantedLevel() + 2, WANTED_LEVEL6));
}

void CCheat::WantedLevelDownCheat()
{
    FindPlayerPed(-1)->CheatWantedLevel(WANTED_CLEAN);
}

void CCheat::SunnyWeatherCheat()
{
    CWeather::ForceWeatherNow(WEATHER_SUNNY_LA);
}

void CCheat::ExtraSunnyWeatherCheat()
{
    CWeather::ForceWeatherNow(WEATHER_EXTRASUNNY_LA);
}

void CCheat::CloudyWeatherCheat()
{
    CWeather::ForceWeatherNow(WEATHER_CLOUDY_LA);
}

void CCheat::RainyWeatherCheat()
{
    CWeather::ForceWeatherNow(WEATHER_RAINY_COUNTRYSIDE);
}

void CCheat::FoggyWeatherCheat()
{
    CWeather::ForceWeatherNow(WEATHER_FOGGY_SF);
}

void CCheat::FastTimeCheat()
{
    if (CTimer::GetTimeScale() < 4.0f)
    {
        CTimer::SetTimeScale(CTimer::GetTimeScale() * 2.0f);
    }
}

void CCheat::SlowTimeCheat()
{
    if (CTimer::GetTimeScale() > 0.25f)
    {
        CTimer::SetTimeScale(CTimer::GetTimeScale() * 0.5f);
    }
}

CVehicle *CCheat::VehicleCheat(int32 modelId)
{
    CVehicle *pNewVehicle = NULL;

    if (FindPlayerPed(-1)->GetAreaCode() != AREA_MAIN_MAP)
    {
        return NULL;
    }

    if (CPools::GetVehiclePool().GetNoOfUsedSpaces() > 50)
    {
        return NULL;
    }

    uint32 flags = CStreaming::GetModelFlags(modelId);
    CStreaming::RequestModel(modelId, STREAMING_GAME_REQUIRED);
    CStreaming::LoadAllRequestedModels(false);

    if (CStreaming::HasModelLoaded(modelId))
    {
        if (!(flags & STREAMING_GAME_REQUIRED))
        {
            CStreaming::SetModelIsDeletable(modelId);
            CStreaming::SetModelTxdIsDeletable(modelId);
        }

        switch (((CVehicleModelInfo *)CModelInfo::GetModelInfo(modelId))->GetVehicleClass())
        {
        case VEHICLE_TYPE_MONSTERTRUCK:
            pNewVehicle = new CMonsterTruck(modelId, RANDOM_VEHICLE);
            break;
        case VEHICLE_TYPE_QUADBIKE:
            pNewVehicle = new CQuadBike(modelId, RANDOM_VEHICLE);
            break;
        case VEHICLE_TYPE_HELI:
            pNewVehicle = new CHeli(modelId, RANDOM_VEHICLE);
            break;
        case VEHICLE_TYPE_PLANE:
            pNewVehicle = new CPlane(modelId, RANDOM_VEHICLE);
            break;
        case VEHICLE_TYPE_BIKE:
            pNewVehicle = new CBike(modelId, RANDOM_VEHICLE);
            ((CBike *)pNewVehicle)->m_nBikeFlags.bOnSideStand = true;
            break;
        case VEHICLE_TYPE_BMX:
            pNewVehicle = new CBmx(modelId, RANDOM_VEHICLE);
            ((CBmx *)pNewVehicle)->m_nBikeFlags.bOnSideStand = true;
            break;
        case VEHICLE_TYPE_TRAILER:
            pNewVehicle = new CTrailer(modelId, RANDOM_VEHICLE);
            break;
        case VEHICLE_TYPE_BOAT:
            pNewVehicle = new CBoat(modelId, RANDOM_VEHICLE);
            break;
        default:
            pNewVehicle = new CAutomobile(modelId, RANDOM_VEHICLE, true);
            break;
        }

        if (pNewVehicle)
        {
            float vehicleRadius = CModelInfo::GetColModel(pNewVehicle->GetModelIndex()).GetBoundRadius();

            CVector vecSpawnPos = FindPlayerPed(-1)->GetPosition();
            vecSpawnPos += FindPlayerPed(-1)->GetMatrix().GetForward() * (vehicleRadius + 2.0f);

            pNewVehicle->SetPosition(vecSpawnPos);
            pNewVehicle->SetOrientation(0.0f, 0.0f, FindPlayerPed(-1)->m_fCurrentHeading + HALFPI);
            pNewVehicle->SetStatus(STATUS_ABANDONED);
            pNewVehicle->SetCarDoorLocks(CARLOCK_UNLOCKED);

            CWorld::Add(pNewVehicle);

            CTheScripts::ClearSpaceForMissionEntity(vecSpawnPos, pNewVehicle);

            if (pNewVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
            {
                ((CBike *)pNewVehicle)->PlaceOnRoadProperly();
            }
            else if (pNewVehicle->GetBaseVehicleType() != VEHICLE_TYPE_BOAT)
            {
                ((CAutomobile *)pNewVehicle)->PlaceOnRoadProperly();
            }
        }
    }

    return pNewVehicle;
}

void CCheat::TankCheat()
{
    VehicleCheat(432);
}

void CCheat::StockCarCheat()
{
    VehicleCheat(504);
}

void CCheat::StockCar2Cheat()
{
    VehicleCheat(505);
}

void CCheat::StockCar3Cheat()
{
    VehicleCheat(502);
}

void CCheat::StockCar4Cheat()
{
    VehicleCheat(503);
}

void CCheat::HearseCheat()
{
    VehicleCheat(442);
}

void CCheat::LovefistCheat()
{
    VehicleCheat(409);
}

void CCheat::TrashmasterCheat()
{
    VehicleCheat(408);
}

void CCheat::GolfcartCheat()
{
    VehicleCheat(457);
}

void CCheat::BlowUpCarsCheat()
{
    Int32 i;

    CVehiclePool &VehPool = CPools::GetVehiclePool();
    CVehicle *pVehicle;

    i = VehPool.GetSize();
    while (i--)
    {
        pVehicle = VehPool.GetSlot(i);
        if (pVehicle)
        {
            pVehicle->BlowUpCar(NULL, false);
        }
    }
}

void CCheat::MayhemCheat()
{
    m_aCheatsActive[MAYHEM_CHEAT] = !m_aCheatsActive[MAYHEM_CHEAT];

    if (m_aCheatsActive[MAYHEM_CHEAT])
    {
        // one i for both loops, as in the original's DWARF: this compiler's for scope leaves the for's i in the block
        for (int i = PEDTYPE_CIVMALE; i <= PEDTYPE_PROSTITUTE; i++)
        {
            CPedType::SetPedTypeAsAcquaintance(ACQUAINTANCE_TYPE_PED_HATE, i, 0xfffff);
        }

        CPedPool &pool = CPools::GetPedPool();
        CPed *pPed;

        i = pool.GetSize();
        while (i--)
        {
            pPed = pool.GetSlot(i);
            if (pPed && !pPed->IsPlayer())
            {
                for (int k = PEDTYPE_CIVMALE; k <= PEDTYPE_PROSTITUTE; k++)
                {
                    pPed->m_acquaintances.SetAsAcquaintance(ACQUAINTANCE_TYPE_PED_HATE, CPedType::GetPedFlag(k));
                }

                CPed *pClosest = pPed->GetPedIntelligence()->GetClosestPedInRange();
                if (pClosest)
                {
                    CEventAcquaintancePedHate eventHate(pClosest);
                    eventHate.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT);
                    pPed->GetPedIntelligence()->AddEvent(eventHate, false);
                }
            }
        }
    }
}

void CCheat::EverybodyAttacksPlayerCheat()
{
    m_aCheatsActive[EVERYBODYATTACKSPLAYER_CHEAT] = !m_aCheatsActive[EVERYBODYATTACKSPLAYER_CHEAT];

    if (m_aCheatsActive[EVERYBODYATTACKSPLAYER_CHEAT])
    {
        CPedPool &pool = CPools::GetPedPool();
        CPed *pPed;

        int i = pool.GetSize();
        while (i--)
        {
            pPed = pool.GetSlot(i);
            if (pPed && !pPed->IsPlayer())
            {
                pPed->m_acquaintances.SetAsAcquaintance(ACQUAINTANCE_TYPE_PED_HATE,
                                                        CPedType::GetPedFlag(PEDTYPE_PLAYER1));

                CEventAcquaintancePedHate event(FindPlayerPed(-1));
                event.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT);
                pPed->GetPedIntelligence()->AddEvent(event, false);
            }
        }
    }
}

void CCheat::SuicideCheat()
{
    CPedDamageResponseCalculator damageResponseCalculator(NULL, 1000.0f, WEAPONTYPE_UNARMED, PED_SPHERE_CHEST, false);
    CEventDamage event(NULL, CTimer::GetTimeInMilliseconds(), WEAPONTYPE_UNARMED, PED_SPHERE_CHEST, 0, false, false);

    if (event.AffectsPed(FindPlayerPed(-1)))
    {
        damageResponseCalculator.ComputeDamageResponse(FindPlayerPed(-1), event.GetDamageResponseData(), true);
    }
    else
    {
        event.GetDamageResponseData().SetDamageCalculated();
    }

    FindPlayerPed(-1)->GetPedIntelligence()->AddEvent(event, false);
}

void CCheat::JetpackCheat()
{
    if (!FindPlayerPed(-1)->GetPedIntelligence()->GetTaskJetPack())
    {
        CTask *pTask = new CTaskSimpleJetPack(NULL, 10.0f, 0, NULL);
        CEventScriptCommand cEvent(TASK_PRIORITY_PRIMARY, pTask, false);
        FindPlayerPed(-1)->GetPedIntelligence()->AddEvent(cEvent, false);
    }
}

void CCheat::PinkCarsCheat()
{
    m_aCheatsActive[PINKCARS_CHEAT] = !m_aCheatsActive[PINKCARS_CHEAT];
    if (m_aCheatsActive[PINKCARS_CHEAT])
    {
        m_aCheatsActive[BLACKCARS_CHEAT] = false;
    }
}

void CCheat::BlackCarsCheat()
{
    m_aCheatsActive[BLACKCARS_CHEAT] = !m_aCheatsActive[BLACKCARS_CHEAT];
    if (m_aCheatsActive[BLACKCARS_CHEAT])
    {
        m_aCheatsActive[PINKCARS_CHEAT] = false;
    }
}

void CCheat::FatCheat()
{
    // the fat stat
    CStats::SetStatValue(FAT, 1000.0f);
    if (FindPlayerPed(-1)->GetPedState() != PED_DRIVING)
    {
        CClothes::RebuildPlayer(FindPlayerPed(-1), false);
    }
}

void CCheat::MuscleCheat()
{
    // the muscle stat
    CStats::SetStatValue(BODY_MUSCLE, 1000.0f);
    if (FindPlayerPed(-1)->GetPedState() != PED_DRIVING)
    {
        CClothes::RebuildPlayer(FindPlayerPed(-1), false);
    }
}

void CCheat::SkinnyCheat()
{
    CStats::SetStatValue(FAT, 0.0f);
    CStats::SetStatValue(BODY_MUSCLE, 0.0f);

    if (FindPlayerPed(-1)->GetPedState() != PED_DRIVING)
    {
        CClothes::RebuildPlayer(FindPlayerPed(-1), false);
    }
}

void CCheat::ElvisLivesCheat()
{
    m_aCheatsActive[ELVISLIVES_CHEAT] = !m_aCheatsActive[ELVISLIVES_CHEAT];

    if (m_aCheatsActive[ELVISLIVES_CHEAT])
    {
        Int32 Array[8] = {82, 83, 84, -2, -2, -2, -2, -2};
        CStreaming::StreamPedsIntoRandomSlots(Array);
    }
}

void CCheat::VillagePeopleCheat()
{
    m_aCheatsActive[VILLAGEPEOPLE_CHEAT] = !m_aCheatsActive[VILLAGEPEOPLE_CHEAT];

    if (m_aCheatsActive[VILLAGEPEOPLE_CHEAT])
    {
        Int32 Array[8] = {27, 161, 287, 284, 248, -2, -2, -2};
        CStreaming::StreamPedsIntoRandomSlots(Array);

        EverybodyAttacksPlayerCheat();

        m_aCheatsActive[WEAPONSFORALL_CHEAT] = true;
    }
    else
    {
        m_aCheatsActive[WEAPONSFORALL_CHEAT] = false;
        EverybodyAttacksPlayerCheat();
    }
}

void CCheat::BeachPartyCheat()
{
    m_aCheatsActive[BEACHPARTY_CHEAT] = !m_aCheatsActive[BEACHPARTY_CHEAT];

    if (m_aCheatsActive[BEACHPARTY_CHEAT])
    {
        Int32 Array[8] = {18, 45, 138, 139, 140, -2, -2, -2};
        CStreaming::StreamPedsIntoRandomSlots(Array);

        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("torso", NULL, CLOTHES_TEX_SHIRT);
        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("shortskhaki", "shorts", CLOTHES_TEX_TROUSERS);
        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("flipflop", "flipflop", CLOTHES_TEX_SHOES);
        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("glasses04dark", "glasses04", CLOTHES_TEX_GLASSES);

        if (FindPlayerPed(-1)->GetPedState() != PED_DRIVING)
        {
            CClothes::RebuildPlayer(FindPlayerPed(-1), false);
        }

        ExtraSunnyWeatherCheat();

        ClearVehiclePopulationCheats(BEACHPARTY_CHEAT);

        CStreaming::ReclassifyLoadedCars();
    }
}

void CCheat::GangsCheat()
{
    m_aCheatsActive[GANGS_CHEAT] = !m_aCheatsActive[GANGS_CHEAT];

    if (m_aCheatsActive[GANGS_CHEAT])
    {
        Int32 Array[8] = {102, 103, 104, 105, 106, 108, 109, 110};
        CStreaming::StreamPedsIntoRandomSlots(Array);
    }
}

void CCheat::GangLandCheat()
{
    m_aCheatsActive[GANGLAND_CHEAT] = !m_aCheatsActive[GANGLAND_CHEAT];
    CPopulation::m_bOnlyCreateRandomGangMembers = m_aCheatsActive[GANGLAND_CHEAT];
}

void CCheat::NinjaCheat()
{
    m_aCheatsActive[NINJA_CHEAT] = !m_aCheatsActive[NINJA_CHEAT];

    if (m_aCheatsActive[NINJA_CHEAT])
    {
        Int32 Array[8] = {117, 118, 120, -2, -2, -2, -2, -2};
        CStreaming::StreamPedsIntoRandomSlots(Array);

        ClearVehiclePopulationCheats(NINJA_CHEAT);

        CStreaming::ReclassifyLoadedCars();

        if (!m_aCheatsActive[BLACKCARS_CHEAT])
        {
            BlackCarsCheat();
        }

        CStreaming::RequestModel(MODEL_KATANA, STREAMING_GAME_REQUIRED);
        CStreaming::LoadAllRequestedModels(false);

        FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_KATANA, 0, true);
        FindPlayerPed(-1)->SetCurrentWeapon(WEAPONTYPE_KATANA);
    }
    else
    {
        if (m_aCheatsActive[BLACKCARS_CHEAT])
        {
            BlackCarsCheat();
        }
    }
}

void CCheat::LoveConquersAllCheat()
{
    m_aCheatsActive[LOVECONQUERSALL_CHEAT] = !m_aCheatsActive[LOVECONQUERSALL_CHEAT];

    if (m_aCheatsActive[LOVECONQUERSALL_CHEAT])
    {
        Int32 Array[8] = {249, 63, 64, 75, 238, 85, 207, -2};
        CStreaming::StreamPedsIntoRandomSlots(Array);

        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("gimpleg", "gimpleg", CLOTHES_TEX_EXTRA1);

        if (FindPlayerPed(-1)->GetPedState() != PED_DRIVING)
        {
            CClothes::RebuildPlayer(FindPlayerPed(-1), false);
        }
    }
}

void CCheat::AllCarsAreShitCheat()
{
    m_aCheatsActive[ALLCARSARESHIT_CHEAT] = !m_aCheatsActive[ALLCARSARESHIT_CHEAT];

    if (m_aCheatsActive[ALLCARSARESHIT_CHEAT])
    {
        ClearVehiclePopulationCheats(ALLCARSARESHIT_CHEAT);
        CStreaming::ReclassifyLoadedCars();
    }
}

void CCheat::AllCarsAreGreatCheat()
{
    m_aCheatsActive[ALLCARSAREGREAT_CHEAT] = !m_aCheatsActive[ALLCARSAREGREAT_CHEAT];

    if (m_aCheatsActive[ALLCARSAREGREAT_CHEAT])
    {
        ClearVehiclePopulationCheats(ALLCARSAREGREAT_CHEAT);
        CStreaming::ReclassifyLoadedCars();
    }
}

void CCheat::FlyboyCheat()
{
    VehicleCheat(520);
}

void CCheat::VortexCheat()
{
    VehicleCheat(539);
}

void CCheat::MidnightCheat()
{
    m_aCheatsActive[MIDNIGHT_CHEAT] = !m_aCheatsActive[MIDNIGHT_CHEAT];

    if (m_aCheatsActive[MIDNIGHT_CHEAT])
    {
        CClock::ms_nGameClockHours = 0;
        CClock::ms_nGameClockMinutes = 0;
        CClock::ms_nGameClockSeconds = 0;
    }
}

void CCheat::DuskCheat()
{
    m_aCheatsActive[DUSK_CHEAT] = !m_aCheatsActive[DUSK_CHEAT];

    if (m_aCheatsActive[DUSK_CHEAT])
    {
        CClock::ms_nGameClockHours = 21;
        CClock::ms_nGameClockMinutes = 0;
        CClock::ms_nGameClockSeconds = 0;
    }
}

void CCheat::StormCheat()
{
    CWeather::ForceWeatherNow(WEATHER_RAINY_COUNTRYSIDE);
    CWeather::Rain = 1.0f;
    CWeather::Wind = 1.0f;
}

void CCheat::SandstormCheat()
{
    CWeather::ForceWeatherNow(WEATHER_SANDSTORM_DESERT);
}

void CCheat::PredatorCheat()
{
}

void CCheat::ParachuteCheat()
{
    CStreaming::RequestModel(MODEL_GUN_PARA, STREAMING_GAME_REQUIRED);
    CStreaming::LoadAllRequestedModels(false);

    FindPlayerPed(-1)->GiveWeapon(WEAPONTYPE_PARACHUTE, 0, true);
    FindPlayerPed(-1)->SetCurrentWeapon(WEAPONTYPE_PARACHUTE);
}

void CCheat::NotWantedCheat()
{
    FindPlayerPed(-1)->CheatWantedLevel(WANTED_CLEAN);
    m_aCheatsActive[NOTWANTED_CHEAT] = !m_aCheatsActive[NOTWANTED_CHEAT];
}

void CCheat::WantedCheat()
{
    FindPlayerPed(-1)->CheatWantedLevel(WANTED_LEVEL6);
}

void CCheat::RiotCheat()
{
    m_aCheatsActive[RIOT_CHEAT] = !m_aCheatsActive[RIOT_CHEAT];
}

void CCheat::FunhouseCheat()
{
    m_aCheatsActive[FUNHOUSE_CHEAT] = !m_aCheatsActive[FUNHOUSE_CHEAT];

    if (m_aCheatsActive[FUNHOUSE_CHEAT])
    {
        Int32 Array[8] = {167, 205, 264, -2, -2, -2, -2, -2};
        CStreaming::StreamPedsIntoRandomSlots(Array);

        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("torso", "torso", CLOTHES_TEX_SHIRT);
        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("legsheart", "legs", CLOTHES_TEX_TROUSERS);
        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("timberhike", "bask1", CLOTHES_TEX_SHOES);
        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("groucho", "grouchos", CLOTHES_TEX_GLASSES);
        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("hairpink", "head", CLOTHES_TEX_HEAD);

        if (FindPlayerPed(-1)->GetPedState() != PED_DRIVING)
        {
            CClothes::RebuildPlayer(FindPlayerPed(-1), false);
        }

        ClearVehiclePopulationCheats(FUNHOUSE_CHEAT);

        CStreaming::ReclassifyLoadedCars();

        ExtraSunnyWeatherCheat();
        CPostEffects::m_bHeatHazeFX = true;
    }
    else
    {
        CPostEffects::m_bHeatHazeFX = false;
    }
}

void CCheat::AdrenalineCheat()
{
    m_aCheatsActive[ADRENALINE_CHEAT] = !m_aCheatsActive[ADRENALINE_CHEAT];

    if (m_aCheatsActive[ADRENALINE_CHEAT])
    {
        CPickups::GivePlayerGoodiesWithPickUpMI(MI_PICKUP_ADRENALINE, 0);
    }
    else
    {
        FindPlayerPed(-1)->GetPlayerData()->m_bAdrenaline = false;
    }
}

void CCheat::DrivebyCheat()
{
    m_aCheatsActive[DRIVEBY_CHEAT] = !m_aCheatsActive[DRIVEBY_CHEAT];

    if (m_aCheatsActive[DRIVEBY_CHEAT])
    {
        if (FindPlayerPed(-1)->m_WeaponSlots[WEAPONSLOT_TYPE_SMG].m_eWeaponType == WEAPONTYPE_UNARMED)
        {
            FindPlayerPed(-1)->GiveDelayedWeapon(WEAPONTYPE_MICRO_UZI, 150);
            FindPlayerPed(-1)->SetCurrentWeapon(WEAPONTYPE_MICRO_UZI);
        }
    }
}

void CCheat::CountrysideInvasionCheat()
{
    m_aCheatsActive[COUNTRYSIDEINVASION_CHEAT] = !m_aCheatsActive[COUNTRYSIDEINVASION_CHEAT];

    if (m_aCheatsActive[COUNTRYSIDEINVASION_CHEAT])
    {
        Int32 Array[8] = {196, 197, 198, 157, 158, 159, 160, 161};
        CStreaming::StreamPedsIntoRandomSlots(Array);

        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("timberfawn", "bask1", CLOTHES_TEX_SHOES);
        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("captruck", "captruck", CLOTHES_TEX_HAT);
        FindPlayerPed(-1)->GetPlayerData()->m_pClothes->SetTextureAndModel("countrytr", "countrytr", CLOTHES_TEX_EXTRA1);

        if (FindPlayerPed(-1)->GetPedState() != PED_DRIVING)
        {
            CClothes::RebuildPlayer(FindPlayerPed(-1), false);
        }

        ClearVehiclePopulationCheats(COUNTRYSIDEINVASION_CHEAT);

        CStreaming::ReclassifyLoadedCars();
    }
}

void CCheat::StaminaCheat()
{
    CStats::SetStatValue(STAMINA, 1000.0f);
}

void CCheat::WeaponSkillsCheat()
{
    CStats::SetStatValue(WEAPONTYPE_PISTOL_SKILL, 1000.0f);
    CStats::SetStatValue(WEAPONTYPE_PISTOL_SILENCED_SKILL, 1000.0f);
    CStats::SetStatValue(WEAPONTYPE_DESERT_EAGLE_SKILL, 1000.0f);
    CStats::SetStatValue(WEAPONTYPE_SHOTGUN_SKILL, 1000.0f);
    CStats::SetStatValue(WEAPONTYPE_SAWNOFF_SHOTGUN_SKILL, 1000.0f);
    CStats::SetStatValue(WEAPONTYPE_SPAS12_SHOTGUN_SKILL, 1000.0f);
    CStats::SetStatValue(WEAPONTYPE_MICRO_UZI_SKILL, 1000.0f);
    CStats::SetStatValue(WEAPONTYPE_MP5_SKILL, 1000.0f);
    CStats::SetStatValue(WEAPONTYPE_AK47_SKILL, 1000.0f);
    CStats::SetStatValue(WEAPONTYPE_M4_SKILL, 1000.0f);
    CStats::SetStatValue(WEAPONTYPE_SNIPERRIFLE_SKILL, 1000.0f);
}

void CCheat::VehicleSkillsCheat()
{
    CStats::SetStatValue(DRIVING_SKILL, 1000.0f);
    CStats::SetStatValue(FLYING_SKILL, 1000.0f);
    CStats::SetStatValue(BIKE_SKILL, 1000.0f);
    CStats::SetStatValue(CYCLE_SKILL, 1000.0f);
}

void CCheat::ApacheCheat()
{
    VehicleCheat(425);
}

void CCheat::QuadCheat()
{
    VehicleCheat(471);
}

void CCheat::TankerCheat()
{
    CVehicle *pTanker = VehicleCheat(514);

    if (pTanker)
    {
        CStreaming::RequestModel(MODEL_PETROTR, 0);
        CStreaming::LoadAllRequestedModels(false);

        if (CStreaming::HasModelLoaded(MODEL_PETROTR))
        {
            CVehicle *pNewVehicle = new CTrailer(584, RANDOM_VEHICLE);

            if (pNewVehicle)
            {
                pNewVehicle->SetPosition(pTanker->GetPosition());
                pNewVehicle->SetOrientation(0.0f, 0.0f, 200.0f * PI / 180.0f);
                pNewVehicle->SetStatus(STATUS_ABANDONED);

                CWorld::Add(pNewVehicle);

                pNewVehicle->SetTowLink(pTanker, true);
            }
        }
    }
}

void CCheat::DozerCheat()
{
    VehicleCheat(486);
}

void CCheat::StuntPlaneCheat()
{
    VehicleCheat(513);
}

void CCheat::MonsterTruckCheat()
{
    VehicleCheat(556);
}
