// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "../Core/dma.h"

#include "../Maths/Vector.h"

struct CInteriorAttr
{
    uint8 m_type;
    int8 m_group;
    uint8 m_width;
    uint8 m_depth;
    uint8 m_height;
    int8 m_door;
    int8 m_lDoorStart;
    int8 m_lDoorEnd;
    int8 m_rDoorStart;
    int8 m_rDoorEnd;
    int8 m_tDoorStart;
    int8 m_tDoorEnd;
    int8 m_lWindowStart;
    int8 m_lWindowEnd;
    int8 m_rWindowStart;
    int8 m_rWindowEnd;
    int8 m_tWindowStart;
    int8 m_tWindowEnd;
    int8 m_noGoLeft[3];
    int8 m_noGoBottom[3];
    int8 m_noGoWidth[3];
    int8 m_noGoDepth[3];
    uint8 m_seed;
    uint8 m_status;
    float m_rot;
};

enum
{
    ET_INTERIOR = 5,
};

class C2dEffect
{
public:
    CVector m_posn;
    uint8 m_type;
    uint8 _pad0d[3];
    union
    {
        CInteriorAttr i;
        uint8 _pad[0x30];  // the other kinds of effect, not declared yet
    } attr;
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
