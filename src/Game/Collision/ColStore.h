// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Rect.h"
#include "../Templates/Pool.h"

class CQuadTreeNode;
class CRect;
class CVector;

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

#define NUM_COL_SLOTS 255  // the collision file pool's size; Android's name, not the original's (unconfirmed)

class CColStore
{
    static CPool<ColDef, ColDef> *ms_pColPool;
    static CQuadTreeNode *ms_pQuadTree;
    static bool m_onlyBB;
public:
    static void Initialise();
    static void Shutdown();
    // ColStore.h:41 in the original's DWARF, without a body; this file's copy (410300) returns the pool's size
    static int32 GetSize() { return NUM_COL_SLOTS; }
    static int32 AddColSlot(const char *pName);
    static void RemoveColSlot(int32 index);
    // FAKEMATCH (#3382): the bodies of IsValidSlot, GetFirstModel and GetLastModel are in the files that read them, as
    // an inline here touches ms_pColPool before ColStore.cpp's definitions, which puts it last of the file's .bss, after
    // m_onlyBB, where the original has it before (Android has the bodies here)
    static bool IsValidSlot(int32 index);
    static const char *GetColName(int32);
    static int32 FindColSlot(const char *pName);
    static void AddRef(int32 index);
    static void RemoveRef(int32 index);
    static void LoadCol(int32 index, const char *pFilename);
    static bool LoadCol(int32 index, uint8 *pBuffer, int32 size);
    static void RemoveCol(int32 index);
    static void IncludeModelIndex(int32 index, int32 modelIndex);
    static int32 GetFirstModel(int32 index);
    static int32 GetLastModel(int32 index);
    static CRect &GetBoundingBox(int32 index);
    static void SetCollisionRequired(const CVector &posn, int32 areaCode);
    static void LoadCollision(CVector posn, bool bLoadScene);
    static void EnsureCollisionIsInMemory(const CVector &posn);
    static void AddCollisionNeededAtPosn(const CVector &posn);
    static void RequestCollision(const CVector &posn, int32 areaCode);
    static bool HasCollisionLoaded(const CVector &posn, int32 areaCode);
    static void LoadAllBoundingBoxes();
    static void BoundingBoxesPostProcess();
    static void RemoveAllCollision();
    static void LoadAllCollision();
};
