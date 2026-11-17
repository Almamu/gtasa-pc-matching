#include "PedGeometryAnalyser.h"
#include <float.h>
#include "Ped.h"
#include "PedGroup.h"
#include "PedIntelligence.h"
#include "copped.h"
#include "../Collision/ColLine.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColPoint.h"
#include "../Collision/ColSphere.h"

#include "../Control/Route.h"
#include "../Core/Entity.h"
#include "../Core/Physical.h"
#include "../Core/Pools.h"
#include "../Core/SurfaceTable.h"
#include "../Core/World.h"
#include "../Interiors/InteriorManager.h"
#include "../Maths/Maths.h"
#include "../Maths/Vector.h"
#include "../Maths/Vector2D.h"
#include "../Maths/matrix.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Task/Task.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/WaterLevel.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (8510f0-851190, #383)
#include "../Vehicles/handlingMgr.h"

inline CBoundingBox &CBaseModelInfo::GetBoundingBox()
{
    return *m_pColModel;
}

inline float CEntity::GetBoundRadius() const
{
    return CModelInfo::GetBoundingBox(m_nModelIndex).GetBoundRadius();
}

class CCollision
{
public:
    static bool TestLineOfSight(const CColLine &line, const CMatrix &mat, CColModel &colModel, bool bSeeThroughStuff,
                                bool bShootThroughStuff);
};

const bool CPedGeometryAnalyser::ms_bUseEntityBoundsCaching = false;
const bool CPedGeometryAnalyser::ms_bUseLineOfSightCaching = false;
const bool CPedGeometryAnalyser::ms_bDisplayProfilingInfo = false;
const float CPedGeometryAnalyser::ms_fTargetRange = 40.0f;
const float CPedGeometryAnalyser::ms_fInAirOffset = 1.5f;
const float CPedGeometryAnalyser::ms_fClearTargetSearchDistance = 5.0f;
float CPedGeometryAnalyser::ms_fPedNominalRadius = 0.35f;

// Android's, empty there too and at the same place: the file's first function, with no callers (5f13e0)
void ResetDebugPedAICounters()
{
}

int CPedGeometryAnalyser::ComputePedShotSide(const CPed &ped, const CVector &ShotOrigin)
{
    // Android assigns x and y one at a time; the PC code computes both GetPosition()s under one m_pMat test before
    // either subtraction, as constructor arguments do
    CVector2D vec2DPedDist(ShotOrigin.x - ped.GetPosition().x, ShotOrigin.y - ped.GetPosition().y);

    float theta = CMaths::ATan2(-vec2DPedDist.x, vec2DPedDist.y);

    float angle = theta - ped.m_fCurrentHeading;

    angle += PI / 4.0f;

    if (angle < 0.0f)
        angle += TWOPI;

    int quadrant = angle / HALFPI;

    return quadrant;
}

int CPedGeometryAnalyser::ComputePedHitSide(const CPed &ped, const CPhysical &physical)
{
    return ComputePedHitSide(ped, physical.m_vecMoveSpeed);
}

int CPedGeometryAnalyser::ComputePedHitSide(const CPed &ped, const CVector &vHitVel)
{
    CVector vPhysicalDir;
    vPhysicalDir.FromMultiply(vHitVel, -1.0f);
    vPhysicalDir.Normalise();

    CVector vPedDirs[4];
    ComputeEntityDirs(ped, vPedDirs);

    float fBestDot = -1.0f;
    int iDir;
    for (int i = 0; i < 4; i++)
    {
        const float fDot = DotProduct(vPhysicalDir, vPedDirs[i]);
        if (fDot >= fBestDot)
        {
            fBestDot = fDot;
            iDir = i;
        }
    }
    return iDir;
}

int CPedGeometryAnalyser::ComputeEntityHitSide(const CPed &ped, CEntity &entity)
{
    return ComputeEntityHitSide(ped.GetPosition(), entity);
}

int CPedGeometryAnalyser::ComputeEntityHitSide(const CVector &vPos, CEntity &entity)
{
    CVector normals[4];
    float ds[4];
    ComputeEntityBoundingBoxSegmentPlanes(vPos.z, entity, normals, ds);
    return ComputeEntityHitSide(vPos, normals, ds);
}

int CPedGeometryAnalyser::ComputeEntityHitSide(const CVector &vPos, const CVector *segmentplane_normals,
                                               const float *segmentplane_ds)
{
    // the PC code counts the sides modulo 4 from i + 4, as ComputeRouteRoundEntityBoundingBox does, and returns that
    int iDir = 0;
    int i;
    for (i = 0; i < 4; i++)
    {
        const int i0 = (i + 4 - 1) % 4;
        const int i1 = (i + 4) % 4;
        float f0 = DotProduct(vPos, segmentplane_normals[i0]);
        f0 += segmentplane_ds[i0];
        float f1 = DotProduct(vPos, segmentplane_normals[i1]);
        f1 += segmentplane_ds[i1];
        if (f0 >= 0.0f && f1 < 0.0f)
        {
            iDir = i1;
            break;
        }
    }
    return iDir;
}

void CPedGeometryAnalyser::ComputeEntityDirs(const CEntity &entity, CVector *dirs)
{
    CVector vEntityForward = entity.GetForward();
    CVector vEntityRight = entity.GetRight();
    dirs[0] = vEntityForward;
    dirs[1].FromMultiply(vEntityRight, -1.0f);
    dirs[2].FromMultiply(vEntityForward, -1.0f);
    dirs[3] = vEntityRight;
}

void CPedGeometryAnalyser::ComputeEntityBoundingBoxCentre(const float fHeight, CEntity &entity, CVector &vCentre)
{
    ComputeEntityBoundingBoxCentreUncachedAll(fHeight, entity, vCentre);
}

void CPedGeometryAnalyser::ComputeEntityBoundingBoxCentreUncachedAll(float fHeight, CEntity &entity, CVector &vCentre)
{
    CVector corners[4];
    ComputeEntityBoundingBoxCorners(fHeight, entity, corners);
    ComputeEntityBoundingBoxCentreUncached(fHeight, corners, vCentre);
}

void CPedGeometryAnalyser::ComputeEntityBoundingBoxCentreUncached(const float fHeight, const CVector *corners,
                                                                  CVector &vCentre)
{
    vCentre.x = vCentre.y = 0.0f;
    vCentre.z = fHeight;
    for (int i = 0; i < 4; i++)
    {
        vCentre.x += corners[i].x;
        vCentre.y += corners[i].y;
    }
    vCentre.x *= 0.25f;
    vCentre.y *= 0.25f;
}

void CPedGeometryAnalyser::ComputeEntityBoundingBoxCorners(const float fHeight, CEntity &entity, CVector *corners)
{
    ComputeEntityBoundingBoxCornersUncached(fHeight, entity, corners);
}

