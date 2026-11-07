#include "GenericGameStorage.h"
#include "SaveStructures.h"
#include "../Control/gangwars.h"
#include "../Control/stuntjump.h"
#include "../Core/Pools.h"
#include "../Core/Stats.h"
#include "../Core/zones.h"
#include "../Buildings/IplStore.h"
#include "../Control/pickups.h"
#include "../Vehicles/cargen.h"
#include "../Objects/Object.h"
#include "../Core/player.h"
#include "../Renderer/Streaming.h"
#include "../Control/gamelogic.h"
#include "../Control/setpieces.h"
#include "../Control/shopping.h"
#include "../Control/tag.h"
#include "../Peds/Gangs.h"
#include "../Peds/PedType.h"
#include "../Renderer/specialfx.h"

bool CGameLogic::Save()
{
    Int32 C;

    CGenericGameStorage::SaveDataToWorkBuffer(&NumAfterDeathStartPoints, 4);
    CGenericGameStorage::SaveDataToWorkBuffer(&bPenaltyForDeathApplies, 1);
    CGenericGameStorage::SaveDataToWorkBuffer(&bPenaltyForArrestApplies, 1);
    CGenericGameStorage::SaveDataToWorkBuffer(&GameState, 1);
    CGenericGameStorage::SaveDataToWorkBuffer(&TimeOfLastEvent, 4);
    for (C = 0; C < NumAfterDeathStartPoints; C++)
    {
        CGenericGameStorage::SaveDataToWorkBuffer(&AfterDeathStartPoints[C], sizeof(CVector));
        CGenericGameStorage::SaveDataToWorkBuffer(&AfterDeathStartPointOrientations[C], 4);
    }
    return true;
}

bool CGameLogic::Load()
{
    Int32 C;

    CGenericGameStorage::LoadDataFromWorkBuffer(&NumAfterDeathStartPoints, 4);
    CGenericGameStorage::LoadDataFromWorkBuffer(&bPenaltyForDeathApplies, 1);
    CGenericGameStorage::LoadDataFromWorkBuffer(&bPenaltyForArrestApplies, 1);
    CGenericGameStorage::LoadDataFromWorkBuffer(&GameState, 1);
    CGenericGameStorage::LoadDataFromWorkBuffer(&TimeOfLastEvent, 4);
    for (C = 0; C < NumAfterDeathStartPoints; C++)
    {
        CGenericGameStorage::LoadDataFromWorkBuffer(&AfterDeathStartPoints[C], sizeof(CVector));
        CGenericGameStorage::LoadDataFromWorkBuffer(&AfterDeathStartPointOrientations[C], 4);
    }
    return true;
}

bool CGangs::Save()
{
    UInt16 loop;

    for (loop = 0; loop < 10; loop++)
        CGenericGameStorage::SaveDataToWorkBuffer(&Gang[loop], sizeof(CGangInfo));
    return true;
}

bool CGangs::Load()
{
    UInt16 loop;

    for (loop = 0; loop < 10; loop++)
        CGenericGameStorage::LoadDataFromWorkBuffer(&Gang[loop], sizeof(CGangInfo));
    return true;
}

bool CSetPieces::Save()
{
    CGenericGameStorage::SaveDataToWorkBuffer(&NumSetPieces, 4);
    CGenericGameStorage::SaveDataToWorkBuffer(aSetPieces, sizeof(aSetPieces));
    return true;
}

bool CSetPieces::Load()
{
    CGenericGameStorage::LoadDataFromWorkBuffer(&NumSetPieces, 4);
    CGenericGameStorage::LoadDataFromWorkBuffer(aSetPieces, sizeof(aSetPieces));
    return true;
}

