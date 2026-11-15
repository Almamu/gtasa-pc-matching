#include "font.h"

#include <rwcore.h>
#include <stdio.h>
#include <string.h>

#include "sprite2d.h"
#include "../Control/script.h"
#include "../FrontEnd/hud_colour.h"
#include "../Core/FileLoader.h"
#include "../Core/FileMgr.h"
#include "../FrontEnd/Frontend.h"
#include "../Maths/Rect.h"
#include "../RwStuff/TxdStore.h"
#include "../skeleton/skeleton.h"
#include "../Text/messages.h"
// the original's file works out Camera.h's constants at startup (854d80, #383)
#include "../Core/Camera.h"
#ifdef NONMATCHING
// for ProcessCurrentString, a draft
#include "../Core/Debug.h"
#endif

class CSprite
{
public:
    static void InitSpriteBuffer();
    static void FlushSpriteBuffer();
};

bool8 CFont::NewLine;
uint8 CFont::PS2Symbol;
CFontDetails CFont::Details;
CFontRenderState CFont::RenderState;
CSprite2d CFont::Sprite[2];
CSprite2d CFont::PS2Sprite[15];

extern "C" UInt16 foreign_table[128];

static char fontBuffer[512];
static char *pFontBufferPosn;

void AsciiToGxtChar(const Char *aStr, char *pOutput)
{
    while (*aStr)
        *pOutput++ = *aStr++;
    *pOutput = 0;
}

char *GxtCharStrcat(char *Base, char *Tail)
{
    char *base = Base;
    char *tail = Tail;
    char *ptr = base;
    while (*ptr)
        ptr++;
    while (*tail)
        *ptr++ = *tail++;
    *ptr = 0;
    return Base;
}

char *GxtCharStrcpy(char *Dest, const char *Src)
{
    char *dest = Dest;
    const char *src = Src;
    while (*src)
        *dest++ = *src++;
    *dest = 0;
    return Dest;
}

uint32 GxtCharStrlen(const char *str)
{
    uint32 i = 0;
    while (*str)
    {
        i++;
        str++;
    }
    return i;
}

char *GxtCharOvrStr(char *Base, char *Tail, int place)
{
    char *base = Base;
    char *tail = Tail;
    char *ptr = base;
    for (int count = 0; count < place; count++)
        ptr++;
    while (*tail)
        *ptr++ = *tail++;
    *ptr = 0;
    return Base;
}

char *GxtCharMakeUpperCase(char *Dest, const char *Src)
{
    char *dest = Dest;
    char *src = (char *)Src;
    while (*src)
    {
        if (*src >= 'a' && *src <= 'z')
            *dest = *src - 32;
        else
            *dest = *src;
        dest++;
        src++;
    }
    *dest = 0;
    return Dest;
}

void MakeUpperCase(char *pString)
{
    while (*pString)
    {
        if (*pString >= 'a' && *pString <= 'z')
            *pString -= 'a' - 'A';
        pString++;
    }
}

void MakeLowerCase(char *pString)
{
    while (*pString)
    {
        if (*pString >= 'A' && *pString <= 'Z')
            *pString += 'a' - 'A';
        pString++;
    }
}

float CFont::GetRenderedCharacterWidth(uint8 Character)
{
    if (Character == 63)
        Character = 0;

    if (RenderState.Proportional == true)
        return Size[RenderState.Style].x[Character];

    return Size[RenderState.Style].NonProportionalWidth;
}

float CFont::GetCharacterSizeFromScript(uint8 Character)
{
    if (Character == 63)
        Character = 0;

    uint8 new_font;
    uint8 extrafont;
    float scale;
    int8 edge;
    bool8 proportional;

    proportional = CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextProportional;
    scale = CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextXScale;
    edge = CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextEdge;
    switch (CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextFontStyle)
    {
    case 3:
        new_font = 1;
        extrafont = 1;
        break;
    case 2:
        new_font = 0;
        extrafont = 2;
        break;
    default:
        new_font = CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextFontStyle;
        extrafont = 0;
        break;
    }

    if (extrafont)
        Character = FindSubFontCharacter(Character, extrafont);
    else
        Character = RemapCharacterWithoutGraphic(Character);

    // the width in a local: summed straight from the table, the original's last block is scheduled otherwise
    if (proportional)
    {
        float fWidth = Size[new_font].x[Character];
        return (fWidth + edge) * scale;
    }
    float fWidth = Size[new_font].NonProportionalWidth;
    return (fWidth + edge) * scale;
}

float CFont::GetCharacterSize(uint8 Character)
{
    if (Character == 63)
        Character = 0;

    if (Details.ExtraFont)
        Character = FindSubFontCharacter(Character, Details.ExtraFont);
    else
        Character = RemapCharacterWithoutGraphic(Character);

    if (Details.Proportional)
        return ((float)Size[Details.Style].x[Character] + Details.EdgeAmount) * Details.ScaleX;
    return ((float)Size[Details.Style].NonProportionalWidth + Details.EdgeAmount) * Details.ScaleX;
}

