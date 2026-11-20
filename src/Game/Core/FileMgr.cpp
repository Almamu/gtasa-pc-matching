#include "FileMgr.h"
#include <rwcore.h>
#include <direct.h>
#include <stdio.h>
#include <string.h>

// the PC's own, which isn't on Android; the label has no decoration, so it's C
extern "C" char *InitUserDirectories();

// Android defines ms_dualLayer and ms_layerStart after the two names: the .bss has them after the names, which with the
// precompiled header means defined ahead of them (b71b60, b71b64)
uint32 CFileMgr::ms_layerStart;
int32 CFileMgr::ms_dualLayer;
char CFileMgr::ms_rootDirName[128];
char CFileMgr::ms_dirName[128];

void CFileMgr::Initialise()
{
    _getcwd(ms_rootDirName, 128);
    strcat(ms_rootDirName, "\\");
}

void CFileMgr::ChangeDir(const char *pDirName)
{
    if (*pDirName == '\\')
    {
        strcpy(ms_dirName, ms_rootDirName);
        pDirName++;
    }

    if (*pDirName != '\0')
    {
        strcat(ms_dirName, pDirName);
        if (pDirName[strlen(pDirName) - 1] != '\\')
            strcat(ms_dirName, "\\");
    }

    _chdir(ms_dirName);
}

void CFileMgr::SetDir(const char *pDirName)
{
    strcpy(ms_dirName, ms_rootDirName);
    if (*pDirName != '\0')
    {
        strcat(ms_dirName, pDirName);
        if (pDirName[strlen(pDirName) - 1] != '\\')
            strcat(ms_dirName, "\\");
    }

    _chdir(ms_dirName);
}

void CFileMgr::SetDirMyDocuments()
{
    strcpy(ms_dirName, InitUserDirectories());
    _chdir(ms_dirName);
}

int32 CFileMgr::LoadFile(const char *pFilename, uint8 *pBuffer, int32 bufferSize, const char *pReadString)
{
    FILE *fp = fopen(pFilename, pReadString);
    if (fp == NULL)
        return -1;

    int32 total = 0;
    int32 numRead;
    do
    {
        numRead = fread(&pBuffer[total], 1, 0x4000, fp);
        if (numRead < 0)
            return -1;
        total += numRead;
    } while (numRead == 0x4000);

    pBuffer[total] = 0;
    fclose(fp);
    return total;
}

int32 CFileMgr::OpenFile(const char *pFilename, const char *pReadString)
{
    return (int32)fopen(pFilename, pReadString);
}

int32 CFileMgr::OpenFileForWriting(const char *pFilename)
{
    return OpenFile(pFilename, "wb");
}

int32 CFileMgr::OpenFileForAppending(const char *pFilename)
{
    return OpenFile(pFilename, "a");
}

int32 CFileMgr::Read(int32 id, char *pData, int32 size)
{
    return fread(pData, 1, size, (FILE *)id);
}

int32 CFileMgr::Write(int32 id, char *pData, int32 size)
{
    return fwrite(pData, 1, size, (FILE *)id);
}

bool CFileMgr::Seek(int32 id, int32 offset, int32 origin)
{
    return fseek((FILE *)id, offset, origin);
}

bool CFileMgr::ReadLine(int32 id, char *pLine, int32 maxLen)
{
    return fgets(pLine, maxLen, (FILE *)id);
}

int32 CFileMgr::CloseFile(int32 id)
{
    return fclose((FILE *)id);
}

int32 CFileMgr::GetTotalSize(int32 id)
{
    int32 pos = RwOsGetFileInterface()->rwftell((void *)id);
    RwOsGetFileInterface()->rwfseek((void *)id, 0, SEEK_END);
    int32 size = RwOsGetFileInterface()->rwftell((void *)id);
    RwOsGetFileInterface()->rwfseek((void *)id, pos, SEEK_SET);
    return size;
}

int32 CFileMgr::Tell(int32 id)
{
    return RwOsGetFileInterface()->rwftell((void *)id);
}

void CFileMgr::InitCdSystem()
{
}

void CFileMgr::InitCd()
{
}

int CFileMgr::GetErrorReadWrite(int32 FileHandle)
{
    return ferror((FILE *)FileHandle);
}

int32 CFileMgr::GetCdError()
{
    return 0;
}

const char *CFileMgr::GetCdErrorString(int32 err)
{
    return NULL;
}

bool CFileMgr::GetCdFile(const char *pFilename, uint32 &posn, uint32 &size)
{
    return false;
}

int32 CFileMgr::ReadCd(uint32 sector, char *pData, uint32 size)
{
    return 0;
}

bool CFileMgr::SyncCd()
{
    return false;
}
