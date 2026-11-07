// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Rect.h"
#include "../Templates/Pool.h"

typedef struct
{
    CRect bb;
    char name[18];
    int16 firstModel;
    int16 lastModel;
    int16 refCount;
    bool loaded;
    bool required;
    bool inMemoryAlways;
    bool interior;
} ColDef;

class CColStore
{
    static CPool<ColDef, ColDef> *ms_pColPool;
public:
    static void AddRef(int32 index);
    static void RemoveRef(int32 index);
    static void IncludeModelIndex(int32 index, int32 modelIndex);
    static int32 GetFirstModel(int32 index)
    {
        ColDef *pColDef = ms_pColPool->GetSlot(index);
        return pColDef->firstModel;
    }
    static int32 GetLastModel(int32 index)
    {
        ColDef *pColDef = ms_pColPool->GetSlot(index);
        return pColDef->lastModel;
    }
    static void RemoveAllCollision();
};