void CFont::LoadFontValues()
{
    char title[32];
    uint8 font_number_in_use = 0;
    int32 num[8];
    char *pLine;

    CFileMgr::SetDir("");
    int32 fid = CFileMgr::OpenFile("DATA\\FONTS.DAT", "rb");

    while ((pLine = CFileLoader::LoadLine(fid)) != NULL)
    {
        if (*pLine == '#' || *pLine == 0)
            continue;

        sscanf(pLine, "%s", title);

        if (strcmp(title, "[TOTAL_FONTS]") == 0)
        {
            pLine = CFileLoader::LoadLine(fid);
            sscanf(pLine, "%d", &num[0]);
        }
        else if (strcmp(title, "[FONT_ID]") == 0)
        {
            pLine = CFileLoader::LoadLine(fid);
            sscanf(pLine, "%d", &num[0]);
            font_number_in_use = num[0];
        }
        else if (strcmp(title, "[REPLACEMENT_SPACE_CHAR]") == 0)
        {
            pLine = CFileLoader::LoadLine(fid);
            sscanf(pLine, "%d", &num[0]);
            Size[font_number_in_use].x[208] = num[0];
        }
        else if (strcmp(title, "[PROP]") == 0)
        {
            for (uint16 char_num = 0; char_num < 208; char_num += 8)
            {
                pLine = CFileLoader::LoadLine(fid);
                sscanf(pLine, "%d  %d  %d  %d  %d  %d  %d  %d", &num[0], &num[1], &num[2], &num[3], &num[4], &num[5],
                       &num[6], &num[7]);
                for (uint8 c = 0; c < 8; c++)
                    Size[font_number_in_use].x[char_num + c] = num[c];
            }
        }
        else if (strcmp(title, "[UNPROP]") == 0)
        {
            pLine = CFileLoader::LoadLine(fid);
            sscanf(pLine, "%d", &num[0]);
            Size[font_number_in_use].NonProportionalWidth = num[0];
        }
    }

    CFileMgr::CloseFile(fid);
}

void CFont::Shutdown()
{
    Sprite[0].Delete();
    Sprite[1].Delete();

    int32 fontTxdId = CTxdStore::FindTxdSlot("fonts");

    CTxdStore::RemoveTxdSlot(fontTxdId);

    for (uint8 c = 1; c < 5; c++)
        PS2Sprite[c].Delete();

    fontTxdId = CTxdStore::FindTxdSlot("ps2btns");
    CTxdStore::RemoveTxdSlot(fontTxdId);
}

void CFont::InitPerFrame()
{
    SetDropShadowPosition(0);
    NewLine = false;
    PS2Symbol = 0;
    RenderState.Style = -1;
    pFontBufferPosn = fontBuffer;
    CSprite::InitSpriteBuffer();
}

// a button symbol's width at the current scale (placeholder name), as PrintChar draws it and RenderFontBuffer steps
// past it. Its own parentheses are what RenderFontBuffer needs (#1766)
#define UNK_MACRO_719840() (RenderState.ScaleY * 17.0f)

// PC's has no Japanese, Korean or Russian branch, and only clips against the screen's edges.
void CFont::PrintChar(float x, float y, uint8 Character)
{
    if (y < 0.0f || RsGlobal.screenHeight < y || x < 0.0f || RsGlobal.screenWidth < x)
        return;

    if (PS2Symbol)
    {
        CRect rect(x, y + RenderState.ScaleY * 2.0f, x + UNK_MACRO_719840(), y + RenderState.ScaleY * 19.0f);
        PS2Sprite[PS2Symbol].Draw(rect, CRGBA(255, 255, 255, RenderState.Colour.alpha));
        return;
    }

    bool8 CharacterIsSpace;
    float Texx, Texy;
    float Width;

    CharacterIsSpace = false;
    if (Character == 0 || Character == '?')
    {
        CharacterIsSpace = true;
        Character = 0;
    }

    Width = GetRenderedCharacterWidth(Character) / 32.0f;

    if (RenderState.ExtraFont == true && Character == 208)
        Character = 0;

    Texy = Character >> 4;
    Texx = Character & 0xF;
    Texx = Texx / 16.0f;

    if (RenderState.Style == 0 || RenderState.Style == 1)
    {
        Texy = Texy / 12.8;
        if (!CharacterIsSpace && RenderState.Slope == 0.0f)
        {
            if (Character >= 192)
            {
                CRect rect(x, y, x + RenderState.ScaleX * 32.0f, y + UNK_MACRO_718A10(RenderState.ScaleY, 32.0f));
                CSprite2d::AddToBuffer(rect, RenderState.Colour, Texx, Texy + 0.0021f, Texx + 0.0625f - 0.001f,
                                       Texy + 0.0021f, Texx, Texy + 0.078125f - 0.016f, Texx + 0.0625f - 0.001f,
                                       Texy + 0.078125f - 0.015f);
            }
            else
            {
                CRect rect(x, y, x + RenderState.ScaleX * 32.0f, y + UNK_MACRO_718A10(RenderState.ScaleY, 40.0f));
                CSprite2d::AddToBuffer(rect, RenderState.Colour, Texx, Texy + 0.0021f, Texx + 0.0625f - 0.001f,
                                       Texy + 0.0021f, Texx, Texy + 0.078125f - 0.0021f, Texx + 0.0625f - 0.001f,
                                       Texy + 0.078125f - 0.0021f);
            }
        }
        else if (!CharacterIsSpace)
        {
            CRect rect(x, y + 0.015f, x + RenderState.ScaleX * 32.0f,
                       y + 0.015f + UNK_MACRO_718A10(RenderState.ScaleY, 40.0f));
            CSprite2d::AddToBuffer(rect, RenderState.Colour, Texx, Texy + 0.00055f, Texx + 0.0625f - 0.001f,
                                   Texy + 0.0021f + 0.01f, Texx, Texy + 0.078125f - 0.009f, Texx + 0.0625f - 0.001f,
                                   Texy + 0.078125f - 0.0021f + 0.01f);
        }
    }
    else
    {
        Texy = Texy / 16.0f;
        if (!CharacterIsSpace)
        {
            CRect rect(x, y, x + Width * (RenderState.ScaleX * 32.0f), y + UNK_MACRO_718A10(RenderState.ScaleY, 32.0f));
            CSprite2d::AddToBuffer(rect, RenderState.Colour, Texx, Texy, Texx + Width / 16.0f, Texy, Texx,
                                   Texy + 0.0625f, Texx + Width / 16.0f - 0.0001f, Texy + 0.0625f - 0.0001f);
        }
    }
}

