#include "GenericGameStorage.h"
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
