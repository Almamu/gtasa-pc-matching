#include "pathfind.h"
#include "../Renderer/Streaming.h"
#include "../RwStuff/MemoryMgr.h"
#include "../Vehicles/Automobile.h"
#include <string.h>

CPathFind ThePaths;

Int32 NumTempExternalNodes;

void CPathFind::Init()
{
    NumTempExternalNodes = 0;
    NumNodeSwitches = 0;
    bActiveRequestForRegions = false;

    for (Int32 C = 0; C < NUM_PATH_MAP_AREAS + NUM_PATH_INTERIOR_AREAS; C++)
    {
        pNodes[C] = NULL;
        pLinks[C] = NULL;
        pAdjacentNodes[C] = NULL;
        pAdjacentNodesDist[C] = NULL;
        pAdjacentNodesFlags[C] = NULL;
        pAdjacentLinks[C] = NULL;
        pTNodes[C] = NULL;
    }

    for (Int32 C = 0; C < NUM_PATH_INTERIOR_AREAS; C++)
        InteriorID[C] = 0xffffffff;
}

void CPathFind::PreparePathData()
{
}

void CPathFind::UnLoadPathFindData(Int32 Region)
{
    if (pNodes[Region])
        CMemoryMgr::Free(pNodes[Region]);
    if (pLinks[Region])
        CMemoryMgr::Free(pLinks[Region]);
    if (pAdjacentNodes[Region])
        CMemoryMgr::Free(pAdjacentNodes[Region]);
    if (pAdjacentLinks[Region])
        CMemoryMgr::Free(pAdjacentLinks[Region]);
    if (pAdjacentNodesDist[Region])
        CMemoryMgr::Free(pAdjacentNodesDist[Region]);
    if (pAdjacentNodesFlags[Region])
        CMemoryMgr::Free(pAdjacentNodesFlags[Region]);

    pNodes[Region] = NULL;
    pLinks[Region] = NULL;
    pAdjacentNodes[Region] = NULL;
    pAdjacentLinks[Region] = NULL;
    pAdjacentNodesDist[Region] = NULL;
    pAdjacentNodesFlags[Region] = NULL;
}

void CPathFind::RemoveNodeFromList(CPathNode *pNode)
{
    pNode->GetPrevious()->SetNext(pNode->GetNext());
    if (pNode->GetNext())
        pNode->GetNext()->SetPrevious(pNode->GetPrevious());

    NodesOnListDuringPathfinding--;
}

void CPathFind::AddNodeToList(CPathNode *pNode, Int32 Dist)
{
    Int16 HashEntry = FindHashValue(Dist);

    pNode->SetNext(apHashTable[HashEntry]);
    pNode->SetPrevious((CPathNode *)&apHashTable[HashEntry]);

    if (apHashTable[HashEntry])
        apHashTable[HashEntry]->SetPrevious(pNode);

    apHashTable[HashEntry] = pNode;

    pNode->DistanceToTarget = Dist;

    NodesOnListDuringPathfinding++;
}

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): its loop padding is a 3-byte `lea esp, [esp]` where cl gives 4 bytes, so the rest sits a byte
// early, with a stray `87` after the `ret`. Otherwise the same.
bool CPathFind::These2NodesAreAdjacent(CNodeAddress Node1, CNodeAddress Node2)
{
    CPathNode *pNode = ThePaths.FindNodePointer(Node1);

    for (Int32 Neighbour = 0; Neighbour < pNode->NumberAdjNodes; Neighbour++)
    {
        if (ThePaths.pAdjacentNodes[Node1.GetRegion()][pNode->IndexAdjacentNodes + Neighbour] == Node2)
        {
            return true;
        }
    }
    return false;
}
#endif

float CPathFind::FindNodeOrientationForCarPlacementFacingDestination(CNodeAddress CarNode, float DestX, float DestY,
                                                                     bool bTowardsDest)
{
    return 0.0f;
}

void CPathFind::AllocatePathFindInfoMem()
{
}

void CPathFind::StoreNodeInfoCar(Int16 ObjectNum, Int16 NodeNum, Int8 TypeOfNode, Int8 LinkedTo, Int16 X, Int16 Y,
                                 Int16 Z, float Width, Int8 LanesIn, Int8 LanesOut, bool bSwitchedOff,
                                 bool bBetweenLevels, UInt8 Speed, bool bRoadBlock, bool bWaterNode, UInt8 Density,
                                 UInt8 SpecialFunction)
{
}

