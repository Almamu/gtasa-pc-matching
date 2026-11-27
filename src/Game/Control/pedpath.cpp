#include "pedpath.h"
#include "../Collision/ColModel.h"
#include "../Core/Entity.h"
#include "../Core/PtrList.h"
#include "../Core/Sector.h"
#include "../Core/World.h"
#include "../Maths/Maths.h"
#include "../Maths/Vector.h"
#include "../ModelInfo/ModelInfo.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84a0a0-84a140, #383)
#include "../Vehicles/handlingMgr.h"

// PC-only stub with no name or use in any source (was FAKEMATCH #2902; closed as unimprovable, maintainer 2026-11-19).
// It's written as a free function with an invented name: nothing in the exe refers to it, so its class, name and
// parameters are unknown. Its address (452f90) is between pathfind.cpp's run and this file's; it's this file's first
// definition because cl emits it in place here, where in pathfind.cpp the original would have had to hold it behind
// LoadPathFindData(int), the end of that unit's deepest chain (#3750).
void EmptyPedPathFunction() // real name unknown: an empty function nothing calls (was sub_452F90)
{
}

// Android has these three as inlines after CalcPedRoute. PC has an out-of-line copy of each at the front of the file
// (452fa0, 452fc0, 453000), RemoveNodeFromList and AddNodeToList with no callers, and CalcPedRoute calls
// PossiblyAddThisNode, so they're plain functions here, in PC's order.
void CPedPath::RemoveNodeFromList(CPedPathNode *pNode)
{
    pNode->pPrevious->pNext = pNode->pNext;
    if (pNode->pNext)
        pNode->pNext->pPrevious = pNode->pPrevious;
}

void CPedPath::AddNodeToList(CPedPathNode *pNode, Int16 Dist, CPedPathNode *pDistList)
{
    pNode->pNext = pDistList[Dist].pNext;
    pNode->pPrevious = &pDistList[Dist];
    if (pDistList[Dist].pNext)
        pDistList[Dist].pNext->pPrevious = pNode;
    pDistList[Dist].pNext = pNode;
    pNode->DistanceToTarget = Dist;
}

// Move an unblocked node into the bucket for Distance if that's shorter than what it has (LARGESTPOSSIBLEDISTANCE: not
// reached yet)
void CPedPath::PossiblyAddThisNode(CPedPathNode *pNode, Int16 Distance, CPedPathNode *pDistList)
{
    if (!pNode->BlockedState && Distance < pNode->DistanceToTarget)
    {
        if (pNode->DistanceToTarget != CPedPathNode::LARGESTPOSSIBLEDISTANCE)
            RemoveNodeFromList(pNode);
        AddNodeToList(pNode, Distance, pDistList);
    }
}

