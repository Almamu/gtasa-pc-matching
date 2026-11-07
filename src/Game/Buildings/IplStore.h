// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Rect.h"
#include "../Templates/Pool.h"

class CEntity;

// 0x34 bytes: ignore at 0x2f (CDummyObject::UpdateFromObject)
typedef struct
{
    CRect bb;
    char name[18];
    int16 firstBuilding;
    int16 lastBuilding;
    int16 firstDummy;
    int16 lastDummy;
    int16 staticIplIndex;
    bool interior;
    bool loaded;
    bool required;
    bool ignore;
    bool ignoreWhenDeleted;
    bool largeIpl;
} IplDef;

class CIplStore
{
public:
    static CPool<IplDef, IplDef> *ms_pPool;
    static bool IsIgnored(int32 index)
    {
        IplDef *pIplDef = ms_pPool->GetSlot(index);
        return pIplDef->ignore;
    }
    static void IncludeEntity(int32 index, CEntity *pEntity);
    static bool Save();
    static bool Load();
};
