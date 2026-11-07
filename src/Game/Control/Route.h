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
    CPointRoute(const CPointRoute &src) { From(src); }
    // not in Android's header: PC has a scalar deleting destructor for it (63cf70), and each delete tests for NULL first
    ~CPointRoute() {}
    CPointRoute &operator=(const CPointRoute &src)
    {
        From(src);
        return *this;
    }
    // the body is a guess from the code its users left: only the used points are copied
    void From(const CPointRoute &src)
    {
        m_iRouteSize = src.m_iRouteSize;
        for (int i = 0; i < m_iRouteSize; i++)
            m_routePoints[i] = src.m_routePoints[i];
    }
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    bool operator==(const CPointRoute &src) const
    {
        if (m_iRouteSize != src.m_iRouteSize)
            return false;
        for (int i = 0; i < m_iRouteSize; i++)
        {
            if (m_routePoints[i] != src.m_routePoints[i])
                return false;
        }
        return true;
    }
    bool operator!=(const CPointRoute &src) const { return !(*this == src); }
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
    const CVector &Get(const int i) const { return m_routePoints[i]; }
    int GetSize() const { return m_iRouteSize; }
    void Reverse()
    {
        int i0 = 0;
        int i1 = m_iRouteSize - 1;
        while (i0 < i1)
        {
            CVector a = m_routePoints[i0];
            m_routePoints[i0] = m_routePoints[i1];
            m_routePoints[i1] = a;
            i0++;
            i1--;
        }
    }
    void Remove(const int index)
    {
        for (int i = index; i < m_iRouteSize - 1; i++)
            m_routePoints[i] = m_routePoints[i + 1];
        m_iRouteSize--;
    }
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
    CNodeRoute()
        : m_iRouteSize(0)
    {
    }
    // not in Android's header: PC has a scalar deleting destructor for it (6694c0)
    ~CNodeRoute() {}
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    void Clear() { m_iRouteSize = 0; }
    bool Add(const CNodeAddress &routeElement)
    {
        if (m_iRouteSize < 8)
        {
            m_routePoints[m_iRouteSize] = routeElement;
            m_iRouteSize++;
            return true;
        }
        return false;
    }
    const CNodeAddress &Get(const int i) const { return m_routePoints[i]; }
    int GetSize() const { return m_iRouteSize; }
    void SetSize(const int iSize)
    {
        if (iSize <= 8)
            m_iRouteSize = iSize;
    }
    void Reverse()
    {
        int i0 = 0;
        int i1 = m_iRouteSize - 1;
        while (i0 < i1)
        {
            CNodeAddress a = m_routePoints[i0];
            m_routePoints[i0] = m_routePoints[i1];
            m_routePoints[i1] = a;
            i0++;
            i1--;
        }
    }
};