void CPathFind::StoreNodeInfoPed(Int16 ObjectNum, Int16 NodeNum, Int8 TypeOfNode, Int8 LinkedTo, Int16 X, Int16 Y,
                                 Int16 Z, float Width, bool OnRoad, UInt8 Density, bool bDontWanderHere,
                                 UInt8 SpecialFunction)
{
}

void CPathFind::StoreDetachedNodeInfoPed(Int32 NodeNumber, Int8 TypeOfNode, Int32 LinkedTo, float X, float Y, float Z,
                                         float Width, bool OnRoad, bool bSwitchedOff, bool bBetweenLevels,
                                         UInt8 Density, bool bDontWanderHere, UInt8 ArgSpecialFunction,
                                         bool bInteriorNode)
{
}

void CPathFind::StoreDetachedNodeInfoCar(Int32 NodeNumber, Int8 TypeOfNode, Int32 LinkedTo, float X, float Y, float Z,
                                         float Width, Int8 LanesIn, Int8 LanesOut, bool bSwitchedOff,
                                         bool bBetweenLevels, UInt8 Speed, bool bRoadBlock, bool bWaterNode,
                                         UInt8 Density, bool bUnderBridge, UInt8 ArgSpecialFunction)
{
}

void CPathFind::RegisterMarker(CVector *pCoors)
{
}

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): its loop padding is a 2-byte `lea ecx, [ecx]` where cl gives 3 bytes, so the rest sits a byte
// early. Otherwise the same.
// Follows the road from pFromNode on through pToNode for as long as it doesn't fork (parking and other special nodes
// don't count as a way on): true if it ends.
bool CPathFind::ThisNodeWillLeadIntoADeadEnd(CPathNode *pToNode, CPathNode *pFromNode)
{
    CPathNode *pSuccessFullCandidate;

    while (1)
    {
        pSuccessFullCandidate = NULL;

        for (Int32 Neighbour = 0; Neighbour < pToNode->NumberAdjNodes; Neighbour++)
        {
            CPathNode *pCandidate = NULL;
            CNodeAddress Candidate =
                ThePaths.pAdjacentNodes[pToNode->Address.GetRegion()][pToNode->IndexAdjacentNodes + Neighbour];

            if (IsRegionLoaded(Candidate))
            {
                pCandidate = FindNodePointer(Candidate);
                if (pCandidate && pCandidate != pFromNode)
                {
                    switch (pCandidate->SpecialFunction)
                    {
                    case CPathNode::SPECIAL_PARKING_PARALLEL:
                    case CPathNode::SPECIAL_PARKING_PERPENDICULAR:
                    case CPathNode::SPECIAL_VALET:
                    case CPathNode::SPECIAL_NIGHTCLUB:
                    case CPathNode::SPECIAL_DELIVERIES:
                    case CPathNode::SPECIAL_VALET_UNLOAD:
                    case CPathNode::SPECIAL_NIGHTCLUB_UNLOAD:
                    case CPathNode::SPECIAL_DRIVE_THROUGH:
                    case CPathNode::SPECIAL_DRIVE_THROUGH_WINDOW:
                    case CPathNode::SPECIAL_DELIVERIES_UNLOAD:
                        break;
                    default:
                        if (pSuccessFullCandidate)
                            return false;
                        pSuccessFullCandidate = pCandidate;
                        break;
                    }
                }
            }
        }

        if (pSuccessFullCandidate)
        {
            pFromNode = pToNode;
            pToNode = pSuccessFullCandidate;
        }
        else
        {
            return true;
        }
    }
}
#endif

// Forgets the switched areas past the first 54, presumably the ones the game sets up before any mission
void CPathFind::TidyUpNodeSwitchesAfterMission()
{
    NumNodeSwitches = MIN(NumNodeSwitches, 54);
}

void CPathFind::SwitchRoadsInAngledArea(float X1, float Y1, float Z1, float X2, float Y2, float Z2,
                                        float DistanceFrom1To4, Bool8 bCarNodes, Bool8 bOnOrOff)
{
}