#ifdef NONMATCHING
// (bbc, 2026-11-17) MainVecPerp is now written ahead of the two ABS sums (Android has it after them, and libGTASA has no
// row for it either way, as asm27 says): 409 -> 181 bytes, and the `fld; fchs; fstp` and every corner store fall into the original's places. What's left is the two
// sphere-loop SIB swaps (5f2213, 5f230d/5f2310, asm14's rank note) and `lea ecx, [esp + 60h]` (&center for
// world_center.FromMultiply), which cl schedules at the top of the join block (5f23d7) where the original has it right
// before its `push ecx`, between the z member's `fmul` and `fstp`. For that lea, tried: `0.5f * (...)`, `(bbmin +
// bbmax)`, brackets round the whole product, `const CVector center`, `/ 2.0f` (+4), `center = ...` after the declaration
// and `center *= 0.5f` (both much worse), the temporary passed straight to FromMultiply (much worse), world_center
// declared first or at the block's top, and the lengths and sizes as plain `float` (the DWARF's): no change. Removing
// the else block's own `int i;` fixes both SIB swaps but flips three other operand orders (200 bytes); moving it first
// among that block's locals changes nothing.
// (asm27, 2026-11-16) With registers and esp slots masked: 34 lines, and none is a statement difference. The original
// has MainVecPerp's `fld; fchs; fstp` between the Offset blocks' last store and the ABS tests, where this has it after
// them, though libGTASA has no row for MainVecPerp between 517/518 (the ABS sums) and 521 (corners[0]). The rest is the
// corners' stores (`lea [.. + 0ch]`, `+ 18h`, `+ 24h` and the member copies) scheduled at other places, and the
// sphere loop's `lea`. No change made.
// (steam3, 2026-11-14) Steam's VC10 build (60ddc0, `likely` pair: same calls and shape, 1099 against 1093 instructions)
// stores the FLT_MAX bounds before it computes ped_base and ped_top, and sums OffsetWidth as Android writes it
// (Width1 + Width2): both written so, VC10 166 -> 148 against Steam and cl 13 29 -> 23 masked. The rest of VC10's
// difference is x87 operand order in the Offset products and the corners (Steam loads the matrix member first); a
// greedy search over every Offset statement's operand and term orders (VC10 only) found nothing better, and the
// statements are Android's columns, so that looks like the compilers', not the source.
// the setup of the object branch differs: the original keeps the FLT_MAX vectors in stack slots and has a word test in ax
// Also tried (nslot, 2026-11-12): every block-scope local declared at the function's top (all at once and one at a
// time), each function-scope local moved into the innermost block that holds its uses or into a block of its own,
// class-type locals declared and then assigned, and chained assignments split: no change.
// (ch17, 2026-11-13) The height test reads a constant of the file, not the 6.0f literal: 86c6a8, right after
// ms_fTargetRange (86c69c), ms_fInAirOffset (86c6a0) and ms_fClearTargetSearchDistance (86c6a4). Android folds it and
// has no name for it, so it's a placeholder, defined here while only the draft reads it.
// (free3, 2026-11-13) 2487 -> 2265 bytes. The FLT_MAX bounds are immediates stored straight into bbmin's and bbmax's
// members z, y, x (no temporary), which is a chained assignment, not Android's CVector(...) copies. What's left is
// mostly the twelve Min/Max updates: the original stores in BOTH outcomes (`jp L; fstp st(0); fld [bbmin.x]; L: fstp
// [bbmin.x]`), where CMaths::Min's `?:` lets cl turn `x = Min(x, v)` into a conditional store. A Min/Max written as
// `if (a < b) return a; return b;` gives exactly the original's code (411 bytes left, bbmin in the original's slot,
// then a commuted lea and the corners' float order), but that body in Maths.h breaks matched functions elsewhere,
// and the `?:`, swapped-operand, MIN/MAX-macro and reference-returning forms all make the conditional store. So the
// original's update here is some other inline (a box-extending helper?) that nothing else in the binary shows yet.
// (minmax, 2026-11-14) It's CMaths::Min/Max after all: libGTASA's rows show the original's Min and Max ARE that if
// and two returns (FAKEMATCH #2426). With them in Maths.h this draft goes from 186 to 41 masked differences.
// (solo38, 2026-11-14) Maths.h has them now: 2265 bytes to 411.
// (x8g, 2026-11-14) line-diff (line-diff-fixup's text) has only spacing left: every line pairs with the original's in
// order with the same columns, and the DWARF's inlines (GetMatrix, GetColModel, GetModelIndex, GetCollisionData,
// GetType, the twelve CMaths::Min/Max, the CVector operators) are all called here, so no missing getter or node. The
// 29 masked hunks: two `lea`/`fld` SIB swaps (5f2213, 5f230d: SecuROM's, the function is rewritten), bbmax's
// `fld [G]; fadd [local]` operand order, a `lea ecx, [esp + 60h]` and two stores' places, MainVecPerp's
// `fld; fchs; fstp` scheduled ahead of the corners' loads in the original, and two float slots ([esp + 14h] and
// [esp + 18h]) read the other way round in the corners.
// (asm14, 2026-11-16) The commute log has the sphere loop's address after strength reduction as `add tv2068
// [tv1376+0]`, ranks 0x500 against 0x0008: the induction temporary (i * 20, ebx) outranks the m_pSphereArray load, so
// it's the base. The original's array-first order needs tv2068 at a multiple of 1024 (rank 0: 20 temporaries fewer
// ahead of it, or 1004 more). Not tried, as the other hunks are still open.
// (asm12, 2026-11-16) Correction to x8g: the two SIB swaps aren't SecuROM's. It patched only one instruction of this
// function, the `sub esp, 84h` at 5f1fa0 (`nop; jmp` to its stub in the cracked exe, config/rewritten.csv
// 5f1fa0-5f1fa6), which this draft already gives; everywhere else a patched function is cl's byte for byte (#2526's
// table), so `lea eax, [edx + ebx]` (5f2213) and `fld [edx + ebx]; lea ecx, [edx + ebx]` (5f230d) are cl's operand
// order (the sphere loop's array pointer as the base), real differences like the rest, and not --equivalent's.
// (asm23, 2026-11-16) libGTASA's column gaps give the original's operand orders in three places where they differ from
// Android's. Each OffsetWidth1 line has `MainVec.x * mat.yy` (or `mat.yx`) first: the multiply is at 484/497/510:41,
// 3 characters later than `mat.yy *` gives. Each TotalSize line is `float TotalSizeX = LengthXProj * SizeBBX * 2.0f;`:
// the multiply is at 466:34 and the doubling at :44. The sizes and lengths are plain `float` in the DWARF. The middle
// operator of each Offset line has 3 characters on each side (aligned text, no room for brackets). All of these
// together leave the draft at 23 masked, as cl ranks the operands of a `*` or `+` itself, so none is applied.
// (dA, 2026-11-16) Pass 18's levers have no site here. Every DWARF local is declared in this text at its block (the
// function's `i`, which the DWARF has as const 0, is the corners loop's), the inlined operators sit on the lines this
// text has them on (462, 479-480, 492-493, 505-506, 521-524; the corners' two products once each, as clang's CSE leaves
// them), and the DWARF's `int i;` is at 395 with the box loop's row at 396, so the FLT_MAX stores have no line after the
// locals as in Android's text: they're in the row-less 381-388, ahead of ped_base (389), as written here. Both sphere-loop swaps (5f2213, 5f230d) come from the same
// address after strength reduction (array + i * 20, reloaded from pColData after FromMultiply), so it stays by index.
// (bb2, 2026-11-16) The other hunk: center's `lea ecx, [esp + 60h]` for FromMultiply, which the original has just
// before its `push ecx` (after the last centre product, ahead of that product's `fstp`), comes out second in the
// radius block here, and the 4 bytes shift the rest. It stays there with the sum's operands turned round, `0.5f *` first,
// `const`, world_center declared first, and the centre moved ahead of the SizeBB lines (179 bytes, the same 65 lines).
// Passing the sum to FromMultiply as a temporary is 2681. No change made.
static const float unk_86c6a8 = 6.0f;

