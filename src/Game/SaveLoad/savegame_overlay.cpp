#include "GenericGameStorage.h"
#include "SaveStructures.h"
#include "../Control/gangwars.h"
#include "../Control/stuntjump.h"
#include "../Core/Pools.h"
#include "../Core/Stats.h"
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
