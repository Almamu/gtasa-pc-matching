// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Rect.h"

// 0x2c bytes (CColAccel::addColDef's argument)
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
public:
    static void IncludeModelIndex(int32 index, int32 modelIndex);
    static void RemoveAllCollision();
};
