#pragma once

#include "../Core/dma.h"

template <typename T, int SIZE>
class CStore
{
public:
    T &operator[](int32 i) { return m_storeArray[i]; }
    T *FirstElement() { return m_storeArray; }
private:
    int32 m_nextItem;
    T m_storeArray[SIZE];
};
