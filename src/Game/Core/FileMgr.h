// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"

class CFileMgr
{
public:
    static void SetDir(const char *pDirName);
    static int32 OpenFile(const char *pFilename, const char *pReadString);
    static int32 CloseFile(int32 id);
};
