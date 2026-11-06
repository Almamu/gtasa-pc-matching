// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"

class CColModel;

class CFileLoader
{
public:
    static char *LoadLine(int32 fid);
    static void LoadCollisionModel(uint8 *pBuffer, CColModel &colModel, const char *pModelName);
    static void LoadCollisionModelVer2(uint8 *pBuffer, uint32 size, CColModel &colModel, const char *pModelName);
    static void LoadCollisionModelVer3(uint8 *pBuffer, uint32 size, CColModel &colModel, const char *pModelName);
};