bool CPedType::Save()
{
    UInt32 loop, loop2;
    uint32 acquaintances;

    for (loop = 0; loop < PEDTYPE_LAST_PEDTYPE; loop++)
    {
        for (loop2 = 0; loop2 < MAX_NUM_ACQUAINTANCE_TYPES; loop2++)
        {
            acquaintances = ms_apPedTypes[loop].m_acquaintances.GetAcquaintances(loop2);
            CGenericGameStorage::SaveDataToWorkBuffer(&acquaintances, 4);
        }
    }
    return true;
}

bool CPedType::Load()
{
    UInt32 loop, loop2;
    uint32 acquaintances;

    for (loop = 0; loop < PEDTYPE_LAST_PEDTYPE; loop++)
    {
        for (loop2 = 0; loop2 < MAX_NUM_ACQUAINTANCE_TYPES; loop2++)
        {
            CGenericGameStorage::LoadDataFromWorkBuffer(&acquaintances, 4);
            ms_apPedTypes[loop].m_acquaintances.SetAcquaintances(loop2, acquaintances);
        }
    }
    return true;
}

bool CTagManager::Save()
{
    UInt32 loop;

    CGenericGameStorage::SaveDataToWorkBuffer(&ms_numTags, 4);
    for (loop = 0; loop < ms_numTags; loop++)
        CGenericGameStorage::SaveDataToWorkBuffer(&ms_tagDesc[loop].m_alpha, 1);
    return true;
}

bool CTagManager::Load()
{
    UInt32 loop;

    // PC saves the count here, where Android loads it, and then loads the tags' alphas
    CGenericGameStorage::SaveDataToWorkBuffer(&ms_numTags, 4);
    for (loop = 0; loop < ms_numTags; loop++)
        CGenericGameStorage::LoadDataFromWorkBuffer(&ms_tagDesc[loop].m_alpha, 1);
    return true;
}

bool CShopping::Save()
{
    UInt32 loop;

    CGenericGameStorage::SaveDataToWorkBuffer(&ms_numPriceModifiers, 4);
    for (loop = 0; loop < ms_numPriceModifiers; loop++)
        CGenericGameStorage::SaveDataToWorkBuffer(&ms_priceModifiers[loop], 8);
    CGenericGameStorage::SaveDataToWorkBuffer(&ms_numBuyableItems, 4);
    CGenericGameStorage::SaveDataToWorkBuffer(ms_bHasBought, ms_numBuyableItems);
    return true;
}

bool CShopping::Load()
{
    UInt32 loop;

    CGenericGameStorage::LoadDataFromWorkBuffer(&ms_numPriceModifiers, 4);
    for (loop = 0; loop < ms_numPriceModifiers; loop++)
        CGenericGameStorage::LoadDataFromWorkBuffer(&ms_priceModifiers[loop], 8);
    CGenericGameStorage::LoadDataFromWorkBuffer(&ms_numBuyableItems, 4);
    CGenericGameStorage::LoadDataFromWorkBuffer(ms_bHasBought, ms_numBuyableItems);
    return true;
}

bool C3dMarkers::LoadUser3dMarkers()
{
    for (int32 i = 0; i < 5; i++)
        CGenericGameStorage::LoadDataFromWorkBuffer(&ms_user3dMarkers[i], sizeof(user3dMarkers));
    return true;
}

bool C3dMarkers::SaveUser3dMarkers()
{
    for (int32 i = 0; i < 5; i++)
        CGenericGameStorage::SaveDataToWorkBuffer(&ms_user3dMarkers[i], sizeof(user3dMarkers));
    return true;
}

bool CPools::Save()
{
    // PC saves only the ped and object pools here, and stops if the peds fail
    if (!SavePedPool())
        return false;
    return SaveObjectPool();
}

bool CPools::Load()
{
    if (!LoadPedPool())
        return false;
    return LoadObjectPool();
}

bool CPlayerInfo::Save()
{
    int32 SizeOfSaveStructure = sizeof(CPlayerInfoSaveStructure);
    CPlayerInfoSaveStructure PlayerInfoSaveStructure;

    PlayerInfoSaveStructure.Construct(this);
    CGenericGameStorage::SaveDataToWorkBuffer(&SizeOfSaveStructure, 4);
    CGenericGameStorage::SaveDataToWorkBuffer(&PlayerInfoSaveStructure, sizeof(CPlayerInfoSaveStructure));
    return true;
}