void CPedPath::AddBlockade(CEntity *pEntity, CPedPathNode (*aNodes)[40], CVector *pTopLeftPoint)
{
    CVector Forward, Side;
    float DeltaX, DeltaY, DeltaThingX, DeltaThingY;
    float LengthFront, LengthBack, HalfWidth;
    float DotProductFront, DotProductSide;
    Int16 CountX, CountY;

    LengthFront = pEntity->GetColModel().GetBoundBoxMax().y + 0.3f;
    LengthBack = pEntity->GetColModel().GetBoundBoxMin().y - 0.3f;
    HalfWidth = pEntity->GetColModel().GetBoundBoxMax().x + 0.3f;

    Forward.x = pEntity->GetMatrix().xy;
    Forward.y = pEntity->GetMatrix().yy;
    Side.x = pEntity->GetMatrix().GetRight().x;
    Side.y = pEntity->GetMatrix().GetRight().y;

    DeltaThingX = pTopLeftPoint->x - pEntity->GetMatrix().GetTranslate().x;
    DeltaThingY = pTopLeftPoint->y - pEntity->GetMatrix().GetTranslate().y;

    if (pEntity->GetBoundCentre().x + pEntity->GetBoundRadius() < pTopLeftPoint->x ||
        pEntity->GetBoundCentre().y + pEntity->GetBoundRadius() < pTopLeftPoint->y ||
        pEntity->GetBoundCentre().x - pEntity->GetBoundRadius() > pTopLeftPoint->x + 28.0f ||
        pEntity->GetBoundCentre().y - pEntity->GetBoundRadius() > pTopLeftPoint->y + 28.0f)
        return;

    for (CountX = 0; CountX < 40; CountX++)
    {
        for (CountY = 0; CountY < 40; CountY++)
        {
            if (!aNodes[CountX][CountY].BlockedState)
            {
                DeltaX = DeltaThingX + CountX * 0.7f;
                DeltaY = DeltaThingY + CountY * 0.7f;

                DotProductSide = Side.x * DeltaX + Side.y * DeltaY;
                if (ABS(DotProductSide) < HalfWidth)
                {
                    DotProductFront = DeltaX * Forward.x + DeltaY * Forward.y;
                    // |= rather than Android's =: the original reads the byte once and stores it back with
                    // `or dl, 1`, and cl only emits that read-modify-write for an |; `= true` is `mov byte ptr [ecx], 1`
                    if (DotProductFront < LengthFront && DotProductFront > LengthBack)
                        aNodes[CountX][CountY].BlockedState |= true;
                }
            }
        }
    }
}

void CPedPath::AddBlockadeSectorList(CPtrList &list, CPedPathNode (*aNodes)[40], CVector *pTopLeftPoint)
{
    CPtrNode *pNode = list.GetHeadPtr();

    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != CWorld::GetCurrentScanCode() && pEntity->GetUsesCollision())
        {
            pEntity->SetScanCode(CWorld::GetCurrentScanCode());
            AddBlockade(pEntity, aNodes, pTopLeftPoint);
        }
    }
}

void CPedPath::AddBuildingBlockade(CEntity *pEntity, CPedPathNode (*aNodes)[40], CVector *pTopLeftPoint)
{
    CVector Forward, Side;
    float DeltaX, DeltaY, DeltaThingX, DeltaThingY;
    float LengthFront, LengthBack, HalfWidth;
    float DotProductFront, DotProductSide;
    Int16 CountX, CountY;

    if (!pEntity->GetIsTypeBuilding())
        return;

    LengthFront = pEntity->GetColModel().GetBoundBoxMax().y + 0.3f;
    LengthBack = pEntity->GetColModel().GetBoundBoxMin().y - 0.3f;
    HalfWidth = pEntity->GetColModel().GetBoundBoxMax().x + 0.3f;

    Forward.x = pEntity->GetMatrix().xy;
    Forward.y = pEntity->GetMatrix().yy;
    Side.x = pEntity->GetMatrix().GetRight().x;
    Side.y = pEntity->GetMatrix().GetRight().y;

    DeltaThingX = pTopLeftPoint->x - pEntity->GetMatrix().GetTranslate().x;
    DeltaThingY = pTopLeftPoint->y - pEntity->GetMatrix().GetTranslate().y;

    if (pEntity->GetBoundCentre().x + pEntity->GetBoundRadius() < pTopLeftPoint->x ||
        pEntity->GetBoundCentre().y + pEntity->GetBoundRadius() < pTopLeftPoint->y ||
        pEntity->GetBoundCentre().x - pEntity->GetBoundRadius() > pTopLeftPoint->x + 28.0f ||
        pEntity->GetBoundCentre().y - pEntity->GetBoundRadius() > pTopLeftPoint->y + 28.0f)
        return;

    for (CountX = 0; CountX < 40; CountX++)
    {
        for (CountY = 0; CountY < 40; CountY++)
        {
            if (!aNodes[CountX][CountY].BlockedState)
            {
                DeltaX = DeltaThingX + CountX * 0.7f;
                DeltaY = DeltaThingY + CountY * 0.7f;

                DotProductSide = Side.x * DeltaX + Side.y * DeltaY;
                if (ABS(DotProductSide) < HalfWidth)
                {
                    DotProductFront = DeltaX * Forward.x + DeltaY * Forward.y;
                    // |= rather than Android's =: the original reads the byte once and stores it back with
                    // `or dl, 1`, and cl only emits that read-modify-write for an |; `= true` is `mov byte ptr [ecx], 1`
                    if (DotProductFront < LengthFront && DotProductFront > LengthBack)
                        aNodes[CountX][CountY].BlockedState |= true;
                }
            }
        }
    }
}