void CFont::PrintStringFromBottom(float x, float Bottomy, char *pCharacters)
{
    Int16 NumberLines = GetNumberLines(x, Bottomy, pCharacters);

    Bottomy -= GetHeight() * NumberLines;

    if (Details.Slope != 0.0f)
        Bottomy -= Details.Slope * (Details.SlopeRefX - x) + Details.SlopeRefY;

    PrintString(x, Bottomy, pCharacters);
}

void CFont::PrintString(float x, float y, char *pCharacters)
{
    if (*pCharacters != '*' && *pCharacters != '\0')
    {
        if (Details.Background)
        {
            RenderState.Colour.red = Details.Color.red;
            RenderState.Colour.green = Details.Color.green;
            RenderState.Colour.blue = Details.Color.blue;

            CRect TextBox;
            GetTextRect(&TextBox, x, y, pCharacters);

            if (Details.BackgroundOutline)
            {
                TextBox.top -= 1.0f;
                TextBox.bottom += 1.0f;
                TextBox.left -= 1.0f;
                TextBox.right += 1.0f;

                FrontEndMenuManager.DrawWindow(TextBox, NULL, 0, Details.BGColor, false, true);
            }
            else
                CSprite2d::DrawRect(TextBox, Details.BGColor);

            Details.Background = false;
        }

        ProcessStringToDisplay(x, y, pCharacters);
    }
}

Int16 CFont::GetNumberLines(float x, float y, char *pCharacters)
{
    return ProcessCurrentString(false, x, y, pCharacters);
}

void CFont::ProcessStringToDisplay(float x, float y, char *pCharacters)
{
    ProcessCurrentString(true, x, y, pCharacters);
}