bool CPlayerInfo::Load()
{
    int32 SizeOfSaveStructure;
    CPlayerInfoSaveStructure PlayerInfoSaveStructure;

    CGenericGameStorage::LoadDataFromWorkBuffer(&SizeOfSaveStructure, 4);
    CGenericGameStorage::LoadDataFromWorkBuffer(&PlayerInfoSaveStructure, sizeof(CPlayerInfoSaveStructure));
    PlayerInfoSaveStructure.Extract(this);
    return true;
}

bool CStats::Save()
{
    // bank the kills since the last checkpoint
    IncrementStat(TOTAL_LEGITIMATE_KILLS, GetStatValue(KILLS_SINCE_LAST_CHECKPOINT));
    SetStatValue(KILLS_SINCE_LAST_CHECKPOINT, 0.0f);
    CGenericGameStorage::SaveDataToWorkBuffer(StatTypesFloat, sizeof(StatTypesFloat));
    CGenericGameStorage::SaveDataToWorkBuffer(StatTypesInt, sizeof(StatTypesInt));
    CGenericGameStorage::SaveDataToWorkBuffer(PedsKilledOfThisType, sizeof(PedsKilledOfThisType));
    CGenericGameStorage::SaveDataToWorkBuffer(LastMissionPassedName, sizeof(LastMissionPassedName));
    PopulateFavoriteRadioStationList();
    CGenericGameStorage::SaveDataToWorkBuffer(FavoriteRadioStationList, sizeof(FavoriteRadioStationList));
    CGenericGameStorage::SaveDataToWorkBuffer(TimesMissionAttempted, sizeof(TimesMissionAttempted));
    for (uint32 c = 0; c < 128; c++)
        CGenericGameStorage::SaveDataToWorkBuffer(&StatMessage[c].processed, 1);
    return true;
}

bool CStats::Load()
{
    CGenericGameStorage::LoadDataFromWorkBuffer(StatTypesFloat, sizeof(StatTypesFloat));
    CGenericGameStorage::LoadDataFromWorkBuffer(StatTypesInt, sizeof(StatTypesInt));
    CGenericGameStorage::LoadDataFromWorkBuffer(PedsKilledOfThisType, sizeof(PedsKilledOfThisType));
    CGenericGameStorage::LoadDataFromWorkBuffer(LastMissionPassedName, sizeof(LastMissionPassedName));
    CGenericGameStorage::LoadDataFromWorkBuffer(FavoriteRadioStationList, sizeof(FavoriteRadioStationList));
    CGenericGameStorage::LoadDataFromWorkBuffer(TimesMissionAttempted, sizeof(TimesMissionAttempted));
    for (uint32 c = 0; c < 128; c++)
        CGenericGameStorage::LoadDataFromWorkBuffer(&StatMessage[c].processed, 1);
    return true;
}

bool CStreaming::Save()
{
    uint8 flags;

    // each resource's streaming flags if it's loaded, else 0xff
    for (int32 i = 0; i < NUM_RESOURCE_IDS; i++)
    {
        flags = 0xff;

        if (ms_aInfoForModel[i].GetStatus() == STREAMING_LOADED)
            flags = ms_aInfoForModel[i].GetFlags();
        CGenericGameStorage::SaveDataToWorkBuffer(&flags, sizeof(flags));
    }
    return true;
}

bool CStreaming::Load()
{
    uint8 flags;

    for (int32 i = 0; i < NUM_RESOURCE_IDS; i++)
    {
        CGenericGameStorage::LoadDataFromWorkBuffer(&flags, sizeof(flags));

        if (ms_aInfoForModel[i].GetStatus() == STREAMING_LOADED && flags != 0xff)
            ms_aInfoForModel[i].SetFlag(flags);
    }
    return true;
}