bool CPedGeometryAnalyser::ComputeEntityBoundingBoxCornersUncached(const float fHeight, CEntity &entity,
                                                                   CVector *corners)
{
    CVector bbmin, bbmax;
    int i;

    if (entity.GetType() == ENTITY_TYPE_BUILDING && entity.m_nFlags.bIsTempBuilding &&
        g_interiorMan.GetBoundingBox(&entity, corners))
    {
        for (i = 0; i < 4; i++)
            corners[i].z = fHeight;
        return true;
    }

    {
        const CMatrix &mat = entity.GetMatrix();
        CColModel &colModel = CModelInfo::GetColModel(entity.GetModelIndex());
        CCollisionData *pColData = colModel.GetCollisionData();

        bool is_tall = colModel.GetBoundBox().m_vecMax.z - colModel.GetBoundBox().m_vecMin.z > unk_86c6a8;

        if (entity.GetType() != ENTITY_TYPE_OBJECT || pColData == NULL || !is_tall ||
            (!pColData->m_nNoOfBoxes && !pColData->m_nNoOfSpheres))
        {
            bbmin = colModel.GetBoundBox().m_vecMin;
            bbmax = colModel.GetBoundBox().m_vecMax;
        }
        else
        {
            bbmin.x = bbmin.y = bbmin.z = FLT_MAX;
            bbmax.x = bbmax.y = bbmax.z = -FLT_MAX;

            float ped_base = fHeight - 1.0f;
            float ped_top = fHeight + 1.0f;
            CVector wld_min, wld_max;
            CVector sphere_min, sphere_max;
            int i;

            for (i = 0; i < pColData->m_nNoOfBoxes; i++)
            {
                wld_min.FromMultiply(mat, pColData->m_pBoxArray[i].m_vecMin);
                wld_max.FromMultiply(mat, pColData->m_pBoxArray[i].m_vecMax);

                if (wld_min.z < ped_base && wld_max.z < ped_base)
                    continue;
                if (wld_min.z > ped_top && wld_max.z > ped_top)
                    continue;

                bbmin.x = CMaths::Min(bbmin.x, pColData->m_pBoxArray[i].m_vecMin.x);
                bbmin.y = CMaths::Min(bbmin.y, pColData->m_pBoxArray[i].m_vecMin.y);
                bbmin.z = CMaths::Min(bbmin.z, pColData->m_pBoxArray[i].m_vecMin.z);
                bbmax.x = CMaths::Max(bbmax.x, pColData->m_pBoxArray[i].m_vecMax.x);
                bbmax.y = CMaths::Max(bbmax.y, pColData->m_pBoxArray[i].m_vecMax.y);
                bbmax.z = CMaths::Max(bbmax.z, pColData->m_pBoxArray[i].m_vecMax.z);
            }

            for (i = 0; i < pColData->m_nNoOfSpheres; i++)
            {
                sphere_min = pColData->m_pSphereArray[i].m_vecCentre;
                sphere_min.x -= pColData->m_pSphereArray[i].m_fRadius;
                sphere_min.y -= pColData->m_pSphereArray[i].m_fRadius;
                sphere_min.z -= pColData->m_pSphereArray[i].m_fRadius;
                sphere_max = pColData->m_pSphereArray[i].m_vecCentre;
                sphere_max.x += pColData->m_pSphereArray[i].m_fRadius;
                sphere_max.y += pColData->m_pSphereArray[i].m_fRadius;
                sphere_max.z += pColData->m_pSphereArray[i].m_fRadius;

                wld_min.FromMultiply(mat, sphere_min);
                wld_max.FromMultiply(mat, sphere_max);

                if (wld_min.z < ped_base && wld_max.z < ped_base)
                    continue;
                if (wld_min.z > ped_top && wld_max.z > ped_top)
                    continue;

                bbmin.x = CMaths::Min(bbmin.x, pColData->m_pSphereArray[i].m_vecCentre.x -
                                                   pColData->m_pSphereArray[i].m_fRadius);
                bbmin.y = CMaths::Min(bbmin.y, pColData->m_pSphereArray[i].m_vecCentre.y -
                                                   pColData->m_pSphereArray[i].m_fRadius);
                bbmin.z = CMaths::Min(bbmin.z, pColData->m_pSphereArray[i].m_vecCentre.z -
                                                   pColData->m_pSphereArray[i].m_fRadius);
                bbmax.x = CMaths::Max(bbmax.x, pColData->m_pSphereArray[i].m_vecCentre.x +
                                                   pColData->m_pSphereArray[i].m_fRadius);
                bbmax.y = CMaths::Max(bbmax.y, pColData->m_pSphereArray[i].m_vecCentre.y +
                                                   pColData->m_pSphereArray[i].m_fRadius);
                bbmax.z = CMaths::Max(bbmax.z, pColData->m_pSphereArray[i].m_vecCentre.z +
                                                   pColData->m_pSphereArray[i].m_fRadius);
            }
        }

        bbmin.x -= ms_fPedNominalRadius;
        bbmin.y -= ms_fPedNominalRadius;
        bbmin.z -= ms_fPedNominalRadius;
        bbmax.x += ms_fPedNominalRadius;
        bbmax.y += ms_fPedNominalRadius;
        bbmax.z += ms_fPedNominalRadius;

        const float LengthXProj = mat.xx * mat.xx + mat.yx * mat.yx;
        const float LengthYProj = mat.xy * mat.xy + mat.yy * mat.yy;
        const float LengthZProj = mat.xz * mat.xz + mat.yz * mat.yz;

        const float SizeBBX = (bbmax.x - bbmin.x) * 0.5f;
        const float SizeBBY = (bbmax.y - bbmin.y) * 0.5f;
        const float SizeBBZ = (bbmax.z - bbmin.z) * 0.5f;

        CVector center = (bbmax + bbmin) * 0.5f;
        CVector world_center;
        world_center.FromMultiply(mat, center);

        const float TotalSizeX = SizeBBX * LengthXProj * 2.0f;
        const float TotalSizeY = SizeBBY * LengthYProj * 2.0f;
        const float TotalSizeZ = SizeBBZ * LengthZProj * 2.0f;

        float OffsetLength, OffsetLength1, OffsetLength2;
        float OffsetWidth, OffsetWidth1, OffsetWidth2;
        CVector MainVec, MainVecPerp;
        CVector HigherPoint, LowerPoint;

        if (TotalSizeX > TotalSizeY && TotalSizeX > TotalSizeZ)
        {
            MainVec = CVector(mat.xx, mat.yx, 0.0f);
            HigherPoint = world_center + SizeBBX * MainVec;
            LowerPoint = world_center - SizeBBX * MainVec;
            MainVec.Normalise();

            OffsetLength1 = SizeBBY * (MainVec.y * mat.yy + MainVec.x * mat.xy);
            OffsetWidth1 = SizeBBY * (mat.yy * MainVec.x - MainVec.y * mat.xy);
            OffsetLength2 = SizeBBZ * (MainVec.y * mat.yz + MainVec.x * mat.xz);
            OffsetWidth2 = SizeBBZ * (MainVec.x * mat.yz - MainVec.y * mat.xz);
        }
        else if (TotalSizeY > TotalSizeZ)
        {
            MainVec = CVector(mat.xy, mat.yy, 0.0f);
            HigherPoint = world_center + SizeBBY * MainVec;
            LowerPoint = world_center - SizeBBY * MainVec;
            MainVec.Normalise();

            OffsetLength1 = SizeBBX * (MainVec.y * mat.yx + MainVec.x * mat.xx);
            OffsetWidth1 = SizeBBX * (mat.yx * MainVec.x - MainVec.y * mat.xx);
            OffsetLength2 = SizeBBZ * (MainVec.y * mat.yz + MainVec.x * mat.xz);
            OffsetWidth2 = SizeBBZ * (MainVec.x * mat.yz - MainVec.y * mat.xz);
        }
        else
        {
            MainVec = CVector(mat.xz, mat.yz, 0.0f);
            HigherPoint = world_center + SizeBBZ * MainVec;
            LowerPoint = world_center - SizeBBZ * MainVec;
            MainVec.Normalise();

            OffsetLength1 = SizeBBX * (MainVec.y * mat.yx + MainVec.x * mat.xx);
            OffsetWidth1 = SizeBBX * (mat.yx * MainVec.x - MainVec.y * mat.xx);
            OffsetLength2 = SizeBBY * (MainVec.y * mat.yy + MainVec.x * mat.xy);
            OffsetWidth2 = SizeBBY * (MainVec.x * mat.yy - MainVec.y * mat.xy);
        }

        MainVecPerp = CVector(MainVec.y, -MainVec.x, 0.0f);

        OffsetLength = ABS(OffsetLength1) + ABS(OffsetLength2);
        OffsetWidth = ABS(OffsetWidth1) + ABS(OffsetWidth2);

        corners[0] = HigherPoint + OffsetLength * MainVec - OffsetWidth * MainVecPerp;
        corners[1] = LowerPoint - OffsetLength * MainVec - OffsetWidth * MainVecPerp;
        corners[2] = LowerPoint - OffsetLength * MainVec + OffsetWidth * MainVecPerp;
        corners[3] = HigherPoint + OffsetLength * MainVec + OffsetWidth * MainVecPerp;

        corners[0].z = corners[1].z = corners[2].z = corners[3].z = fHeight;
    }

    return true;
}
#endif

void CPedGeometryAnalyser::ComputeEntityBoundingBoxPlanes(const float fHeight, CEntity &entity, CVector *out_normals,
                                                          float *out_ds)
{
    ComputeEntityBoundingBoxPlanesUncachedAll(fHeight, entity, out_normals, out_ds);
}

void CPedGeometryAnalyser::ComputeEntityBoundingBoxPlanesUncachedAll(const float fHeight, CEntity &entity,
                                                                     CVector *out_normals, float *out_ds)
{
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(fHeight, entity, corners);
    ComputeEntityBoundingBoxPlanesUncached(fHeight, corners, out_normals, out_ds);
}

