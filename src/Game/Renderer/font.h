// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "color.h"

// The DWARF's anonymous enums (font.h:141 and font.h:155): CFont::SetFontStyle's styles (FO_FONT_STYLE_JAPAN is the
// same style as SPACEAGE) and CFont::SetOrientation's alignments
enum
{
    FO_FONT_STYLE_BANK,
    FO_FONT_STYLE_STANDARD,
    FO_FONT_STYLE_SPACEAGE,
    FO_FONT_STYLE_HEADING,
    FO_FONT_STYLE_JAPAN_BANK,
    FO_FONT_STYLE_HEADING_JAPAN,
    FO_FONT_STYLE_STANDARD_JAPAN,
    FO_FONT_STYLE_JAPAN = 2,
};

enum
{
    FO_CENTRE,
    FO_LEFT,
    FO_RIGHT,
};

// PC's text is 8-bit: PrintString and AsciiToGxtChar take a char pointer (asm labels ...PrintStringEffPc and
// AsciiToGxtCharPKcPc), and the strings handed to them are char arrays.
class CFont
{
public:
    static void InitPerFrame();
    static void RenderFontBuffer();
    static void PrintString(float x, float y, char *pCharacters);
    static void SetProportional(bool8 prop);
    // PC's takes the width and the height (it stores both at 0x719380), where Android's takes only the height
    static void SetScale(float fWidth, float fHeight);
    static void SetColor(CRGBA Color);
    static void SetRightJustifyWrap(float Wrap);
    static void SetWrapx(float x);
    static void SetCentreSize(float x);
    static void SetFontStyle(uint8 NewStyle);
    static void SetDropColor(CRGBA Color);
    static void SetEdge(int8 Amount);
    static void SetOrientation(uint8 orientation);
    static void SetBackground(bool8 bground, bool8 outline);
};

// the thunk at 0x71a210 (labelled RenderFontBuffer, no name in Android) that jumps to CFont::RenderFontBuffer: PC's
// callers call it where Android's call CFont::RenderFontBuffer
void RenderFontBuffer();

// defined in font.cpp
void AsciiToGxtChar(const Char *aStr, char *pOutput);