void CPedPath::AddBuildingBlockadeSectorList(CPtrList &list, CPedPathNode (*aNodes)[40], CVector *pTopLeftPoint)
{
    CPtrNode *pNode = list.GetHeadPtr();

    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != CWorld::GetCurrentScanCode() && pEntity->GetUsesCollision())
        {
            pEntity->SetScanCode(CWorld::GetCurrentScanCode());
            AddBuildingBlockade(pEntity, aNodes, pTopLeftPoint);
        }
    }
}

// A route for a ped round vehicles and objects (not with PPFLG_CANJUMPCARS) over a 40x40 grid of 0.7 m cells, centred
// halfway between the two points; the target has to be within 85% of the grid's 28 m. aNodes[x][y]: a node pointer's
// +-40 is the next cell in x and +-1 in y. The search spreads out from the target with a queue bucketed by distance
// (aDistList; a straight step costs 5, a diagonal 7) until it reaches the start, then walks back down the distances
// from the start, writing up to NumNodesRequested points.
// These are the original's, against Android: the three ABS tests as separate `if`s (their failures return before the
// pushes); the target node's distance and links stored through aNodes' index; `!Done` in the inner loop's condition
// and one test for leaving the outer one; the walk back inside `if (Done)` with `return false` last (the original's
// one `return false` is the function's last block, and both failures jump to it); pCurrentNode = pStartNode after the
// search (it reads pStartNode's register); the back walk testing `pCurrentNode != pTargetNode` first, `pNextNode =
// NULL` ahead of the tests, and pCurrentNode set before the point is written.
// The original calls PossiblyAddThisNode eight times, where cl inlines it unless each call weighs 74 or more: a call's
// weight goes down as its block's estimated frequency goes up, everything after a `for` with an increment counts as
// inside that loop, and a loop with two exit tests counts for less
// (docs/symptoms/2026-11-13-0801-the-inline-weight-*). So the sector and aDistList loops can't be Android's `for`s,
// while the node loop is one, as AdvanceCurrentScanCode is inlined after it.
UInt8 CPedPath::CalcPedRoute(UInt8 Flag, CVector StartCoors, CVector TargetCoors, CVector *pCoorsList,
                             Int16 *pNumNodesGiven, Int16 NumNodesRequested)
{
    CPedPathNode aNodes[40][40];
    Int16 CountX, CountY, StartX, StartY, TargetX, TargetY;
    CVector TopLeftPoint, BottomRightPoint;
    CVector Diff, NodeCoors;
    Int16 CurrentDist, C;
    CPedPathNode aDistList[416];
    CPedPathNode *pStartNode, *pTargetNode, *pCurrentNode, *pNextNode;
    Int32 nLeft, nRight, nTop, nBottom;
    UInt8 Done;
    Int32 LoopX, LoopY;

    *pNumNodesGiven = 0;

    Diff = TargetCoors - StartCoors;

    if (ABS(Diff.x) > 28.0f * 0.85f)
        return false;
    if (ABS(Diff.y) > 28.0f * 0.85f)
        return false;
    if (ABS(Diff.z) > 28.0f * 0.85f)
        return false;

    TopLeftPoint = (StartCoors + TargetCoors) * 0.5f - CVector(14.0f, 14.0f, 0.0f);
    BottomRightPoint = TopLeftPoint + CVector(28.0f, 28.0f, 0.0f);

    StartX = (StartCoors.x - TopLeftPoint.x) / 0.7f;
    StartY = (StartCoors.y - TopLeftPoint.y) / 0.7f;
    TargetX = (TargetCoors.x - TopLeftPoint.x) / 0.7f;
    TargetY = (TargetCoors.y - TopLeftPoint.y) / 0.7f;

    if (StartX == TargetX && StartY == TargetY)
        return false;

    for (CountX = 0; CountX < 40; CountX++)
    {
        for (CountY = 0; CountY < 40; CountY++)
        {
            aNodes[CountX][CountY].BlockedState = false;
            aNodes[CountX][CountY].DistanceToTarget = CPedPathNode::LARGESTPOSSIBLEDISTANCE;
            aNodes[CountX][CountY].X = CountX;
            aNodes[CountX][CountY].Y = CountY;
        }
    }

    CWorld::AdvanceCurrentScanCode();

    nLeft = MAX((Int32)CMaths::Floor(TopLeftPoint.x / 50.0f + 60.0f), 0);
    nTop = MAX((Int32)CMaths::Floor(TopLeftPoint.y / 50.0f + 60.0f), 0);
    nRight = MIN((Int32)CMaths::Floor(BottomRightPoint.x / 50.0f + 60.0f), 119);
    nBottom = MIN((Int32)CMaths::Floor(BottomRightPoint.y / 50.0f + 60.0f), 119);

    // Accepted as readable (maintainer, 2026-11-24; was FAKEMATCH #2181).
    // `while` loops here and for aDistList below, where Android has `for`s: C2 takes a `for` with an
    // increment for an irreducible loop, so code after it gets 5x the flow ahead of it, and the eight calls' blocks go
    // from 1.46 (weighted 74) to 22 (56). Android's line table says the original has Android's three `for`s (each
    // increment or test on its header line), and with them no form of the search gets the calls under 1.48 without
    // four more tests ahead of them (docs/symptoms/2026-11-14-*-cl-13s-block-frequency-*), so something else kept
    // its eight calls out of line. No `for` with an increment avoids the leak: the front end always lays it out
    // increment first (docs/symptoms/2026-11-14-1150-*)
    if (Flag != PPFLG_CANJUMPCARS)
    {
        LoopY = nTop;
        while (LoopY <= nBottom)
        {
            LoopX = nLeft;
            while (LoopX <= nRight)
            {
                CRepeatSector &rsector = CWorld::GetRepeatSector(LoopX, LoopY);
                AddBlockadeSectorList(rsector.GetOverlapVehiclePtrList(), aNodes, &TopLeftPoint);
                AddBlockadeSectorList(rsector.GetOverlapObjectPtrList(), aNodes, &TopLeftPoint);
                LoopX++;
            }
            LoopY++;
        }
    }

    C = 0;
    while (C < 416)
    {
        aDistList[C].pNext = NULL;
        aDistList[C].pPrevious = NULL;
        C++;
    }

    pStartNode = &aNodes[StartX][StartY];
    pTargetNode = &aNodes[TargetX][TargetY];

    pTargetNode->BlockedState = false;

    aDistList[0].pNext = pTargetNode;
    aNodes[TargetX][TargetY].DistanceToTarget = 0;
    aNodes[TargetX][TargetY].pNext = NULL;
    aNodes[TargetX][TargetY].pPrevious = &aDistList[0];

    CurrentDist = 0;
    Done = false;
    while (!Done)
    {
        for (pCurrentNode = aDistList[CurrentDist].pNext; pCurrentNode && !Done; pCurrentNode = pCurrentNode->pNext)
        {
            if (pCurrentNode == pStartNode)
            {
                Done = true;
                break;
            }
            if (pCurrentNode->X > 0)
            {
                PossiblyAddThisNode(pCurrentNode - 40, CurrentDist + 5, aDistList);
                if (pCurrentNode->Y > 0)
                    PossiblyAddThisNode(pCurrentNode - 41, CurrentDist + 7, aDistList);
                if (pCurrentNode->Y < 39)
                    PossiblyAddThisNode(pCurrentNode - 39, CurrentDist + 7, aDistList);
            }
            if (pCurrentNode->X < 39)
            {
                PossiblyAddThisNode(pCurrentNode + 40, CurrentDist + 5, aDistList);
                if (pCurrentNode->Y > 0)
                    PossiblyAddThisNode(pCurrentNode + 39, CurrentDist + 7, aDistList);
                if (pCurrentNode->Y < 39)
                    PossiblyAddThisNode(pCurrentNode + 41, CurrentDist + 7, aDistList);
            }
            if (pCurrentNode->Y > 0)
                PossiblyAddThisNode(pCurrentNode - 1, CurrentDist + 5, aDistList);
            if (pCurrentNode->Y < 39)
                PossiblyAddThisNode(pCurrentNode + 1, CurrentDist + 5, aDistList);
        }
        if (Done || CurrentDist == 414)
            break;
        CurrentDist++;
    }

    if (Done)
    {
        pCurrentNode = pStartNode;
        *pNumNodesGiven = 0;
        // Accepted as the original's: class U, maintainer 2026-11-20 on #3296 (was FAKEMATCH #2182).
        // A store nothing reads, to Android's unused NodeCoors. The original adds the two
        // z coordinates as Target + Start, which needs StartCoors.z referred to by name somewhere in the function
        NodeCoors.z = StartCoors.z;

        while (pCurrentNode != pTargetNode && *pNumNodesGiven < NumNodesRequested)
        {
            pNextNode = NULL;
            if (pCurrentNode->X > 0 && (pCurrentNode - 40)->DistanceToTarget + 5 == pCurrentNode->DistanceToTarget)
                pNextNode = pCurrentNode - 40;
            else if (pCurrentNode->X < 39 && (pCurrentNode + 40)->DistanceToTarget + 5 == pCurrentNode->DistanceToTarget)
                pNextNode = pCurrentNode + 40;
            else if (pCurrentNode->Y > 0 && (pCurrentNode - 1)->DistanceToTarget + 5 == pCurrentNode->DistanceToTarget)
                pNextNode = pCurrentNode - 1;
            else if (pCurrentNode->Y < 39 && (pCurrentNode + 1)->DistanceToTarget + 5 == pCurrentNode->DistanceToTarget)
                pNextNode = pCurrentNode + 1;
            else if (pCurrentNode->X > 0 && pCurrentNode->Y > 0 &&
                     (pCurrentNode - 41)->DistanceToTarget + 7 == pCurrentNode->DistanceToTarget)
                pNextNode = pCurrentNode - 41;
            else if (pCurrentNode->X > 0 && pCurrentNode->Y < 39 &&
                     (pCurrentNode - 39)->DistanceToTarget + 7 == pCurrentNode->DistanceToTarget)
                pNextNode = pCurrentNode - 39;
            else if (pCurrentNode->X < 39 && pCurrentNode->Y > 0 &&
                     (pCurrentNode + 39)->DistanceToTarget + 7 == pCurrentNode->DistanceToTarget)
                pNextNode = pCurrentNode + 39;
            else if (pCurrentNode->X < 39 && pCurrentNode->Y < 39 &&
                     (pCurrentNode + 41)->DistanceToTarget + 7 == pCurrentNode->DistanceToTarget)
                pNextNode = pCurrentNode + 41;

            pCurrentNode = pNextNode;
            pCoorsList[*pNumNodesGiven] = TopLeftPoint;
            pCoorsList[*pNumNodesGiven].x += pCurrentNode->X * 0.7f;
            pCoorsList[*pNumNodesGiven].y += pCurrentNode->Y * 0.7f;
            (*pNumNodesGiven)++;
        }

        return true;
    }

    return false;
}
