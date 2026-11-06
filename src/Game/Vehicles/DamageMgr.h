// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

typedef enum
{
    FRONT_LEFT_PANEL,
    FRONT_RIGHT_PANEL,
    REAR_LEFT_PANEL,
    REAR_RIGHT_PANEL,
    WINDSCREEN_PANEL,
    FRONT_BUMPER,
    REAR_BUMPER,
    MAX_PANELS,
} ePanels;

class CDamageManager
{
public:
    float fWheelDamageEffect;
    uint8 m_Engine;
    uint8 m_Wheel[4];
    uint8 m_Door[6];
    uint32 m_Lights;
    uint32 m_Panels;
};