bool CPathFind::ThisNodeHasToBeSwitchedOff(CPathNode *pNode)
{
    if (pNode->SpecialFunction == CPathNode::SPECIAL_PARKING_PARALLEL ||
        pNode->SpecialFunction == CPathNode::SPECIAL_PARKING_PERPENDICULAR)
        return false;
    return true;
}

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): `and [esi + eax + 19h], bl` has base and index the other way round from cl's `[eax + esi +
// 19h]`. Otherwise the same.
void CPathFind::UnMarkAllRoadNodesAsDontWander()
{
    for (Int32 Region = 0; Region < NUM_PATH_MAP_AREAS; Region++)
    {
        if (pNodes[Region])
        {
            for (Int32 Node = 0; Node < NumNodesCarNodes[Region]; Node++)
            {
                CPathNode *pNode = &pNodes[Region][Node];
                pNode->DontWanderHere = false;
            }
        }
    }
}
#endif

void CPathFind::MarkRoadsBetweenLevelsInArea(float MinX, float MaxX, float MinY, float MaxY, float MinZ, float MaxZ)
{
}

void CPathFind::PedMarkRoadsBetweenLevelsInArea(float MinX, float MaxX, float MinY, float MaxY, float MinZ, float MaxZ)
{
}

void CPathFind::MarkRoadsBetweenLevelsNodeAndNeighbours(Int32 Node)
{
}

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): a 3-byte `lea esp, [esp]` for cl's 7, `mov al, [edx + esi]` / `shr al, 1` / `and al, 1` where
// cl has `xor eax, eax` / `mov al, [esi + edx]` / `shr eax, 1` / `and eax, 1`, and junk after the `ret`. Otherwise the
// same.
bool CPathFind::TestForPedTrafficLight(CNodeAddress Node1, CNodeAddress Node2)
{
    Int16 Neighbours;

    if (!IsRegionLoaded(Node1) || !IsRegionLoaded(Node2))
        return false;

    for (Neighbours = 0; Neighbours < FindNodePointer(Node1)->NumberAdjNodes; Neighbours++)
    {
        if (pAdjacentNodes[Node1.GetRegion()][FindNodePointer(Node1)->IndexAdjacentNodes + Neighbours] == Node2)
        {
            return (pAdjacentNodesFlags[Node1.GetRegion()][FindNodePointer(Node1)->IndexAdjacentNodes + Neighbours] &
                    ANFLAG_TRAFFICLIGHT) != 0;
        }
    }
    return false;
}
#endif

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): a 3-byte `lea esp, [esp]` for cl's 7, `mov al, [edx + esi]` / `and al, 1` where cl has `xor
// eax, eax` / `mov al, [esi + edx]` / `and eax, 1`, and junk after the `ret`. Otherwise the same.
bool CPathFind::TestCrossesRoad(CNodeAddress Node1, CNodeAddress Node2)
{
    Int16 Neighbours;

    if (!IsRegionLoaded(Node1) || !IsRegionLoaded(Node2))
        return false;

    for (Neighbours = 0; Neighbours < FindNodePointer(Node1)->NumberAdjNodes; Neighbours++)
    {
        if (pAdjacentNodes[Node1.GetRegion()][FindNodePointer(Node1)->IndexAdjacentNodes + Neighbours] == Node2)
        {
            return pAdjacentNodesFlags[Node1.GetRegion()][FindNodePointer(Node1)->IndexAdjacentNodes + Neighbours] &
                   ANFLAG_CROSSESROAD;
        }
    }
    return false;
}
#endif

Int32 CPathFind::FindRegionForCoors(float X, float Y)
{
    Int32 ResultX = (X - -PATH_MAP_HALF_WIDTH) / PATH_MAP_AREA_SIZE;
    ResultX = MAX(ResultX, 0);
    ResultX = MIN(ResultX, NUM_PATH_MAP_AREA_X - 1);
    Int32 ResultY = (Y - -PATH_MAP_HALF_WIDTH) / PATH_MAP_AREA_SIZE;
    ResultY = MAX(ResultY, 0);
    ResultY = MIN(ResultY, NUM_PATH_MAP_AREA_Y - 1);

    return ResultX + ResultY * NUM_PATH_MAP_AREA_X;
}

