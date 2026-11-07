// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include <rphanim.h>
#include <rpskin.h>

RpAtomic *GetFirstAtomic(RpClump *pClump);
RpHAnimHierarchy *GetAnimHierarchyFromClump(RpClump *pClump);

inline bool IsClumpSkinned(RpClump *pClump)
{
    RpAtomic *pAtomic = GetFirstAtomic(pClump);
    if (pAtomic)
    {
        RpSkin *pSkin = RpSkinGeometryGetSkin(RpAtomicGetGeometry(pAtomic));
        return pSkin != NULL;
    }
    return false;
}
