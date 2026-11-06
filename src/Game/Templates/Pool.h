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
    int32 GetSize() { return m_nSize; }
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
    void Delete(T *pT)
    {
        int32 index = (StorageType *)pT - m_aStorage;
        SetIsFree(index, true);
        if (index < m_nFreeIndex)
            m_nFreeIndex = index;
    }
    bool GetIsFree(int32 index) { return (m_aFlags[index] & 0x80) != 0; }
    int32 GetReference(int32 index) { return m_aFlags[index] & 0x7f; }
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
