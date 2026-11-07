// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

// Android's ids are u_native; here they're ints, as CFileMgr's are
int32 OpenFile(const char *pFilename, const char *pReadString);
bool8 ReadLine(int32 id, char *pLine, int32 maxLen);
int32 CloseFile(int32 id);

class FxPrtMult_c
{
public:
    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
    float m_size;
    float m_rot;
    float m_life;
    FxPrtMult_c();
    FxPrtMult_c(float red, float green, float blue, float alpha, float size, float rot, float life);
    void SetUp(float red, float green, float blue, float alpha, float size, float rot, float life);
};
