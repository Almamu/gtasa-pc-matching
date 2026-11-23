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

// the texture dictionary slots (RESOURCE_ID_COL - RESOURCE_ID_TXD); Android's name, which its text marks as its own
// and not confirmed
#define TXDSTORE_SIZE 5000

class CTxdStore
{
public:
    static CPool<TxdDef, TxdDef> *ms_pTxdPool;
    static RwTexDictionary *ms_pStoredTxd;
    static int32 ms_lastSlotFound;
    // Android's TxdStore.h:33-34 and the DWARF's: libGTASA's texture database names, not PC's
    static char ms_curName[64];
    static char ms_storedName[64];

    static void Initialise();
    static void Shutdown();
    static void GameShutdown();
    static bool PluginAttach();
    static int32 AddTxdSlot(const char *pName);
    static void RemoveTxdSlot(int32 index);
    // libGTASA's DWARF declares this (TxdStore.h:45); no libGTASA unit defines it: the precompiled header's payment
    // (carai)
    static int32 GetSize();
    static bool IsValidSlot(int32 index) { return ms_pTxdPool->GetSlot(index) != NULL; }
    static RwTexDictionary *GetTxd(int32 index) { return ms_pTxdPool->GetSlot(index)->pTxd; }
    // libGTASA's DWARF declares this (TxdStore.h:52); no libGTASA unit defines it: a payment (#2103)
    static UInt32 GetTxdHashKey(int32);
    static void SetParentTxdSlot(int32 index, int32 parent) { ms_pTxdPool->GetSlot(index)->parentId = parent; }
    static int32 GetParentTxdSlot(int32 index) { return ms_pTxdPool->GetSlot(index)->parentId; }
    // libGTASA's DWARF declares this (TxdStore.h:58); no libGTASA unit defines it: a payment (#2103)
    static const char *GetTxdName(int32);
    static int32 FindTxdSlot(const char *pName);
    static int32 FindTxdSlotFromHashKey(const int32 hashKey);
    static void Create(int32 index);
    static bool LoadTxd(int32 index, const char *pFilename);
    static bool LoadTxd(int32 index, RwStream *pStream);
    static bool StartLoadTxd(int32 index, RwStream *pStream);
    static bool FinishLoadTxd(int32 index, RwStream *pStream);
    static void RemoveTxd(int32 index);
    static void SetCurrentTxd(int32 index);
    static void PushCurrentTxd();
    static void PopCurrentTxd();
    static void AddRef(int32 index);
    static void RemoveRef(int32 index);
    static void RemoveRefWithoutDelete(int32 index);
    static int32 GetNumRefs(int32 index);
    static int32 GetSpecialTxdSlot(int32 index);
    static RwTexture *TxdStoreFindCB(const char *pTexname);

private:
    static void SetTxdParent(RwTexDictionary *pTxd, RwTexDictionary *pParent);
    static RwTexDictionary *GetTxdParent(RwTexDictionary *pTxd);
    static void SetupTxdParent(int32 index);
};