#ifdef NONMATCHING
// (near3, 2026-11-15) Still 3. The three tests are the original's guard (with fCurrentY's store), a second test in the
// block that saves edi (so inside edi's shrink-wrap region, its je going to the `pop edi`), and the bottom test, which
// jumps past the second one. What doesn't give two separate loads: an `if` round the loop with its test as
// `*(signed char *)p`, `NewStringChars[0]`, or a store to the escaped PreviousColourTokenUsed between the two (all
// share one `mov al, [esi]`, 5); `while (*p != '\0' || bDone)` with a false local (#2583: not rotated) is 18-25 off.
// With rotation switched off in a patched logging C2 the guard and the loop's header do keep two `cmp byte ptr [esi], 0`,
// but the latch is then a jmp back to the header, so an unrotated loop isn't the original's shape either.
// libGTASA: the loop is line 1561 with rows [9 41~], the load at column 9 (`\twhile (`) but the compare and branch at
// 41, where r15c puts a while's branch on the keyword (column 2) for every form tried (while, for, do, &&, ||, a folded
// flag, a negation or a cast in the test). So the original's line 1561 is longer than Android's `while`, with something
// at column 41 that isn't found. Lines 1558-1560 have no rows, so nothing backs a guard `if` (clang would fold its
// test into the loop's anyway). The colour2 forms below stay asm-only, as colour2 said.
// (colour2, 2026-11-15) 45 -> 3 masked instructions; FirstWord now takes bl. The original puts every store after the
// branch it follows (cl moves no store across a branch), and that's what this text does:
// - the newline arm's LineCharStart/NumberSpaces/LastWordEndx/FirstWord resets come AFTER the fCurrentX if/else (the
//   original's `mov ebp, esi; ...; mov bl, 1` sit in its join). This is the colour lever: Details.Centre's range no
//   longer reaches the resets' block (n=7), so it drops from -38 to -58 and FirstWord (-52) is coloured first;
// - TempCoorx = x in the else arm of `if (!Details.RightJustify)` in both arms that set it (the original's store of x
//   comes after the test, laid out first), and fCurrentX's 0 at the top in an else arm (`jmp; mov [fCurrentX], 0`);
// - FirstWord, PreviousColourTokenUsed and LastWordEndx set ahead of the fCurrentX test (the original's `mov bl, 1;
//   mov byte [..], 0; mov dword [..], 0` before its jne), and LastWordEndx before FirstWord in both arms (scheduling).
// What's left is the original's second `cmp byte ptr [esi], 0; je` on the way into the loop (after its guard, around
// `push edi`). An `if (*pNewStringChars != '\0')` round the loop gives the two tests but loads *pNewStringChars into
// al once for both (5 masked, against 3), as the guard copy is folded into the if's load; *NewStringChars and
// NewStringChars[0] fold the same way.
// (colgap, 2026-11-15) Exact numbers from the per-block hook (#2451): FirstWord needs 22 points, not 23 - at a tie
// FirstWord's higher order (285 > 188) colours it first, so -38 is enough (or Centre's range at -60). FirstWord is
// referenced in blk3 (+10), blk13 (+8), blk48 (+28), blk65 (+8) and blk69 (+12), and is NOT live through the newline
// arm (blk15-47), so it only loses where Centre's range (blk7-59) loses too, plus blk4-6 (-18) and blk60-73 (-36).
// The original's five FirstWord instructions are ours, so the 22 must come from a reference that leaves no code or
// from n: one more FirstWord def/use in a w=2 block it lives through with n >= 3 and Centre isn't in (blk5/blk6: +22
// exactly, blk64: +34), or blk52 (+28, Centre -2), or blk57 in the w=4 inner loop (+44, Centre -4); or Centre one
// reference block fewer (blk48: -28 and more). `bool8 FirstWord = true;` at the declaration, or FirstWord and
// LastWordEndx set ahead of the fCurrentX test: -54 (+6). fCurrentX by if/else, `FirstWord == false` in either test,
// the last two statements swapped: -60.
// (fresh, 2026-11-15) Still 45 masked. Colour log (#2451) on current main: in the first pass the split range of
// Details.Centre's byte (`?Details@CFont@@...A`, id 28, prio -38, order 188) is the last one coloured and takes ebx
// (`mov bl, [Details+19h]` at the loop's first test, kept across the calls), then FirstWord (id 17, prio -60, order
// 285) is dropped; its second-pass piece (prio -26, only ecx/edx free) goes to memory. The original's order is the
// other way round (FirstWord in bl, Centre reloaded into cl after each call), so there FirstWord's range out-scores
// Centre's: FirstWord needs 23 or more points over Centre (or Centre 23 fewer): one more reference of FirstWord in a
// loop block (w 2, cost 2 per def/use, times that block's n), or fewer loop blocks it lives through unreferenced
// (-2n each; it is live through the whole loop), or one fewer Centre test in the loop. The loop is a plain loop
// (freq 10, no irreducible flag), so the weights aren't the cause. Not measured further (the per-block hook of
// helpers/idareg isn't in the official logging compiler).
// (solo5, 2026-11-14) The space after a word is PC's own: the original pushes 0 for GetCharacterSize and steps past the
// space with no test (`push 0; call 719750; ...; inc esi`), as GetNextSpace only stops at ' ', '\0' or '~' and those
// two are tested first, where Android's `*pNewStringChars - ' '` and `if (*pNewStringChars == ' ')` (for its Japanese
// arm) compiled to a sub and a test here. 766 -> 756 bytes, 34 -> 33 masked instructions. What's left is FirstWord:
// the original keeps it in bl, and Details.Centre in cl, reloaded after each call; here the allocator log has
// FirstWord at weight 0 (prio -26, only ecx and edx free) and the Centre range (prio -38, free: ebx) coloured first,
// so Centre takes ebx across the calls and FirstWord stays in memory. Not moved by: bool for FirstWord, FirstWord and
// LastWordEndx set ahead of the fCurrentX test (755), or an `if (*pNewStringChars != '\0')` round the loop for the
// original's two tests on the way in (716 bytes, but both tests come before the pushes).
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: colour + slots. the original pushes ebx at
// entry and its locals sit 4 higher; ours never uses ebx [60/766]
// PC's: no Japanese text and no punctuation test before a line break, and a colour token carried over to the next
// line is always copied into NewTempChars ahead of the rest of the string. A draft, 0x3c1 bytes against 0x3c0: the
// original keeps FirstWord in bl from the start and tests the loop's `*pNewStringChars` twice on the way in, where cl
// keeps FirstWord in a frame slot, uses ebx for 0, and jumps into the loop. bool, UInt8, an extra local, and Int32 or
// declaration-time zeroes for NumberLines and NumberSpaces (the original zeroes both first) didn't change that. The
// original sets fCurrentX in an if/else (a store of 0 in the else); that form alone takes 94 to 92 instructions. 1 to 6
// valued locals: no change (n3c2)
// Also tried (nslot, 2026-11-12): every block-scope local declared at the function's top (all at once and one at a
// time), each function-scope local moved into the innermost block that holds its uses or into a block of its own,
// class-type locals declared and then assigned, and chained assignments split: no change.
// (gp3d, statement-level batch variants) 76 -> 61 differing instructions (nd.py): LineCharStart set before the fCurrentX
// test, LastCharOfLine set in an if/else on NewLine, and GetNextSpace called after the width is added. Moving
// LastWordEndx's zeroing out of the function's top also helps (to 48) but changes its meaning, so it isn't kept.
Int16 CFont::ProcessCurrentString(bool8 PrintTheString, float x, float y, char *NewStringChars)
{
    char *pNewStringChars = NewStringChars;
    char NewTempChars[256];
    bool8 FirstWord;
    Int16 NumberSpaces = 0;
    float LastWordEndx;
    char *LineCharStart;
    float TempLengthTest;
    float TempCoorx;
    Int16 NumberLines = 0;
    char PreviousColourTokenUsed;

    CRGBA original_colour = Details.Color;

    FirstWord = true;
    PreviousColourTokenUsed = 0;
    LastWordEndx = 0.0f;

    float fCurrentX;
    LineCharStart = pNewStringChars;
    if (!Details.Centre && !Details.RightJustify)
        fCurrentX = x;
    else
        fCurrentX = 0.0f;

    float fCurrentY = y;

    while (*pNewStringChars != '\0')
    {
        PS2Symbol = 0;

        float WordWidth = GetStringWidth(pNewStringChars, false, false);

        if (*pNewStringChars == '~')
        {
            CRGBA colour;
            pNewStringChars = ParseToken(pNewStringChars, colour, true, &PreviousColourTokenUsed);
        }

        if (!Details.Centre)
        {
            if (Details.RightJustify)
                TempLengthTest = x - Details.RightJustifyWrap;
            else
                TempLengthTest = Details.WrapEnd;
        }
        else
            TempLengthTest = Details.Centrex;

        if ((fCurrentX + WordWidth > TempLengthTest && !FirstWord) || NewLine)
        {
            float PixelsToAdd = 0.0f;
            char *LastCharOfLine;

            if (PS2Symbol)
                pNewStringChars -= 3;

            if (NewLine)
                LastCharOfLine = pNewStringChars - 3;
            else
                LastCharOfLine = pNewStringChars;

            if (Details.Justify && !Details.Centre)
                PixelsToAdd = (Details.WrapEnd - LastWordEndx) / NumberSpaces;

            if (!Details.Centre)
            {
                if (!Details.RightJustify)
                    TempCoorx = x;
                else
                {
                    fCurrentX -= GetCharacterSize(0);
                    TempCoorx = x - fCurrentX;
                }
            }
            else
                TempCoorx = x - fCurrentX * 0.5f;

            NumberLines++;
            if (PrintTheString)
                RenderString(TempCoorx, fCurrentY, LineCharStart, LastCharOfLine, PixelsToAdd);

            if (PreviousColourTokenUsed)
            {
                sprintf(gString, "~%c~", PreviousColourTokenUsed);

                AsciiToGxtChar(gString, NewTempChars);

                if (NewLine)
                    LastCharOfLine += 3;

                GxtCharStrcat(NewTempChars, LastCharOfLine);
                pNewStringChars = NewTempChars;

                PreviousColourTokenUsed = 0;
            }

            NewLine = false;

            fCurrentY += GetHeight();

            if (Details.Centre || Details.RightJustify)
                fCurrentX = 0.0f;
            else
                fCurrentX = x;

            LineCharStart = pNewStringChars;
            NumberSpaces = 0;
            LastWordEndx = 0.0f;
            FirstWord = true;
        }
        else
        {
            fCurrentX += WordWidth;
            pNewStringChars = GetNextSpace(pNewStringChars);

            if (*pNewStringChars == '\0')
            {
                if (!Details.Centre)
                {
                    if (!Details.RightJustify)
                        TempCoorx = x;
                    else
                        TempCoorx = x - fCurrentX;
                }
                else
                    TempCoorx = x - fCurrentX * 0.5f;

                NumberLines++;
                if (PrintTheString)
                    RenderString(TempCoorx, fCurrentY, LineCharStart, pNewStringChars, 0.0f);
            }
            else
            {
                if (!FirstWord)
                    NumberSpaces++;

                if (*pNewStringChars == '~')
                {
                }
                else
                {
                    fCurrentX += GetCharacterSize(0);
                    pNewStringChars++;
                }

                LastWordEndx = fCurrentX;
                FirstWord = false;
            }
        }

        if (PS2Symbol)
            PS2Symbol = 0;
    }

    if (PrintTheString)
        SetColor(original_colour);

    return NumberLines;
}
#endif

