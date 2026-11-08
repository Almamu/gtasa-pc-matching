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
private:
    int32 m_nextItem;
    T m_storeArray[SIZE];
};
