#pragma once

#include <stddef.h>
#include "../Core/dma.h"

template <typename T, typename S>
class CPool
{
public:
    typedef T ReturnType;
    typedef uint8 StorageType[sizeof(S)];
protected:
    StorageType *m_aStorage;
    uint8 *m_aFlags;
    int32 m_nSize;
    int32 m_nFreeIndex;
    bool m_bOwnsArrays;
    bool m_bDealWithNoMemory;
public:
    CPool(const char *pName)
    {
        m_aStorage = NULL;
        m_aFlags = NULL;
        m_nSize = 0;
        m_nFreeIndex = 0;
    }
    CPool(int32 nSize, const char *pName)
    {
        m_aStorage = new StorageType[nSize];
        m_aFlags = new uint8[nSize];
        m_bOwnsArrays = true;
        m_nSize = nSize;
        m_nFreeIndex = -1;
        for (int32 i = 0; i < nSize; i++)
        {
            SetIsFree(i, true);
            SetReference(i, 0);
        }
    }
    CPool(int32, ReturnType *, uint8 *, const char *);
    ~CPool() { Flush(); }
    void SavePool();
    void LoadPool();
    static int32 GetStorageSize() { return sizeof(S); }
    int32 GetSize() { return m_nSize; }
    int32 GetFreeIndex();
    int32 GetNoOfUsedSpaces()
    {
        int32 nNoOfUsedSpaces = 0;
        for (int32 i = 0; i < m_nSize; i++)
        {
            if (!GetIsFree(i))
                nNoOfUsedSpaces++;
        }
        return nNoOfUsedSpaces;
    }
    // the DWARF records GetNoOfUsedSpaces inlined in it (CEscalator::Update)
    int32 GetNoOfFreeSpaces() { return m_nSize - GetNoOfUsedSpaces(); }
    void Init(int32 nSize, ReturnType *pPool, uint8 *pFlags)
    {
        m_aStorage = (StorageType *)pPool;
        m_aFlags = pFlags;
        m_bOwnsArrays = false;
        m_nSize = nSize;
        m_nFreeIndex = -1;
        for (int32 i = 0; i < nSize; i++)
        {
            SetIsFree(i, true);
            SetReference(i, 0);
        }
    }
    void Flush()
    {
        if (m_nSize > 0)
        {
            if (m_bOwnsArrays)
            {
                delete[] m_aStorage;
                delete[] m_aFlags;
            }
            m_aStorage = NULL;
            m_aFlags = NULL;
            m_nSize = 0;
            m_nFreeIndex = 0;
        }
    }
    void Empty()
    {
        for (Int32 C = 0; C < m_nSize; C++)
        {
            SetIsFree(C, true);
            SetReference(C, 0);
        }
    }
    T *New()
    {
        bool wrap = false;
        do
        {
            if (++m_nFreeIndex == m_nSize)
            {
                m_nFreeIndex = 0;
                if (wrap)
                    return NULL;
                wrap = true;
            }
        } while (!GetIsFree(m_nFreeIndex));
        SetIsFree(m_nFreeIndex, false);
        SetReference(m_nFreeIndex, GetReference(m_nFreeIndex) + 1);
        return (T *)&m_aStorage[m_nFreeIndex];
    }
    T *New(int32 index)
    {
        StorageType *pT = &m_aStorage[index >> 8];
        SetNotFreeAt(index);
        return (T *)pT;
    }
    void Delete(T *pT)
    {
        int32 index = (StorageType *)pT - m_aStorage;
        SetIsFree(index, true);
        if (index < m_nFreeIndex)
            m_nFreeIndex = index;
    }
    // No test of the index for being negative, which Android's has: CPools::GetVehicle and CCarGenerator::Process go
    // straight to the flags
    T *GetAt(int32 index)
    {
        if (m_aFlags[index >> 8] == (index & 0xff))
            return (T *)&m_aStorage[index >> 8];
        return NULL;
    }
    // the DWARF's SetNotFreeAt has no slot local, and a FreeIndexSet that nothing reads (always false)
    void SetNotFreeAt(int32 index)
    {
        SetIsFree(index >> 8, false);
        SetReference(index >> 8, index & 0x7f);

        bool FreeIndexSet = false;
        for (m_nFreeIndex = 0; !GetIsFree(m_nFreeIndex); m_nFreeIndex++)
            ;
    }
    // `+` where Android has `|`: every inlined copy of the vehicle pool's adds (`add eax, edx`), and CPools::GetVehicleRef
    // matches with it. The out-of-line copy (424160) and CRemote's have the flags' address as [index + flags], which
    // nothing here gives yet
    int32 GetIndex(T *pT)
    {
        int32 index = (StorageType *)pT - m_aStorage;
        return (index << 8) + m_aFlags[index];
    }
    int32 GetJustIndex(T *pT)
    {
        int32 index = (StorageType *)pT - m_aStorage;
        return index;
    }
    int32 GetJustIndex_NoFreeAssert(T *pT)
    {
        int32 index = (StorageType *)pT - m_aStorage;
        return index;
    }
    void SetFlagsValue(Int32, UInt8);
    void StoreInMem(UInt8 **, UInt8 **);
    void CopyBackFromMem(UInt8 **, UInt8 **);
    void RemoveTempMem(UInt8 **, UInt8 **);
    // The original's GetSlot is an if/return (libGTASA's rows Pool.h:349 col 5 and 352, no inlined call in it), which
    // CPedAttractorManager::RestoreStuffFromMem needs; the ternary's NULL was jump-threaded. The original defines it
    // after the class (DWARF line 347), as it does New, Delete, GetAt, GetIndex and eleven more, but moving it there
    // adds two symbols to every unit from Pool.h on (il-dump), which flips the count-fragile 55a780, 5bd830 and 5f8180
    // (docs/symptoms/2026-11-15-0029-*)
    T *GetSlot(int32 index)
    {
        if (m_aFlags[index] & 0x80)
            return NULL;
        return (T *)&m_aStorage[index];
    }
    // the original has mov al, [flags + index]; shr al, 7 in every pool
    bool GetIsFree(int32 index) { return m_aFlags[index] >> 7; }
    int32 GetReference(int32 index) { return m_aFlags[index] & 0x7f; }
    UInt8 GetFlags(int32);
    bool IsValidPtr(T *pPtr)
    {
        int32 index = (StorageType *)pPtr - m_aStorage;
        if (index < 0 || index >= m_nSize)
            return false;
        // an if, where Android returns !GetIsFree(index): CPool<CBuilding>'s copy (404050) is shr al, 7; not al; and al, 1,
        // which only this gives (the ! folds into (~flags) >> 7), and IsBuildingPointerValid's test is then a js on the flags
        if (GetIsFree(index))
            return false;
        return true;
    }
    void SetCanDealWithNoMemory(bool b) { m_bDealWithNoMemory = b; }
protected:
    void SetIsFree(int32 index, bool bIsFree)
    {
        if (bIsFree)
            m_aFlags[index] |= 0x80;
        else
            m_aFlags[index] &= ~0x80;
    }
    void SetReference(int32 index, int32 nReference)
    {
        m_aFlags[index] = (m_aFlags[index] & 0x80) | (nReference & 0x7f);
    }
};