void CFont::GetTextRect(CRect *pRect, float x, float y, char *pCharacters)
{
    UInt8 NumberLines = GetNumberLines(x, y, pCharacters);

    if (Details.Centre)
    {
        pRect->left = x - (Details.Centrex * 0.5f + 4.0f);
        pRect->right = x + (Details.Centrex * 0.5f + 4.0f);
    }
    else if (Details.RightJustify)
    {
        pRect->left = Details.RightJustifyWrap - 4.0f;
        pRect->right = x + 4.0f;
    }
    else
    {
        pRect->left = x - 4.0f;
        pRect->right = Details.WrapEnd + 4.0f;
    }

    pRect->top = y - 4.0f;
    pRect->bottom = y + GetHeight() * NumberLines + 4.0f;
}

float CFont::GetStringWidth(char *pInCharacters, bool8 bIncludeSpaces, bool8 bUsingWithScriptValues)
{
    char *pCharacters = pInCharacters;

    float Width = 0.0f;
    bool8 FoundTilda = false;
    bool8 FoundWord = false;
    char TempString[400];
    Int32 NewCharLoop;

    Int32 TotalLength = CMessages::GetGxtStringLength(pCharacters);

    for (NewCharLoop = 0; NewCharLoop < (TotalLength > 399 ? 399 : TotalLength); NewCharLoop++)
        TempString[NewCharLoop] = pCharacters[NewCharLoop];
    TempString[NewCharLoop] = 0;

    CMessages::InsertPlayerControlKeysInString(TempString);

    pCharacters = TempString;

    while ((*pCharacters != ' ' || bIncludeSpaces) && *pCharacters != '\0')
    {
        if (*pCharacters == '~')
        {
            if (!bIncludeSpaces && (FoundTilda || FoundWord))
                return Width;

            pCharacters++;
            while (*pCharacters != '~')
                pCharacters++;
            pCharacters++;

            if (FoundWord || *pCharacters == '~')
                FoundTilda = true;
        }
        else
        {
            if (!bIncludeSpaces && *pCharacters == ' ' && FoundTilda)
                return Width;

            if (!bUsingWithScriptValues)
                Width += GetCharacterSize(*pCharacters - ' ');
            else
                Width += GetCharacterSizeFromScript(*pCharacters - ' ');

            pCharacters++;
            FoundWord = true;
        }
    }

    return Width;
}

char *CFont::GetNextSpace(char *pCharacters)
{
    while (*pCharacters != ' ' && *pCharacters != '\0' && *pCharacters != '~')
        pCharacters++;

    return pCharacters;
}

void CFont::FilterOutTokensFromString(char *String)
{
    char buf[256];
    GxtCharStrcpy(buf, String);

    char *pCharacters = buf;

    int32 i = 0;

    while (*pCharacters != '\0')
    {
        if (*pCharacters == '~')
        {
            pCharacters++;
            while (*pCharacters != '~')
                pCharacters++;
        }
        else
            String[i++] = *pCharacters;

        pCharacters++;
    }

    String[i] = 0;
}

