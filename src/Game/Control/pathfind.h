// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"

#define EMPTY_NODE_REGION 0xffff
#define EMPTY_LINK_ADDRESS 0xffff

class CNodeAddress
{
    UInt16 Region;
    UInt16 Index;
public:
    CNodeAddress() { SetEmpty(); }
    UInt32 GetRegion() const { return Region; }
    UInt32 GetIndex() const { return Index; }
    void SetEmpty() { Region = EMPTY_NODE_REGION; }
    bool IsEmpty() const { return Region == EMPTY_NODE_REGION; }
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

class CPathNode
{
public:
    // SpecialFunction's values
    enum
    {
        SPECIAL_NONE,
        SPECIAL_PARKING_PARALLEL,
        SPECIAL_PARKING_PERPENDICULAR,
        SPECIAL_VALET,
        SPECIAL_NIGHTCLUB,
        SPECIAL_DELIVERIES,
        SPECIAL_VALET_UNLOAD,
        SPECIAL_NIGHTCLUB_UNLOAD,
        SPECIAL_DRIVE_THROUGH,
        SPECIAL_DRIVE_THROUGH_WINDOW,
        SPECIAL_DELIVERIES_UNLOAD
    };

private:
    CPathNode *pNext;
    CPathNode *pPrevious;
public:
    Int16 CoorsX;
    Int16 CoorsY;
    Int16 CoorsZ;
    Int16 DistanceToTarget;
    Int16 IndexAdjacentNodes;
    CNodeAddress Address;
    UInt8 Width;
    UInt8 Group;
    UInt8 NumberAdjNodes : 4;
    UInt8 OnDeadEnd : 1;
    UInt8 SwitchedOff : 1;
    UInt8 RoadBlock : 1;
    UInt8 WaterNode : 1;
    UInt8 SwitchedOffOriginal : 1;
    UInt8 AlreadyFound : 1;
    UInt8 DontWanderHere : 1;
    UInt8 InteriorNode : 1;
    UInt8 Speed : 2;
    UInt8 Dummy : 2;
    UInt8 Density : 4;
    UInt8 SpecialFunction : 4;
    CPathNode *GetPrevious() { return pPrevious; }
    CPathNode *GetNext() { return pNext; }
    void SetPrevious(CPathNode *pPtr) { pPrevious = pPtr; }
    void SetNext(CPathNode *pPtr) { pNext = pPtr; }
    CVector GetCoors() { return CVector(CoorsX / 8.0f, CoorsY / 8.0f, CoorsZ / 8.0f); }
};

class CPathFind
{
public:
    void SetLinksBridgeLights(float MinX, float MaxX, float MinY, float MaxY, bool Value);
    void AllocatePathFindInfoMem();
    UInt8 ColourGroups[2];
    CPathNode *apHashTable[512];
    CPathNode *pNodes[72];
    CCarPathLink *pLinks[72];
    void LoadPathFindData(Int32 Region);
    void LoadPathFindData(RwStream *pStream, Int32 Region);
    void UnLoadPathFindData(Int32 Region);
    void LoadSceneForPathNodes(CVector CenterCoors);
    bool IsWaterNodeNearby(CVector Coors, float Range);
    void ReInit();
    void Shutdown();
    void UpdateStreaming(bool bForce);
    void StartNewInterior(UInt32 ID);
    CNodeAddress AddNodeToNewInterior(float X, float Y, float Z, bool bDontWander, Int8 ConnectsTo1, Int8 ConnectsTo2,
                                      Int8 ConnectsTo3, Int8 ConnectsTo4, Int8 ConnectsTo5, Int8 ConnectsTo6);
    void AddInteriorLink(Int32 Node1, Int32 Node2);
    void AddInteriorLinkToExternalNode(Int32 Node, CNodeAddress ExternalNode);
    void RemoveInteriorLinks(Int32 Node);
    CNodeAddress FindNearestExteriorNodeToInteriorNode(Int32 Node);
    void CompleteNewInterior(CNodeAddress *pNearestExteriorNode);
    void RemoveInterior(UInt32 ID);
    bool AreNodesLoadedForArea(float MinX, float MaxX, float MinY, float MaxY);
    bool IsRegionLoaded(CNodeAddress Node) { return pNodes[Node.GetRegion()] != NULL; }
    bool IsRegionLoaded(CLinkAddress Link) { return pNodes[Link.GetRegion()] != NULL; }
    CPathNode *FindNodePointer(CNodeAddress Node) { return &pNodes[Node.GetRegion()][Node.GetIndex()]; }
    CCarPathLink *FindLinkPointer(CLinkAddress Link) { return &pLinks[Link.GetRegion()][Link.GetIndex()]; }
    bool Save();
    bool Load();
};

extern CPathFind ThePaths;