void CPedGeometryAnalyser::ComputeEntityBoundingBoxPlanesUncached(const float fHeight, const CVector *in_corners,
                                                                  CVector *out_normals, float *out_ds)
{
    CVector v0 = in_corners[3];
    int i;
    for (i = 0; i < 4; i++)
    {
        const CVector &v1 = in_corners[i];
        CVector w = v1 - v0;
        w.Normalise();
        out_normals[i] = CVector(w.y, -w.x, 0.0f);
        out_ds[i] = -DotProduct(v0, out_normals[i]);
        v0 = v1;
    }
}

void CPedGeometryAnalyser::ComputeEntityBoundingBoxSegmentPlanes(const float fHeight, CEntity &entity, CVector *normals,
                                                                 float *ds)
{
    ComputeEntityBoundingBoxSegmentPlanesUncachedAll(fHeight, entity, normals, ds);
}

void CPedGeometryAnalyser::ComputeEntityBoundingBoxSegmentPlanesUncachedAll(const float fHeight, CEntity &entity,
                                                                            CVector *normals, float *ds)
{
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(fHeight, entity, corners);
    CVector vCenter;
    ComputeEntityBoundingBoxCentreUncached(fHeight, corners, vCenter);
    ComputeEntityBoundingBoxSegmentPlanesUncached(corners, vCenter, normals, ds);
}

void CPedGeometryAnalyser::ComputeEntityBoundingBoxSegmentPlanesUncached(const CVector *in_corners, CVector &in_center,
                                                                         CVector *normals, float *ds)
{
    int i;
    for (i = 0; i < 4; i++)
    {
        CVector vDir;
        vDir.FromSubtract(in_corners[i], in_center);
        normals[i] = CVector(-vDir.y, vDir.x, 0.0f);
        // The corner second, where Android passes it first (#1092): DotProduct's argument temporaries are numbered in
        // argument order ($T26638/$T26639 in the commute log), each product loads the higher-numbered one first, and
        // the original loads the corner's components first
        ds[i] = -DotProduct(normals[i], in_corners[i]);
    }
}

void CPedGeometryAnalyser::ComputeEntityBoundingSphere(const CPed &ped, CEntity &entity, CColSphere &sphere)
{
    CVector corners[4];
    ComputeEntityBoundingBoxCorners(ped.GetPosition().z, entity, corners);
    CVector vCentre;
    ComputeEntityBoundingBoxCentre(ped.GetPosition().z, entity, vCentre);
    float fRadius = 0.0f;
    int i;
    for (i = 0; i < 4; i++)
    {
        const float fRadiusSquared = (corners[i] - vCentre).MagnitudeSqr();
        if (fRadiusSquared > fRadius)
            fRadius = fRadiusSquared;
    }
    fRadius = CMaths::Sqrt(fRadius) * 1.1f;
    sphere.Set(fRadius, vCentre, 0, 0, 255);
}

int CPedGeometryAnalyser::ComputeRouteRoundEntityBoundingBox(const CPed &ped, CEntity &entity,
                                                             const CVector &vTargetPos, CPointRoute &route,
                                                             int iForceDirection)
{
    return ComputeRouteRoundEntityBoundingBox(ped, ped.GetPosition(), entity, vTargetPos, route, iForceDirection);
}

