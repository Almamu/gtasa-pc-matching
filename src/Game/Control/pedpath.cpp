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

inline float CEntity::GetBoundRadius() const
{
    return CModelInfo::GetModelInfo(m_nModelIndex)->GetColModel().GetBoundRadius();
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

#ifdef NONMATCHING
// inl2 (2026-11-12, inline cost): PossiblyAddThisNode's early cost (83) moves with nothing tried (Android's `>`, nested
// or early-return bodies, a pList local in AddNodeToList, `&aDistList[0]`, `&pCurrentNode[-40]`, `(Int16)` arguments),
// so only the sites' weight (55/56 against inlT 74) can keep it a call. Of 144 loop-form combinations (the node clear,
// the sector and aDistList loops as for/while/do, the search's outer while/for(;;)/do and inner for/while) and the
// Done/break forms, only these lift every site to 74 or more: all three loops ahead of the search written as `while`
// (91/111; the function goes from 583 normalised instructions off to 47), but the node-clear loop as a while doubles
// AdvanceCurrentScanCode's weight (38 to 78) and it's called where the original inlines it; any form that leaves
// AdvanceCurrentScanCode at 38 keeps four or more sites at 64. A loop condition `pCurrentNode && !Done` with the
// sites in an `else` reaches 74/87 too, but makes Done a real flag where the original threads the break.
// Differs in block layout and register allocation (0x72f bytes against 0x740), and cl inlines PossiblyAddThisNode
// where the original calls it (`#pragma auto_inline(off)` around PossiblyAddThisNode stops that, and leaves only the
// rest): the original jumps from the StartX/TargetX test to one `return false` at the end, which the exhausted search
// shares, where cl puts that return straight after the test; with it the loop padding moves, the target node's
// DistanceToTarget, pNext and pPrevious are stored through aNodes' index instead of pTargetNode, and `mov eax, ebx`
// (pCurrentNode = pStartNode) comes after the store of `*pNumNodesGiven = 0` instead of before it. Nesting the rest in
// `if (StartX != TargetX || StartY != TargetY)` with `return false` after it, or a `break` with `if (Done)` for the
// exhausted search, changed nothing or made it worse. These are the original's, against Android: the three ABS tests
// as separate `if`s (their failures return before the pushes), pCurrentNode = pStartNode after the search (it reads
// pStartNode's register), the back walk testing `pCurrentNode != pTargetNode` first, `pNextNode = NULL` ahead of the
// tests, and pCurrentNode set before the point is written.
// The logging compiler (nlead) scores the eight PossiblyAddThisNode calls early=83, weighted=55-56 against inlT=74, so
// they inline; Android's order (the three as inlines after CalcPedRoute), Android's `DistanceToTarget > Distance`, a
// do-while or `for (;;)` outer loop and a while inner loop leave them inlined (0x990 bytes against 0x740).
// A route for a ped round vehicles and objects (not with PPFLG_CANJUMPCARS) over a 40x40 grid of 0.7 m cells, centred
// halfway between the two points; the target has to be within 85% of the grid's 28 m. aNodes[x][y]: a node pointer's
// +-40 is the next cell in x and +-1 in y. The search spreads out from the target with a queue bucketed by distance
// (aDistList; a straight step costs 5, a diagonal 7) until it reaches the start, then walks back down the distances
// from the start, writing up to NumNodesRequested points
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

    if (Flag != PPFLG_CANJUMPCARS)
    {
        for (LoopY = nTop; LoopY <= nBottom; LoopY++)
        {
            for (LoopX = nLeft; LoopX <= nRight; LoopX++)
            {
                CRepeatSector &rsector = CWorld::GetRepeatSector(LoopX, LoopY);
                AddBlockadeSectorList(rsector.GetOverlapVehiclePtrList(), aNodes, &TopLeftPoint);
                AddBlockadeSectorList(rsector.GetOverlapObjectPtrList(), aNodes, &TopLeftPoint);
            }
        }
    }

    for (C = 0; C < 416; C++)
    {
        aDistList[C].pNext = NULL;
        aDistList[C].pPrevious = NULL;
    }

    pStartNode = &aNodes[StartX][StartY];
    pTargetNode = &aNodes[TargetX][TargetY];

    pTargetNode->BlockedState = false;

    aDistList[0].pNext = pTargetNode;
    pTargetNode->DistanceToTarget = 0;
    pTargetNode->pNext = NULL;
    pTargetNode->pPrevious = &aDistList[0];

    CurrentDist = 0;
    Done = false;
    while (!Done)
    {
        for (pCurrentNode = aDistList[CurrentDist].pNext; pCurrentNode; pCurrentNode = pCurrentNode->pNext)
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
        if (Done)
            break;
        if (CurrentDist == 414)
            return false;
        CurrentDist++;
    }

    *pNumNodesGiven = 0;
    pCurrentNode = pStartNode;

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
#endif