uint8 CFont::FindSubFontCharacter(uint8 Character, uint8 subfont_type)
{
    if (subfont_type == 1)
    {
        if (Character == 26)
            return 154;

        if (Character >= 8 && Character <= 9)
        {
            Character += 86;
            return Character;
        }

        if (Character == 4)
            return 93;
        if (Character == 7)
            return 206;
        if (Character == 14)
            return 207;
        if (Character == 1)
            return 208;
    }

    if (Character == 143)
        return 205;
    if (Character == 31)
        return 91;
    if (Character == 6)
        return 10;
    if (Character == 62)
        return 32;

    if (Character >= 16 && Character <= 25)
    {
        Character += 128;
        return Character;
    }
    if (Character >= 33 && Character <= 58)
    {
        Character += 122;
        return Character;
    }
    if (Character >= 65 && Character <= 90)
    {
        Character += 90;
        return Character;
    }
    if (Character >= 96 && Character <= 118)
    {
        Character += 85;
        return Character;
    }
    if (Character >= 119 && Character <= 140)
    {
        Character += 62;
        return Character;
    }
    if (Character >= 141 && Character <= 142)
        return 204;

    return Character;
}

uint8 CFont::character_code(UInt8 a)
{
    if (a >= 128)
        return foreign_table[a - 128];
    return a;
}

void CFont::SetScale(float fWidth, float fHeight)
{
    Details.ScaleX = fWidth;
    Details.ScaleY = fHeight;
}

// One case per language, 1 to 4, each with its own body: the jump table has four entries
// that go to one block, which cases sharing a body don't give (they compile to a range check)
void CFont::SetScaleLang(float fWidth, float fHeight)
{
    switch ((Int32)FrontEndMenuManager.m_PrefsLanguage)
    {
    case 1:
        fWidth *= 0.8f;
        break;
    case 2:
        fWidth *= 0.8f;
        break;
    case 3:
        fWidth *= 0.8f;
        break;
    case 4:
        fWidth *= 0.8f;
        break;
    }

    Details.ScaleX = fWidth;
    Details.ScaleY = fHeight;
}

void CFont::SetSlantRefPoint(float x, float y)
{
    Details.SlopeRefX = x;
    Details.SlopeRefY = y;
}

void CFont::SetSlant(float angle)
{
    Details.Slope = angle;
}

void CFont::SetColor(CRGBA Color)
{
    Details.Color = Color;

    if (Details.AlphaFade < 255.0f)
    {
        float Temp = Details.Color.alpha;
        Temp = Details.AlphaFade * Temp;
        Temp /= 255.0f;
        Details.Color.alpha = Temp;
    }
}

void CFont::SetFontStyle(uint8 NewStyle)
{
    switch (NewStyle)
    {
    case 2:
        Details.Style = 0;
        Details.ExtraFont = 2;
        break;
    case 3:
        Details.Style = 1;
        Details.ExtraFont = 1;
        break;
    default:
        Details.Style = NewStyle;
        Details.ExtraFont = 0;
        break;
    }
}

void CFont::SetWrapx(float x)
{
    Details.WrapEnd = x;
}

void CFont::SetCentreSize(float x)
{
    Details.Centrex = x;
}

void CFont::SetRightJustifyWrap(float Wrap)
{
    Details.RightJustifyWrap = Wrap;
}

void CFont::SetAlphaFade(float Alpha)
{
    Details.AlphaFade = Alpha;
}

void CFont::SetDropColor(CRGBA Color)
{
    Details.DropColor = Color;

    if (Details.AlphaFade < 255.0f)
    {
        float Temp = Details.Color.alpha;
        Temp = Details.AlphaFade * Temp;
        Temp /= 255.0f;
        Details.DropColor.alpha = Temp;
    }
}

void CFont::SetDropShadowPosition(int8 Amount)
{
    Details.EdgeAmount = 0;
    Details.EdgeSpace = 0;
    Details.DropAmount = Amount;
}

void CFont::SetEdge(int8 Amount)
{
    Details.DropAmount = 0;
    Details.EdgeAmount = Amount;
    Details.EdgeSpace = Amount;
}

void CFont::SetProportional(bool8 prop)
{
    Details.Proportional = prop;
}

void CFont::SetBackground(bool8 bground, bool8 outline)
{
    Details.Background = bground;
    Details.BackgroundOutline = outline;
}

void CFont::SetBackgroundColor(CRGBA Color)
{
    Details.BGColor = Color;
}

void CFont::SetJustify(bool8 justify)
{
    Details.Justify = justify;
}

void CFont::SetOrientation(uint8 orientation)
{
    switch (orientation)
    {
    case 0:
        Details.Centre = true;
        Details.RightJustify = false;
        break;
    case 1:
        Details.Centre = false;
        Details.RightJustify = false;
        break;
    case 2:
        Details.Centre = false;
        Details.RightJustify = true;
        break;
    }
}

uint8 CFont::RemapCharacterWithoutGraphic(uint8 Character)
{
    uint8 c = Character;
    if (Character == 145)
        c = 64;
    else if (Character > 155)
        c = 0;
    return c;
}