// Where PC's code differs from Android's source, read off the asm: the tolerance loop's last two arms test the int
// sides (`cmp esi, 1`), not the floats again; iPlane2 is tested before iPlane1; a path clear on one side only is two
// `&&` tests, each with its own store (the original keeps a copy of `iChosenPath = 2` there that the `||` form merges
// away); the forced direction and the returned value are `== 1 ? 1 : 2` (`setne`), and the second route is added
// under `else if (iChosenPath == 2)`.
int CPedGeometryAnalyser::ComputeRouteRoundEntityBoundingBox(const CPed &ped, const CVector &vStartPos, CEntity &entity,
                                                             const CVector &vTargetPos, CPointRoute &route,
                                                             int iForceDirection)
{
    route.Clear();

    CVector corners[4];
    CVector normals[4];
    float ds[4];
    int i;

    float fInitialPedRadius = ms_fPedNominalRadius;
    ms_fPedNominalRadius = 0.175f;
    ComputeEntityBoundingBoxCorners(ped.GetPosition().z, entity, corners);
    ComputeEntityBoundingBoxPlanes(ped.GetPosition().z, entity, normals, ds);
    ms_fPedNominalRadius = fInitialPedRadius;

    for (i = 0; i < 4; i++)
    {
        const float fStartDist = DotProduct(normals[i], vStartPos) + ds[i];
        const float fTargetDist = DotProduct(normals[i], vTargetPos) + ds[i];
        if (fStartDist > 0.0f && fTargetDist > 0.0f)
            return 0;
    }

    CVector seg_normals[4];
    float seg_ds[4];
    ComputeEntityBoundingBoxSegmentPlanes(ped.GetPosition().z, entity, seg_normals, seg_ds);
    // FAKEMATCH (#2151): Android compares the two calls directly. Named as the function's end names iSide0 and
    // iSide2, they're two of the three locals more than Android's that the function's float operand orders want
    const int iStartSide = ComputeEntityHitSide(vStartPos, seg_normals, seg_ds);
    const int iTargetSide = ComputeEntityHitSide(vTargetPos, seg_normals, seg_ds);
    if (iStartSide == iTargetSide)
        return 0;

    ComputeEntityBoundingBoxCorners(ped.GetPosition().z, entity, corners);
    ComputeEntityBoundingBoxPlanes(ped.GetPosition().z, entity, normals, ds);

    CVector vPos1;
    CVector vPos2;
    bool bLiesOutside = false;

    vPos1 = vStartPos;
    vPos2 = vTargetPos;
    CVector w = vPos2 - vPos1;
    w.Normalise();
    CVector v = vPos1;
    const float fTolerance = 0.2f;

    for (i = 0; i < 4; i++)
    {
        const float fSide1 = DotProduct(normals[i], vPos1) + ds[i];
        const int iSide1 = fSide1 > fTolerance ? 1 : (fSide1 < -fTolerance ? -1 : 0);
        const float fSide2 = DotProduct(normals[i], vPos2) + ds[i];
        const int iSide2 = fSide2 > fTolerance ? 1 : (fSide2 < -fTolerance ? -1 : 0);

        if (iSide1 != -1 && iSide2 != -1)
        {
            bLiesOutside = true;
            if (iSide1 == 0)
            {
                const float fNewDist1 = fTolerance - fSide1;
                vPos1 += normals[i] * fNewDist1;
            }
            if (iSide2 == 0)
            {
                const float fNewDist2 = fTolerance - fSide2;
                vPos2 += normals[i] * fNewDist2;
            }
        }
        else if (iSide1 == -1 && iSide2 == 1)
        {
            const float t = -(DotProduct(v, normals[i]) + ds[i]) / DotProduct(normals[i], w);
            vPos2 = v + w * t;
        }
        else if (iSide1 == 1 && iSide2 == -1)
        {
            const float t = -(DotProduct(v, normals[i]) + ds[i]) / DotProduct(normals[i], w);
            vPos1 = v + w * t;
        }
    }

    if (!bLiesOutside)
    {
        CColSphere sphere;
        ComputeEntityBoundingSphere(ped, entity, sphere);

        CVector w = vTargetPos - vStartPos;
        w.z = 0.0f;
        if (w.Magnitude() == 0.0f)
            return 0;

        w.Normalise();
        CVector v = vStartPos;
        if (!sphere.IntersectRay(v, w, vPos1, vPos2))
            return 0;
    }

    int iPlane1 = -1;
    int iPlane2 = -1;
    v = vPos1;
    w = vPos2 - vPos1;
    w.Normalise();

    for (i = 0; i < 4; i++)
    {
        const float ffSide1 = DotProduct(normals[i], vPos1) + ds[i];
        const float ffSide2 = DotProduct(normals[i], vPos2) + ds[i];

        if (ffSide1 == 0.0f && ffSide2 == 0.0f)
        {
        }
        else if (ffSide1 >= 0.0f && ffSide2 <= 0.0f)
        {
            iPlane1 = i;
            const float t = -(ds[i] + DotProduct(v, normals[i])) / DotProduct(normals[i], w);
            vPos1 = v + w * t;
        }
        else if (ffSide1 <= 0.0f && ffSide2 >= 0.0f)
        {
            iPlane2 = i;
            const float t = -(ds[i] + DotProduct(v, normals[i])) / DotProduct(normals[i], w);
            vPos2 = v + w * t;
        }
    }

    if (iPlane2 < 0 || iPlane1 < 0)
        return 0;

    // `+ 4 - 1`: the line table puts each `+ 4` add on the line before its own (the `- 1`'s line, two columns before
    // it), as EarlyCSE keeps that copy of `iPlane + 4`; the `- 1` folds into a `+ 3` (#943).
    const int iTargetCorner1 = (iPlane2 + 4 - 1) % 4;
    const int iTargetCorner2 = (iPlane2 + 4) % 4;
    const int iStartCorner1 = (iPlane1 + 4 - 1) % 4;
    const int iStartCorner2 = (iPlane1 + 4) % 4;

    CVector vPath1[5];
    int iPath1Size = 0;
    vPath1[iPath1Size++] = vStartPos;
    vPath1[iPath1Size++] = corners[iStartCorner1];
    {
        int iStart1 = iStartCorner1;
        while (iStart1 != iTargetCorner2)
        {
            iStart1 = (iStart1 + 3) % 4;
            vPath1[iPath1Size] = corners[iStart1];
            iPath1Size++;
        }
    }
    vPath1[iPath1Size] = vTargetPos;
    iPath1Size++;

    CVector vPath2[5];
    int iPath2Size = 0;
    vPath2[iPath2Size++] = vStartPos;
    vPath2[iPath2Size++] = corners[iStartCorner2];
    {
        int iStart2 = iStartCorner2;
        while (iStart2 != iTargetCorner1)
        {
            iStart2 = (iStart2 + 5) % 4;
            vPath2[iPath2Size] = corners[iStart2];
            iPath2Size++;
        }
    }
    vPath2[iPath2Size] = vTargetPos;
    iPath2Size++;

    int iChosenPath;

    if (iForceDirection == 0)
    {
        CVector vCentre(0.0f, 0.0f, 0.0f);
        int k;
        for (k = 0; k < 4; k++)
            vCentre += corners[k];
        vCentre *= 0.25f;

        CEntity *pHitEntity1 = NULL;
        int iPath1Block = iPath1Size;
        bool bIsPath1Clear = true;
        {
            CVector v0 = vPath1[0];
            for (k = 1; k < iPath1Size; k++)
            {
                const CVector &v1 = vPath1[k];
                CVector vDir = v1 - v0;
                vDir.z = 0.0f;
                vDir.Normalise();
                vDir *= 0.5f;
                vDir = CVector(vDir.y, -vDir.x, 0.0f);
                if (DotProduct(v1 - vCentre, vDir) < 0.0f)
                    vDir *= -1.0f;
                CVector v0prime = v0 + vDir;
                CVector v1prime = v1 + vDir;
                CColPoint colPoint;
                bool bHit = CWorld::ProcessLineOfSight(v0, v1, colPoint, pHitEntity1, true, true, true, true, false,
                                                       false, false, false);
                if (!bHit)
                    bHit = CWorld::ProcessLineOfSight(v0prime, v1prime, colPoint, pHitEntity1, true, true, true, true,
                                                      false, false, false, false);
                if (bHit)
                {
                    if (pHitEntity1 != &entity && pHitEntity1 != (const CEntity *)&ped)
                    {
                        if (pHitEntity1->GetType() == ENTITY_TYPE_PED)
                        {
                            if (((CPed *)pHitEntity1)->GetMoveState() == PEDMOVE_STILL)
                            {
                                bIsPath1Clear = false;
                                iPath1Block = k;
                                break;
                            }
                            else
                            {
                                // FAKEMATCH (#2151): Android tests the product in the `else if`, as the second path
                                // does below; named here, in one of the two loops only, it's the one more local and
                                // the one more temporary of C2's that the dot products' operand order wants
                                const float fDir = DotProduct(v1 - v0, pHitEntity1->GetMatrix().GetForward());
                                if (fDir < 0.0f)
                                {
                                    bIsPath1Clear = false;
                                    iPath1Block = k;
                                    break;
                                }
                            }
                        }
                        else
                        {
                            bIsPath1Clear = false;
                            iPath1Block = k;
                            break;
                        }
                    }
                    else
                        pHitEntity1 = NULL;
                }
                v0 = v1;
            }
        }

        CEntity *pHitEntity2 = NULL;
        int iPath2Block = iPath2Size;
        bool bIsPath2Clear = true;
        {
            CVector v0 = vPath2[0];
            for (k = 1; k < iPath2Size; k++)
            {
                const CVector &v1 = vPath2[k];
                CVector vDir = v1 - v0;
                vDir.z = 0.0f;
                vDir.Normalise();
                vDir *= 0.5f;
                vDir = CVector(vDir.y, -vDir.x, 0.0f);
                if (DotProduct(v1 - vCentre, vDir) < 0.0f)
                    vDir *= -1.0f;
                CVector v0prime = v0 + vDir;
                CVector v1prime = v1 + vDir;
                CColPoint colPoint;
                bool bHit = CWorld::ProcessLineOfSight(v0, v1, colPoint, pHitEntity2, true, true, true, true, false,
                                                       false, false, false);
                if (!bHit)
                    bHit = CWorld::ProcessLineOfSight(v0prime, v1prime, colPoint, pHitEntity2, true, true, true, true,
                                                      false, false, false, false);
                if (bHit)
                {
                    if (pHitEntity2 != &entity && pHitEntity2 != (const CEntity *)&ped)
                    {
                        if (pHitEntity2->GetType() == ENTITY_TYPE_PED)
                        {
                            if (((CPed *)pHitEntity2)->GetMoveState() == PEDMOVE_STILL)
                            {
                                bIsPath2Clear = false;
                                iPath2Block = k;
                                break;
                            }
                            else if (DotProduct(v1 - v0, pHitEntity2->GetMatrix().GetForward()) < 0.0f)
                            {
                                bIsPath2Clear = false;
                                iPath2Block = k;
                                break;
                            }
                        }
                        else
                        {
                            bIsPath2Clear = false;
                            iPath2Block = k;
                            break;
                        }
                    }
                    else
                        pHitEntity2 = NULL;
                }
                v0 = v1;
            }
        }

        float fLength1 = 0.0f;
        for (k = 0; k < iPath1Size - 1; k++)
            fLength1 += (vPath1[k + 1] - vPath1[k]).Magnitude();
        float fLength2 = 0.0f;
        for (k = 0; k < iPath2Size - 1; k++)
            fLength2 += (vPath2[k + 1] - vPath2[k]).Magnitude();

        if (bIsPath1Clear && bIsPath2Clear)
        {
            if (fLength1 < fLength2)
                iChosenPath = 1;
            else
                iChosenPath = 2;
        }
        else if (bIsPath1Clear && !bIsPath2Clear)
            iChosenPath = 1;
        else if (!bIsPath1Clear && bIsPath2Clear)
            iChosenPath = 2;
        else if (iPath1Block == 1 && iPath2Block > 1)
            iChosenPath = 2;
        else if (iPath1Block > 1 && iPath2Block == 1)
            iChosenPath = 1;
        else if (pHitEntity1 == pHitEntity2)
        {
            if (fLength1 < fLength2)
                iChosenPath = 1;
            else
                iChosenPath = 2;
        }
        else
        {
            const float fRadiusBlockage1 =
                CModelInfo::GetColModel(pHitEntity1->GetModelIndex()).GetBoundSphere().m_fRadius;
            const float fRadiusBlockage2 =
                CModelInfo::GetColModel(pHitEntity2->GetModelIndex()).GetBoundSphere().m_fRadius;
            if (fRadiusBlockage1 < fRadiusBlockage2)
                iChosenPath = 1;
            else
                iChosenPath = 2;
        }
    }
    else
        iChosenPath = iForceDirection == 1 ? 1 : 2;

    if (iChosenPath == 1)
    {
        for (i = 1; i < iPath1Size - 1; i++)
            route.Add(vPath1[i]);
    }
    else if (iChosenPath == 2)
    {
        for (i = 1; i < iPath2Size - 1; i++)
            route.Add(vPath2[i]);
    }

    const CVector &vStartPos2 = vStartPos;
    route.Add(vTargetPos);
    if (route.GetSize() > 1)
    {
        const CVector &v0 = vStartPos2;
        const CVector &v1 = route.Get(0);
        const CVector &v2 = route.Get(1);
        const int iSide0 = ComputeEntityHitSide(v0, entity);
        const int iSide2 = ComputeEntityHitSide(v2, entity);
        if (iSide0 == iSide2)
            route.Remove(0);
    }
    route.Remove(route.GetSize() - 1);

    return iChosenPath == 1 ? 1 : 2;
}

