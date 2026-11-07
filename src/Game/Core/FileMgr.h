// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"

class CFileMgr
{
public:
    static void SetDir(const char *pDirName);
    // Android's ids are u_native; here they're ints, as the labels have them
    static int32 OpenFile(const char *pFilename, const char *pReadString);
    static int32 OpenFileForWriting(const char *pFilename);
    // Android's ReadBytes, which the label here calls Read
    static int32 Read(int32 id, char *pData, int32 size);
    static int32 Write(int32 id, char *pData, int32 size);
    static bool Seek(int32 id, int32 offset, int32 origin);
    static bool ReadLine(int32 id, char *pLine, int32 maxLen);
    static int32 CloseFile(int32 id);
    static int32 GetTotalSize(int32 id);
};
