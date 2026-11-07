// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Renderer/color.h"

class CRect;

class CMenuManager
{
public:
    uint8 _pad00[0x84];  // 0x00: the members before m_PrefsLanguage, not declared yet
    int8 m_PrefsLanguage;  // 0x84: CFont::SetScaleLang reads it at ba67cc
    uint8 _pad85[0x98 - 0x85];  // 0x85: the members before gallery_image_buffer, not declared yet
    char *gallery_image_buffer;  // 0x98: jpeg.cpp's BufferFillInputBuffer reads it at ba67e0
    uint8 _pad9c[0xe9 - 0x9c];  // 0x9c: the members before m_MainMenu, not declared yet
    bool8 m_MainMenu;  // 0xe9

    void DrawWindow(const CRect &Rectangle, char *Header, uint8 FadedAmount, CRGBA colour, uint8 swirls,
                    uint8 background);
};

extern CMenuManager FrontEndMenuManager;
