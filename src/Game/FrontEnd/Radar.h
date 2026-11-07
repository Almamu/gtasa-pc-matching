// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

enum eBlipType
{
    BLIPTYPE_UNUSED,
    BLIPTYPE_CAR,
    BLIPTYPE_CHAR,
    BLIPTYPE_OBJECT,
};

class CRadar
{
public:
    static void ClearBlipForEntity(eBlipType BlipType, Int32 EntityHandle);
    static void RemoveRadarSections();
};