// The only user of CFontRenderState's generated operator=, which wouldn't be emitted without it. The parentheses round
// the PS2 symbol's width load EdgeAmount before ScaleY, as the original does.
void CFont::RenderFontBuffer()
{
    uint8 ThisChar;
    CRGBA rgba;
    CRGBA temp_rgba;

    if (pFontBufferPosn == fontBuffer)
        return;

    Sprite[RenderState.Style].SetRenderState();

    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);

    char *pBufferPosn = fontBuffer;
    RenderState = *(CFontRenderState *)pBufferPosn;

    float x = RenderState.x;
    float y = RenderState.y;

    rgba = RenderState.Colour;

    pBufferPosn += sizeof(CFontRenderState);

    while (pBufferPosn < pFontBufferPosn)
    {
        if (*pBufferPosn == '\0')
        {
            pBufferPosn++;
            while ((int32)pBufferPosn & 3)
                pBufferPosn++;

            if (pBufferPosn >= pFontBufferPosn)
                break;

            RenderState = *(CFontRenderState *)pBufferPosn;

            x = RenderState.x;
            y = RenderState.y;

            temp_rgba = RenderState.Colour;
            rgba = temp_rgba;

            pBufferPosn += sizeof(CFontRenderState);
        }

        PS2Symbol = 0;

        while (*pBufferPosn == '~' && !PS2Symbol)
        {
            pBufferPosn = ParseToken(pBufferPosn, rgba, RenderState.Shadow, NULL);

            if (!RenderState.Shadow)
                RenderState.Colour = rgba;
        }

        ThisChar = *pBufferPosn - ' ';

        if (RenderState.ExtraFont)
            ThisChar = FindSubFontCharacter(ThisChar, RenderState.ExtraFont);
        else
            ThisChar = RemapCharacterWithoutGraphic(ThisChar);

        if (RenderState.Slope != 0.0f)
            y = RenderState.Slope * (RenderState.SlopeRefX - x) + RenderState.SlopeRefY;

        if (!PS2Symbol || !RenderState.Shadow)
            PrintChar(x, y, ThisChar);

        if (PS2Symbol)
        {
            x += RenderState.EdgeAmount + UNK_MACRO_719840();
        }
        else
            x += (GetRenderedCharacterWidth(ThisChar) + RenderState.EdgeAmount) * RenderState.ScaleX;

        if (ThisChar == 0)
            x += RenderState.PixelsToAdd;

        if (*pBufferPosn != '\0' && !PS2Symbol)
            pBufferPosn++;

        if (PS2Symbol)
        {
            PS2Symbol = 0;
            Sprite[RenderState.Style].SetRenderState();
        }
    }

    CSprite::FlushSpriteBuffer();

    CSprite2d::RenderVertexBuffer();

    pFontBufferPosn = fontBuffer;
}

// Every screen-scaled offset is bracketed whole, `(edgeAmount * (RsGlobal.screenWidth / 640.0f))`, as a scaling
// macro would expand: without the outer brackets the fifth edge call loads RsGlobal.screenWidth after reloading y
void CFont::RenderString(float x, float y, char *pCharacterStart, char *pCharacterEnd, float PixelsToAdd)
{
    CRGBA ColourInUse = Details.Color;

    if (RenderState.Style != Details.Style)
    {
        RenderFontBuffer();
        RenderState.Style = Details.Style;
    }

    if (Details.DropAmount != 0.0f)
    {
        Details.Shadow = true;

        CRGBA colour = Details.Color;
        Int16 dropAmount = Details.DropAmount;

        Details.Color = Details.DropColor;
        Details.DropAmount = 0;

        if (Details.Slope != 0.0f)
        {
            Details.SlopeRefX += (dropAmount * (RsGlobal.screenWidth / 640.0f));
            Details.SlopeRefY += (dropAmount * (RsGlobal.screenHeight / 448.0f));
        }

        RenderString(x + (dropAmount * (RsGlobal.screenWidth / 640.0f)),
                     y + (dropAmount * (RsGlobal.screenHeight / 448.0f)), pCharacterStart, pCharacterEnd, PixelsToAdd);

        Details.Color = colour;
        Details.DropAmount = dropAmount;
        Details.Shadow = false;
    }
    else if (Details.EdgeAmount != 0.0f)
    {
        Details.Shadow = true;

        CRGBA colour = Details.Color;
        Int16 edgeAmount = Details.EdgeAmount;

        Details.Color = Details.DropColor;
        Details.EdgeAmount = 0;

        if (Details.Slope != 0.0f)
        {
            Details.SlopeRefX += (edgeAmount * (RsGlobal.screenWidth / 640.0f));
            Details.SlopeRefY += (edgeAmount * (RsGlobal.screenHeight / 448.0f));
        }

        RenderString(x + (edgeAmount * (RsGlobal.screenWidth / 640.0f)),
                     y - (edgeAmount * (RsGlobal.screenHeight / 448.0f)), pCharacterStart, pCharacterEnd, PixelsToAdd);
        RenderString(x - (edgeAmount * (RsGlobal.screenWidth / 640.0f)),
                     y - (edgeAmount * (RsGlobal.screenHeight / 448.0f)), pCharacterStart, pCharacterEnd, PixelsToAdd);
        RenderString(x + (edgeAmount * (RsGlobal.screenWidth / 640.0f)),
                     y + (edgeAmount * (RsGlobal.screenHeight / 448.0f)), pCharacterStart, pCharacterEnd, PixelsToAdd);
        RenderString(x - (edgeAmount * (RsGlobal.screenWidth / 640.0f)),
                     y + (edgeAmount * (RsGlobal.screenHeight / 448.0f)), pCharacterStart, pCharacterEnd, PixelsToAdd);

        RenderString(x + (edgeAmount * (RsGlobal.screenWidth / 640.0f)), y, pCharacterStart, pCharacterEnd,
                     PixelsToAdd);
        RenderString(x - (edgeAmount * (RsGlobal.screenWidth / 640.0f)), y, pCharacterStart, pCharacterEnd,
                     PixelsToAdd);
        RenderString(x, y + (edgeAmount * (RsGlobal.screenHeight / 448.0f)), pCharacterStart, pCharacterEnd,
                     PixelsToAdd);
        RenderString(x, y - (edgeAmount * (RsGlobal.screenHeight / 448.0f)), pCharacterStart, pCharacterEnd,
                     PixelsToAdd);

        Details.Color = colour;
        Details.EdgeAmount = edgeAmount;
        Details.Shadow = false;
    }

    // Android's 26 counts its 16-bit characters: PC's text is 8-bit, and the original keeps 52 bytes free
    if (pFontBufferPosn >= &fontBuffer[512] - (pCharacterEnd - pCharacterStart + 52))
        RenderFontBuffer();

    CFontRenderState *pFontRenderState = (CFontRenderState *)pFontBufferPosn;
    pFontRenderState->x = x;
    pFontRenderState->y = y;
    pFontRenderState->ScaleX = Details.ScaleX;
    pFontRenderState->ScaleY = Details.ScaleY;
    pFontRenderState->Colour = Details.Color;
    pFontRenderState->PixelsToAdd = PixelsToAdd;
    pFontRenderState->Slope = Details.Slope;
    pFontRenderState->SlopeRefX = Details.SlopeRefX;
    pFontRenderState->SlopeRefY = Details.SlopeRefY;
    pFontRenderState->ExtraFont = Details.ExtraFont;
    pFontRenderState->Proportional = Details.Proportional;
    pFontRenderState->Style = Details.Style;
    pFontRenderState->Shadow = Details.Shadow;
    pFontRenderState->EdgeAmount = Details.EdgeSpace;

    pFontBufferPosn = (char *)((CFontRenderState *)pFontBufferPosn + 1);

    while (pCharacterStart < pCharacterEnd)
    {
        if (*pCharacterStart == '~')
        {
            CRGBA colour = Details.Color;
            const char *pTokenEnd = ParseToken(pCharacterStart, colour, RenderState.Shadow, NULL);

            if (!Details.Shadow && !PS2Symbol)
            {
                Details.Color.red = colour.red;
                Details.Color.green = colour.green;
                Details.Color.blue = colour.blue;
                ColourInUse = Details.Color;
            }

            PS2Symbol = 0;

            while (pCharacterStart != pTokenEnd)
                *pFontBufferPosn++ = *pCharacterStart++;
        }
        else
            *pFontBufferPosn++ = *pCharacterStart++;
    }

    *pFontBufferPosn++ = 0;

    while ((int32)pFontBufferPosn & 3)
        pFontBufferPosn++;

    if (!Details.Shadow)
        Details.Color = ColourInUse;
}

