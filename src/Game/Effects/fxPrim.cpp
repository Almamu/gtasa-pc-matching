#include "fxPrim.h"

#include <stdio.h>

#include "fxManager.h"
#include "fxUtils.h"

// Android's (its fxPrim.cpp:7): the file's .data (8a6230)
RwBlendFunction g_blendFunctions[11] = {
    rwBLENDZERO,      rwBLENDONE,          rwBLENDSRCCOLOR,    rwBLENDINVSRCCOLOR,
    rwBLENDSRCALPHA,  rwBLENDINVSRCALPHA,  rwBLENDDESTALPHA,   rwBLENDINVDESTALPHA,
    rwBLENDDESTCOLOR, rwBLENDINVDESTCOLOR, rwBLENDSRCALPHASAT,
};

// a matrix entry stored as a signed 16-bit fraction. libGTASA's rows put all of each `x / 32767.0f` (the load, the
// conversion and the divide) at one column: a macro (#2777). real name unknown: named from what it does
#define FX_DIV32767(x) ((x) / 32767.0f)

FxPrimBP_c::FxPrimBP_c()
{
    m_texturePtr = NULL;
    m_texturePtr2 = NULL;
    m_texturePtr3 = NULL;
    m_texturePtr4 = NULL;
}

FxPrimBP_c::~FxPrimBP_c()
{
    if (m_texturePtr)
    {
        RwTextureDestroy(m_texturePtr);
        m_texturePtr = NULL;
    }

    if (m_texturePtr2)
    {
        RwTextureDestroy(m_texturePtr2);
        m_texturePtr2 = NULL;
    }

    if (m_texturePtr3)
    {
        RwTextureDestroy(m_texturePtr3);
        m_texturePtr3 = NULL;
    }

    // this build tests the third one twice, and never the fourth
    if (m_texturePtr3)
    {
        RwTextureDestroy(m_texturePtr3);
        m_texturePtr3 = NULL;
    }
}

void FxPrimBP_c::GetRWMatrix(RwMatrix *mat)
{
    if (m_matVals_i16 == NULL)
    {
        mat->right.x = 1.0f;
        mat->right.y = 0.0f;
        mat->right.z = 0.0f;
        mat->up.x = 0.0f;
        mat->up.y = 1.0f;
        mat->up.z = 0.0f;
        mat->at.x = 0.0f;
        mat->at.y = 0.0f;
        mat->at.z = 1.0f;
        mat->pos.x = 0.0f;
        mat->pos.y = 0.0f;
        mat->pos.z = 0.0f;
    }
    else
    {
        mat->right.x = FX_DIV32767(m_matVals_i16[0]);
        mat->right.y = FX_DIV32767(m_matVals_i16[1]);
        mat->right.z = FX_DIV32767(m_matVals_i16[2]);

        mat->up.x = FX_DIV32767(m_matVals_i16[3]);
        mat->up.y = FX_DIV32767(m_matVals_i16[4]);
        mat->up.z = FX_DIV32767(m_matVals_i16[5]);

        mat->at.x = FX_DIV32767(m_matVals_i16[6]);
        mat->at.y = FX_DIV32767(m_matVals_i16[7]);
        mat->at.z = FX_DIV32767(m_matVals_i16[8]);

        mat->pos.x = FX_DIV32767(m_matVals_i16[9]);
        mat->pos.y = FX_DIV32767(m_matVals_i16[10]);
        mat->pos.z = FX_DIV32767(m_matVals_i16[11]);
    }
}

FxPrim_c::FxPrim_c()
{
    m_bpPtr = NULL;
    m_fxSysPtr = NULL;
    m_enabled = true;
}

FxPrim_c::~FxPrim_c()
{
    m_bpPtr = NULL;
    m_fxSysPtr = NULL;
}

void FxPrim_c::Enable(bool8 on)
{
    m_enabled = on;
}

bool8 FxPrimBP_c::Load(int32 fileId, int32 version, FxName32_t *textureInfo)
{
    char lineBuff[256];
    char charBuff[128];
    int32 intVar;
    float matTemp[12];

    ReadLine(fileId, lineBuff, 256);
    sscanf(lineBuff, "%s", charBuff);

    ReadLine(fileId, lineBuff, 256);
    sscanf(lineBuff, "%s %s", charBuff, charBuff);

    ReadLine(fileId, lineBuff, 256);
    sscanf(lineBuff, "%s %f %f %f %f %f %f %f %f %f %f %f %f", charBuff, &matTemp[0], &matTemp[1], &matTemp[2],
           &matTemp[3], &matTemp[4], &matTemp[5], &matTemp[6], &matTemp[7], &matTemp[8], &matTemp[9], &matTemp[10],
           &matTemp[11]);

    if (matTemp[0] == 1.0f && matTemp[1] == 0.0f && matTemp[2] == 0.0f && matTemp[3] == 0.0f && matTemp[4] == 1.0f &&
        matTemp[5] == 0.0f && matTemp[6] == 0.0f && matTemp[7] == 0.0f && matTemp[8] == 1.0f && matTemp[9] == 0.0f &&
        matTemp[10] == 0.0f && matTemp[11] == 0.0f)
    {
        m_matVals_i16 = NULL;
    }
    else
    {
        m_matVals_i16 = (int16 *)g_fxMan.m_fxMemPool.GetMem(12 * sizeof(int16), 2);

        for (int32 i = 0; i < 12; i++)
            m_matVals_i16[i] = matTemp[i] * 32767.0f;
    }

    ReadLine(fileId, lineBuff, 256);
    sscanf(lineBuff, "%s %s", charBuff, textureInfo[0].txt);

    if (version > 101)
    {
        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %s", charBuff, textureInfo[1].txt);

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %s", charBuff, textureInfo[2].txt);

        ReadLine(fileId, lineBuff, 256);
        sscanf(lineBuff, "%s %s", charBuff, textureInfo[3].txt);
    }

    ReadLine(fileId, lineBuff, 256);
    sscanf(lineBuff, "%s %d", charBuff, &intVar);
    m_alphaOn = intVar;

    ReadLine(fileId, lineBuff, 256);
    sscanf(lineBuff, "%s %d", charBuff, &intVar);
    m_srcBlendId = intVar;

    ReadLine(fileId, lineBuff, 256);
    sscanf(lineBuff, "%s %d", charBuff, &intVar);
    m_dstBlendId = intVar;

    m_fxInfoMan.Load(fileId, version);

    return true;
}
