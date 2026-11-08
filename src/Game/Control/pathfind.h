// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"

// The path map's regions: 8 x 8 regions of 750 m over the 6000 m square map (from -3000, -3000), indexed X + Y * 8,
// then 8 slots for interiors' node lists (regions 64-71). Names Android's (ours, not the original's).
#define NUM_PATH_MAP_AREA_X 8
#define NUM_PATH_MAP_AREA_Y 8
#define NUM_PATH_MAP_AREAS (NUM_PATH_MAP_AREA_X * NUM_PATH_MAP_AREA_Y)
#define NUM_PATH_INTERIOR_AREAS 8
#define PATH_MAP_AREA_SIZE 750.0f
#define PATH_MAP_HALF_WIDTH 3000.0f

// DoPathSearch's hash table of open nodes, by distance to the target modulo its size
#define PF_HASH_TABLE_SIZE 512

// The areas SwitchRoadsOffInArea remembers, to switch the nodes of regions loaded later
#define MAX_NUM_NODE_SWITCHES 64

// A node given dynamic links has its adjacent nodes moved to a block of spare slots past its region's list
#define PF_DYNAMIC_LINK_BLOCK_SIZE 12

// The two node graphs a search can use
#define PFGRAPH_CARS 0
#define PFGRAPH_PEDS 1

#define EMPTY_NODE_REGION 0xffff
#define EMPTY_LINK_ADDRESS 0xffff

class CTempPathNode;

struct CNodesSwitchedOnOrOff
{
    float MinX;
    float MaxX;
    float MinY;
    float MaxY;
    float MinZ;
    float MaxZ;
    bool bOff;
    bool bCars;
};

