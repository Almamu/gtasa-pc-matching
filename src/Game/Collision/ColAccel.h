// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Buildings/IplStore.h"
#include "ColModel.h"
#include "ColStore.h"
#include "../Core/dma.h"
#include "../Maths/Rect.h"

class CEntity;

// 0x30 bytes (CColAccel::addCacheCol's stride)
struct CColAccelItem
{
    CBoundingBox m_bounds;  // 0x0
    int32 m_iModelIndex;  // 0x28
    uint16 m_level : 8;  // 0x2c
    uint16 m_hasCollisionVols : 8;  // 0x2d
};

// 0x14 bytes
struct CIplAccelItem
{
    int32 m_iIndex;  // 0x0
    int32 m_iLodIndex;  // 0x4
    int32 m_iModelIndex;  // 0x8
    int32 m_iLodModelIndex;  // 0xc
    int32 m_iActions;  // 0x10
};

// 0x18 bytes
struct CColDefAccelItem
{
    CRect bb;  // 0x0
    int16 firstModel;  // 0x10
    int16 lastModel;  // 0x12
    bool inMemoryAlways;  // 0x14
    bool interior;  // 0x15
};

// CIplAccelItem::m_iActions: names Android's decompilation's, not the original's (unconfirmed)
#define IPLACTION_UNDERWATER 1
#define IPLACTION_SHARE_LOD_COL 2
#define IPLACTION_LOD_DISTANCE 4
#define IPLACTION_IS_LOD 8

// the cache's fixed-size arrays; names Android's decompilation's, not the original's (unconfirmed)
#define MAX_IPL_SECTIONS 64
#define NUM_IPL_DEFS 256
#define MAX_COL_DEFS 256

class CColAccel
{
public:
    enum CacheState
    {
        STATE_NONE,
        STATE_SAVING,
        STATE_LOADING,
    };
protected:
    static CColAccel::CacheState m_iCacheState;
    static char *mp_cCacheName;
    static CColAccelItem *mp_caccColItems;
    static int32 m_iNumColItems;
    static int32 m_iCachingColSize;
    static CIplAccelItem *mp_caccIPLItems;
    static int32 m_iNumIPLItems;
    static int32 m_iCachingIPLSize;
    static int32 *m_iSectionSize;
    static int32 m_iNumSections;
    static IplDef *m_iplDefs;
    static CColDefAccelItem *m_colBounds;
    static int32 m_iNumColBounds;
public:
    static bool isCacheLoading();
    static void startCache();
    static void endCache();
    static void cacheLoadCol();
    static void addCacheCol(int32 iModelIndex, const CColModel &r_colModel);
    static void cacheIPLSection(CEntity **ppListIn, int32 iListSize);
    static void addIPLEntity(CEntity **ppListIn, int32 iListSize, int32 iEntityIndex);
    static void setIplDef(int32 index, IplDef rect);
    static IplDef getIplDef(int32 index);
    static void addColDef(ColDef colDef);
    static void getColDef(ColDef &colDef);
};