Int32 CPathFind::FindXRegionForCoors(float X)
{
    Int32 ResultX = (X - -PATH_MAP_HALF_WIDTH) / PATH_MAP_AREA_SIZE;
    ResultX = MAX(ResultX, 0);
    ResultX = MIN(ResultX, NUM_PATH_MAP_AREA_X - 1);
    return ResultX;
}

Int32 CPathFind::FindYRegionForCoors(float Y)
{
    Int32 ResultY = (Y - -PATH_MAP_HALF_WIDTH) / PATH_MAP_AREA_SIZE;
    ResultY = MAX(ResultY, 0);
    ResultY = MIN(ResultY, NUM_PATH_MAP_AREA_Y - 1);
    return ResultY;
}

float CPathFind::FindXCoorsForRegion(Int32 Region)
{
    return Region * PATH_MAP_AREA_SIZE - PATH_MAP_HALF_WIDTH;
}

float CPathFind::FindYCoorsForRegion(Int32 Region)
{
    return Region * PATH_MAP_AREA_SIZE - PATH_MAP_HALF_WIDTH;
}

void CPathFind::FindStartPointOfRegion(Int32 RegionX, Int32 RegionY, float &ResultX, float &ResultY)
{
    ResultX = RegionX * PATH_MAP_AREA_SIZE - PATH_MAP_HALF_WIDTH;
    ResultY = RegionY * PATH_MAP_AREA_SIZE - PATH_MAP_HALF_WIDTH;
}

void CPathFind::SetLinksBridgeLights(float MinX, float MaxX, float MinY, float MaxY, bool Value)
{
    Int32 Links;

    for (Int32 Region = 0; Region < NUM_PATH_MAP_AREAS; Region++)
    {
        if (pNodes[Region])
        {
            for (Links = 0; Links < NumCarPathLinks[Region]; Links++)
            {
                CCarPathLink *pLink = &pLinks[Region][Links];
                if (pLink->GetCoorsX() > MinX && pLink->GetCoorsX() < MaxX && pLink->GetCoorsY() > MinY &&
                    pLink->GetCoorsY() < MaxY)
                {
                    pLink->BridgeLights = Value;
                }
            }
        }
    }
}

void CPathFind::TakeWidthIntoAccountForCoors(CNodeAddress Node1, CNodeAddress Node2, UInt16 RandomSeed, float *pX,
                                             float *pY)
{
    if (!Node1.IsEmpty() && IsRegionLoaded(Node1))
    {
        if (!Node2.IsEmpty() && IsRegionLoaded(Node2))
        {
            CPathNode *pNode1 = FindNodePointer(Node1);
            CPathNode *pNode2 = FindNodePointer(Node2);
            *pX += (((Int16)RandomSeed & 15) - 7) * MIN(pNode1->Width, pNode2->Width) * 0.00775f;
            *pY += ((((Int16)RandomSeed >> 4) & 15) - 7) * MIN(pNode1->Width, pNode2->Width) * 0.00775f;
        }
    }
}

