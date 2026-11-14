#include "cover.h"
#include "TaskAllocator/formation.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColTriangle.h"
#include "../Core/Pools.h"
#include "../Core/PtrList.h"
#include "../Core/Sector.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../Maths/matrix.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Renderer/2DEffect.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Buildings/Building.h"

class CReplay
{
public:
    static uint8 Mode;
};

CCoverPoint CCover::m_aPoints[100];
Int32 CCover::m_NumPoints;
CPtrListDoubleLink CCover::m_ListOfProcessedBuildings;
bool CCover::bRenderCoverPoints;
Int32 CCover::LastTimeRecorded;
Int32 CCover::SlowestTimeRecorded;

void CCover::Init()
{
    m_NumPoints = 0;
    m_ListOfProcessedBuildings.Flush();

    for (Int32 C = 0; C < 100; C++)
    {
        m_aPoints[C].m_Type = 0;
    }
}

#ifdef NONMATCHING
// (solo33, 2026-11-14) The original's DWARF lists no GetMoveSpeed or GetUp inline in this function, but those two
// return references and add no C2 temporary: m_vecMoveSpeed for case 2's and the vehicles' speed and `.zz` for case
// 1's up test leave tv679/683/687 where they are. The squares need 4 to 8 more temporaries ahead of the vehicle loop
// (docs/symptoms/2026-11-14-0716-*: an IL node each, such as a float getter in place of a member read).
// (x87d, 2026-11-13) The x87 move scan's pair here (699916, `fld st(2)` two places early) is the square order
// below, not scheduling: no sched-node lever applies.
// (mtx, 2026-11-13) Now 13 bytes (12 instructions) on main, the same square order. Unchanged or worse, as getter/member
// swaps (one symbol each): case 2's speed as m_vecMoveSpeed (12), CPlaceable::GetUp() for either up test or both
// (58-86 instructions).
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: operand order (commute log, line 125): `add
// (mul tv679) fd70 (mul tv687) 0370 (mul tv683) 0070`: a square's hash is 3*n*64 mod 65536, which wraps between tv682
// and tv683, so z (tv679) sorts first. With 4 or more C2 temporaries ahead of line 125 all three wrap and it's x, y, z:
// four `* 1.0f` bracket pairs in case 1's GetUp().z test MATCH (5 too; 1-2 don't). The original had 4+ more temporaries
// before the vehicle loop; Android's single `if`, a float local for the speed and `Int32 i;` at the top don't add any.
// (gp3a, 2026-11-12) Also tried: statement-level batch variants (adjacent swaps, sinks/hoists, tail-merge shapes,
// if/else arm swaps, call brackets per callee, accessor subsets, 1-7 valued-local probes): still 6 bytes.
// 6 bytes differ: the vehicle loop's Magnitude sums its squares y, z, x where the original sums x, y, z, though the same
// inline in the switch above matches. Nesting the tests, a copy or a reference to the speed, a float for the magnitude,
// CMaths::Sqrt of MagnitudeSqr, moving i and pVeh, and 0 to 63 declarations ahead of the file don't change it. The node is
// written out because CPtrListDoubleLink::Add has a `new`, so the logging compiler has no line for it and it stays a call
// where the original inlines it. Also tried (2026-11-11): the parentheses search, 1-8 valued-local probes, the squares
// written out in all six orders (cl gives the same code for each), Android's single `if`, m_vecMoveSpeed directly, and
// the 2D distance as a local, FromSubtract or CVector2D: still 6 bytes
// Also tried (p2c, 2026-11-12): each subset of the three Magnitude/Magnitude2D calls bracketed, `0.005f > ...`, a
// double 0.005, m_vecMoveSpeed, a CPhysical cast, a CVector copy: still 6 bytes.
// (na6, 2026-11-12) It is the valued-locals count, as a threshold: with N `int zzN = 0;` lines at the top of the body
// it is 6 bytes for N = 0 to 25 and matches for every N from 26 to 70 (docs/symptoms/2026-11-12-1540). So the original
// has at least 26 more valued locals somewhere, which no single local explains: look at whole inlines, such as the
// CPtrListDoubleLink::Add the original inlines and this writes out. A `__forceinline` copy of Add here gives other code
// (27 bytes, the function 0x28 shorter); Android's CMaths::Floor and ternary clamps are 382 bytes or more.
// (na11, 2026-11-12) Not the inlined Add: Android's `m_ListOfProcessedBuildings.Add(pBuilding)` stays a call, even
// `__forceinline`, as a callee with a `new` is only scored when the caller has EH (the original has none). Forced in
// with a test local with an out-of-line destructor it inlines, and the threshold is 22 probes with it and without it.
// It's C2's temporary numbering: the listing's tv numbers start at 819 for 0 to 25 probes, 851 for 26 to 57, 883 for
// 58 to 89 (a step every 32), and only the 819 band gives y, z, x; without the object loop they start at 670 and it's
// x, y, z. So the original has 6 or more symbols more (or enough fewer). Probes count anywhere in the body, and inside
// an inline's body; an empty inline's parameters, Android's `Int32 i;` and its single `if` don't move it
// (docs/symptoms/2026-11-12-1622).
// (lscan, 2026-11-14) Android's line table (columns = indent): the sector scan is one indent inside a
// `!FindPlayerVehicle(-1, false)` test (its `!` at column 7, the Y loop at 4) rather than after an early return, and the
// object block is one indent shallower than here (AddCoverPoint at 6: `pObject && z > 0.95f` in one test). Either or
// both: the same 13 bytes.
void CCover::Update()
{
    if (CReplay::Mode == 1)
        return;

    for (Int32 C = 0; C < 100; C++)
    {
        switch (m_aPoints[C].m_Type)
        {
        case 0:
            break;
        case 2:
            if (m_aPoints[C].m_pEntity == NULL)
            {
                m_aPoints[C].m_Type = 0;
                m_NumPoints--;
            }
            else if (((CPhysical *)m_aPoints[C].m_pEntity)->GetMoveSpeed().Magnitude() > 0.01f)
            {
                m_aPoints[C].m_Type = 0;
                m_NumPoints--;
            }
            break;
        case 1:
            if (m_aPoints[C].m_pEntity == NULL)
            {
                m_aPoints[C].m_Type = 0;
                m_NumPoints--;
            }
            else if (m_aPoints[C].m_pEntity->GetMatrix().GetUp().z < 0.9f)
            {
                m_aPoints[C].m_Type = 0;
                m_NumPoints--;
            }
            break;
        case 3:
            if (m_aPoints[C].m_pEntity == NULL)
            {
                m_aPoints[C].m_Type = 0;
                m_NumPoints--;
            }
            break;
        }
    }

    if ((CTimer::m_FrameCounter & 31) == 26)
    {
        CVehiclePool &VehiclePool = CPools::GetVehiclePool();
        Int32 i = VehiclePool.GetSize();
        while (i--)
        {
            CVehicle *pVeh = VehiclePool.GetSlot(i);
            if (pVeh && pVeh->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
            {
                if (pVeh->GetMoveSpeed().Magnitude() < 0.005f && pVeh->m_nVehicleFlags.bDoesProvideCover)
                {
                    if ((FindPlayerCoors(-1) - pVeh->GetPosition()).Magnitude2D() < 25.0f)
                    {
                        AddCoverPoint(2, pVeh, NULL, 0, 255);
                    }
                }
            }
        }
    }
    else if ((CTimer::m_FrameCounter & 31) == 28)
    {
        CObjectPool &Pool = CPools::GetObjectPool();
        Int32 i = Pool.GetSize();
        while (i--)
        {
            CObject *pObject = Pool.GetSlot(i);
            if (pObject)
            {
                if (pObject->GetMatrix().GetUp().z > 0.95f)
                {
                    bool bCanBeUsed = pObject->CanBeUsedToTakeCoverBehind();
                    if (bCanBeUsed)
                    {
                        if ((FindPlayerCoors(-1) - pObject->GetPosition()).Magnitude2D() < 25.0f)
                        {
                            AddCoverPoint(1, pObject, NULL, 0, 255);
                        }
                    }
                }
            }
        }
    }
    else if ((CTimer::m_FrameCounter & 7) == 5)
    {
        CPtrNode *pNode = m_ListOfProcessedBuildings.GetHeadPtr();
        while (pNode)
        {
            CPtrNode *pNextNode = pNode->GetNextPtr();
            CEntity *pBuilding = (CEntity *)pNode->GetPtr();

            if (!ShouldThisBuildingHaveItsCoverPointsCreated((CBuilding *)pBuilding))
            {
                RemoveCoverPointsForThisEntity(pBuilding);
                ((CPtrNodeDoubleLink *)pNode)->Remove(m_ListOfProcessedBuildings);
                delete (CPtrNodeDoubleLink *)pNode;
            }
            pNode = pNextNode;
        }

        if (FindPlayerVehicle(-1, false))
            return;

        float MinX = FindPlayerCoors(-1).x - 30.0f;
        float MinY = FindPlayerCoors(-1).y - 30.0f;
        float MaxX = FindPlayerCoors(-1).x + 30.0f;
        float MaxY = FindPlayerCoors(-1).y + 30.0f;

        Int32 MinSectorX = MAX((Int32)floor(MinX / 50.0f + 60.0f), 0);
        Int32 MinSectorY = MAX((Int32)floor(MinY / 50.0f + 60.0f), 0);
        Int32 MaxSectorX = MIN((Int32)floor(MaxX / 50.0f + 60.0f), 119);
        Int32 MaxSectorY = MIN((Int32)floor(MaxY / 50.0f + 60.0f), 119);

        CWorld::AdvanceCurrentScanCode();

        for (Int32 Y = MinSectorY; Y <= MaxSectorY; Y++)
        {
            for (Int32 X = MinSectorX; X <= MaxSectorX; X++)
            {
                CSector &Sector = CWorld::GetSector(X, Y);
                for (CPtrNodeSingleLink *pBNode = Sector.GetOverlapBuildingPtrList().GetHeadPtr(); pBNode;
                     pBNode = (CPtrNodeSingleLink *)pBNode->GetNextPtr())
                {
                    CBuilding *pBuilding = (CBuilding *)pBNode->GetPtr();
                    if (pBuilding->GetScanCode() != CWorld::GetCurrentScanCode())
                    {
                        pBuilding->SetScanCode(CWorld::GetCurrentScanCode());
                        if (ShouldThisBuildingHaveItsCoverPointsCreated(pBuilding))
                        {
                            if (!m_ListOfProcessedBuildings.IsMemberOfList(pBuilding))
                            {
                                FindCoverPointsForThisBuilding(pBuilding);
                                CPtrNodeDoubleLink *pNewNode = new CPtrNodeDoubleLink(pBuilding);
                                pNewNode->Add(m_ListOfProcessedBuildings);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}
#endif

void CCover::AddCoverPoint(Int32 Type, CEntity *pEntity, CVector *pCoors, Int8 Usage, UInt8 CoverDir)
{
    if (m_NumPoints >= 100)
        return;

    for (Int32 C = 0; C < 100; C++)
    {
        if (m_aPoints[C].m_Type == Type)
        {
            switch (m_aPoints[C].m_Type)
            {
            case 1:
                if (pEntity == m_aPoints[C].m_pEntity)
                    return;
                break;
            case 2:
                if (pEntity == m_aPoints[C].m_pEntity)
                    return;
                break;
            case 3:
                if (*pCoors == m_aPoints[C].m_Coors)
                    return;
                break;
            }
        }

        if (m_aPoints[C].m_Type != 0)
        {
            CVector Coors;
            if (pCoors)
                Coors = *pCoors;
            else if (pEntity)
                Coors = pEntity->GetPosition();

            if ((m_aPoints[C].m_Coors - Coors).Magnitude() < 0.8f)
                return;

            if ((m_aPoints[C].m_Coors - Coors).Magnitude() < 2.0f)
            {
                UInt8 DirDiff = m_aPoints[C].m_CoverDirection - CoverDir;
                if (DirDiff < 32 || DirDiff > 223)
                    return;
            }
        }
    }

    Int32 Slot = 0;
    while (m_aPoints[Slot].m_Type != 0)
        Slot++;

    m_aPoints[Slot].m_Type = Type;
    m_aPoints[Slot].m_CoverDirection = CoverDir;
    m_aPoints[Slot].m_Usage = Usage;
    m_NumPoints++;

    for (Int32 C = 0; C < 2; C++)
    {
        m_aPoints[Slot].m_pPedsUsingThisCover[C] = NULL;
    }

    m_aPoints[Slot].m_pEntity = pEntity;
    if (pEntity)
    {
        if (pEntity->GetIsTypeBuilding() && pEntity->GetIplIndex() == 0)
        {
        }
        else
        {
            pEntity->RegisterReference(&m_aPoints[Slot].m_pEntity);
        }
    }

    if (pCoors)
    {
        m_aPoints[Slot].m_Coors = *pCoors;
    }
}

void CCover::RemoveCoverPointsForThisEntity(CEntity *pEntity)
{
    for (Int32 C = 0; C < 100; C++)
    {
        if (m_aPoints[C].m_Type != 0)
        {
            if (pEntity == m_aPoints[C].m_pEntity)
            {
                if (m_aPoints[C].m_pEntity)
                    m_aPoints[C].m_pEntity->CleanUpOldReference(&m_aPoints[C].m_pEntity);
                m_aPoints[C].m_Type = 0;
                m_aPoints[C].m_pEntity = NULL;
                m_NumPoints--;
            }
        }
    }
}

void CCover::FindCoverPointsForThisBuilding(CBuilding *pBuilding)
{
    CBaseModelInfo *pModelInfo = CModelInfo::GetModelInfo(pBuilding->GetModelIndex());

    Int32 NumEffects = pModelInfo->GetNum2dEffects();
    for (int32 C = 0; C < NumEffects; C++)
    {
        C2dEffect *pEffect = pModelInfo->Get2dEffect(C);

        if (pEffect->m_type == ET_COVERPOINT)
        {
            CVector Temp(pEffect->attr.c.DirOfCoverX, pEffect->attr.c.DirOfCoverY, 0.0f);
            UInt8 Dir = FindDirFromVector(Multiply3x3(pBuilding->GetMatrix(), Temp));
            CVector Coors = pBuilding->GetMatrix() * pEffect->m_posn;
            AddCoverPoint(3, pBuilding, &Coors, pEffect->attr.c.Usage, Dir);
        }
    }
}

CVector CCover::FindVectorFromFirstToMissingVertex(CColTriangle *pTriangle, Int32 *pSharedVert, CVector *pVertices)
{
    Int32 MissingVert;

    if (pTriangle->m_nIndex1 != pSharedVert[0] && pTriangle->m_nIndex1 != pSharedVert[1])
    {
        MissingVert = pTriangle->m_nIndex1;
    }
    else if (pTriangle->m_nIndex2 != pSharedVert[0] && pTriangle->m_nIndex2 != pSharedVert[1])
    {
        MissingVert = pTriangle->m_nIndex2;
    }
    else
    {
        MissingVert = pTriangle->m_nIndex3;
    }

    return pVertices[MissingVert] - pVertices[pSharedVert[0]];
}

float CCover::CalculateHorizontalSize(CColTriangle *pTriangle, CVector *pVertices)
{
    float MinX, MinY, MaxX, MaxY;

    MinX = MaxX = pVertices[pTriangle->m_nIndex1].x;
    MinY = MaxY = pVertices[pTriangle->m_nIndex1].y;

    MinX = MIN(MinX, pVertices[pTriangle->m_nIndex2].x);
    MinX = MIN(MinX, pVertices[pTriangle->m_nIndex3].x);
    MaxX = MAX(MaxX, pVertices[pTriangle->m_nIndex2].x);
    MaxX = MAX(MaxX, pVertices[pTriangle->m_nIndex3].x);
    MinY = MIN(MinY, pVertices[pTriangle->m_nIndex2].y);
    MinY = MIN(MinY, pVertices[pTriangle->m_nIndex3].y);
    MaxY = MAX(MaxY, pVertices[pTriangle->m_nIndex2].y);
    MaxY = MAX(MaxY, pVertices[pTriangle->m_nIndex3].y);

    return CMaths::Sqrt((MaxX - MinX) * (MaxX - MinX) + (MaxY - MinY) * (MaxY - MinY));
}

void CCover::Find2HighestPoints(CColTriangle *pTriangle, CVector *pVertices, Int32 &Vertex1, Int32 &Vertex2)
{
    if (pVertices[pTriangle->m_nIndex1].z < pVertices[pTriangle->m_nIndex2].z &&
        pVertices[pTriangle->m_nIndex1].z < pVertices[pTriangle->m_nIndex3].z)
    {
        Vertex1 = pTriangle->m_nIndex2;
        Vertex2 = pTriangle->m_nIndex3;
    }
    else if (pVertices[pTriangle->m_nIndex2].z < pVertices[pTriangle->m_nIndex1].z &&
             pVertices[pTriangle->m_nIndex2].z < pVertices[pTriangle->m_nIndex3].z)
    {
        Vertex1 = pTriangle->m_nIndex1;
        Vertex2 = pTriangle->m_nIndex3;
    }
    else
    {
        Vertex1 = pTriangle->m_nIndex1;
        Vertex2 = pTriangle->m_nIndex2;
    }
}

bool CCover::DoLineCheckWithinObject(CColTriangle *pTriangles, Int32 NumTriangles, CVector *pVertices,
                                     CVector *pNormals, CVector Point1, CVector Point2)
{
    CVector Point, Cross1, Cross2, Cross3;
    float Dot1, Dot2, W, Side1, Side2, Side3;
    CColTriangle *pTriangle;

    for (Int32 C = 0; C < NumTriangles; C++)
    {
        pTriangle = &pTriangles[C];

        Dot1 = DotProduct(Point1 - pVertices[pTriangle->m_nIndex1], pNormals[C]);
        Dot2 = DotProduct(Point2 - pVertices[pTriangle->m_nIndex1], pNormals[C]);

        if (Dot1 * Dot2 < 0.0f)
        {
            W = ABS(Dot1) / (ABS(Dot1) + ABS(Dot2));
            Point = (Point2 * W) + (Point1 * (1.0f - W));

            Cross1 = CrossProduct(Point - pVertices[pTriangle->m_nIndex1],
                                  pVertices[pTriangle->m_nIndex2] - pVertices[pTriangle->m_nIndex1]);
            Side1 = DotProduct(Cross1, pNormals[C]);

            Cross2 = CrossProduct(Point - pVertices[pTriangle->m_nIndex2],
                                  pVertices[pTriangle->m_nIndex3] - pVertices[pTriangle->m_nIndex2]);
            Side2 = DotProduct(Cross2, pNormals[C]);

            if (Side1 * Side2 > 0.0f)
            {
                Cross3 = CrossProduct(Point - pVertices[pTriangle->m_nIndex3],
                                      pVertices[pTriangle->m_nIndex1] - pVertices[pTriangle->m_nIndex3]);
                Side3 = DotProduct(Cross3, pNormals[C]);

                if (Side1 * Side3 > 0.0f)
                    return true;
            }
        }
    }

    return false;
}

bool CCover::ShouldThisBuildingHaveItsCoverPointsCreated(CBuilding *pBuilding)
{
    float Dist = (pBuilding->GetBoundCentre() - FindPlayerCoors(-1)).Magnitude();

    if (Dist < CModelInfo::GetModelInfo(pBuilding->GetModelIndex())->GetColModel().GetBoundRadius() + 30.0f)
    {
        return true;
    }

    return false;
}

// The line table puts the non-attack test (895) before the attack one (903) and leaves lines 890-891 between the
// range test and the bForAttack test: the two target distances are computed there (PedToTarget first, the DWARF's
// order) and sunk into the attack arm; the macro ABS (no CMaths::Abs in the DWARF) at 884
CCoverPoint *CCover::FindAndReserveCoverPoint(CPed *pPed, CVector &TargetCoors, bool bForAttack)
{
    CVector PointCoors;
    Int32 BestCoverPoint = -1;
    float ClosestDist = 99999.9f;
    float Distance_PointToPed;
    float Distance_PedToTarget;
    float Distance_PointToTarget;

    for (Int32 C = 0; C < 100; C++)
    {
        RemoveCoverPointIfEntityLost(&m_aPoints[C]);

        if (m_aPoints[C].CanAccomodateAnotherPed())
        {
            switch (m_aPoints[C].m_Type)
            {
            case 1:
            case 2:
                PointCoors = m_aPoints[C].m_pEntity->GetPosition();
                break;
            case 3:
                PointCoors = m_aPoints[C].m_Coors;
                break;
            }

            if (m_aPoints[C].m_Type != 3 ||
                DotProduct(FindVectorFromDir(m_aPoints[C].m_CoverDirection), TargetCoors - m_aPoints[C].m_Coors) > 0.0f)
            {
                if (ABS(pPed->GetPosition().z - PointCoors.z) < 4.0f)
                {
                    Distance_PointToPed = (pPed->GetPosition() - PointCoors).Magnitude2D();
                    if (Distance_PointToPed < 15.0f)
                    {
                        Distance_PedToTarget = (pPed->GetPosition() - TargetCoors).Magnitude2D();
                        Distance_PointToTarget = (PointCoors - TargetCoors).Magnitude2D();

                        if (!bForAttack)
                        {
                            if (Distance_PointToPed < ClosestDist)
                            {
                                ClosestDist = Distance_PointToPed;
                                BestCoverPoint = C;
                            }
                        }
                        else
                        {
                            if (Distance_PointToPed < ClosestDist &&
                                (Distance_PointToTarget < Distance_PedToTarget + 4.0f))
                            {
                                ClosestDist = Distance_PointToPed;
                                BestCoverPoint = C;
                            }
                        }
                    }
                }
            }
        }
    }

    if (BestCoverPoint >= 0)
    {
        m_aPoints[BestCoverPoint].ReserveCoverPointForPed(pPed);
        return &m_aPoints[BestCoverPoint];
    }

    return NULL;
}

bool CCover::FindCoordinatesCoverPoint(CCoverPoint *pCoverPoint, CPed *pPed, CVector &TargetCoors, CVector &ResultCoors)
{
    bool bPedFound = false;
    for (Int32 C = 0; C < 2; C++)
    {
        if (pCoverPoint->m_pPedsUsingThisCover[C] == pPed)
            bPedFound = true;
    }

    if (bPedFound)
    {
        switch (pCoverPoint->m_Type)
        {
        case 1:
        {
            CEntity *pEntity = pCoverPoint->m_pEntity;
            if (pEntity == NULL)
                return false;

            CColModel &ColModel = CModelInfo::GetModelInfo(pEntity->GetModelIndex())->GetColModel();
            float Size = MAX(ColModel.GetBoundBoxMax().x, ColModel.GetBoundBoxMax().y) + 0.4f;
            CVector Dir = TargetCoors - pEntity->GetPosition();
            Dir.z = 0.0f;
            Dir.Normalise();
            ResultCoors = pEntity->GetPosition() - Size * Dir;
            return true;
        }
        case 2:
        {
            CVehicle *pVehicle = (CVehicle *)pCoverPoint->m_pEntity;
            if (pVehicle == NULL)
                return false;

            CPointList PointList;
            CColModel &ColModel = CModelInfo::GetModelInfo(pVehicle->GetModelIndex())->GetColModel();
            CFormation::FindCoverPointsBehindBox(&PointList, TargetCoors, &pVehicle->GetMatrix(),
                                                 &ColModel.GetBoundSphere().m_vecCentre, &ColModel.GetBoundBoxMin(),
                                                 &ColModel.GetBoundBoxMax(), 1000000.0f);
            if (PointList.m_nPoints == 2)
            {
                if ((PointList.m_aPoints[0] - pPed->GetPosition()).Magnitude2D() <
                    (PointList.m_aPoints[1] - pPed->GetPosition()).Magnitude2D())
                    ResultCoors = PointList.m_aPoints[0];
                else
                    ResultCoors = PointList.m_aPoints[1];
                return true;
            }
            return false;
        }
        case 3:
            ResultCoors = pCoverPoint->m_Coors;
            return true;
        }
    }

    return false;
}

UInt8 CCover::FindDirFromVector(CVector Dir)
{
    return CMaths::ATan2(-Dir.x, Dir.y) * (256.0f / TWOPI);
}

CVector CCover::FindVectorFromDir(UInt8 Dir)
{
    CVector Result;

    Result.z = 0.0f;
    float Angle = Dir * (TWOPI / 256.0f);

    Result.x = -CMaths::Sin(Angle);
    Result.y = CMaths::Cos(Angle);

    return Result;
}

void CCover::RemoveCoverPointIfEntityLost(CCoverPoint *pPoint)
{
    switch (pPoint->m_Type)
    {
    case 1:
    case 2:
    case 3:
        if (pPoint->m_pEntity == NULL)
        {
            pPoint->m_Type = 0;
            m_NumPoints--;
        }
        break;
    }
}

bool CCover::DoesCoverPointStillProvideCover(CCoverPoint *pPoint, CVector TargetCoors)
{
    if (pPoint == NULL)
        return false;

    RemoveCoverPointIfEntityLost(pPoint);

    if (pPoint->m_Type == 0)
        return false;

    if (pPoint->m_Type == 3)
    {
        if (DotProduct(FindVectorFromDir(pPoint->m_CoverDirection), TargetCoors - pPoint->m_Coors) > 0.0f)
            return true;
        return false;
    }

    return true;
}

bool CCoverPoint::CanAccomodateAnotherPed()
{
    switch (m_Type)
    {
    case 0:
        return false;
    case 2:
        return m_pPedsUsingThisCover[0] == NULL || m_pPedsUsingThisCover[1] != NULL;
    default:
        return m_pPedsUsingThisCover[0] == NULL;
    }
}

void CCoverPoint::ReserveCoverPointForPed(CPed *pPed)
{
    for (Int32 C = 0; C < 2; C++)
    {
        if (m_pPedsUsingThisCover[C] == pPed)
            return;
        if (m_pPedsUsingThisCover[C] == NULL)
        {
            m_pPedsUsingThisCover[C] = pPed;
            pPed->RegisterReference((CEntity **)&m_pPedsUsingThisCover[C]);
            return;
        }
    }
}

void CCoverPoint::ReleaseCoverPointForPed(CPed *pPed)
{
    for (Int32 C = 0; C < 2; C++)
    {
        if (m_pPedsUsingThisCover[C] == pPed)
        {
            if (m_pPedsUsingThisCover[C])
                m_pPedsUsingThisCover[C]->CleanUpOldReference((CEntity **)&m_pPedsUsingThisCover[C]);
            m_pPedsUsingThisCover[C] = NULL;
        }
    }
}
