// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "../Core/dma.h"

class C2dEffect
{
    char m_pad[0x40];
};

extern RwInt32 g2dEffectPluginOffset;

inline uint32 RpGeometryGetNum2dEffects(RpGeometry *pGeom)
{
    if (*RWPLUGINOFFSET(uint32 *, pGeom, g2dEffectPluginOffset))
        return **RWPLUGINOFFSET(uint32 *, pGeom, g2dEffectPluginOffset);
    return 0;
}

inline C2dEffect *RpGeometryGet2dEffect(RpGeometry *pGeom, uint32 index)
{
    uint8 *pData = *RWPLUGINOFFSET(uint8 *, pGeom, g2dEffectPluginOffset);
    return &((C2dEffect *)(pData + 4))[index];
}
