#include <rwcore.h>
#include <stdio.h>

#include "../Core/dma.h"
#include "../Renderer/color.h"
#include "../Renderer/font.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (855e40-855ee0, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"

void NotifyTrapFire(unsigned int nTrap)
{
}

void NotifyTriggerFail(unsigned int nTrigger)
{
}

UInt32 triggerDisplay[32];
UInt32 trapDisplay[32];

void SecuromDisplayInit()
{
    for (UInt32 i = 0; i < 32; i++)
    {
        triggerDisplay[i] = 1000;
        trapDisplay[i] = 1000;
    }
}

void test()
{
    char testString[] = "This is a test";

    rwstrcmp(testString, "This is a test");
}

void SecuromStateDisplay()
{
    UInt32 i;

    CFont::SetColor(CRGBA(200, 200, 200, 255));
    CFont::SetFontStyle(FO_FONT_STYLE_STANDARD);
    CFont::SetScale(0.5f, 0.8f);
    CFont::SetEdge(2);
    CFont::SetDropColor(CRGBA(0, 0, 0, 255));
    CFont::SetProportional(true);
    CFont::SetWrapx(640.0f);
    CFont::SetRightJustifyWrap(0.0f);
    CFont::SetOrientation(FO_LEFT);

    char output_string[256];
    char Str[256];

    for (i = 0; i < 16; i++)
    {
        if (triggerDisplay[i] > 0)
        {
            sprintf(Str, "Trigger: %d", i);
            AsciiToGxtChar(Str, output_string);
            CFont::PrintString(30.0f, 140 + i * 12, output_string);

            triggerDisplay[i]--;
        }

        if (triggerDisplay[i + 16] > 0)
        {
            sprintf(Str, "Trigger: %d", i + 16);
            AsciiToGxtChar(Str, output_string);
            CFont::PrintString(160.0f, 140 + i * 12, output_string);

            triggerDisplay[i + 16]--;
        }
    }

    for (i = 0; i < 16; i++)
    {
        if (trapDisplay[i] > 0)
        {
            sprintf(Str, "Trap: %d", i);
            AsciiToGxtChar(Str, output_string);
            CFont::PrintString(350.0f, 140 + i * 12, output_string);

            trapDisplay[i]--;
        }

        if (trapDisplay[i + 16] > 0)
        {
            sprintf(Str, "Trap: %d", i + 16);
            AsciiToGxtChar(Str, output_string);
            CFont::PrintString(450.0f, 140 + i * 12, output_string);

            trapDisplay[i + 16]--;
        }
    }
}
