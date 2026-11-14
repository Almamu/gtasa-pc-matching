#include "Route.h"
#include "../Core/Pools.h"
#include "autopilot.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (849620-8496c0, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"
#include "curves.h"
#include "../Maths/Maths.h"

void *CPointRoute::operator new(size_t nSize)
{
    return CPools::GetPointRoutePool().New();
}

// Equivalent: one byte off: the original's lea is [index + flags] (lea eax, [edx + ecx]) and this compiles to [flags + index]. Tried in
// CPool::Delete: bitfield flags, by cast and as the member's type, a bool bitfield, an unsigned index, GetJustIndex, and
// setting the flag directly; the source's order of base and index doesn't change it
void CPointRoute::operator delete(void *pVoid)
{
    CPools::GetPointRoutePool().Delete((CPointRoute *)pVoid);
}

void *CPatrolRoute::operator new(size_t nSize)
{
    return CPools::GetPatrolRoutePool().New();
}

// Equivalent: one byte off: the original's lea is [index + flags] (lea eax, [edx + ecx]) and this compiles to [flags + index]. Tried in
// CPool::Delete: bitfield flags, by cast and as the member's type, a bool bitfield, an unsigned index, GetJustIndex, and
// setting the flag directly; the source's order of base and index doesn't change it
void CPatrolRoute::operator delete(void *pVoid)
{
    CPools::GetPatrolRoutePool().Delete((CPatrolRoute *)pVoid);
}

void *CNodeRoute::operator new(size_t nSize)
{
    return CPools::GetNodeRoutePool().New();
}

// Equivalent: one byte off: the original's lea is [index + flags] (lea eax, [edx + ecx]) and this compiles to [flags + index]. Tried in
// CPool::Delete: bitfield flags, by cast and as the member's type, a bool bitfield, an unsigned index, GetJustIndex, and
// setting the flag directly; the source's order of base and index doesn't change it
void CNodeRoute::operator delete(void *pVoid)
{
    CPools::GetNodeRoutePool().Delete((CNodeRoute *)pVoid);
}

// CAutoPilot, Android's autopilot.cpp: this binary has its two functions here, after the routes' operator delete and
// the inline copies that follow it

#define LANEWIDTH 5.4f

// As in the original, FindLinkPointer is called again for each OneWayLaneOffset. Unlike Android, each DirXb * 0.01f
// goes through pathfind.h's link-direction macro, whose brackets cl needs (without them it multiplies by the Int8
// before the 0.01f): libGTASA's rows put the whole product at the macro's one column
void CAutoPilot::ModifySpeed(float NewSpeed)
{
    float Interp;
    float OldDirX, OldDirY, NewDirX, NewDirY;

    NewSpeed = CMaths::Max(NewSpeed, 0.01f);

    Interp = (float)(CTimer::GetTimeInMilliseconds() - TimeToLeaveLink) / (float)TimeToGetToNextLink;

    ActualSpeed = NewSpeed;

    if (!ThePaths.IsRegionLoaded(OldLink))
        return;
    if (!ThePaths.IsRegionLoaded(NewLink))
        return;

    CCarPathLink *pOldLink = ThePaths.FindLinkPointer(OldLink);
    CCarPathLink *pNewLink = ThePaths.FindLinkPointer(NewLink);

    OldDirX = UNK_MACRO_422760(pOldLink->DirXb) * InvertDirOldLink;
    OldDirY = UNK_MACRO_422760(pOldLink->DirYb) * InvertDirOldLink;
    NewDirX = UNK_MACRO_422760(pNewLink->DirXb) * InvertDirNewLink;
    NewDirY = UNK_MACRO_422760(pNewLink->DirYb) * InvertDirNewLink;

    float OldLaneOffset = (OldLane + ThePaths.FindLinkPointer(OldLink)->OneWayLaneOffset()) * LANEWIDTH;
    float NewLaneOffset = (NewLane + ThePaths.FindLinkPointer(NewLink)->OneWayLaneOffset()) * LANEWIDTH;

    TimeToGetToNextLink = (1000.0f / ActualSpeed) *
                          CCurves::CalcSpeedScaleFactor(
                              CVector(pOldLink->GetCoorsX() + OldLaneOffset * OldDirY,
                                      pOldLink->GetCoorsY() - OldLaneOffset * OldDirX, 0.0f),
                              CVector(pNewLink->GetCoorsX() + NewLaneOffset * NewDirY,
                                      pNewLink->GetCoorsY() - NewLaneOffset * NewDirX, 0.0f),
                              UNK_MACRO_422760(pOldLink->DirXb) * InvertDirOldLink,
                              UNK_MACRO_422760(pOldLink->DirYb) * InvertDirOldLink,
                              UNK_MACRO_422760(pNewLink->DirXb) * InvertDirNewLink,
                              UNK_MACRO_422760(pNewLink->DirYb) * InvertDirNewLink);

    TimeToLeaveLink = CTimer::GetTimeInMilliseconds() - Interp * TimeToGetToNextLink;
}

void CAutoPilot::RemoveOnePathNode()
{
    Int16 C;

    NumPathNodes--;
    for (C = 0; C < NumPathNodes; C++)
        aPathNodeList[C] = aPathNodeList[C + 1];
}