bool CGangWars::Save()
{
    int32 SizeOfSaveStructure = sizeof(CGangWarsSaveStructure);
    CGangWarsSaveStructure GangWarsSaveStructure;

    GangWarsSaveStructure.Construct();
    CGenericGameStorage::SaveDataToWorkBuffer(&SizeOfSaveStructure, 4);
    CGenericGameStorage::SaveDataToWorkBuffer(&GangWarsSaveStructure, sizeof(CGangWarsSaveStructure));
    return true;
}

bool CGangWars::Load()
{
    int32 SizeOfSaveStructure;
    CGangWarsSaveStructure GangWarsSaveStructure;

    CGenericGameStorage::LoadDataFromWorkBuffer(&SizeOfSaveStructure, 4);
    CGenericGameStorage::LoadDataFromWorkBuffer(&GangWarsSaveStructure, sizeof(CGangWarsSaveStructure));
    GangWarsSaveStructure.Extract();
    return true;
}

bool CStuntJumpManager::Save()
{
    CGenericGameStorage::SaveDataToWorkBuffer(&m_iNumJumps, 4);

    for (int32 i = 0; i < 256; i++)
    {
        if (!mp_poolStuntJumps->GetIsFree(i))
        {
            CStuntJump *pStuntJump = mp_poolStuntJumps->GetSlot(i);
            CGenericGameStorage::SaveDataToWorkBuffer(pStuntJump, sizeof(CStuntJump));
        }
    }
    return true;
}

bool CStuntJumpManager::Load()
{
    int32 numJumps;

    CGenericGameStorage::LoadDataFromWorkBuffer(&numJumps, 4);
    for (int32 i = 0; i < numJumps; i++)
    {
        CStuntJump *pStuntJump = mp_poolStuntJumps->New();
        CGenericGameStorage::LoadDataFromWorkBuffer(pStuntJump, sizeof(CStuntJump));
    }
    m_iNumJumps = numJumps;
    return true;
}

// not in Android: the asm's label for the float PC saves after the territory percentage
extern float PctTerritoriesOwnedsBeforeWar;

void CGangWarsSaveStructure::Construct()
{
    int32 i;

    m_bGangWarsActive = CGangWars::bGangWarsActive;
    m_State = CGangWars::State;
    m_TimeStarted = CGangWars::TimeStarted;

    m_ZoneInfoToFightOver = -1;

    if (CGangWars::pZoneInfoToFightOver)
    {
        for (i = 0; i < CTheZones::TotalNumberOfZoneInfos; i++)
        {
            if (CGangWars::pZoneInfoToFightOver == &CTheZones::ZoneInfoArray[i])
            {
                m_ZoneInfoToFightOver = i;
                break;
            }
        }
    }

    m_ZoneToFightOver = -1;

    if (CGangWars::pZoneToFightOver)
    {
        for (i = 0; i < CTheZones::TotalNumberOfNavigationZones; i++)
        {
            if (CGangWars::pZoneToFightOver == &CTheZones::NavigationZoneArray[i])
            {
                m_ZoneToFightOver = i;
                break;
            }
        }
    }

    m_CoorsOfPlayerAtStartOfWar = CGangWars::CoorsOfPlayerAtStartOfWar;
    m_Gang1 = CGangWars::Gang1;
    m_Gang2 = CGangWars::Gang2;
    m_WarFerocity = CGangWars::WarFerocity;
    m_LastTimeInArea = CGangWars::LastTimeInArea;
    m_State2 = CGangWars::State2;
    m_TimeTillNextAttack = CGangWars::TimeTillNextAttack;
    m_PointOfAttack = CGangWars::PointOfAttack;
    m_FightTimer = CGangWars::FightTimer;
    m_RadarBlip = CGangWars::RadarBlip;
    m_bPlayerIsCloseby = CGangWars::bPlayerIsCloseby;
    m_TerritoryUnderControlPercentage = CGangWars::TerritoryUnderControlPercentage;
    m_f54 = PctTerritoriesOwnedsBeforeWar;
}

