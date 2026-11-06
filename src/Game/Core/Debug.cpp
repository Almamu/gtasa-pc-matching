#include "Debug.h"

#include <stddef.h>

int16 CDebug::ms_nCurrentTextLine;

void CDebug::DebugInitTextBuffer()
{
    ms_nCurrentTextLine = 0;
}

void CDebug::DebugAddText(const char *pText)
{
}

void CDebug::DebugDisplayTextBuffer()
{
}

// No callers. Android's Debug.cpp has GetReturnAddress and GetStackPointer next, in that order, both returning NULL.
uint32 *GetReturnAddress()
{
    return NULL;
}

uint32 *GetStackPointer()
{
    return NULL;
}
