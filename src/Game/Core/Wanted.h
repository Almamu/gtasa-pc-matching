// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"

class CCopPed;

class CWanted
{
public:
    uint8 _pad00[0xc];  // 0x00: not declared yet
    UInt32 m_LastTimeWantedLevelChanged;  // 0x0c
    uint8 _pad10[0x1c];  // 0x10: not declared yet
    Int32 m_WantedLevel;  // 0x2c
    void RemovePursuitCop(CCopPed *pCopPed);
    Int32 GetWantedLevel() { return m_WantedLevel; }
};
