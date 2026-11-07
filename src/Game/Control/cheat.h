#pragma once

#include "../Core/dma.h"

class CCheat
{
public:
    static bool8 m_aCheatsActive[111];

    static bool8 IsCheatActive(uint32 ch) { return m_aCheatsActive[ch]; }
    static bool IsPopulationCheatActive();

    // Android's enum has cheats this build doesn't, so these are this build's values.
    enum eCheat
    {
        FASTWEATHER_CHEAT = 11,
        TRAFFICLIGHTS_CHEAT = 30,
        BEACHPARTY_CHEAT = 41,
        GANGLAND_CHEAT = 43,
        NINJA_CHEAT = 44,
        ALLCARSARESHIT_CHEAT = 46,
        ALLCARSAREGREAT_CHEAT = 47,
        MIDNIGHT_CHEAT = 55,
        DUSK_CHEAT = 56,
        SCUBA_CHEAT = 62,
        NOTWANTED_CHEAT = 65,
        RIOT_CHEAT = 69,
        FUNHOUSE_CHEAT = 70,
        COUNTRYSIDEINVASION_CHEAT = 75,
    };
    static void ResetCheats();
};
