// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"

#define EMPTY_LINK_ADDRESS 0xffff

class CNodeAddress
{
    UInt16 Region;
    UInt16 Index;
public:
    bool operator==(const CNodeAddress &Other) const { return Region == Other.Region && Index == Other.Index; }
    bool operator!=(const CNodeAddress &Other) const { return Region != Other.Region || Index != Other.Index; }
};

class CLinkAddress
{
    UInt16 Address;
public:
    UInt32 GetRegion() const { return Address >> 10; }
    UInt32 GetIndex() const { return Address & 0x3ff; }
    bool IsEmpty() const { return Address == EMPTY_LINK_ADDRESS; }
};

class CCarPathLink
{
public:
    Int16 CoorsX;
    Int16 CoorsY;
    CNodeAddress Node1;
    Int8 DirXb;
    Int8 DirYb;
    UInt8 Width;
    UInt8 LanesTo : 3;
    UInt8 LanesFro : 3;
    UInt8 TrafficLightsNode1HasMoreNeighbours : 1;
    UInt8 Dummy1 : 1;
    UInt8 TrafficLightsCycle : 2;
    UInt8 BridgeLights : 1;
    float GetCoorsX() { return CoorsX / 8.0f; }
    float GetCoorsY() { return CoorsY / 8.0f; }
};

class CPathNode;

class CPathFind
{
public:
    UInt8 ColourGroups[2];
    CPathNode *apHashTable[512];
    CPathNode *pNodes[72];
    CCarPathLink *pLinks[72];
    void ReInit();
    void Shutdown();
    void UpdateStreaming(bool bForce);
    bool IsRegionLoaded(CLinkAddress Link) { return pNodes[Link.GetRegion()] != NULL; }
    CCarPathLink *FindLinkPointer(CLinkAddress Link) { return &pLinks[Link.GetRegion()][Link.GetIndex()]; }
    bool Save();
    bool Load();
};

extern CPathFind ThePaths;