void CGangWarsSaveStructure::Extract()
{
    CGangWars::bGangWarsActive = m_bGangWarsActive;
    CGangWars::State = m_State;
    CGangWars::TimeStarted = m_TimeStarted;

    if (m_ZoneInfoToFightOver == -1)
        CGangWars::pZoneInfoToFightOver = NULL;
    else
        CGangWars::pZoneInfoToFightOver = &CTheZones::ZoneInfoArray[m_ZoneInfoToFightOver];

    if (m_ZoneToFightOver == -1)
        CGangWars::pZoneToFightOver = NULL;
    else
        CGangWars::pZoneToFightOver = &CTheZones::NavigationZoneArray[m_ZoneToFightOver];

    CGangWars::CoorsOfPlayerAtStartOfWar = m_CoorsOfPlayerAtStartOfWar;
    CGangWars::Gang1 = m_Gang1;
    CGangWars::Gang2 = m_Gang2;
    CGangWars::WarFerocity = m_WarFerocity;
    CGangWars::LastTimeInArea = m_LastTimeInArea;
    CGangWars::State2 = m_State2;
    CGangWars::TimeTillNextAttack = m_TimeTillNextAttack;
    CGangWars::PointOfAttack = m_PointOfAttack;
    CGangWars::FightTimer = m_FightTimer;
    CGangWars::RadarBlip = m_RadarBlip;
    CGangWars::bPlayerIsCloseby = m_bPlayerIsCloseby;
    CGangWars::TerritoryUnderControlPercentage = m_TerritoryUnderControlPercentage;
    PctTerritoriesOwnedsBeforeWar = m_f54;
}

bool CTheZones::Save()
{
    UInt16 loop;
    CGenericGameStorage::SaveDataToWorkBuffer(&m_CurrLevel, sizeof(m_CurrLevel));
    CGenericGameStorage::SaveDataToWorkBuffer(&TotalNumberOfNavigationZones, sizeof(TotalNumberOfNavigationZones));
    CGenericGameStorage::SaveDataToWorkBuffer(&TotalNumberOfZoneInfos, sizeof(TotalNumberOfZoneInfos));
    CGenericGameStorage::SaveDataToWorkBuffer(&TotalNumberOfMapZones, sizeof(TotalNumberOfMapZones));

    for (loop = 0; loop < TotalNumberOfNavigationZones; loop++)
    {
        CGenericGameStorage::SaveDataToWorkBuffer(&NavigationZoneArray[loop], sizeof(CZone));
    }

    for (loop = 0; loop < TotalNumberOfZoneInfos; loop++)
    {
        CGenericGameStorage::SaveDataToWorkBuffer(&ZoneInfoArray[loop], sizeof(CZoneInfo));
    }

    for (loop = 0; loop < TotalNumberOfMapZones; loop++)
    {
        CGenericGameStorage::SaveDataToWorkBuffer(&MapZoneArray[loop], sizeof(CZone));
    }

    CGenericGameStorage::SaveDataToWorkBuffer(&ZonesVisited[0][0], sizeof(ZonesVisited));
    CGenericGameStorage::SaveDataToWorkBuffer(&ZonesRevealed, sizeof(ZonesRevealed));
    return true;
}

