// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CMenuManager
{
public:
    uint8 _pad00[0xe9];  // 0x00: the members before m_MainMenu, not declared yet
    bool8 m_MainMenu;  // 0xe9
};

extern CMenuManager FrontEndMenuManager;