float CCarPathLink::OneWayLaneOffset()
{
    if (LanesTo == 0)
        return 0.5f - LanesFro * 0.5f;
    if (LanesFro == 0)
        return 0.5f - LanesTo * 0.5f;
    return Width / 86.4f + 0.5f;
}

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): base and index swapped in ten addresses, `66 83 FA FF` for `cmp dx, -1` where cl has `66 81 FA
// FF FF`, and a `jmp` left after the `ret`. Otherwise the same.
bool CAutomobile::HasCarStoppedBecauseOfLight() const
{
    if (GetStatus() == STATUS_SIMPLE || GetStatus() == STATUS_PHYSICS)
    {
        Int32 Neighbours;

        if (ThePaths.IsRegionLoaded(AutoPilot.OldNode) && ThePaths.IsRegionLoaded(AutoPilot.NewNode))
        {
            for (Neighbours = 0; Neighbours < ThePaths.FindNodePointer(AutoPilot.OldNode)->NumberAdjNodes; Neighbours++)
            {
                if (ThePaths
                        .pAdjacentNodes[AutoPilot.OldNode.GetRegion()]
                                       [ThePaths.FindNodePointer(AutoPilot.OldNode)->IndexAdjacentNodes + Neighbours] ==
                    AutoPilot.NewNode)
                {
                    CLinkAddress Link =
                        ThePaths.pAdjacentLinks[AutoPilot.OldNode.GetRegion()]
                                               [ThePaths.FindNodePointer(AutoPilot.OldNode)->IndexAdjacentNodes +
                                                Neighbours];
                    if (ThePaths.IsRegionLoaded(Link) && ThePaths.FindLinkPointer(Link)->TrafficLightsCycle)
                        return true;
                }
            }

            if (!AutoPilot.VeryOldNode.IsEmpty() && ThePaths.IsRegionLoaded(AutoPilot.VeryOldNode))
            {
                for (Neighbours = 0; Neighbours < ThePaths.FindNodePointer(AutoPilot.VeryOldNode)->NumberAdjNodes;
                     Neighbours++)
                {
                    if (ThePaths.pAdjacentNodes[AutoPilot.VeryOldNode.GetRegion()]
                                               [ThePaths.FindNodePointer(AutoPilot.VeryOldNode)->IndexAdjacentNodes +
                                                Neighbours] == AutoPilot.OldNode)
                    {
                        CLinkAddress Link =
                            ThePaths
                                .pAdjacentLinks[AutoPilot.VeryOldNode.GetRegion()]
                                               [ThePaths.FindNodePointer(AutoPilot.VeryOldNode)->IndexAdjacentNodes +
                                                Neighbours];
                        if (ThePaths.IsRegionLoaded(Link) && ThePaths.FindLinkPointer(Link)->TrafficLightsCycle)
                            return true;
                    }
                }
            }
        }
    }
    return false;
}
#endif

UInt8 ToBeStreamed[NUM_PATH_MAP_AREA_X][NUM_PATH_MAP_AREA_Y];

void CPathFind::MarkRegionsForCoors(CVector Coors, float Range)
{
    Int32 MinRegionX = MAX(0, FindXRegionForCoors(Coors.x - Range));
    Int32 MaxRegionX = MIN(NUM_PATH_MAP_AREA_X - 1, FindXRegionForCoors(Coors.x + Range));
    Int32 MinRegionY = MAX(0, FindXRegionForCoors(Coors.y - Range));  // FindXRegionForCoors in Android too (same sum)
    Int32 MaxRegionY = MIN(NUM_PATH_MAP_AREA_Y - 1, FindYRegionForCoors(Coors.y + Range));

    for (Int32 RegionX = MinRegionX; RegionX <= MaxRegionX; RegionX++)
    {
        for (Int32 RegionY = MinRegionY; RegionY <= MaxRegionY; RegionY++)
        {
            ToBeStreamed[RegionX][RegionY] = true;
        }
    }
}

static bool gNeedExtraPaths;
static CVector gPathPosn;

void CPathFind::SetPathsNeededAtPosition(const CVector &posn)
{
    gPathPosn = posn;
    gNeedExtraPaths = true;
}

void CPathFind::ReleaseRequestedNodes()
{
    bActiveRequestForRegions = false;
}

bool CPathFind::AreNodesLoadedForArea(float MinX, float MaxX, float MinY, float MaxY)
{
    Int32 BlockXMin, BlockYMin, BlockXMax, BlockYMax, LoopX, LoopY;

    BlockXMin = FindXRegionForCoors(MinX);
    BlockYMin = FindYRegionForCoors(MinY);
    BlockXMax = FindXRegionForCoors(MaxX);
    BlockYMax = FindYRegionForCoors(MaxY);

    for (LoopX = BlockXMin; LoopX <= BlockXMax; LoopX++)
    {
        for (LoopY = BlockYMin; LoopY <= BlockYMax; LoopY++)
        {
            if (!pNodes[LoopX + LoopY * NUM_PATH_MAP_AREA_X])
                return false;
        }
    }
    return true;
}

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): `cmp byte ptr [esi + ebx], 0` has base and index the other way round from cl's `[ebx + esi]`.
// Otherwise the same (a static ToBeStreamed and no RegionIndex local changed nothing).
void CPathFind::LoadSceneForPathNodes(CVector CenterCoors)
{
    Int32 RegionX, RegionY;

    memset(ToBeStreamed, 0, sizeof(ToBeStreamed));

    MarkRegionsForCoors(CenterCoors, 350.0f);

    for (RegionX = 0; RegionX < NUM_PATH_MAP_AREA_X; RegionX++)
    {
        for (RegionY = 0; RegionY < NUM_PATH_MAP_AREA_Y; RegionY++)
        {
            if (ToBeStreamed[RegionX][RegionY])
                CStreaming::RequestPathRegion(RegionX + RegionY * NUM_PATH_MAP_AREA_X, 0);
        }
    }
}
#endif