bool CPedGeometryAnalyser::ComputeRouteRoundSphere(const CPed &ped, const CColSphere &sphere,
                                                   const CVector &vStartPoint, const CVector &vTarget,
                                                   CVector &vNewTarget, CVector &vDetourTarget)
{
    CVector v1;
    CVector v2;
    const CVector &v = ped.GetPosition();
    CVector w;

    vNewTarget = vTarget;

    if (sphere.IntersectPoint(vTarget))
    {
        w.FromSubtract(vTarget, vStartPoint);
        w.Normalise();
        if (sphere.IntersectRay(v, w, v1, v2))
            vNewTarget = v2;
    }

    w.FromSubtract(vNewTarget, v);
    w.Normalise();
    if (!sphere.IntersectRay(vNewTarget, w, v1, v2))
    {
        vDetourTarget = vNewTarget;
        return false;
    }

    const CVector vVecToTarget = vNewTarget - v;
    const CVector vVecToFirstIntersection = v1 - v;
    if (vVecToTarget.MagnitudeSqr() < vVecToFirstIntersection.MagnitudeSqr())
    {
        vDetourTarget = vNewTarget;
        return false;
    }

    if (sphere.IntersectRay(v, w, v1, v2))
    {
        CVector vDiff;
        vDiff.FromSubtract(sphere.m_vecCentre, v);
        const float t = DotProduct(vDiff, w);
        CVector vPos = w;
        vPos *= t;
        vPos += v;
        vDiff.FromSubtract(vPos, sphere.m_vecCentre);
        vDiff.Normalise();
        vDiff *= sphere.m_fRadius;
        vDetourTarget.FromAdd(sphere.m_vecCentre, vDiff);
    }
    return true;
}

bool CPedGeometryAnalyser::ComputeClosestSurfacePoint(const CPed &ped, CEntity &entity, CVector &vClosestPoint)
{
    return ComputeClosestSurfacePoint(ped.GetPosition(), entity, vClosestPoint);
}

bool CPedGeometryAnalyser::ComputeClosestSurfacePoint(const CVector &pos, CEntity &entity, CVector &vClosestPoint)
{
    CVector corners[4];
    ComputeEntityBoundingBoxCorners(pos.z, entity, corners);
    return ComputeClosestSurfacePoint(pos, corners, vClosestPoint);
}

bool CPedGeometryAnalyser::ComputeClosestSurfacePoint(const CVector &pos, const CVector *corners,
                                                      CVector &vClosestPoint)
{
    bool bFoundPoint = false;
    float fMin2 = FLT_MAX;
    int i;

    for (i = 0; i < 4; i++)
    {
        const int i0 = i % 4;
        const int i1 = (i + 1) % 4;
        const CVector &v0 = corners[i0];
        const CVector &v1 = corners[i1];
        CVector w;
        w.FromSubtract(v1, v0);
        const float l = w.Magnitude();
        const float lInverse = 1.0f / l;
        w *= lInverse;
        CVector pv;
        pv.FromSubtract(pos, v0);
        const float t = DotProduct(pv, w);
        if (t >= 0.0f && t <= l)
        {
            CVector vt = w;
            vt *= t;
            vt += v0;
            CVector vDiff;
            vDiff.FromSubtract(pos, vt);
            const float f2 = vDiff.MagnitudeSqr();
            if (f2 < fMin2)
            {
                fMin2 = f2;
                vClosestPoint = vt;
                bFoundPoint = true;
            }
        }
    }

    if (!bFoundPoint)
    {
        for (i = 0; i < 4; i++)
        {
            CVector vDiff;
            vDiff.FromSubtract(corners[i], pos);
            const float f2 = vDiff.MagnitudeSqr();
            if (f2 < fMin2)
            {
                fMin2 = f2;
                vClosestPoint = corners[i];
                bFoundPoint = true;
            }
        }
    }

    return bFoundPoint;
}

// The dot products' terms are summed by their address temporaries' numbers mod 4 (#2579): with Android's
// unbracketed fDot = DotProduct(normals[i], w), the normals' x and z temporaries are 3 mod 4 and y's 1, which gives
// the original's x, y, z in every sum (the bracketed fDot calls kept for #1988 left all three at 2 mod 4: z, y, x).
bool CPedGeometryAnalyser::GetIsLineOfSightClear(const CPed &ped, const CVector &vTarget, CEntity &entity,
                                                 float &fIntersectionLength)
{
    CVector v1 = ped.GetPosition();
    CVector v2 = vTarget;

    CColSphere sphere;
    ComputeEntityBoundingSphere(ped, entity, sphere);
    CVector w;
    w.FromSubtract(v2, v1);
    const float fStartLength = w.NormaliseAndMag();
    CVector vTmp1, vTmp2;
    if (!sphere.IntersectRay(v1, w, vTmp1, vTmp2))
        return true;

    CVector normals[4];
    float ds[4];
    ComputeEntityBoundingBoxPlanes(ped.GetPosition().z, entity, normals, ds);

    bool bIntersection = true;
    fIntersectionLength = 0.0f;
    const float fTolerance = ms_fPedNominalRadius;
    bool bStartIsInside = true;
    bool bEndIsInside = true;

    int i;
    for (i = 0; i < 4; i++)
    {
        const float f1 = DotProduct(v1, normals[i]) + ds[i];
        const float f2 = DotProduct(v2, normals[i]) + ds[i];

        int iSide1 = 0;
        if (f1 > fTolerance)
            iSide1 = 1;
        else if (f1 < -fTolerance)
            iSide1 = -1;

        int iSide2 = 0;
        if (f2 > fTolerance)
            iSide2 = 1;
        else if (f2 < -fTolerance)
            iSide2 = -1;

        if (iSide1 >= 0 && iSide2 >= 0)
        {
            bIntersection = false;
            break;
        }

        if (iSide1 > 0)
        {
            const float fDot = DotProduct(normals[i], w);
            if (fDot > 0.001f)
            {
                const float t = -(DotProduct(v1, normals[i]) + ds[i]) / fDot;
                CVector wt = w;
                wt *= t;
                v1.FromAdd(v1, wt);
            }
        }
        else if (iSide2 > 0)
        {
            const float fDot = DotProduct(normals[i], w);
            if (fDot > 0.001f)
            {
                const float t = -(DotProduct(v1, normals[i]) + ds[i]) / fDot;
                CVector wt = w;
                wt *= t;
                v2.FromAdd(v1, wt);
            }
        }
    }

    if (bIntersection)
    {
        w.FromSubtract(v2, v1);
        fIntersectionLength = w.Magnitude();
    }
    return !bIntersection;
}

bool CPedGeometryAnalyser::GetIsLineOfSightClear(const CVector &vStart, const CVector &vTarget, CEntity &entity)
{
    CColLine line(vStart, vTarget);
    return !CCollision::TestLineOfSight(line, entity.GetMatrix(),
                                        CModelInfo::GetModelInfo(entity.GetModelIndex())->GetColModel(), false, false);
}

