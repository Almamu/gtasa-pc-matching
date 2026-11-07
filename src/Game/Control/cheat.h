#pragma once

#include "../Core/dma.h"

class CCheat
{
public:
    static bool8 m_aCheatsActive[111];

    static bool8 IsCheatActive(uint32 ch) { return m_aCheatsActive[ch]; }
    static bool IsPopulationCheatActive();
    static bool8 IsRecruitCheatActive();

    // Android's enum has cheats this build doesn't, so these are this build's values.
    enum eCheat
    {
        FASTWEATHER_CHEAT = 11,
        TRAFFICLIGHTS_CHEAT = 30,
        GANGLAND_CHEAT = 43,
        FLYINGCARS_CHEAT = 48,
        MIDNIGHT_CHEAT = 55,
        DUSK_CHEAT = 56,
        SCUBA_CHEAT = 62,
        NOTWANTED_CHEAT = 65,
        RIOT_CHEAT = 69,
        RECRUITME_CHEAT = 76,
        RECRUITME_AK47_CHEAT = 77,
        RECRUITME_ROCKET_CHEAT = 78,
    };
    static void ResetCheats();
};

inline bool8 CCheat::IsRecruitCheatActive()
{
    return m_aCheatsActive[RECRUITME_CHEAT] || m_aCheatsActive[RECRUITME_AK47_CHEAT] ||
           m_aCheatsActive[RECRUITME_ROCKET_CHEAT];
}
