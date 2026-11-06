// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

#include "../Core/dma.h"
#include "../Templates/Pool.h"

// 0xc bytes here (CPlayerSkin::GetSkinTexture): Android's has its database name and keepCPU after these
typedef struct
{
    RwTexDictionary *pTxd;
    int16 refCount;
    int16 parentId;
    uint32 m_hashKey;
} TxdDef;

class CTxdStore
{
public:
    static CPool<TxdDef, TxdDef> *ms_pTxdPool;
    static RwTexDictionary *GetTxd(int32 index) { return ms_pTxdPool->GetSlot(index)->pTxd; }
    static int32 FindTxdSlot(const char *pName);
    static int32 AddTxdSlot(const char *pName);
    static void RemoveTxdSlot(int32 index);
    static void Create(int32 index);
    static bool LoadTxd(int32 index, const char *pFilename);
    static void SetCurrentTxd(int32 index);
    static void PushCurrentTxd();
    static void PopCurrentTxd();
    static void AddRef(int32 index);
    static void RemoveRef(int32 index);
};