int CPedGeometryAnalyser::IsWanderPathClear(const CVector &vStart, const CVector &vEnd, const float fMaxHeightChange,
                                            const int iMaxNoOfSamples)
{
    if (CMaths::Abs(vStart.z - vEnd.z) > fMaxHeightChange)
        return WANDER_PATH_BLOCKED_HEIGHT;

    const float fHeight = vStart.z < vEnd.z ? vStart.z : vEnd.z;
    // the original's form, where Android copies vStart and vEnd and passes CVector(startPos.x, startPos.y, fHeight): in
    // libGTASA.so's line table the ends' loads are at 1553:26 and 1554:22, the `x` of `CVector startPos(vStart.x` and
    // `CVector endPos(vEnd.x` (Android's `= vStart` would be at 21 and 19), and the call's two argument copies at 1573:36
    // and 1573:54, with the call at 6: `if(!CWorld::GetIsLineOfSightClear(CVector(startPos),CVector(endPos), ...`
    // gives exactly those columns under the original's clang, and Android's arguments don't fit
    CVector startPos(vStart.x, vStart.y, fHeight);
    CVector endPos(vEnd.x, vEnd.y, fHeight);
    if (!CWorld::GetIsLineOfSightClear(CVector(startPos), CVector(endPos), true, false, false, false, false, false,
                                       false))
        return WANDER_PATH_BLOCKED_LOS;

    CVector w = vEnd - vStart;
    const float l = w.Magnitude();
    int iNoOfSamples = (int)CMaths::Floor(l);
    if (iNoOfSamples > iMaxNoOfSamples)
        iNoOfSamples = iMaxNoOfSamples;
    if (iNoOfSamples == 0)
        return WANDER_PATH_CLEAR;

    w.Normalise();
    int i;
    for (i = 1; i < iNoOfSamples; i++)
    {
        const CVector v = vStart + w * (float)i;
        float fWaterZ;
        if (CWaterLevel::GetWaterLevel(v.x, v.y, v.z, &fWaterZ, false, NULL))
        {
            const CVector vWaterPos(v.x, v.y, fWaterZ);
            const float fEndZ = vStart.z > vEnd.z ? vStart.z : vEnd.z;
            CColPoint colPoint;
            CEntity *pHitEntity = NULL;
            if (!CWorld::ProcessVerticalLine(vWaterPos, fEndZ, colPoint, pHitEntity, true, false, false, false, false,
                                             false, NULL))
                return WANDER_PATH_BLOCKED_WATER;
        }
    }

    CColPoint colPoint;
    CEntity *pHitEntity = NULL;
    if (!CWorld::ProcessVerticalLine(vStart, vStart.z - 5.0f, colPoint, pHitEntity, true, false, false, false, false,
                                     false, NULL))
        return WANDER_PATH_BLOCKED_SHARP_DROP;

    float z = colPoint.GetPosition().z + 0.5f;
    for (i = 1; i < iNoOfSamples; i++)
    {
        CVector v1 = vStart + w * (float)i;
        v1.z = z;
        if (!CWorld::ProcessVerticalLine(v1, v1.z - 2.0f, colPoint, pHitEntity, true, false, false, false, false, false,
                                         NULL))
            return WANDER_PATH_BLOCKED_SHARP_DROP;
        if (CMaths::Abs(colPoint.GetPosition().z - z) > 1.0f)
            return WANDER_PATH_BLOCKED_SHARP_DROP;
        z = colPoint.GetPosition().z + 0.5f;
    }

    return WANDER_PATH_CLEAR;
}

void CPedGeometryAnalyser::ComputeMoveDirToAvoidEntity(const CPed &ped, CEntity &entity, CVector &vMoveDir)
{
    CVector normals[4];
    float ds[4];
    ComputeEntityBoundingBoxPlanes(ped.GetPosition().z, entity, normals, ds);

    const float fLeftDist = DotProduct(normals[1], ped.GetPosition()) + ds[1];
    const float fRightDist = DotProduct(ped.GetPosition(), normals[3]) + ds[3];

    if (fLeftDist > 0.0f)
        vMoveDir = normals[1];
    else if (fRightDist > 0.0f)
        vMoveDir = normals[3];
    else if (fLeftDist > fRightDist)
        vMoveDir = normals[1];
    else
        vMoveDir = normals[3];
}

bool CPedGeometryAnalyser::CanPedJumpObstacle(const CPed &ped, const CEntity &entity, const CVector &vContactNormal,
                                              const CVector &vContactPos)
{
    CVector vecWaistPos, vecTestAheadPos;
    vecWaistPos = ped.GetPosition();
    vecTestAheadPos = ped.GetMatrix().GetForward();

    if (entity.m_nFlags.bIsTempBuilding)
        return false;

    if (g_surfaceInfos.IsShallowWater(ped.m_LastMaterialToHaveBeenStandingOn))
        return true;

    if (vContactNormal.z > 0.17f)
    {
        if (vContactNormal.z > 0.9f)
            return false;

        CColModel &PedCol = CModelInfo::GetColModel(ped.GetModelIndex());
        CCollisionData *pPedColData = PedCol.GetCollisionData();
        vecWaistPos.z +=
            pPedColData->m_pSphereArray[0].m_vecCentre.z - vContactNormal.z * pPedColData->m_pSphereArray[0].m_fRadius;

        float fHorizontalNormalMag = vContactNormal.Magnitude2D();
        if (vContactNormal.z > 0.5f)
        {
            vecTestAheadPos.x = -vContactNormal.x;
            vecTestAheadPos.y = -vContactNormal.y;
            vecTestAheadPos.z = 0.0f;
            vecTestAheadPos /= fHorizontalNormalMag;
            vecTestAheadPos += vecTestAheadPos * fHorizontalNormalMag * pPedColData->m_pSphereArray[0].m_fRadius;
            // Android has MIN(2.0f / fHorizontalNormalMag, 4.0f): the original compares 4.0f against the quotient
            vecTestAheadPos *= MIN(4.0f, 2.0f / fHorizontalNormalMag);
        }
        else
            vecTestAheadPos += vecTestAheadPos * fHorizontalNormalMag * pPedColData->m_pSphereArray[0].m_fRadius;
    }
    else
    {
        if (!CPedGroups::IsInPlayersGroup(&ped))
            vecWaistPos.z += -0.15f;
    }

    if (CWorld::GetIsLineOfSightClear(vecWaistPos, vecTestAheadPos + vecWaistPos, true, false, false, true, false,
                                      false, false))
    {
        CVector vLandTestPos = vecTestAheadPos * 3.0f + vecWaistPos;
        bool bGroundFound = false;
        const float fGroundZ =
            CWorld::FindGroundZFor3DCoord(vLandTestPos.x, vLandTestPos.y, vLandTestPos.z, &bGroundFound, NULL);
        const float fDiff = vLandTestPos.z - fGroundZ;
        if (bGroundFound && fDiff < 3.0f)
            return true;
    }

    return false;
}

bool CPedGeometryAnalyser::CanPedJumpObstacle(const CPed &ped, const CEntity &entity)
{
    if (entity.m_nFlags.bIsTempBuilding)
        return false;

    const CVector &v1 = ped.GetPosition();
    const CVector &vDir = ped.GetMatrix().GetForward();
    CVector v2;
    v2.FromAdd(v1, vDir);
    return CWorld::GetIsLineOfSightClear(v1, v2, true, false, false, true, false, false, false);
}

bool CPedGeometryAnalyser::CanPedTargetPoint(const CPed &ped, const CVector &vTarget, const bool bUseDirectionTest)
{
    const CVector &vPedDir = ped.GetMatrix().GetForward();
    CVector vDiff;
    vDiff.FromSubtract(vTarget, ped.GetPosition());
    if (bUseDirectionTest && DotProduct(vDiff, vPedDir) < 0.0f)
        return false;
    if (vDiff.MagnitudeSqr() > ms_fTargetRange * ms_fTargetRange)
        return false;

    CVector vEye = ped.GetPosition() + CVector(0.0f, 0.0f, 0.75f);
    return CWorld::GetIsLineOfSightClear(vEye, vTarget, true, false, false, true, false, true, false);
}

bool CPedGeometryAnalyser::CanPedTargetPed(CPed &targetter, CPed &targettee, const bool bUseDirectionTest)
{
    CVector vEye = targettee.GetPosition() + CVector(0.0f, 0.0f, 0.75f);
    if (targettee.GetPedIntelligence()->GetTaskSecondaryDuck())
        vEye.z += -1.0f;
    return CanPedTargetPoint(targetter, vEye, bUseDirectionTest);
}