bool CTheZones::Load()
{
    UInt16 loop;
    Init();
    CGenericGameStorage::LoadDataFromWorkBuffer(&m_CurrLevel, sizeof(m_CurrLevel));
    CGenericGameStorage::LoadDataFromWorkBuffer(&TotalNumberOfNavigationZones, sizeof(TotalNumberOfNavigationZones));
    CGenericGameStorage::LoadDataFromWorkBuffer(&TotalNumberOfZoneInfos, sizeof(TotalNumberOfZoneInfos));
    CGenericGameStorage::LoadDataFromWorkBuffer(&TotalNumberOfMapZones, sizeof(TotalNumberOfMapZones));

    for (loop = 0; loop < TotalNumberOfNavigationZones; loop++)
    {
        CGenericGameStorage::LoadDataFromWorkBuffer(&NavigationZoneArray[loop], sizeof(CZone));
    }

    for (loop = 0; loop < TotalNumberOfZoneInfos; loop++)
    {
        CGenericGameStorage::LoadDataFromWorkBuffer(&ZoneInfoArray[loop], sizeof(CZoneInfo));
    }

    for (loop = 0; loop < TotalNumberOfMapZones; loop++)
    {
        CGenericGameStorage::LoadDataFromWorkBuffer(&MapZoneArray[loop], sizeof(CZone));
    }

    CGenericGameStorage::LoadDataFromWorkBuffer(&ZonesVisited[0][0], sizeof(ZonesVisited));
    CGenericGameStorage::LoadDataFromWorkBuffer(&ZonesRevealed, sizeof(ZonesRevealed));
    return true;
}

bool CObject::Save()
{
    int32 SizeOfSaveStructure = sizeof(CObjectSaveStructure);
    CObjectSaveStructure ObjectSaveStructure;

    ObjectSaveStructure.Construct(this);
    CGenericGameStorage::SaveDataToWorkBuffer(&SizeOfSaveStructure, 4);
    CGenericGameStorage::SaveDataToWorkBuffer(&ObjectSaveStructure, sizeof(CObjectSaveStructure));
    return true;
}

bool CObject::Load()
{
    int32 SizeOfSaveStructure;
    CObjectSaveStructure ObjectSaveStructure;

    CGenericGameStorage::LoadDataFromWorkBuffer(&SizeOfSaveStructure, 4);
    CGenericGameStorage::LoadDataFromWorkBuffer(&ObjectSaveStructure, sizeof(CObjectSaveStructure));
    ObjectSaveStructure.Extract(this);
    return true;
}

bool CIplStore::Save()
{
    UInt32 poolSize, loop;
    IplDef *pIplDef;
    bool8 bSave;

    // the pool's size is a constant here: the original stores 256 and loops up to it
    poolSize = 256;
    CGenericGameStorage::SaveDataToWorkBuffer(&poolSize, 4);
    for (loop = 1; loop < 256; loop++)
    {
        pIplDef = ms_pPool->GetSlot(loop);
        bSave = pIplDef && pIplDef->loaded && pIplDef->ignore;
        CGenericGameStorage::SaveDataToWorkBuffer(&bSave, 1);
    }
    return true;
}

bool CIplStore::Load()
{
    UInt32 poolSize, loop;
    IplDef *pIplDef;
    bool8 bLoad;

    CGenericGameStorage::LoadDataFromWorkBuffer(&poolSize, 4);
    for (loop = 1; loop < 256; loop++)
    {
        pIplDef = ms_pPool->GetSlot(loop);
        CGenericGameStorage::LoadDataFromWorkBuffer(&bLoad, 1);
        if (pIplDef)
        {
            if (bLoad)
                RequestIplAndIgnore(loop);
            else if (pIplDef->loaded && pIplDef->ignore)
                RemoveIplAndIgnore(loop);
        }
    }
    return true;
}

