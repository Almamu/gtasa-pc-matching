// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CMenuManager
{
public:
    uint8 _pad00[0x98];  // 0x00: the members before gallery_image_buffer, not declared yet
    char *gallery_image_buffer;  // 0x98: jpeg.cpp's BufferFillInputBuffer reads it at ba67e0
    uint8 _pad9c[0xe9 - 0x9c];  // 0x9c: the members before m_MainMenu, not declared yet
    bool8 m_MainMenu;  // 0xe9
};

extern CMenuManager FrontEndMenuManager;
