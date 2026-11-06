// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CEntity;

class CPedIntelligence
{
    uint8 _pad00[0x130];  // 0x00: not declared yet
    CEntity *m_nearbyPeds[16];  // 0x130: m_pedScanner's m_entities, and CPedScanner isn't declared yet
public:
    CEntity **GetNearbyPeds() { return m_nearbyPeds; }
};