bool CTheCarGenerators::Save()
{
    UInt16 loop;
    int32 count = 0;

    for (loop = 0; loop < 500; loop++)
    {
        if (CarGeneratorArray[loop].m_level == 0 && CarGeneratorArray[loop].m_used)
            count++;
    }
    CGenericGameStorage::SaveDataToWorkBuffer(&count, 4);
    CGenericGameStorage::SaveDataToWorkBuffer(&ProcessCounter, 1);
    CGenericGameStorage::SaveDataToWorkBuffer(&GenerateEvenIfPlayerIsCloseCounter, 1);
    for (loop = 0; loop < 500; loop++)
    {
        if (CarGeneratorArray[loop].m_level == 0 && CarGeneratorArray[loop].m_used)
        {
            CGenericGameStorage::SaveDataToWorkBuffer(&loop, 2);
            CGenericGameStorage::SaveDataToWorkBuffer(&CarGeneratorArray[loop], sizeof(CCarGenerator));
        }
    }
    CGenericGameStorage::SaveDataToWorkBuffer(&m_SpecialPlateHandler.m_nSpecialPlates, 4);
    for (loop = 0; loop < CSpecialPlateHandler::MAX_SPECIAL_PLATES; loop++)
        CGenericGameStorage::SaveDataToWorkBuffer(&m_SpecialPlateHandler.m_aSpecialPlates[loop], sizeof(TSpecialPlate));
    return true;
}

bool CTheCarGenerators::Load()
{
    UInt16 loop, slot_to_write_to;

    Init();
    CGenericGameStorage::LoadDataFromWorkBuffer(&NumOfCarGenerators, 4);
    CGenericGameStorage::LoadDataFromWorkBuffer(&ProcessCounter, 1);
    CGenericGameStorage::LoadDataFromWorkBuffer(&GenerateEvenIfPlayerIsCloseCounter, 1);
    for (loop = 0; loop < NumOfCarGenerators; loop++)
    {
        CGenericGameStorage::LoadDataFromWorkBuffer(&slot_to_write_to, 2);
        if (slot_to_write_to < 500)
            CGenericGameStorage::LoadDataFromWorkBuffer(&CarGeneratorArray[slot_to_write_to], sizeof(CCarGenerator));
    }
    CGenericGameStorage::LoadDataFromWorkBuffer(&m_SpecialPlateHandler.m_nSpecialPlates, 4);
    for (loop = 0; loop < CSpecialPlateHandler::MAX_SPECIAL_PLATES; loop++)
        CGenericGameStorage::LoadDataFromWorkBuffer(&m_SpecialPlateHandler.m_aSpecialPlates[loop],
                                                    sizeof(TSpecialPlate));
    return true;
}


bool CPickups::Save()
{
    Int32 Pickup;
    UInt16 loop;

    for (Pickup = 0; Pickup < NUMPICKUPS; Pickup++)
        CGenericGameStorage::SaveDataToWorkBuffer(&aPickUps[Pickup], sizeof(CPickup));
    CGenericGameStorage::SaveDataToWorkBuffer(&CollectedPickUpIndex, 2);
    CGenericGameStorage::SaveDataToWorkBuffer(&DisplayHelpMessage, 1);
    for (loop = 0; loop < NUMCOLLECTEDPICKUPS; loop++)
        CGenericGameStorage::SaveDataToWorkBuffer(&aPickUpsCollected[loop], 4);
    return true;
}

bool CPickups::Load()
{
    Int32 Pickup;
    UInt16 loop;

    for (Pickup = 0; Pickup < NUMPICKUPS; Pickup++)
    {
        CGenericGameStorage::LoadDataFromWorkBuffer(&aPickUps[Pickup], sizeof(CPickup));
        // the saved object pointer is stale: the pickup makes its object again
        if (aPickUps[Pickup].Type != PICKUP_NONE)
        {
            if (aPickUps[Pickup].pObject)
            {
                aPickUps[Pickup].pObject = NULL;
                aPickUps[Pickup].bIsPickupNearby = false;
            }
        }
    }
    NumMessages = 0;
    CGenericGameStorage::LoadDataFromWorkBuffer(&CollectedPickUpIndex, 2);
    CGenericGameStorage::LoadDataFromWorkBuffer(&DisplayHelpMessage, 1);
    for (loop = 0; loop < NUMCOLLECTEDPICKUPS; loop++)
        CGenericGameStorage::LoadDataFromWorkBuffer(&aPickUpsCollected[loop], 4);
    return true;
}
