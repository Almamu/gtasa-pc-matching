#include "Route.h"
#include "../Core/Pools.h"

void *CPointRoute::operator new(size_t nSize)
{
    return CPools::GetPointRoutePool().New();
}

#ifdef NONMATCHING
// one byte off: the original's lea is [index + flags] (lea eax, [edx + ecx]) and this compiles to [flags + index]. Tried in
// CPool::Delete: bitfield flags, by cast and as the member's type, a bool bitfield, an unsigned index, GetJustIndex, and
// setting the flag directly; the source's order of base and index doesn't change it
void CPointRoute::operator delete(void *pVoid)
{
    CPools::GetPointRoutePool().Delete((CPointRoute *)pVoid);
}
#endif

void *CPatrolRoute::operator new(size_t nSize)
{
    return CPools::GetPatrolRoutePool().New();
}

#ifdef NONMATCHING
// one byte off: the original's lea is [index + flags] (lea eax, [edx + ecx]) and this compiles to [flags + index]. Tried in
// CPool::Delete: bitfield flags, by cast and as the member's type, a bool bitfield, an unsigned index, GetJustIndex, and
// setting the flag directly; the source's order of base and index doesn't change it
void CPatrolRoute::operator delete(void *pVoid)
{
    CPools::GetPatrolRoutePool().Delete((CPatrolRoute *)pVoid);
}
#endif

void *CNodeRoute::operator new(size_t nSize)
{
    return CPools::GetNodeRoutePool().New();
}

#ifdef NONMATCHING
// one byte off: the original's lea is [index + flags] (lea eax, [edx + ecx]) and this compiles to [flags + index]. Tried in
// CPool::Delete: bitfield flags, by cast and as the member's type, a bool bitfield, an unsigned index, GetJustIndex, and
// setting the flag directly; the source's order of base and index doesn't change it
void CNodeRoute::operator delete(void *pVoid)
{
    CPools::GetNodeRoutePool().Delete((CNodeRoute *)pVoid);
}
#endif
