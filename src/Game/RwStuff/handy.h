// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include <rphanim.h>

#include "../Core/dma.h"

RpHAnimHierarchy *GetAnimHierarchyFromSkinClump(RpClump *pClump);
RpAtomic *GetFirstAtomic(RpClump *pClump);
RwTexture *GetFirstTexture(RwTexDictionary *pTxd);
RwTexture *RwTexDictionaryFindHashNamedTexture(RwTexDictionary *pTxd, uint32 hashKey);
