// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"

class CFileMgr
{
public:
    static void SetDir(const char *pDirName);
    // Android's ids are u_native; here they're ints, as the labels have them
    static int32 OpenFile(const char *pFilename, const char *pReadString);
    static bool ReadLine(int32 id, char *pLine, int32 maxLen);
    static int32 CloseFile(int32 id);
};
