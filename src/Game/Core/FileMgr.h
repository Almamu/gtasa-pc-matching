// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"

// windows.h defines this as a macro, and a file can include it before this header
#ifdef GetCurrentDirectory
#undef GetCurrentDirectory
#endif

class CFileMgr
{
public:
    static void Initialise();
    static void ChangeDir(const char *pDirName);
    static void SetDir(const char *pDirName);
    static void SetDirMyDocuments();
    // Android's ids are u_native; here they're ints, as the labels have them
    static int32 LoadFile(const char *pFilename, uint8 *pBuffer, int32 bufferSize, const char *pReadString);
    static int32 OpenFile(const char *pFilename, const char *pReadString);
    static int32 OpenFileForWriting(const char *pFilename);
    static int32 OpenFileForAppending(const char *pFilename);
    // Android's ReadBytes, which the label here calls Read
    static int32 Read(int32 id, char *pData, int32 size);
    static int32 Write(int32 id, char *pData, int32 size);
    static bool Seek(int32 id, int32 offset, int32 origin);
    static bool ReadLine(int32 id, char *pLine, int32 maxLen);
    static int32 CloseFile(int32 id);
    static int32 GetTotalSize(int32 id);
    static int32 Tell(int32 id);
    static void InitCdSystem();
    static void InitCd();
    static int GetErrorReadWrite(int32 FileHandle);
    // libGTASA's DWARF declares it (fileMgr.h:102) and no unit of libGTASA defines it; it pays for the count-fragile
    // units' header moves (#3499)
    static char *GetRootDirectory();
    static int32 GetCdError();
    static const char *GetCdErrorString(int32 err);
    static bool GetCdFile(const char *pFilename, uint32 &posn, uint32 &size);
    static int32 ReadCd(uint32 sector, char *pData, uint32 size);
    static bool SyncCd();

    static int32 IsDVDDualLayer() { return ms_dualLayer; }
    // declared without a body in Android; streaming.cpp's copy (407050) follows IsDVDDualLayer's
    static uint32 GetDVDLayer1Start() { return ms_layerStart; }
    // declared without a body in Android; AEUserRadioTrackManager.cpp has the copy (4f2f70)
    static char *GetCurrentDirectory() { return ms_dirName; }
    static int32 ms_dualLayer;
    static uint32 ms_layerStart;

private:
    static char ms_rootDirName[128];
    static char ms_dirName[128];
};