// An interior's nodes and links as the script gives them, until CompleteNewInterior builds its region. Names
// Android's, not the original's.
#define MAX_NUM_INTERIOR_NODES 64
#define MAX_NUM_INTERIOR_NODE_LINKS 6
#define MAX_NUM_INTERIOR_EXTERIOR_LINKS 8

bool bInteriorBeingBuilt;
UInt32 InteriorIDBeingBuilt;
Int32 NewInteriorSlot;
Int32 NumNodesGiven;
float XCoorGiven[MAX_NUM_INTERIOR_NODES];
float YCoorGiven[MAX_NUM_INTERIOR_NODES];
float ZCoorGiven[MAX_NUM_INTERIOR_NODES];
bool DontWanderGiven[MAX_NUM_INTERIOR_NODES];
Int8 ConnectsToGiven[MAX_NUM_INTERIOR_NODES][MAX_NUM_INTERIOR_NODE_LINKS];  // -1: unused

Int32 NumLinksToExteriorNodes;
Int32 aInteriorNodeLinkedToExterior[MAX_NUM_INTERIOR_EXTERIOR_LINKS];
// CNodeAddress has a constructor, so defining it would bring in a static initialiser the build can't place yet
extern CNodeAddress aExteriorNodeLinkedTo[MAX_NUM_INTERIOR_EXTERIOR_LINKS];

void CPathFind::StartNewInterior(UInt32 ID)
{
    bInteriorBeingBuilt = true;
    InteriorIDBeingBuilt = ID;
    NumNodesGiven = 0;
    NumLinksToExteriorNodes = 0;

    NewInteriorSlot = 0;
    while (InteriorID[NewInteriorSlot] != 0xffffffff)
    {
        NewInteriorSlot++;
    }
}

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): the six reads and writes of ConnectsToGiven have base and index the other way round from cl's
// (`[ecx + eax + ...]` against `[eax + ecx + ...]`). Otherwise the same.
void CPathFind::AddInteriorLink(Int32 Node1, Int32 Node2)
{
    Int32 FreeLink;

    FreeLink = 0;
    while (ConnectsToGiven[Node1][FreeLink] >= 0 && FreeLink < MAX_NUM_INTERIOR_NODE_LINKS)
    {
        FreeLink++;
    }
    ConnectsToGiven[Node1][FreeLink] = Node2;

    FreeLink = 0;
    while (ConnectsToGiven[Node2][FreeLink] >= 0 && FreeLink < MAX_NUM_INTERIOR_NODE_LINKS)
    {
        FreeLink++;
    }
    ConnectsToGiven[Node2][FreeLink] = Node1;
}
#endif

void CPathFind::AddInteriorLinkToExternalNode(Int32 Node, CNodeAddress ExternalNode)
{
    aInteriorNodeLinkedToExterior[NumLinksToExteriorNodes] = Node;
    aExteriorNodeLinkedTo[NumLinksToExteriorNodes] = ExternalNode;

    NumLinksToExteriorNodes++;
}

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): the two ConnectsToGiven accesses have base and index the other way round from cl's, and junk
// follows the `ret`. Otherwise the same.
void CPathFind::RemoveInteriorLinks(Int32 Node)
{
    Int32 TestNode, Link;

    for (TestNode = 0; TestNode < NumNodesGiven; TestNode++)
    {
        for (Link = 0; Link < MAX_NUM_INTERIOR_NODE_LINKS; Link++)
        {
            if (TestNode == Node || ConnectsToGiven[TestNode][Link] == Node)
            {
                ConnectsToGiven[TestNode][Link] = -1;
            }
        }
    }
}
#endif

