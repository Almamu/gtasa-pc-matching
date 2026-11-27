#pragma once

#include "dma.h"

class CVector;

class CDebug
{
public:
    Int32 NumMessagesInReleaseMode;
    static bool m_bUseZTestOnDebugStuff;
    static char ms_aTextBuffer[15][80];
    static int16 ms_nCurrentTextLine;
    static void DebugInitTextBuffer();
    static void DebugAddText(const char *pText);
    static void DebugDisplayTextBuffer();
    static void DebugLog(const char *fmt, ...) {}
    static void DebugMessage(const char *, ...);
    static void DebugString(const char *, int32, int32);
    static void DebugSystemError(const char *, int32);
    static void DebugLine2D(float, float, float, float, int32, int32);
    static void DebugCircle2D(float, float, float, float, int32);
    // FAKEMATCH (#4216): the empty bodies are inferred. Neither PC nor libGTASA has either overload's code or a call
    // to it (libGTASA has no symbol for them, defined or imported), DebugLog above is an empty inline in both (a weak
    // symbol in libGTASA), and code-less functions that draw with them (CRange2D/CRange3D::DebugShowRange,
    // CPathFind::CheckGrid and Shutdown, CGlass::Update) come out where their arguments' header inlines put them
    static void DebugLine3D(float, float, float, float, float, float, UInt32, UInt32) {}
    static void DebugLine3D(const CVector &, const CVector &, UInt32, UInt32) {}
    static void RenderTheDebugLines();
    static void RenderTheDebugSpheres();
    static void RenderDebugSphere3D(float, float, float, float);
    static void RenderDebugSphere3DWithFaceTex(float, float, float, float);
    static void RenderTheDebugPolys();
    static void DebugPoly(float, float, float, float, float, float, float, float, float, UInt8, UInt8, UInt8, bool);
    static void PrintToScreenCoors(char *, Int16, Int16);
    static void PrintBufferedStringsToScreen();
    static void Open();
    static void Close();
    static void DumpGameInfo();
};

void SetupExceptionHandler();
uint32 *GetReturnAddress();
uint32 *GetStackPointer();

// Android has char gString[352], but here the next label is 356 bytes on, so the size is left out
extern char gString[];
// tempStatsBuf in the asm before (renamed): 352 bytes just before gString, in Debug.cpp's data as Android's gString2 is, and the stats
// screen builds its lines in it as Android's does in gString2
extern char gString2[352];