class CNodeAddress
{
    UInt16 Region;
    UInt16 Index;
public:
    CNodeAddress() { SetEmpty(); }
    UInt32 GetRegion() const { return Region; }
    UInt32 GetIndex() const { return Index; }
    void Set(UInt32 ArgRegion, UInt32 ArgIndex)
    {
        Region = ArgRegion;
        Index = ArgIndex;
    }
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
    float OneWayLaneOffset();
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
    CPathNode *pNodes[NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS];
    CCarPathLink *pLinks[NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS];
    CNodeAddress *pAdjacentNodes[NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS];
    UInt8 *pAdjacentNodesDist[NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS];
    UInt8 *pAdjacentNodesFlags[NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS];
    // pAdjacentNodesFlags' bits
    enum
    {
        ANFLAG_CROSSESROAD = 1,
        ANFLAG_TRAFFICLIGHT,
    };
    // PC: 0xda4 and 0xea4, 64 entries each where Android has 72 (Init's loop still clears 72 of each)
    CLinkAddress *pAdjacentLinks[NUM_PATH_MAP_AREAS];
    CTempPathNode *pTNodes[NUM_PATH_MAP_AREAS];
    Int32 NumNodes[NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS];
    Int32 NumNodesCarNodes[NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS];
    Int32 NumNodesPedNodes[NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS];
    Int32 NumCarPathLinks[NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS];
    Int32 NumAdjNodesOnList[NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS];
    enum
    {
        MAX_NUM_DYNAMIC_LINKS = 16,
    };
    Int32 OldAdjNodeIndex[NUM_PATH_MAP_AREAS][MAX_NUM_DYNAMIC_LINKS];
    Int32 NewAdjNodeIndex[NUM_PATH_MAP_AREAS][MAX_NUM_DYNAMIC_LINKS];
    Int32 NodesOnListDuringPathfinding;  // 0x3544
    UInt32 InteriorID[NUM_PATH_INTERIOR_AREAS];
    Int32 NumNodeSwitches;  // 0x3568
    CNodesSwitchedOnOrOff NodeSwitches[MAX_NUM_NODE_SWITCHES];
    bool bActiveRequestForRegions;  // 0x3c6c
    float RequestMinX;
    float RequestMaxX;
    float RequestMinY;
    float RequestMaxY;
    void Init();
    void PreparePathData();
    void RemoveNodeFromList(CPathNode *pNode);
    void AddNodeToList(CPathNode *pNode, Int32 Dist);
    bool These2NodesAreAdjacent(CNodeAddress Node1, CNodeAddress Node2);
    float CalcDistToAnyConnectingLinks(CPathNode *pNode, CVector SearchCoors);
    float FindNodeOrientationForCarPlacementFacingDestination(CNodeAddress CarNode, float DestX, float DestY,
                                                              bool bTowardsDest);
    Int16 FindHashValue(Int32 Dist) { return Dist & (PF_HASH_TABLE_SIZE - 1); }
    void StoreNodeInfoCar(Int16 ObjectNum, Int16 NodeNum, Int8 TypeOfNode, Int8 LinkedTo, Int16 X, Int16 Y, Int16 Z,
                          float Width, Int8 LanesIn, Int8 LanesOut, bool bSwitchedOff, bool bBetweenLevels, UInt8 Speed,
                          bool bRoadBlock, bool bWaterNode, UInt8 Density, UInt8 SpecialFunction);
    void StoreNodeInfoPed(Int16 ObjectNum, Int16 NodeNum, Int8 TypeOfNode, Int8 LinkedTo, Int16 X, Int16 Y, Int16 Z,
                          float Width, bool OnRoad, UInt8 Density, bool bDontWanderHere, UInt8 SpecialFunction);
    void StoreDetachedNodeInfoPed(Int32 NodeNumber, Int8 TypeOfNode, Int32 LinkedTo, float X, float Y, float Z,
                                  float Width, bool OnRoad, bool bSwitchedOff, bool bBetweenLevels, UInt8 Density,
                                  bool bDontWanderHere, UInt8 ArgSpecialFunction, bool bInteriorNode);
    void StoreDetachedNodeInfoCar(Int32 NodeNumber, Int8 TypeOfNode, Int32 LinkedTo, float X, float Y, float Z,
                                  float Width, Int8 LanesIn, Int8 LanesOut, bool bSwitchedOff, bool bBetweenLevels,
                                  UInt8 Speed, bool bRoadBlock, bool bWaterNode, UInt8 Density, bool bUnderBridge,
                                  UInt8 ArgSpecialFunction);
    void RegisterMarker(CVector *pCoors);
    bool ThisNodeWillLeadIntoADeadEnd(CPathNode *pToNode, CPathNode *pFromNode);
    void TidyUpNodeSwitchesAfterMission();
    void SwitchRoadsInAngledArea(float X1, float Y1, float Z1, float X2, float Y2, float Z2, float DistanceFrom1To4,
                                 Bool8 bCarNodes, Bool8 bOnOrOff);
    bool ThisNodeHasToBeSwitchedOff(CPathNode *pNode);
    void UnMarkAllRoadNodesAsDontWander();
    void MarkRoadsBetweenLevelsInArea(float MinX, float MaxX, float MinY, float MaxY, float MinZ, float MaxZ);
    void PedMarkRoadsBetweenLevelsInArea(float MinX, float MaxX, float MinY, float MaxY, float MinZ, float MaxZ);
    void MarkRoadsBetweenLevelsNodeAndNeighbours(Int32 Node);
    bool TestForPedTrafficLight(CNodeAddress Node1, CNodeAddress Node2);
    bool TestCrossesRoad(CNodeAddress Node1, CNodeAddress Node2);
    Int32 FindRegionForCoors(float X, float Y);
    Int32 FindXRegionForCoors(float X);
    Int32 FindYRegionForCoors(float Y);
    float FindXCoorsForRegion(Int32 Region);
    float FindYCoorsForRegion(Int32 Region);
    void FindStartPointOfRegion(Int32 RegionX, Int32 RegionY, float &ResultX, float &ResultY);
    void TakeWidthIntoAccountForCoors(CNodeAddress Node1, CNodeAddress Node2, UInt16 RandomSeed, float *pX, float *pY);
    void MarkRegionsForCoors(CVector Coors, float Range);
    void SetPathsNeededAtPosition(const CVector &posn);
    void ReleaseRequestedNodes();
    void AddDynamicLinkBetween2Nodes_For1Node(CNodeAddress Node, CNodeAddress LinkedToNode);
    void ReInit();
    void RemoveBadStartNode(CVector StartCoors, CNodeAddress *pNodeList, Int16 *pNumNodes);
    void LoadPathFindData(Int32 Region);
    void LoadPathFindData(RwStream *pStream, Int32 Region);
    void UnLoadPathFindData(Int32 Region);
    void LoadSceneForPathNodes(CVector CenterCoors);
    bool IsWaterNodeNearby(CVector Coors, float Range);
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
    CNodeAddress FindNthNodeClosestToCoors(CVector SearchCoors, UInt8 GraphType, float CutoffDist,
                                           bool bIgnoreSwitchedOff, bool bIgnoreBetweenLevels, Int32 N, bool bWaterNode,
                                           bool bIgnoreInteriors, CNodeAddress *pNMinus1th);
    void FindNodePairClosestToCoors(CVector SearchCoors, UInt8 GraphType, CNodeAddress *pNode1, CNodeAddress *pNode2,
                                    float *pOrientation, float MinDistApart, float CutoffDistForNodeSearch,
                                    bool bIgnoreSwitchedOff, bool bIgnoreBetweenLevels, bool bWaterNode);
    CVector FindNodeCoorsForScript(CNodeAddress Node, bool *pSuccess);
};

extern CPathFind ThePaths;