void MakeSureLinkExists(Int8 Node, Int8 LinkedTo)
{
    Int32 C;

    for (C = 0; C < MAX_NUM_INTERIOR_NODE_LINKS; C++)
    {
        if (ConnectsToGiven[LinkedTo][C] == Node)
            return;
    }

    for (C = 0; C < MAX_NUM_INTERIOR_NODE_LINKS; C++)
    {
        if (ConnectsToGiven[LinkedTo][C] < 0)
        {
            ConnectsToGiven[LinkedTo][C] = Node;
            return;
        }
    }
}

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): base and index swapped in ten addresses (with the 4-byte `[ebp + edx + 0]` forms that brings),
// `66 83 3E FF` for `cmp word ptr [esi], -1` where cl has `66 81 3E FF FF`, and junk after the `ret`. Otherwise the
// same.
void CPathFind::AddDynamicLinkBetween2Nodes_For1Node(CNodeAddress Node, CNodeAddress LinkedToNode)
{
    CPathNode *pNode = &pNodes[Node.GetRegion()][Node.GetIndex()];
    Int32 Region = Node.GetRegion();
    Int32 FromIndex, ToIndex;

    if (pNode->IndexAdjacentNodes < NumAdjNodesOnList[Region])
    {
        Int32 FreeBlock = 0;

        while (!pAdjacentNodes[Region][NumAdjNodesOnList[Region] + FreeBlock * PF_DYNAMIC_LINK_BLOCK_SIZE].IsEmpty())
        {
            FreeBlock++;
        }

        FromIndex = pNode->IndexAdjacentNodes;
        ToIndex = NumAdjNodesOnList[Region] + FreeBlock * PF_DYNAMIC_LINK_BLOCK_SIZE;

        for (Int32 C = 0; C < pNode->NumberAdjNodes; C++)
        {
            pAdjacentNodes[Region][ToIndex + C] = pAdjacentNodes[Region][FromIndex + C];
            pAdjacentNodesDist[Region][ToIndex + C] = pAdjacentNodesDist[Region][FromIndex + C];
            pAdjacentNodesFlags[Region][ToIndex + C] = pAdjacentNodesFlags[Region][FromIndex + C];
        }

        if (Region < NUM_PATH_MAP_AREAS)
        {
            for (Int32 k = 0; k < MAX_NUM_DYNAMIC_LINKS; k++)
            {
                if (OldAdjNodeIndex[Region][k] < 0)
                {
                    OldAdjNodeIndex[Region][k] = pNode->IndexAdjacentNodes;
                    NewAdjNodeIndex[Region][k] = ToIndex;
                    break;
                }
            }
        }
    }
    else
    {
        ToIndex = pNode->IndexAdjacentNodes;
    }

    pAdjacentNodes[Region][ToIndex + pNode->NumberAdjNodes] = LinkedToNode;
    pAdjacentNodesDist[Region][ToIndex + pNode->NumberAdjNodes] = 5;
    pAdjacentNodesFlags[Region][ToIndex + pNode->NumberAdjNodes] = 0;

    pNode->NumberAdjNodes++;
    pNode->IndexAdjacentNodes = ToIndex;
}
#endif

