// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Renderer/color.h"

class CRect;

enum LANGUAGE
{
    LANGUAGE_ENGLISH,
    LANGUAGE_FRENCH,
    LANGUAGE_GERMAN,
};

class CMenuManager
{
public:
    uint8 _pad00[0x33];  // 0x00: not declared yet
    bool8 m_field33;  // 0x33: CGame::InitAfterLostFocus sets it
    uint8 _pad34[0x3c - 0x34];  // 0x34: not declared yet
    int32 m_field3c;  // 0x3c: the brightness, as CTimeCycle::CalcColoursForPoint reads it at ba6784
    uint8 _pad40[0x4b - 0x40];  // 0x40: not declared yet
    bool8 m_PrefsUseWideScreen;  // 0x4b
    uint8 _pad4c;  // 0x4c: not declared yet
    bool8 m_PrefsAutoRetune;  // 0x4d
    Int8 m_PrefsAudioOutputMode;  // 0x4e
    int8 m_PrefsSfxVolume;  // 0x4f
    int8 m_PrefsMusicVolume;  // 0x50
    bool8 m_PrefsUseBass;  // 0x51
    Int8 m_PrefsRadioStation;  // 0x52
    uint8 _pad53[0x5c - 0x53];  // 0x53: not declared yet
    bool8 m_field5c;  // 0x5c: CGame::InitAfterLostFocus reads it
    bool8 m_WantsToRestartGame;  // 0x5d
    uint8 _pad5e[0x60 - 0x5e];  // 0x5e: not declared yet
    bool8 WantsToLoad;  // 0x60
    uint8 _pad61[0x80 - 0x61];  // 0x61: not declared yet
    int32 m_PrefsKeyboardLanguage;  // 0x80: a LANGUAGE
    int8 m_PrefsLanguage;  // 0x84: CFont::SetScaleLang reads it at ba67cc
    uint8 _pad85[0x98 - 0x85];  // 0x85: the members before gallery_image_buffer, not declared yet
    char *gallery_image_buffer;  // 0x98: jpeg.cpp's BufferFillInputBuffer reads it at ba67e0
    uint8 _pad9c[0xd0 - 0x9c];  // 0x9c: the members before m_ControlMethod, not declared yet
    Int8 m_ControlMethod;  // 0xd0
    uint8 _padd1[0xe9 - 0xd1];  // 0xd1: the members before m_MainMenu, not declared yet
    bool8 m_MainMenu;  // 0xe9

    void DrawWindow(const CRect &Rectangle, char *Header, uint8 FadedAmount, CRGBA colour, uint8 swirls,
                    uint8 background);
    void DrawFrontEnd();
    void Process();
    void UnloadTextures();
    void MessageScreen(const char *pText, bool bFullScreen, bool bPushBack);
    bool8 CheckMissionPackValidMenu();
};

extern CMenuManager FrontEndMenuManager;
