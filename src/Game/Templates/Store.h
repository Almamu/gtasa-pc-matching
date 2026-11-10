#pragma once

#include "../Core/dma.h"

template <typename T, int SIZE>
class CStore
{
public:
    CStore() { m_nextItem = 0; }
    T *GetNextItem() { return &m_storeArray[m_nextItem++]; }
    T &operator[](int32 i) { return m_storeArray[i]; }
    T *FirstElement() { return m_storeArray; }
    // FAKEMATCH (#1348): public for CModelInfo::ShutDown, in place of Android's GetItemsUsed and SetItemsUsed
    int32 m_nextItem;
private:
    T m_storeArray[SIZE];
};
