// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Renderer/color.h"

#include "../Core/dma.h"

class CEntity;
class CPedGenerator;

class CScriptsForBrains
{
public:
    void CheckIfNewEntityNeedsScript(CEntity *pNewEntity, Int8 BrainType, CPedGenerator *pPedGen);
};

struct intro_text_line
{
    float ScriptTextXScale;  // 0x0
    float ScriptTextYScale;  // 0x4
    CRGBA ScriptTextColor;  // 0x8
    Bool8 ScriptTextJustify;  // 0xc
    Bool8 ScriptTextCentre;  // 0xd
    Bool8 ScriptTextBackgrnd;  // 0xe
    Bool8 ScriptTextBackgrndOnlyText;  // 0xf
    float ScriptTextWrapX;  // 0x10
    float ScriptTextCentreSize;  // 0x14
    CRGBA ScriptTextBackgrndColor;  // 0x18
    Bool8 ScriptTextProportional;  // 0x1c
    CRGBA ScriptTextDropShadowColour;  // 0x1d
    Int8 ScriptTextDropShadow;  // 0x21
    Int8 ScriptTextEdge;  // 0x22
    Bool8 ScriptTextBeforeFade;  // 0x23
    Bool8 ScriptTextRightJustify;  // 0x24
    UInt8 Pad;  // 0x25
    Int32 ScriptTextFontStyle;  // 0x28
    float ScriptTextAtX;  // 0x2c
    float ScriptTextAtY;  // 0x30
    Char ScriptTextLabel[8];  // 0x34
    Int32 NumberToInsert1;  // 0x3c
    Int32 NumberToInsert2;  // 0x40
};

class CTheScripts
{
public:
    static intro_text_line IntroTextLines[];
    static UInt16 NumberOfIntroTextLinesThisFrame;
    static CScriptsForBrains ScriptsForBrains;
    static Bool8 bPlayerIsOffTheMap;
    static bool IsPlayerOnAMission();
};
