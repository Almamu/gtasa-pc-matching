#include <stdio.h>
#include <string.h>

#include "fxEmitter.h"
#include "fxInterp.h"
#include "fxManager.h"
#include "fxUtils.h"
#include "../RwStuff/TxdStore.h"

int32 OpenFile(const char *pFilename, const char *pReadString);
int32 CloseFile(int32 id);

bool8 FxManager_c::LoadFxProject(char *filename)
{
    char txdFilename[128];

    strcpy(txdFilename, filename);
    int32 len = strlen(txdFilename);

    txdFilename[len - 4] = 'P';
    txdFilename[len - 3] = 'C';
    txdFilename[len - 2] = '.';
    txdFilename[len - 1] = 't';
    txdFilename[len] = 'x';
    txdFilename[len + 1] = 'd';
    txdFilename[len + 2] = '\0';

    m_txdIndex = CTxdStore::AddTxdSlot("fx");
    CTxdStore::LoadTxd(m_txdIndex, txdFilename);
    CTxdStore::AddRef(m_txdIndex);

    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(m_txdIndex);

    int32 fileId = OpenFile(filename, "r");
    if (fileId <= 0)
        return false;

    char lineBuff[256];
    char charBuff[128];

    ReadLine(fileId, lineBuff, 256);
    sscanf(lineBuff, "%s", charBuff);

    while (true)
    {
        ReadLine(fileId, lineBuff, 256);
        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s", charBuff);

        if (strcmp(charBuff, "FX_SYSTEM_DATA:") == 0)
            LoadFxSystemBP(filename, fileId);
        else
            break;
    }

    CloseFile(fileId);

    CTxdStore::PopCurrentTxd();

    m_fxMemPool.Optimise();

    return true;
}

FxSystemBP_c *FxManager_c::LoadFxSystemBP(char *filename, int32 fileId)
{
    char lineBuff[256];
    int32 version;

    ReadLine(fileId, lineBuff, 256);
    sscanf(lineBuff, "%d", &version);

    FxSystemBP_c *fxSysBPPtr = new FxSystemBP_c;
    fxSysBPPtr->Load(filename, fileId, version);

    m_fxSystemBPList.AddItem(fxSysBPPtr);

    return fxSysBPPtr;
}

bool8 FxEmitterBP_c::LoadTextures(FxName32_t *textureInfo, int32 version)
{
    char maskName[64];

    sprintf(maskName, "%sm", textureInfo[0].txt);
    m_texturePtr = RwTextureRead(textureInfo[0].txt, maskName);
    if (m_texturePtr == NULL)
        m_texturePtr = RwTextureRead(textureInfo[0].txt, NULL);

    if (version > 101)
    {
        if (strcmp(textureInfo[1].txt, "NULL") != 0)
        {
            sprintf(maskName, "%sm", textureInfo[1].txt);
            m_texturePtr2 = RwTextureRead(textureInfo[1].txt, maskName);
            if (m_texturePtr2 == NULL)
                m_texturePtr2 = RwTextureRead(textureInfo[1].txt, NULL);
        }

        if (strcmp(textureInfo[2].txt, "NULL") != 0)
        {
            sprintf(maskName, "%sm", textureInfo[2].txt);
            m_texturePtr3 = RwTextureRead(textureInfo[2].txt, maskName);
            if (m_texturePtr3 == NULL)
                m_texturePtr3 = RwTextureRead(textureInfo[2].txt, NULL);
        }

        if (strcmp(textureInfo[3].txt, "NULL") != 0)
        {
            sprintf(maskName, "%sm", textureInfo[3].txt);
            m_texturePtr4 = RwTextureRead(textureInfo[3].txt, maskName);
            if (m_texturePtr4 == NULL)
                m_texturePtr4 = RwTextureRead(textureInfo[3].txt, NULL);
        }
    }

    return true;
}