void RenderFontBuffer()
{
    CFont::RenderFontBuffer();
}

char *CFont::ParseToken(char *pCharacters, CRGBA &color, bool8 shadow, char *latest_token)
{
    pCharacters++;

    switch (*pCharacters)
    {
    case 'R':
    case 'r':
        if (!shadow)
            color = HudColour.GetRGB(0, color.alpha);
        if (latest_token)
            *latest_token = *pCharacters;
        break;
    case 'G':
    case 'g':
        if (!shadow)
            color = HudColour.GetRGB(1, color.alpha);
        if (latest_token)
            *latest_token = *pCharacters;
        break;
    case 'B':
    case 'b':
        if (!shadow)
            color = HudColour.GetRGB(2, color.alpha);
        if (latest_token)
            *latest_token = *pCharacters;
        break;
    case 'W':
    case 'w':
        if (!shadow)
            color = HudColour.GetRGB(4, color.alpha);
        if (latest_token)
            *latest_token = *pCharacters;
        break;
    case 'H':
    case 'h':
        if (!shadow)
        {
            uint32 r, g, b;
            // FAKEMATCH (#2397): the DWARF has only r, g and b. With the products in the Min calls, as Android has
            // them, cl stores the int for the fild after the first push
            float fRed = color.red * 1.5f;
            float fGreen = color.green * 1.5f;
            float fBlue = color.blue * 1.5f;
            r = CMaths::Min(fRed, 255.0f);
            g = CMaths::Min(fGreen, 255.0f);
            b = CMaths::Min(fBlue, 255.0f);
            color = CRGBA(r, g, b, color.alpha);
        }
        if (latest_token)
            *latest_token = *pCharacters;
        break;
    case 'Y':
    case 'y':
        if (!shadow)
            color = HudColour.GetRGB(11, color.alpha);
        if (latest_token)
            *latest_token = *pCharacters;
        break;
    case 'P':
    case 'p':
        if (!shadow)
            color = HudColour.GetRGB(7, color.alpha);
        if (latest_token)
            *latest_token = *pCharacters;
        break;
    case 'l':
        if (!shadow)
            color = HudColour.GetRGB(5, color.alpha);
        if (latest_token)
            *latest_token = *pCharacters;
        break;
    case 'S':
    case 's':
        if (!shadow)
            color = HudColour.GetRGB(4, color.alpha);
        if (latest_token)
            *latest_token = *pCharacters;
        break;
    case 'Q':
    case 'q':
        PS2Symbol = 7;
        break;
    case 'T':
    case 't':
        PS2Symbol = 8;
        break;
    case 'O':
    case 'o':
        PS2Symbol = 6;
        break;
    case 'X':
    case 'x':
        PS2Symbol = 5;
        break;
    case '<':
        PS2Symbol = 3;
        break;
    case '>':
        PS2Symbol = 4;
        break;
    case 'U':
    case 'u':
        PS2Symbol = 1;
        break;
    case 'D':
    case 'd':
        PS2Symbol = 2;
        break;
    case 'K':
    case 'k':
        PS2Symbol = 9;
        break;
    case 'M':
    case 'm':
        PS2Symbol = 10;
        break;
    case 'A':
    case 'a':
        PS2Symbol = 11;
        break;
    case 'J':
    case 'j':
        PS2Symbol = 12;
        break;
    case 'V':
    case 'v':
        PS2Symbol = 13;
        break;
    case 'C':
    case 'c':
        PS2Symbol = 14;
        break;
    case 'N':
    case 'n':
        NewLine = true;
        break;
    }

    while (*pCharacters != '~')
        pCharacters++;

    if (*pCharacters == '\0')
        return pCharacters + 2;
    return pCharacters + 1;
}