#ifdef NONMATCHING
// Differs only in forms of the original's bytes that were rewritten after compiling (the moved functions of
// docs/decompiling.md): base and index swapped in two addresses, and a `jmp` left after the `ret`. Otherwise the same.
void CPathFind::RemoveInterior(UInt32 ID)
{
    Int32 Slot;

    for (Slot = 0; Slot < NUM_PATH_INTERIOR_AREAS; Slot++)
    {
        if (InteriorID[Slot] == ID)
        {
            InteriorID[Slot] = -1;

            for (Int32 Region = 0; Region < NUM_PATH_MAP_AREAS; Region++)
            {
                if (pNodes[Region])
                {
                    for (Int32 Node = NumNodesCarNodes[Region]; Node < NumNodes[Region]; Node++)
                    {
                        CPathNode *pNode = &pNodes[Region][Node];

                        if (pNode->IndexAdjacentNodes >= NumAdjNodesOnList[Region])
                        {
                            bool bRemovedOne = false;
                            bool bStillOneLeft = false;

                            for (Int32 C = 0; C < pNode->NumberAdjNodes; C++)
                            {
                                CNodeAddress TestNode = pAdjacentNodes[Region][pNode->IndexAdjacentNodes + C];

                                if (TestNode.GetRegion() == Slot + NUM_PATH_MAP_AREAS)
                                {
                                    // the original shifts the region pointers, not the region's adjacent nodes
                                    for (Int32 Clear = C; Clear < pNode->NumberAdjNodes - 1; Clear++)
                                    {
                                        pAdjacentNodes[pNode->IndexAdjacentNodes + Clear] =
                                            pAdjacentNodes[pNode->IndexAdjacentNodes + Clear + 1];
                                    }
                                    pNode->NumberAdjNodes--;
                                    C--;
                                    bRemovedOne = true;
                                }
                                else if (TestNode.GetRegion() >= NUM_PATH_MAP_AREAS)
                                {
                                    bStillOneLeft = true;
                                }
                            }

                            if (bRemovedOne && !bStillOneLeft)
                            {
                                for (Int32 k = 0; k < PF_DYNAMIC_LINK_BLOCK_SIZE; k++)
                                {
                                    pAdjacentNodes[Region][pNode->IndexAdjacentNodes + k].SetEmpty();
                                }

                                for (Int32 k = 0; k < MAX_NUM_DYNAMIC_LINKS; k++)
                                {
                                    if (NewAdjNodeIndex[Region][k] == pNode->IndexAdjacentNodes)
                                    {
                                        pNode->IndexAdjacentNodes = OldAdjNodeIndex[Region][k];
                                        OldAdjNodeIndex[Region][k] = -1;
                                        NewAdjNodeIndex[Region][k] = -1;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }

            CMemoryMgr::Free(pNodes[Slot + NUM_PATH_MAP_AREAS]);
            pNodes[Slot + NUM_PATH_MAP_AREAS] = NULL;

            CMemoryMgr::Free(pAdjacentNodes[Slot + NUM_PATH_MAP_AREAS]);
            pAdjacentNodes[Slot + NUM_PATH_MAP_AREAS] = NULL;

            CMemoryMgr::Free(pAdjacentNodesDist[Slot + NUM_PATH_MAP_AREAS]);
            pAdjacentNodesDist[Slot + NUM_PATH_MAP_AREAS] = NULL;

            CMemoryMgr::Free(pAdjacentNodesFlags[Slot + NUM_PATH_MAP_AREAS]);
            pAdjacentNodesFlags[Slot + NUM_PATH_MAP_AREAS] = NULL;

            NumNodes[Slot + NUM_PATH_MAP_AREAS] = 0;
            NumNodesCarNodes[Slot + NUM_PATH_MAP_AREAS] = 0;
            NumNodesPedNodes[Slot + NUM_PATH_MAP_AREAS] = 0;
            NumCarPathLinks[Slot + NUM_PATH_MAP_AREAS] = 0;
            NumAdjNodesOnList[Slot + NUM_PATH_MAP_AREAS] = 0;
        }
    }
}
#endif

void CPathFind::ReInit()
{
    ReleaseRequestedNodes();
    NumNodeSwitches = 0;
}

void CPathFind::RemoveBadStartNode(CVector StartCoors, CNodeAddress *pNodeList, Int16 *pNumNodes)
{
    float DeltaX1, DeltaY1, DeltaX2, DeltaY2;
    Int16 C;

    if (*pNumNodes < 2)
        return;

    if (!IsRegionLoaded(pNodeList[0]))
        return;
    if (!IsRegionLoaded(pNodeList[1]))
        return;

    CPathNode *pNode0 = FindNodePointer(pNodeList[0]);
    CPathNode *pNode1 = FindNodePointer(pNodeList[1]);

    DeltaX1 = pNode0->GetCoors().x - StartCoors.x;
    DeltaY1 = pNode0->GetCoors().y - StartCoors.y;
    DeltaX2 = pNode1->GetCoors().x - StartCoors.x;
    DeltaY2 = pNode1->GetCoors().y - StartCoors.y;

    if (DeltaX1 * DeltaX2 + DeltaY1 * DeltaY2 < 0.0f)
    {
        (*pNumNodes)--;

        for (C = 0; C < *pNumNodes; C++)
        {
            pNodeList[C] = pNodeList[C + 1];
        }
    }
}