void FxInterpInfoFloat_c::Load(int32 fileId)
{
    char lineBuff[256];
    char charBuff[128];
    int32 intVar;
    float floatVar;

    for (int32 i = 0; i < m_numAttribs; i++)
    {
        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s", charBuff);

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s", charBuff);

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %d", charBuff, &intVar);
        m_looped = intVar;

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %d", charBuff, &intVar);
        m_numKeys = intVar;

        if (i == 0)
            m_times = (uint16 *)g_fxMan.m_fxMemPool.GetMem(m_numKeys * sizeof(uint16), 2);

        m_keys[i] = (float *)g_fxMan.m_fxMemPool.GetMem(m_numKeys * sizeof(float), 4);

        for (int32 j = 0; j < m_numKeys; j++)
        {
            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s", charBuff);

            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s %f", charBuff, &floatVar);
            m_times[j] = floatVar * 256.0f;

            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s %f", charBuff, &m_keys[i][j]);
        }
    }
}

void FxInterpInfoU255_c::Load(int32 fileId)
{
    char lineBuff[256];
    char charBuff[128];
    int32 intVar;
    float floatVar;

    for (int32 i = 0; i < m_numAttribs; i++)
    {
        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s", charBuff);

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s", charBuff);

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %d", charBuff, &intVar);
        m_looped = intVar;

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %d", charBuff, &intVar);
        m_numKeys = intVar;

        if (i == 0)
            m_times = (uint16 *)g_fxMan.m_fxMemPool.GetMem(m_numKeys * sizeof(uint16), 2);

        m_keys[i] = (uint16 *)g_fxMan.m_fxMemPool.GetMem(m_numKeys * sizeof(uint16), 2);

        for (int32 j = 0; j < m_numKeys; j++)
        {
            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s", charBuff);

            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s %f", charBuff, &floatVar);
            m_times[j] = floatVar * 256.0f;

            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s %f", charBuff, &floatVar);
            m_keys[i][j] = floatVar * 256.0f;
        }
    }
}

void FxInterpInfo32_c::Load(int32 fileId)
{
    char lineBuff[256];
    char charBuff[128];
    int32 intVar;
    float floatVar;

    for (int32 i = 0; i < m_numAttribs; i++)
    {
        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s", charBuff);

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s", charBuff);

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %d", charBuff, &intVar);
        m_looped = intVar;

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %d", charBuff, &intVar);
        m_numKeys = intVar;

        if (i == 0)
            m_times = (uint16 *)g_fxMan.m_fxMemPool.GetMem(m_numKeys * sizeof(uint16), 2);

        m_keys[i] = (int16 *)g_fxMan.m_fxMemPool.GetMem(m_numKeys * sizeof(int16), 2);

        for (int32 j = 0; j < m_numKeys; j++)
        {
            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s", charBuff);

            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s %f", charBuff, &floatVar);
            m_times[j] = floatVar * 256.0f;

            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s %f", charBuff, &floatVar);
            m_keys[i][j] = floatVar * 1000.0f;
        }
    }
}

void FxInterpInfo255_c::Load(int32 fileId)
{
    char lineBuff[256];
    char charBuff[128];
    int32 intVar;
    float floatVar;

    for (int32 i = 0; i < m_numAttribs; i++)
    {
        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s", charBuff);

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s", charBuff);

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %d", charBuff, &intVar);
        m_looped = intVar;

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %d", charBuff, &intVar);
        m_numKeys = intVar;

        if (i == 0)
            m_times = (uint16 *)g_fxMan.m_fxMemPool.GetMem(m_numKeys * sizeof(uint16), 2);

        m_keys[i] = (int16 *)g_fxMan.m_fxMemPool.GetMem(m_numKeys * sizeof(int16), 2);

        for (int32 j = 0; j < m_numKeys; j++)
        {
            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s", charBuff);

            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s %f", charBuff, &floatVar);
            m_times[j] = floatVar * 256.0f;

            ReadLine(fileId, lineBuff, 256);
            sscanf(lineBuff, "%s %f", charBuff, &floatVar);
            m_keys[i][j] = floatVar * 128.0f;
        }
    }
}
