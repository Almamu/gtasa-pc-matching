// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "pathfind.h"
#include "../Maths/Vector.h"
#include "../Task/TaskAnims.h"

class CPointRoute
{
    int m_iRouteSize;
    CVector m_routePoints[8];
public:
    CPointRoute()
        : m_iRouteSize(0)
    {
    }
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    void Clear() { m_iRouteSize = 0; }
    bool Add(const CVector &routeElement)
    {
        if (m_iRouteSize < 8)
        {
            m_routePoints[m_iRouteSize] = routeElement;
            m_iRouteSize++;
            return true;
        }
        return false;
    }
    void Remove(const int index)
    {
        for (int i = index; i < m_iRouteSize - 1; i++)
            m_routePoints[i] = m_routePoints[i + 1];
        m_iRouteSize--;
    }
    const CVector &Get(const int index) const { return m_routePoints[index]; }
    int GetSize() const { return m_iRouteSize; }
};

class CPatrolRoute
{
    int m_iRouteSize;
    CAnimNameDescriptor m_anims[8];
    CVector m_routePoints[8];
public:
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
};

class CNodeRoute
{
    int m_iRouteSize;
    CNodeAddress m_routePoints[8];
public:
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
};
