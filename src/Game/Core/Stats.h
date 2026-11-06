#pragma once

#include "dma.h"

#define STAT_DAYS_PASSED_IN_GAME 134

class CStats
{
public:
    static void IncrementStat(UInt16 index, float amount);
};