bool CPedGeometryAnalyser::IsInAir(const CPed &ped)
{
    if (ped.m_nPedFlags.bInVehicle ||
        (ped.GetPedIntelligence()->GetTaskActive() &&
         (ped.GetPedIntelligence()->GetTaskSwim() || ped.GetPedIntelligence()->GetTaskJetPack() ||
          ped.GetPedIntelligence()->GetTaskActiveSimplest()->GetTaskType() == CTaskTypes::TASK_SIMPLE_CLIMB)))
        return false;
    else
    {
        // the PC code sets bIsJumping in an if, reads ms_fInAirOffset where Android has 1.5f, tests bGetGround first and
        // sets it only when the sphere test hits
        bool bIsJumping = false;
        if (ped.GetPedIntelligence()->GetTaskActive() &&
            ped.GetPedIntelligence()->GetTaskActive()->GetTaskType() == CTaskTypes::TASK_COMPLEX_JUMP)
            bIsJumping = true;
        CVector vecStart = ped.GetPosition();
        float fEndZ = ped.GetPosition().z - ms_fInAirOffset;
        CColPoint colPoint;
        CEntity *pEntity;
        bool bGetGround = CWorld::ProcessVerticalLine(vecStart, fEndZ, colPoint, pEntity, true, true, false, true,
                                                      false, false, NULL);
        if (!bGetGround && !bIsJumping)
        {
            vecStart.z -= 1.0f;
            if (CWorld::TestSphereAgainstWorld(vecStart, 0.15f, (CEntity *)&ped, true, false, false, false, false,
                                               false))
                bGetGround = true;
        }
        return !bGetGround;
    }
}

const CPed *CPedGeometryAnalyser::GetNearestPed(const CVector &vPos)
{
    CPed *pNearestPed = NULL;
    float fNearestDist2 = FLT_MAX;
    CPedPool &pool = CPools::GetPedPool();
    int32 i = pool.GetSize();
    while (i--)
    {
        CPed *pPed = pool.GetSlot(i);
        if (pPed)
        {
            CVector vDiff;
            vDiff.FromSubtract(vPos, pPed->GetPosition());
            const float fDist2 = vDiff.MagnitudeSqr();
            if (fDist2 < fNearestDist2)
            {
                fNearestDist2 = fDist2;
                pNearestPed = pPed;
            }
        }
    }
    return pNearestPed;
}

// The last loop counts at its top against (int)(...) + 1, as the original does: with Android's `<=` and the count at
// the bottom, cl keeps bClear in bl and swaps vStart's and the counters' registers through the whole function. The
// fRadius local loads the radius once, as the original does
void CPedGeometryAnalyser::ComputeClearTarget(const CPed &ped, const CVector &vTarget, CVector &vClearTarget)
{
    vClearTarget = vTarget;
    const CVector &vStart = ped.GetPosition();

    {
        CEntity **ppVehicles = ped.GetPedIntelligence()->GetNearbyVehicles();
        const int N = ped.GetPedIntelligence()->GetMaxNumVehiclesInRange();
        for (int i = 0; i < N; i++)
        {
            CEntity *p = ppVehicles[i];
            if (p)
            {
                CVector w;
                w.FromSubtract(p->GetPosition(), vClearTarget);
                if (w.MagnitudeSqr() < ms_fClearTargetSearchDistance * ms_fClearTargetSearchDistance)
                {
                    if (LiesInsideBoundingBox(ped, vClearTarget, *p))
                    {
                        float fIntersectionLength;
                        if (!GetIsLineOfSightClear(ped, vClearTarget, *p, fIntersectionLength))
                        {
                            CVector w;
                            w.FromSubtract(vClearTarget, vStart);
                            w.Normalise();
                            w *= fIntersectionLength + ms_fPedNominalRadius;
                            vClearTarget -= w;
                        }
                    }
                }
            }
        }
    }

    {
        CEntity **ppPeds = ped.GetPedIntelligence()->GetNearbyPeds();
        const int N = 16;
        for (int i = 0; i < N; i++)
        {
            CEntity *p = ppPeds[i];
            if (p)
            {
                CVector w;
                w.FromSubtract(p->GetPosition(), vClearTarget);
                if (w.MagnitudeSqr() < ms_fClearTargetSearchDistance * ms_fClearTargetSearchDistance)
                {
                    if (LiesInsideBoundingBox(ped, vClearTarget, *p))
                    {
                        float fIntersectionLength;
                        if (!GetIsLineOfSightClear(ped, vClearTarget, *p, fIntersectionLength))
                        {
                            CVector w;
                            w.FromSubtract(vClearTarget, vStart);
                            w.Normalise();
                            w *= fIntersectionLength + ms_fPedNominalRadius;
                            vClearTarget -= w;
                        }
                    }
                }
            }
        }
    }

    bool bClear = false;
    CVector wInitial;
    wInitial.FromSubtract(vStart, vClearTarget);
    wInitial.Normalise();
    // FAKEMATCH (#2387): fRadius isn't in the DWARF; `wInitial *= ms_fPedNominalRadius` differs
    const float fRadius = ms_fPedNominalRadius;
    wInitial *= fRadius;
    int nCountLoops = 0;
    const int iMaxCountLoops = (int)(ms_fClearTargetSearchDistance / ms_fPedNominalRadius) + 1;
    while (!bClear && nCountLoops < iMaxCountLoops)
    {
        nCountLoops++;
        CVector w;
        w.FromSubtract(vStart, vClearTarget);
        const float f2 = w.MagnitudeSqr();
        if (f2 < ms_fClearTargetSearchDistance * ms_fClearTargetSearchDistance && DotProduct(w, wInitial) >= 0.0f)
        {
            const int iNoOfHitPoints = ComputeBuildingHitPoints(vStart, vClearTarget);
            if (iNoOfHitPoints % 2 == 1)
                vClearTarget += wInitial;
            else
                bClear = true;
        }
        else
            bClear = true;
    }
}

bool CPedGeometryAnalyser::LiesInsideBoundingBox(const CPed &ped, const CVector &vPos, CEntity &entity)
{
    CVector vDiff;
    vDiff.FromSubtract(vPos, entity.GetPosition());
    const float f2 = vDiff.MagnitudeSqr();
    const float fRadius = entity.GetBoundRadius();
    // the bracket is the original's: libGTASA's row for the product sits at column 18, which with the file's tight
    // products (line 2184 below) is `if(f2 < (fRadius*fRadius))`; it adds the late C2 temporary that moves the loop's
    // walking pointer off the pos.y temporary's number mod 4, so pos.y loads first (docs/symptoms/*late-temporaries*)
    if (f2 < (fRadius * fRadius))
    {
        CVector normals[4];
        float ds[4];
        ComputeEntityBoundingBoxPlanes(ped.GetPosition().z, entity, normals, ds);
        for (int i = 0; i < 4; i++)
        {
            const float f = DotProduct(vPos, normals[i]) + ds[i];
            if (f < 0.0f)
                return true;
        }
    }
    return false;
}

bool CPedGeometryAnalyser::IsEntityBlockingTarget(CEntity *pEntity, const CVector &pos, float radius)
{
    CVector vDiff = pEntity->GetPosition() - pos;
    if (CMaths::Abs(vDiff.z) > 3.0f)
        return false;
    // libGTASA's rows (`*` at 53, `+` at 80, `*` at 88) fit the bound radius product first and the sum in brackets
    if (vDiff.Magnitude2D() > (pEntity->GetBoundRadius() * pEntity->GetBoundRadius() + radius * radius))
        return false;

    CVector normals[4];
    float dists[4];
    float dot;
    // bracketed as its row (`*` at 25) has it with the file's tight products; with the bracket above, this moves the
    // loop's walking pointer two late temporaries on, so pos.y loads first in the loop's dot product
    float obscVal = (radius * 0.5f);
    ComputeEntityBoundingBoxPlanes(pEntity->GetPosition().z, *pEntity, normals, dists);
    for (int s = 0; s < 4; s++)
    {
        dot = DotProduct(normals[s], pos) + dists[s];
        if (dot + obscVal > 0.0f)
            return false;
    }
    return true;
}

int CPedGeometryAnalyser::ComputeBuildingHitPoints(const CVector &vStart, const CVector &vTarget)
{
    CColPoint colPointTmp;
    CEntity *pHitEntityTmp;
    CWorld::ProcessLineOfSight(vStart, vTarget, colPointTmp, pHitEntityTmp, true, false, false, false, true, false,
                               false, false);
    const int iNoOfHitPoints = CWorld::ms_iProcessLineNumCrossings;
    return iNoOfHitPoints;
}
