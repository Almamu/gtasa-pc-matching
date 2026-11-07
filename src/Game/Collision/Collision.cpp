#include <new>
#include "Collision.h"
#include "ColBox.h"
#include "ColLine.h"
#include "ColModel.h"
#include "ColPoint.h"
#include "ColSphere.h"
#include "ColStore.h"
#include "ColTriangle.h"
#include "StoredCollPoly.h"
#include "../Core/Camera.h"
#include "../Maths/Maths.h"
#include "../Maths/matrix.h"
#include "../Renderer/Streaming.h"

eLevelName CCollision::ms_collisionInMemory;
uint32 CCollision::ms_iProcessLineNumCrossings;

void CCollision::Init()
{
    ms_colModelCache.Init(50);
    ms_collisionInMemory = LEVEL_GENERIC;
    CColStore::Initialise();
}

void CCollision::Shutdown()
{
    CLink<CCollisionData *> *pLink = ms_colModelCache.GetLast()->GetPrevious();
    while (pLink != ms_colModelCache.GetFirst())
    {
        if (pLink->item)
            pLink->item->RemoveTrianglePlanes();
        pLink = pLink->GetPrevious();
    }
    ms_colModelCache.Shutdown();
    CColStore::Shutdown();
}

void CCollision::Update()
{
}

void CCollision::SortOutCollisionAfterLoad()
{
    CColStore::LoadCollision(TheCamera.m_cameraMatrix.GetTranslate(), false);
    CStreaming::LoadAllRequestedModels(false);
}

bool CCollision::TestSphereSphere(const CColSphere &sphereA, const CColSphere &sphereB)
{
    return (sphereA.m_vecCentre - sphereB.m_vecCentre).MagnitudeSqr() <
           CMaths::Sqr(sphereA.m_fRadius + sphereB.m_fRadius);
}

void CalculateColPointInsideBox(const CBox &box, const CVector &vec, CColPoint &colPoint);

#ifdef NONMATCHING
// 13 bytes: after the three depths, the original copies the position (push esi; mov esi, [edx]) before it stores
// fDepthZ, and this stores fDepthZ first. A conditional or if-else form, a local copy, SetPosition moved up or
// down, 0.5f for 2.0f and one to seven dead locals didn't change it
void CalculateColPointInsideBox(const CBox &box, const CVector &vec, CColPoint &colPoint)
{
    CVector vecDistanceAlt = vec - (box.m_vecMax + box.m_vecMin) / 2.0f;
    float fDepthX = vecDistanceAlt.x > 0.0f ? box.m_vecMax.x - vec.x : vec.x - box.m_vecMin.x;
    float fDepthY = vecDistanceAlt.y > 0.0f ? box.m_vecMax.y - vec.y : vec.y - box.m_vecMin.y;
    float fDepthZ = vecDistanceAlt.z > 0.0f ? box.m_vecMax.z - vec.z : vec.z - box.m_vecMin.z;

    colPoint.SetPosition(vec);

    if (fDepthX < fDepthY && fDepthX < fDepthZ)
    {
        if (vecDistanceAlt.x > 0.0f)
            colPoint.SetNormal(CVector(1.0f, 0.0f, 0.0f));
        else
            colPoint.SetNormal(CVector(-1.0f, 0.0f, 0.0f));
        colPoint.SetDepth(fDepthX);
    }
    else if (fDepthY < fDepthX && fDepthY < fDepthZ)
    {
        if (vecDistanceAlt.y > 0.0f)
            colPoint.SetNormal(CVector(0.0f, 1.0f, 0.0f));
        else
            colPoint.SetNormal(CVector(0.0f, -1.0f, 0.0f));
        colPoint.SetDepth(fDepthY);
    }
    else
    {
        if (vecDistanceAlt.z > 0.0f)
            colPoint.SetNormal(CVector(0.0f, 0.0f, 1.0f));
        else
            colPoint.SetNormal(CVector(0.0f, 0.0f, -1.0f));
        colPoint.SetDepth(fDepthZ);
    }
}
#endif

#ifdef NONMATCHING
// 2 bytes: the original adds the y test's radius and centre the other way round (fld radius; fadd y), and cl
// loads y first whichever way it's written; x and z match. Either operand order, splitting the tests, an else-if
// chain, one condition for all six, the tests turned round and one to eight dead locals didn't change it
bool CCollision::TestSphereBox(const CSphere &sphere, const CBox &box)
{
    if (sphere.m_vecCentre.x + sphere.m_fRadius < box.m_vecMin.x ||
        sphere.m_vecCentre.x - sphere.m_fRadius > box.m_vecMax.x)
        return false;
    if (sphere.m_fRadius + sphere.m_vecCentre.y < box.m_vecMin.y ||
        sphere.m_vecCentre.y - sphere.m_fRadius > box.m_vecMax.y)
        return false;
    if (sphere.m_vecCentre.z + sphere.m_fRadius < box.m_vecMin.z ||
        sphere.m_vecCentre.z - sphere.m_fRadius > box.m_vecMax.z)
        return false;
    return true;
}
#endif
bool CCollision::ProcessSphereBox(const CColSphere &sphere, const CColBox &box, CColPoint &colPoint,
                                  float &fDistanceSqr)
{
    CVector vec;

    if (sphere.m_vecCentre.x + sphere.m_fRadius < box.m_vecMin.x ||
        sphere.m_vecCentre.x - sphere.m_fRadius > box.m_vecMax.x)
        return false;
    if (sphere.m_vecCentre.x < box.m_vecMin.x)
    {
        if (sphere.m_fRadius + sphere.m_vecCentre.y < box.m_vecMin.y ||
            sphere.m_vecCentre.y - sphere.m_fRadius > box.m_vecMax.y)
            return false;
        if (sphere.m_vecCentre.y < box.m_vecMin.y)
        {
            if (sphere.m_fRadius + sphere.m_vecCentre.z < box.m_vecMin.z ||
                sphere.m_vecCentre.z - sphere.m_fRadius > box.m_vecMax.z)
                return false;
            if (sphere.m_vecCentre.z < box.m_vecMin.z)
            {
                vec = CVector(box.m_vecMin.x, box.m_vecMin.y, box.m_vecMin.z);
            }
            else if (sphere.m_vecCentre.z > box.m_vecMax.z)
            {
                vec = CVector(box.m_vecMin.x, box.m_vecMin.y, box.m_vecMax.z);
            }
            else
            {
                vec = CVector(box.m_vecMin.x, box.m_vecMin.y, sphere.m_vecCentre.z);
            }
        }
        else if (sphere.m_vecCentre.y > box.m_vecMax.y)
        {
            if (sphere.m_fRadius + sphere.m_vecCentre.z < box.m_vecMin.z ||
                sphere.m_vecCentre.z - sphere.m_fRadius > box.m_vecMax.z)
                return false;
            if (sphere.m_vecCentre.z < box.m_vecMin.z)
            {
                vec = CVector(box.m_vecMin.x, box.m_vecMax.y, box.m_vecMin.z);
            }
            else if (sphere.m_vecCentre.z > box.m_vecMax.z)
            {
                vec = CVector(box.m_vecMin.x, box.m_vecMax.y, box.m_vecMax.z);
            }
            else
            {
                vec = CVector(box.m_vecMin.x, box.m_vecMax.y, sphere.m_vecCentre.z);
            }
        }
        else
        {
            if (sphere.m_fRadius + sphere.m_vecCentre.z < box.m_vecMin.z ||
                sphere.m_vecCentre.z - sphere.m_fRadius > box.m_vecMax.z)
                return false;
            if (sphere.m_vecCentre.z < box.m_vecMin.z)
            {
                vec = CVector(box.m_vecMin.x, sphere.m_vecCentre.y, box.m_vecMin.z);
            }
            else if (sphere.m_vecCentre.z > box.m_vecMax.z)
            {
                vec = CVector(box.m_vecMin.x, sphere.m_vecCentre.y, box.m_vecMax.z);
            }
            else
            {
                vec = CVector(box.m_vecMin.x, sphere.m_vecCentre.y, sphere.m_vecCentre.z);
            }
        }
    }
    else if (sphere.m_vecCentre.x > box.m_vecMax.x)
    {
        if (sphere.m_fRadius + sphere.m_vecCentre.y < box.m_vecMin.y ||
            sphere.m_vecCentre.y - sphere.m_fRadius > box.m_vecMax.y)
            return false;
        if (sphere.m_vecCentre.y < box.m_vecMin.y)
        {
            if (sphere.m_fRadius + sphere.m_vecCentre.z < box.m_vecMin.z ||
                sphere.m_vecCentre.z - sphere.m_fRadius > box.m_vecMax.z)
                return false;
            if (sphere.m_vecCentre.z < box.m_vecMin.z)
            {
                vec = CVector(box.m_vecMax.x, box.m_vecMin.y, box.m_vecMin.z);
            }
            else if (sphere.m_vecCentre.z > box.m_vecMax.z)
            {
                vec = CVector(box.m_vecMax.x, box.m_vecMin.y, box.m_vecMax.z);
            }
            else
            {
                vec = CVector(box.m_vecMax.x, box.m_vecMin.y, sphere.m_vecCentre.z);
            }
        }
        else if (sphere.m_vecCentre.y > box.m_vecMax.y)
        {
            if (sphere.m_fRadius + sphere.m_vecCentre.z < box.m_vecMin.z ||
                sphere.m_vecCentre.z - sphere.m_fRadius > box.m_vecMax.z)
                return false;
            if (sphere.m_vecCentre.z < box.m_vecMin.z)
            {
                vec = CVector(box.m_vecMax.x, box.m_vecMax.y, box.m_vecMin.z);
            }
            else if (sphere.m_vecCentre.z > box.m_vecMax.z)
            {
                vec = CVector(box.m_vecMax.x, box.m_vecMax.y, box.m_vecMax.z);
            }
            else
            {
                vec = CVector(box.m_vecMax.x, box.m_vecMax.y, sphere.m_vecCentre.z);
            }
        }
        else
        {
            if (sphere.m_fRadius + sphere.m_vecCentre.z < box.m_vecMin.z ||
                sphere.m_vecCentre.z - sphere.m_fRadius > box.m_vecMax.z)
                return false;
            if (sphere.m_vecCentre.z < box.m_vecMin.z)
            {
                vec = CVector(box.m_vecMax.x, sphere.m_vecCentre.y, box.m_vecMin.z);
            }
            else if (sphere.m_vecCentre.z > box.m_vecMax.z)
            {
                vec = CVector(box.m_vecMax.x, sphere.m_vecCentre.y, box.m_vecMax.z);
            }
            else
            {
                vec = CVector(box.m_vecMax.x, sphere.m_vecCentre.y, sphere.m_vecCentre.z);
            }
        }
    }
    else
    {
        if (sphere.m_fRadius + sphere.m_vecCentre.y < box.m_vecMin.y ||
            sphere.m_vecCentre.y - sphere.m_fRadius > box.m_vecMax.y)
            return false;
        if (sphere.m_vecCentre.y < box.m_vecMin.y)
        {
            if (sphere.m_fRadius + sphere.m_vecCentre.z < box.m_vecMin.z ||
                sphere.m_vecCentre.z - sphere.m_fRadius > box.m_vecMax.z)
                return false;
            if (sphere.m_vecCentre.z < box.m_vecMin.z)
            {
                vec = CVector(sphere.m_vecCentre.x, box.m_vecMin.y, box.m_vecMin.z);
            }
            else if (sphere.m_vecCentre.z > box.m_vecMax.z)
            {
                vec = CVector(sphere.m_vecCentre.x, box.m_vecMin.y, box.m_vecMax.z);
            }
            else
            {
                vec = CVector(sphere.m_vecCentre.x, box.m_vecMin.y, sphere.m_vecCentre.z);
            }
        }
        else if (sphere.m_vecCentre.y > box.m_vecMax.y)
        {
            if (sphere.m_fRadius + sphere.m_vecCentre.z < box.m_vecMin.z ||
                sphere.m_vecCentre.z - sphere.m_fRadius > box.m_vecMax.z)
                return false;
            if (sphere.m_vecCentre.z < box.m_vecMin.z)
            {
                vec = CVector(sphere.m_vecCentre.x, box.m_vecMax.y, box.m_vecMin.z);
            }
            else if (sphere.m_vecCentre.z > box.m_vecMax.z)
            {
                vec = CVector(sphere.m_vecCentre.x, box.m_vecMax.y, box.m_vecMax.z);
            }
            else
            {
                vec = CVector(sphere.m_vecCentre.x, box.m_vecMax.y, sphere.m_vecCentre.z);
            }
        }
        else
        {
            if (sphere.m_fRadius + sphere.m_vecCentre.z < box.m_vecMin.z ||
                sphere.m_vecCentre.z - sphere.m_fRadius > box.m_vecMax.z)
                return false;
            if (sphere.m_vecCentre.z < box.m_vecMin.z)
            {
                vec = CVector(sphere.m_vecCentre.x, sphere.m_vecCentre.y, box.m_vecMin.z);
            }
            else if (sphere.m_vecCentre.z > box.m_vecMax.z)
            {
                vec = CVector(sphere.m_vecCentre.x, sphere.m_vecCentre.y, box.m_vecMax.z);
            }
            else
            {
                CalculateColPointInsideBox(box, sphere.m_vecCentre, colPoint);
                colPoint.SetDepth(colPoint.GetDepth() + sphere.m_fRadius);
                colPoint.SetPosition(colPoint.GetPosition() - colPoint.GetNormal() * sphere.m_fRadius);
                colPoint.SetDataA(sphere.m_data);
                colPoint.SetDataB(box.m_data);
                fDistanceSqr = 0.0f;
                return true;
            }
        }
    }

    CVector vecDistance = sphere.m_vecCentre - vec;
    float fMagnitudeSqr = vecDistance.MagnitudeSqr();
    if (fMagnitudeSqr < fDistanceSqr)
    {
        float fMagnitude = CMaths::Sqrt(fMagnitudeSqr);
        if (fMagnitude <= sphere.m_fRadius)
        {
            colPoint.SetPosition(vec);
            colPoint.SetNormal(vecDistance / fMagnitude);
            colPoint.SetDataA(sphere.m_data);
            colPoint.SetDataB(box.m_data);
            colPoint.SetDepth(sphere.m_fRadius - fMagnitude);
            fDistanceSqr = fMagnitudeSqr;
            return true;
        }
    }
    return false;
}

bool CCollision::PointInTriangle(const CVector &testPoint, const CVector *triPts)
{
    CVector e10 = triPts[1] - triPts[0];
    CVector e20 = triPts[2] - triPts[0];

    float a = DotProduct(e10, e10);
    float c = DotProduct(e20, e20);
    float b = DotProduct(e10, e20);

    float ac_bb = a * c - b * b;

    CVector vp = testPoint - triPts[0];

    float d = DotProduct(vp, e10);
    float e = DotProduct(vp, e20);

    float x = d * c - e * b;
    if (x < 0.0f)
        return false;
    float y = e * a - d * b;
    if (y < 0.0f)
        return false;
    if (x + y > ac_bb)
        return false;
    return true;
}

float CCollision::DistToLineSqr(const CVector *pVecStart, const CVector *pVecEnd, const CVector *pPoint)
{
    CVector vecLine = *pVecEnd - *pVecStart;
    CVector vecPoint = *pPoint - *pVecStart;
    float fDot = DotProduct(vecLine, vecPoint);
    if (fDot <= 0.0f)
        return vecPoint.MagnitudeSqr();

    float fLineLengthSqr = vecLine.MagnitudeSqr();
    if (fDot >= fLineLengthSqr)
        return (*pPoint - *pVecEnd).MagnitudeSqr();

    // the product in brackets, or cl divides first (docs/decompiling.md, floats)
    float fDistSqr = vecPoint.MagnitudeSqr() - (fDot * fDot) / fLineLengthSqr;
    if (fDistSqr <= 0.0f)
        fDistSqr = 0.0f;
    return fDistSqr;
}

float CCollision::DistToMathematicalLine(const CVector *pVecStart, const CVector *pVecEnd, const CVector *pPoint)
{
    CVector vecDirection = *pVecEnd - *pVecStart;

    CVector vec = *pPoint - *pVecStart;
    float fDistanceAlongLine = DotProduct(vec, vecDirection);

    float Val = vec.MagnitudeSqr() - fDistanceAlongLine * fDistanceAlongLine / vecDirection.MagnitudeSqr();
    if (Val <= 0.0f)
        return 0.0f;
    return CMaths::Sqrt(Val);
}

float CCollision::DistToMathematicalLine2D(float LineStartX, float LineStartY, float LineDirX, float LineDirY,
                                           float PointX, float PointY)
{
    float DeltaX = PointX - LineStartX;
    float DeltaY = PointY - LineStartY;

    float fDistanceAlongLine = DeltaX * LineDirX + DeltaY * LineDirY;

    float Val = DeltaX * DeltaX + DeltaY * DeltaY - fDistanceAlongLine * fDistanceAlongLine;
    if (Val <= 0.0f)
        return 0.0f;
    return CMaths::Sqrt(Val);
}

float CCollision::DistAlongLine2D(float LineStartX, float LineStartY, float LineDirX, float LineDirY, float PointX,
                                  float PointY)
{
    float DeltaX = PointX - LineStartX;
    float DeltaY = PointY - LineStartY;

    float fDistanceAlongLine = DeltaX * LineDirX + DeltaY * LineDirY;
    return fDistanceAlongLine;
}

bool CCollision::ProcessLineSphere(const CColLine &line, const CColSphere &sphere, CColPoint &colPoint,
                                   float &fCollisionRatio)
{
    CVector vecDirection = line.m_vecEnd - line.m_vecStart;
    float fMagnitudeSqr = vecDirection.MagnitudeSqr();

    CVector vec = sphere.m_vecCentre - line.m_vecStart;
    float b = -DotProduct(vecDirection, vec);
    float c = vec.MagnitudeSqr() - CMaths::Sqr(sphere.m_fRadius);
    float d = CMaths::Sqr(b) - c * fMagnitudeSqr;

    if (d < 0.0f)
        return false;

    float fRatio = (-b - CMaths::Sqrt(d)) / fMagnitudeSqr;

    if (fRatio < 0.0f || fRatio > 1.0f)
        return false;

    if (fRatio < fCollisionRatio)
    {
        CVector vecPosition = line.m_vecStart + (line.m_vecEnd - line.m_vecStart) * fRatio;
        CVector vecNormal = vecPosition - sphere.m_vecCentre;
        vecNormal.Normalise();
        colPoint.SetPosition(vecPosition);
        colPoint.SetNormal(vecNormal);
        colPoint.SetDataB(sphere.m_data);
        colPoint.SetSurfaceTypeA(0);
        colPoint.SetPieceTypeA(COLPOINT_PIECETYPE_DEFAULT);
        fCollisionRatio = fRatio;
        ms_iProcessLineNumCrossings += 2;
        return true;
    }
    return false;
}

bool CCollision::TestLineBox_DW(const CColLine &line, const CBox &box)
{
    // One element per line, as the DWARF's inlined operator- calls (lines 2208-2211) have them: the order sets the
    // order of the loads, and so Reassociate's ranks (rd.z * r in the x block).
    // clang-format off
    CVector d[4] = {box.m_vecMax - line.m_vecStart,
                    line.m_vecStart - box.m_vecMin,
                    box.m_vecMax - line.m_vecEnd,
                    line.m_vecEnd - box.m_vecMin};
    // clang-format on

    // An outcode per point from the differences' sign bits: a bit per box face the point is outside (bit 0: x below
    // the minimum, bit 1: above the maximum, then y and z). Both points outside one face: no hit; either inside the
    // box: a hit; otherwise the line is tested against each face it crosses. Here each sign bit is shifted down into
    // place one at a time, with the bits already there masked out of the next difference
    uint32 *p = (uint32 *)d;
    int32 s = (((((p[0] & 0xBFFFFFFF | p[3] >> 1) >> 1 | p[4] & 0x9FFFFFFF) >> 1 | p[1] & 0x8FFFFFFF) >> 1 |
                 p[5] & 0x87FFFFFF) >> 1 |
                p[2] & 0x83FFFFFF) >> 26;
    int32 e = (((((p[6] & 0xBFFFFFFF | p[9] >> 1) >> 1 | p[10] & 0x9FFFFFFF) >> 1 | p[7] & 0x8FFFFFFF) >> 1 |
                 p[11] & 0x87FFFFFF) >> 1 |
                p[8] & 0x83FFFFFF) >> 26;
    if (e & s)
        return false;
    if (e * s == 0)
        return true;
    int32 b = s | e;
    CVector rd = line.m_vecEnd - line.m_vecStart;
    float recip, x, y, z, r;

    if (b & 3)
    {
        recip = 1.0f / rd.x;
        if (b & 1)
        {
            r = -(d[1].x * recip);
            y = rd.y * r + line.m_vecStart.y;
            z = rd.z * r + line.m_vecStart.z;
            if (y > box.m_vecMin.y && y < box.m_vecMax.y && z > box.m_vecMin.z && z < box.m_vecMax.z)
                return true;
        }
        if (b & 2)
        {
            r = d[0].x * recip;
            y = rd.y * r + line.m_vecStart.y;
            z = rd.z * r + line.m_vecStart.z;
            if (y > box.m_vecMin.y && y < box.m_vecMax.y && z > box.m_vecMin.z && z < box.m_vecMax.z)
                return true;
        }
    }
    if (b & 12)
    {
        recip = 1.0f / rd.y;
        if (b & 4)
        {
            r = -(d[1].y * recip);
            x = rd.x * r + line.m_vecStart.x;
            z = rd.z * r + line.m_vecStart.z;
            if (x > box.m_vecMin.x && x < box.m_vecMax.x && z > box.m_vecMin.z && z < box.m_vecMax.z)
                return true;
        }
        if (b & 8)
        {
            r = d[0].y * recip;
            x = rd.x * r + line.m_vecStart.x;
            z = rd.z * r + line.m_vecStart.z;
            if (x > box.m_vecMin.x && x < box.m_vecMax.x && z > box.m_vecMin.z && z < box.m_vecMax.z)
                return true;
        }
    }
    if (b & 48)
    {
        recip = 1.0f / rd.z;
        if (b & 16)
        {
            r = -(d[1].z * recip);
            x = rd.x * r + line.m_vecStart.x;
            y = rd.y * r + line.m_vecStart.y;
            if (x > box.m_vecMin.x && x < box.m_vecMax.x && y > box.m_vecMin.y && y < box.m_vecMax.y)
                return true;
        }
        if (b & 32)
        {
            r = d[0].z * recip;
            x = rd.x * r + line.m_vecStart.x;
            y = rd.y * r + line.m_vecStart.y;
            if (x > box.m_vecMin.x && x < box.m_vecMax.x && y > box.m_vecMin.y && y < box.m_vecMax.y)
                return true;
        }
    }
    return false;
}

bool CCollision::TestLineBox(const CColLine &line, const CBox &box)
{
    bool res = TestLineBox_DW(line, box);
    return res;
}

bool CCollision::TestVerticalLineBox(const CColLine &Line, const CBox &box)
{
    float MinZ, MaxZ;

    if (Line.m_vecStart.x > box.m_vecMin.x && Line.m_vecStart.y > box.m_vecMin.y &&
        Line.m_vecStart.x < box.m_vecMax.x && Line.m_vecStart.y < box.m_vecMax.y)
    {
        if (Line.m_vecStart.z < Line.m_vecEnd.z)
        {
            MinZ = Line.m_vecStart.z;
            MaxZ = Line.m_vecEnd.z;
        }
        else
        {
            MinZ = Line.m_vecEnd.z;
            MaxZ = Line.m_vecStart.z;
        }

        if (MinZ > box.m_vecMax.z || MaxZ < box.m_vecMin.z)
            return false;

        return true;
    }
    return false;
}

bool CCollision::ProcessLineBox(const CColLine &line, const CColBox &box, CColPoint &colPoint, float &fCollisionRatio)
{
    CVector vecFinalPosition;
    CVector vecFinalNormal;
    float fFinalRatio = 1.0f;

    if (line.m_vecStart.x > box.m_vecMin.x && line.m_vecStart.y > box.m_vecMin.y &&
        line.m_vecStart.z > box.m_vecMin.z && line.m_vecStart.x < box.m_vecMax.x &&
        line.m_vecStart.y < box.m_vecMax.y && line.m_vecStart.z < box.m_vecMax.z)
    {
        if (line.m_vecEnd.x < box.m_vecMin.x || line.m_vecEnd.y < box.m_vecMin.y || line.m_vecEnd.z < box.m_vecMin.z ||
            line.m_vecEnd.x > box.m_vecMax.x || line.m_vecEnd.y > box.m_vecMax.y || line.m_vecEnd.z > box.m_vecMax.z)
            ms_iProcessLineNumCrossings++;

        CalculateColPointInsideBox(box, line.m_vecStart, colPoint);
        colPoint.SetSurfaceTypeA(0);
        colPoint.SetPieceTypeA(COLPOINT_PIECETYPE_DEFAULT);
        colPoint.SetDataB(box.m_data);
        fCollisionRatio = 0.0f;
        return true;
    }

    float fDistance1 = box.m_vecMin.x - line.m_vecStart.x;
    float fDistance2 = box.m_vecMin.x - line.m_vecEnd.x;

    if (fDistance1 * fDistance2 < 0.0f)
    {
        float fRatio = fDistance1 / (fDistance1 - fDistance2);
        float y = (line.m_vecEnd.y - line.m_vecStart.y) * fRatio + line.m_vecStart.y;
        float z = (line.m_vecEnd.z - line.m_vecStart.z) * fRatio + line.m_vecStart.z;
        if (y > box.m_vecMin.y && y < box.m_vecMax.y && z > box.m_vecMin.z && z < box.m_vecMax.z)
        {
            if (fRatio < fFinalRatio)
            {
                fFinalRatio = fRatio;
                vecFinalPosition = CVector(box.m_vecMin.x, y, z);
                vecFinalNormal = CVector(-1.0f, 0.0f, 0.0f);
            }
        }
    }

    fDistance1 = line.m_vecStart.x - box.m_vecMax.x;
    fDistance2 = line.m_vecEnd.x - box.m_vecMax.x;

    if (fDistance1 * fDistance2 < 0.0f)
    {
        float fRatio = fDistance1 / (fDistance1 - fDistance2);
        float y = (line.m_vecEnd.y - line.m_vecStart.y) * fRatio + line.m_vecStart.y;
        float z = (line.m_vecEnd.z - line.m_vecStart.z) * fRatio + line.m_vecStart.z;
        if (y > box.m_vecMin.y && y < box.m_vecMax.y && z > box.m_vecMin.z && z < box.m_vecMax.z)
        {
            if (fRatio < fFinalRatio)
            {
                fFinalRatio = fRatio;
                vecFinalPosition = CVector(box.m_vecMax.x, y, z);
                vecFinalNormal = CVector(1.0f, 0.0f, 0.0f);
            }
        }
    }

    fDistance1 = box.m_vecMin.y - line.m_vecStart.y;
    fDistance2 = box.m_vecMin.y - line.m_vecEnd.y;

    if (fDistance1 * fDistance2 < 0.0f)
    {
        float fRatio = fDistance1 / (fDistance1 - fDistance2);
        float x = (line.m_vecEnd.x - line.m_vecStart.x) * fRatio + line.m_vecStart.x;
        float z = (line.m_vecEnd.z - line.m_vecStart.z) * fRatio + line.m_vecStart.z;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x && z > box.m_vecMin.z && z < box.m_vecMax.z)
        {
            if (fRatio < fFinalRatio)
            {
                fFinalRatio = fRatio;
                vecFinalPosition = CVector(x, box.m_vecMin.y, z);
                vecFinalNormal = CVector(0.0f, -1.0f, 0.0f);
            }
        }
    }

    fDistance1 = line.m_vecStart.y - box.m_vecMax.y;
    fDistance2 = line.m_vecEnd.y - box.m_vecMax.y;

    if (fDistance1 * fDistance2 < 0.0f)
    {
        float fRatio = fDistance1 / (fDistance1 - fDistance2);
        float x = (line.m_vecEnd.x - line.m_vecStart.x) * fRatio + line.m_vecStart.x;
        float z = (line.m_vecEnd.z - line.m_vecStart.z) * fRatio + line.m_vecStart.z;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x && z > box.m_vecMin.z && z < box.m_vecMax.z)
        {
            if (fRatio < fFinalRatio)
            {
                fFinalRatio = fRatio;
                vecFinalPosition = CVector(x, box.m_vecMax.y, z);
                vecFinalNormal = CVector(0.0f, 1.0f, 0.0f);
            }
        }
    }

    fDistance1 = box.m_vecMin.z - line.m_vecStart.z;
    fDistance2 = box.m_vecMin.z - line.m_vecEnd.z;

    if (fDistance1 * fDistance2 < 0.0f)
    {
        float fRatio = fDistance1 / (fDistance1 - fDistance2);
        float x = (line.m_vecEnd.x - line.m_vecStart.x) * fRatio + line.m_vecStart.x;
        float y = (line.m_vecEnd.y - line.m_vecStart.y) * fRatio + line.m_vecStart.y;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x && y > box.m_vecMin.y && y < box.m_vecMax.y)
        {
            if (fRatio < fFinalRatio)
            {
                fFinalRatio = fRatio;
                vecFinalPosition = CVector(x, y, box.m_vecMin.z);
                vecFinalNormal = CVector(0.0f, 0.0f, -1.0f);
            }
        }
    }

    fDistance1 = line.m_vecStart.z - box.m_vecMax.z;
    fDistance2 = line.m_vecEnd.z - box.m_vecMax.z;

    if (fDistance1 * fDistance2 < 0.0f)
    {
        float fRatio = fDistance1 / (fDistance1 - fDistance2);
        float x = (line.m_vecEnd.x - line.m_vecStart.x) * fRatio + line.m_vecStart.x;
        float y = (line.m_vecEnd.y - line.m_vecStart.y) * fRatio + line.m_vecStart.y;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x && y > box.m_vecMin.y && y < box.m_vecMax.y)
        {
            if (fRatio < fFinalRatio)
            {
                fFinalRatio = fRatio;
                vecFinalPosition = CVector(x, y, box.m_vecMax.z);
                vecFinalNormal = CVector(0.0f, 0.0f, 1.0f);
            }
        }
    }

    if (fFinalRatio < fCollisionRatio)
    {
        colPoint.SetPosition(vecFinalPosition);
        colPoint.SetNormal(vecFinalNormal);
        colPoint.SetDataB(box.m_data);
        colPoint.SetSurfaceTypeA(0);
        colPoint.SetPieceTypeA(COLPOINT_PIECETYPE_DEFAULT);
        fCollisionRatio = fFinalRatio;

        if (line.m_vecEnd.x < box.m_vecMin.x || line.m_vecEnd.y < box.m_vecMin.y || line.m_vecEnd.z < box.m_vecMin.z ||
            line.m_vecEnd.x > box.m_vecMax.x || line.m_vecEnd.y > box.m_vecMax.y || line.m_vecEnd.z > box.m_vecMax.z)
            ms_iProcessLineNumCrossings += 2;
        else
            ms_iProcessLineNumCrossings++;
        return true;
    }
    return false;
}

bool CCollision::Test2DLineAgainst2DLine(float Start1X, float Start1Y, float Delta1X, float Delta1Y, float Start2X,
                                         float Start2Y, float Delta2X, float Delta2Y)
{
    float DotPr1 = (Start2X - Start1X) * Delta1Y - (Start2Y - Start1Y) * Delta1X;
    float DotPr2 = (Start2X - Start1X + Delta2X) * Delta1Y - (Start2Y - Start1Y + Delta2Y) * Delta1X;
    if (DotPr1 * DotPr2 > 0.0f)
        return false;

    DotPr1 = (Start1X - Start2X) * Delta2Y - (Start1Y - Start2Y) * Delta2X;
    DotPr2 = (Start1X - Start2X + Delta1X) * Delta2Y - (Start1Y - Start2Y + Delta1Y) * Delta2X;
    if (DotPr1 * DotPr2 > 0.0f)
        return false;

    return true;
}

bool ProcessDiscCollision(CColPoint &tempTriCol, const CMatrix &matBA, const CColDisk &disk, CColPoint &colPoint,
                          bool &lineCollision, float &lineRatio, CColPoint &lineColPoint)
{
    CVector vecTempColPt, vecTempColNorm;
    bool bCollided = false;
    float fWheelOffsetCalc;

    vecTempColPt = matBA * tempTriCol.GetPosition();
    vecTempColNorm = Multiply3x3(matBA, tempTriCol.GetNormal());

    if (CMaths::Abs(DotProduct(vecTempColNorm, disk.m_vecThickness)) < 0.77f &&
        CMaths::Abs(DotProduct(disk.m_vecThickness, vecTempColPt - disk.m_vecCentre)) < disk.m_fThickness)
    {
        // FAKEMATCH (#957): Android squares the differences in the expression; only these locals load them before the
        // radius, as the original does
        float fOffsetY = vecTempColPt.y - disk.m_vecCentre.y;
        float fOffsetX = vecTempColPt.x - disk.m_vecCentre.x;
        fWheelOffsetCalc = CMaths::Sqr(disk.m_fRadius) - CMaths::Sqr(fOffsetY) - CMaths::Sqr(fOffsetX);
        fWheelOffsetCalc = vecTempColPt.z + CMaths::Sqrt(fWheelOffsetCalc);

        if (fWheelOffsetCalc >= lineRatio)
        {
            lineCollision = true;
            lineRatio = fWheelOffsetCalc;
            lineColPoint = tempTriCol;
            lineColPoint.SetDepth(tempTriCol.GetDepth());
        }
    }
    // 17 is Android's COLPOINT_PIECETYPE_FRONTBIKEWHEEL
    else if (disk.m_data.m_nPieceType < 17 && tempTriCol.GetDepth() > colPoint.GetDepth())
    {
        colPoint = tempTriCol;
        colPoint.SetDepth(tempTriCol.GetDepth());
        colPoint.SetSurfaceTypeB(60);
        bCollided = true;
    }
    return bCollided;
}

#ifdef NONMATCHING
// The cases of the switch differ in scheduling only: the original copies fInterA and fInterB (integer moves)
// between the second and third vertices' loads, where this does them after. The copies first, last or at any
// other place in each case, the vertices' order, the declarations' order and dead locals didn't help
bool CCollision::TestLineTriangle(const CColLine &line, const CollisionVector *aVectors, const CColTriangle &triangle,
                                  const CColTrianglePlane &plane)
{
    CVector normal;
    plane.GetNormal(normal);

    float fNormalOffset = plane.GetNormalOffset();
    float fDistanceToPlane1 = DotProduct(normal, line.m_vecStart) - fNormalOffset;
    float fDistanceToPlane2 = DotProduct(normal, line.m_vecEnd) - fNormalOffset;
    if (fDistanceToPlane1 * fDistanceToPlane2 <= 0.0f)
    {
        CVector vecDelta = line.m_vecEnd - line.m_vecStart;

        float a = normal.x;
        float b = normal.y;
        float c = normal.z;
        float d = fNormalOffset;

        float t = (d - a * line.m_vecStart.x - b * line.m_vecStart.y - c * line.m_vecStart.z) /
                  (a * vecDelta.x + b * vecDelta.y + c * vecDelta.z);
        CVector vecInter = line.m_vecStart + vecDelta * t;

        float fInterA, fInterB;
        float fVertex1A, fVertex1B, fVertex3A, fVertex3B, fVertex2A, fVertex2B;
        switch (plane.m_nPrincipalAxis)
        {
        case PRINCIPAL_AXIS_POS_X:
            fVertex1A = aVectors[triangle.m_nIndex1].y / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].z / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex2].y / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex2].z / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex3].y / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex3].z / 128.0f;
            fInterA = vecInter.y;
            fInterB = vecInter.z;
            break;
        case PRINCIPAL_AXIS_NEG_X:
            fVertex1A = aVectors[triangle.m_nIndex1].y / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].z / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex2].y / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex2].z / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex3].y / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex3].z / 128.0f;
            fInterA = vecInter.y;
            fInterB = vecInter.z;
            break;
        case PRINCIPAL_AXIS_POS_Y:
            fVertex1A = aVectors[triangle.m_nIndex1].z / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].x / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex2].z / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex2].x / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex3].z / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex3].x / 128.0f;
            fInterA = vecInter.z;
            fInterB = vecInter.x;
            break;
        case PRINCIPAL_AXIS_NEG_Y:
            fVertex1A = aVectors[triangle.m_nIndex1].z / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].x / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex2].z / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex2].x / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex3].z / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex3].x / 128.0f;
            fInterA = vecInter.z;
            fInterB = vecInter.x;
            break;
        case PRINCIPAL_AXIS_POS_Z:
            fVertex1A = aVectors[triangle.m_nIndex1].x / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].y / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex2].x / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex2].y / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex3].x / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex3].y / 128.0f;
            fInterA = vecInter.x;
            fInterB = vecInter.y;
            break;
        case PRINCIPAL_AXIS_NEG_Z:
            fVertex1A = aVectors[triangle.m_nIndex1].x / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].y / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex2].x / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex2].y / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex3].x / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex3].y / 128.0f;
            fInterA = vecInter.x;
            fInterB = vecInter.y;
            break;
        }

        if (((fVertex3A - fVertex1A) * (fInterB - fVertex1B) - (fVertex3B - fVertex1B) * (fInterA - fVertex1A)) < 0.0f)
            return false;
        if (((fVertex2A - fVertex1A) * (fInterB - fVertex1B) - (fVertex2B - fVertex1B) * (fInterA - fVertex1A)) > 0.0f)
            return false;
        if (((fVertex2A - fVertex3A) * (fInterB - fVertex3B) - (fVertex2B - fVertex3B) * (fInterA - fVertex3A)) < 0.0f)
            return false;

        return true;
    }
    return false;
}
#endif

#ifdef NONMATCHING
// As TestLineTriangle: everything outside the switch matches, and its cases differ in when the copies of
// fInterA and fInterB are scheduled
bool CCollision::ProcessLineTriangle(const CColLine &line, const CollisionVector *aVectors,
                                     const CColTriangle &triangle, const CColTrianglePlane &plane, CColPoint &colPoint,
                                     float &fCollisionRatio, CStoredCollPoly *pStoredPoly)
{
    CVector normal;
    plane.GetNormal(normal);

    float fNormalOffset = plane.GetNormalOffset();
    float fDistanceToPlane1 = DotProduct(normal, line.m_vecStart) - fNormalOffset;
    float fDistanceToPlane2 = DotProduct(normal, line.m_vecEnd) - fNormalOffset;
    if (fDistanceToPlane1 * fDistanceToPlane2 <= 0.0f)
    {
        CVector vecDelta = line.m_vecEnd - line.m_vecStart;

        float a = normal.x;
        float b = normal.y;
        float c = normal.z;
        float d = fNormalOffset;

        float t = (d - a * line.m_vecStart.x - b * line.m_vecStart.y - c * line.m_vecStart.z) /
                  (a * vecDelta.x + b * vecDelta.y + c * vecDelta.z);
        CVector vecInter = line.m_vecStart + vecDelta * t;

        float fInterA, fInterB;
        float fVertex1A, fVertex1B, fVertex3A, fVertex3B, fVertex2A, fVertex2B;
        switch (plane.m_nPrincipalAxis)
        {
        case PRINCIPAL_AXIS_POS_X:
            fVertex1A = aVectors[triangle.m_nIndex1].y / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].z / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex2].y / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex2].z / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex3].y / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex3].z / 128.0f;
            fInterA = vecInter.y;
            fInterB = vecInter.z;
            break;
        case PRINCIPAL_AXIS_NEG_X:
            fVertex1A = aVectors[triangle.m_nIndex1].y / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].z / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex2].y / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex2].z / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex3].y / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex3].z / 128.0f;
            fInterA = vecInter.y;
            fInterB = vecInter.z;
            break;
        case PRINCIPAL_AXIS_POS_Y:
            fVertex1A = aVectors[triangle.m_nIndex1].z / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].x / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex2].z / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex2].x / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex3].z / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex3].x / 128.0f;
            fInterA = vecInter.z;
            fInterB = vecInter.x;
            break;
        case PRINCIPAL_AXIS_NEG_Y:
            fVertex1A = aVectors[triangle.m_nIndex1].z / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].x / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex2].z / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex2].x / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex3].z / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex3].x / 128.0f;
            fInterA = vecInter.z;
            fInterB = vecInter.x;
            break;
        case PRINCIPAL_AXIS_POS_Z:
            fVertex1A = aVectors[triangle.m_nIndex1].x / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].y / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex2].x / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex2].y / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex3].x / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex3].y / 128.0f;
            fInterA = vecInter.x;
            fInterB = vecInter.y;
            break;
        case PRINCIPAL_AXIS_NEG_Z:
            fVertex1A = aVectors[triangle.m_nIndex1].x / 128.0f;
            fVertex1B = aVectors[triangle.m_nIndex1].y / 128.0f;
            fVertex3A = aVectors[triangle.m_nIndex2].x / 128.0f;
            fVertex3B = aVectors[triangle.m_nIndex2].y / 128.0f;
            fVertex2A = aVectors[triangle.m_nIndex3].x / 128.0f;
            fVertex2B = aVectors[triangle.m_nIndex3].y / 128.0f;
            fInterA = vecInter.x;
            fInterB = vecInter.y;
            break;
        }

        if (((fVertex3A - fVertex1A) * (fInterB - fVertex1B) - (fVertex3B - fVertex1B) * (fInterA - fVertex1A)) < 0.0f)
            return false;
        if (((fVertex2A - fVertex1A) * (fInterB - fVertex1B) - (fVertex2B - fVertex1B) * (fInterA - fVertex1A)) > 0.0f)
            return false;
        if (((fVertex2A - fVertex3A) * (fInterB - fVertex3B) - (fVertex2B - fVertex3B) * (fInterA - fVertex3A)) < 0.0f)
            return false;

        if (t < fCollisionRatio)
        {
            colPoint.SetPosition(line.m_vecStart + (line.m_vecEnd - line.m_vecStart) * t);
            colPoint.SetNormal(normal);
            colPoint.SetSurfaceTypeB(triangle.m_nSurfaceType);
            colPoint.SetPieceTypeB(COLPOINT_PIECETYPE_DEFAULT);
            colPoint.SetLightingB(triangle.m_nLighting);
            colPoint.SetSurfaceTypeA(0);
            colPoint.SetPieceTypeA(COLPOINT_PIECETYPE_DEFAULT);

            if (pStoredPoly)
            {
                DecompressTranslationVector(pStoredPoly->V1, aVectors[triangle.m_nIndex1]);
                DecompressTranslationVector(pStoredPoly->V2, aVectors[triangle.m_nIndex2]);
                DecompressTranslationVector(pStoredPoly->V3, aVectors[triangle.m_nIndex3]);
                pStoredPoly->bValidPolyStored = true;
                pStoredPoly->lighting = triangle.m_nLighting;
            }

            fCollisionRatio = t;
            return true;
        }
    }
    return false;
}
#endif

#ifdef NONMATCHING
// Nothing calls it here. Three differences left: the vertices' decompression is scheduled a little differently
// (two instructions swapped, twice), and the original sums the start's dot product with the normal x, y, z where
// this sums y, x, z; writing it out x, y, z fixes that but flips the (c * ZDelta) product
bool CCollision::ProcessVerticalLineTriangle(const CColLine &line, const CollisionVector *aVectors,
                                             const CColTriangle &triangle, const CColTrianglePlane &plane,
                                             CColPoint &colPoint, float &fCollisionRatio, CStoredCollPoly *pStoredPoly)
{
    CVector vec1, vec2, vec3;

    DecompressTranslationVector(vec1, aVectors[triangle.m_nIndex1]);
    DecompressTranslationVector(vec2, aVectors[triangle.m_nIndex2]);
    DecompressTranslationVector(vec3, aVectors[triangle.m_nIndex3]);

    if (line.m_vecStart.x < vec1.x)
    {
        if (line.m_vecStart.x < vec2.x && line.m_vecStart.x < vec3.x)
            return false;
    }
    else
    {
        if (line.m_vecStart.x > vec2.x && line.m_vecStart.x > vec3.x)
            return false;
    }

    if (line.m_vecStart.y < vec1.y)
    {
        if (line.m_vecStart.y < vec2.y && line.m_vecStart.y < vec3.y)
            return false;
    }
    else
    {
        if (line.m_vecStart.y > vec2.y && line.m_vecStart.y > vec3.y)
            return false;
    }

    CVector normal;
    plane.GetNormal(normal);

    float fNormalOffset = plane.GetNormalOffset();
    float fDistanceToPlane1 = DotProduct(normal, line.m_vecStart) - fNormalOffset;
    float fDistanceToPlane2 = DotProduct(normal, line.m_vecEnd) - fNormalOffset;
    if (fDistanceToPlane1 * fDistanceToPlane2 <= 0.0f)
    {
        float ZDelta = line.m_vecEnd.z - line.m_vecStart.z;

        float a = normal.x;
        float b = normal.y;
        float c = normal.z;
        float d = fNormalOffset;

        float t = (d - a * line.m_vecStart.x - b * line.m_vecStart.y - c * line.m_vecStart.z) / (c * ZDelta);

        CVector vecInter = line.m_vecStart;
        vecInter.z += ZDelta * t;

        float fInterA, fInterB;
        float fVertex1A, fVertex1B, fVertex3A, fVertex3B, fVertex2A, fVertex2B;
        switch (plane.m_nPrincipalAxis)
        {
        case PRINCIPAL_AXIS_POS_X:
            fVertex1A = vec1.y;
            fVertex1B = vec1.z;
            fVertex2A = vec2.y;
            fVertex2B = vec2.z;
            fVertex3A = vec3.y;
            fVertex3B = vec3.z;
            fInterA = vecInter.y;
            fInterB = vecInter.z;
            break;
        case PRINCIPAL_AXIS_NEG_X:
            fVertex1A = vec1.y;
            fVertex1B = vec1.z;
            fVertex3A = vec2.y;
            fVertex3B = vec2.z;
            fVertex2A = vec3.y;
            fVertex2B = vec3.z;
            fInterA = vecInter.y;
            fInterB = vecInter.z;
            break;
        case PRINCIPAL_AXIS_POS_Y:
            fVertex1A = vec1.z;
            fVertex1B = vec1.x;
            fVertex2A = vec2.z;
            fVertex2B = vec2.x;
            fVertex3A = vec3.z;
            fVertex3B = vec3.x;
            fInterA = vecInter.z;
            fInterB = vecInter.x;
            break;
        case PRINCIPAL_AXIS_NEG_Y:
            fVertex1A = vec1.z;
            fVertex1B = vec1.x;
            fVertex3A = vec2.z;
            fVertex3B = vec2.x;
            fVertex2A = vec3.z;
            fVertex2B = vec3.x;
            fInterA = vecInter.z;
            fInterB = vecInter.x;
            break;
        case PRINCIPAL_AXIS_POS_Z:
            fVertex1A = vec1.x;
            fVertex1B = vec1.y;
            fVertex2A = vec2.x;
            fVertex2B = vec2.y;
            fVertex3A = vec3.x;
            fVertex3B = vec3.y;
            fInterA = vecInter.x;
            fInterB = vecInter.y;
            break;
        case PRINCIPAL_AXIS_NEG_Z:
            fVertex1A = vec1.x;
            fVertex1B = vec1.y;
            fVertex3A = vec2.x;
            fVertex3B = vec2.y;
            fVertex2A = vec3.x;
            fVertex2B = vec3.y;
            fInterA = vecInter.x;
            fInterB = vecInter.y;
            break;
        }

        if (((fVertex3A - fVertex1A) * (fInterB - fVertex1B) - (fVertex3B - fVertex1B) * (fInterA - fVertex1A)) < 0.0f)
            return false;
        if (((fVertex2A - fVertex1A) * (fInterB - fVertex1B) - (fVertex2B - fVertex1B) * (fInterA - fVertex1A)) > 0.0f)
            return false;
        if (((fVertex2A - fVertex3A) * (fInterB - fVertex3B) - (fVertex2B - fVertex3B) * (fInterA - fVertex3A)) < 0.0f)
            return false;

        if (t < fCollisionRatio)
        {
            colPoint.SetPosition(line.m_vecStart + (line.m_vecEnd - line.m_vecStart) * t);
            colPoint.SetNormal(normal);
            colPoint.SetSurfaceTypeB(triangle.m_nSurfaceType);
            colPoint.SetPieceTypeB(COLPOINT_PIECETYPE_DEFAULT);
            colPoint.SetLightingB(triangle.m_nLighting);
            colPoint.SetSurfaceTypeA(0);
            colPoint.SetPieceTypeA(COLPOINT_PIECETYPE_DEFAULT);

            if (pStoredPoly)
            {
                pStoredPoly->V1 = vec1;
                pStoredPoly->V2 = vec2;
                pStoredPoly->V3 = vec3;
                pStoredPoly->bValidPolyStored = true;
                pStoredPoly->lighting = triangle.m_nLighting;
            }

            fCollisionRatio = t;
            return true;
        }
    }
    return false;
}
#endif

void CCollision::CalculateTrianglePlanes(CColModel *pModel)
{
    CCollisionData *pColData = pModel->GetCollisionData();
    if (pColData)
        CalculateTrianglePlanes(pColData);
}

void CCollision::CalculateTrianglePlanes(CCollisionData *pColData)
{
    if (pColData->m_nNoOfTriangles == 0)
        return;

    if (pColData->m_pTrianglePlaneArray)
    {
        CLink<CCollisionData *> *pLink = pColData->GetLinkPtr();
        pLink->Remove();
        ms_colModelCache.GetFirst()->Insert(pLink);
    }
    else
    {
        CLink<CCollisionData *> *pLink = ms_colModelCache.Insert(pColData);
        if (pLink == NULL)
        {
            CLink<CCollisionData *> *pTail = ms_colModelCache.GetLast()->GetPrevious();
            pTail->item->RemoveTrianglePlanes();
            ms_colModelCache.Remove(pTail);
            pLink = ms_colModelCache.Insert(pColData);
        }
        pColData->CalculateTrianglePlanes();
        pColData->SetLinkPtr(pLink);
    }
}

void CCollision::RemoveTrianglePlanes(CColModel *pModel)
{
    CCollisionData *pColData = pModel->GetCollisionData();
    if (pColData)
        RemoveTrianglePlanes(pColData);
}

void CCollision::RemoveTrianglePlanes(CCollisionData *pColData)
{
    if (pColData->m_pTrianglePlaneArray == NULL)
        return;
    CLink<CCollisionData *> *pLink = pColData->GetLinkPtr();
    ms_colModelCache.Remove(pLink);
    pColData->RemoveTrianglePlanes();
}

bool CCollision::ProcessSphereSphere(const CColSphere &sphereA, const CColSphere &sphereB, CColPoint &colPoint,
                                     float &fDistanceSqr)
{
    CVector vec = sphereA.m_vecCentre - sphereB.m_vecCentre;
    float fMagnitude = vec.Magnitude() - sphereB.m_fRadius;
    float fDepth = sphereA.m_fRadius - fMagnitude;
    if (fMagnitude < 0.0f)
        fMagnitude = 0.0f;

    float fMagnitudeSqr = CMaths::Sqr(fMagnitude);
    if (fMagnitudeSqr < fDistanceSqr && fMagnitude < sphereA.m_fRadius)
    {
        vec.Normalise();
        colPoint.SetPosition(sphereA.m_vecCentre - fMagnitude * vec);
        colPoint.SetNormal(vec);
        colPoint.SetDataA(sphereA.m_data);
        colPoint.SetDataB(sphereB.m_data);
        colPoint.SetDepth(fDepth);
        fDistanceSqr = fMagnitudeSqr;
        return true;
    }
    return false;
}

// Android's is another algorithm; here it's ProcessSphereTriangle's, with no colpoint
#ifdef NONMATCHING
// Android's TestSphereTriangle is another algorithm: this is ProcessSphereTriangle's (Android's), with no colpoint,
// which is what the asm does. The decompression is scheduled a little differently, the original pushes
// CrossProduct's arguments before the square root of the magnitude, and sums the dot products with the axes y, x,
// z; writing them that way only got from 908 to 884 bytes
bool CCollision::TestSphereTriangle(const CColSphere &sphere, const CollisionVector *aVectors,
                                    const CColTriangle &triangle, const CColTrianglePlane &plane)
{
    CVector normal;
    plane.GetNormal(normal);

    float fDistanceToPlane = DotProduct(sphere.m_vecCentre, normal) - plane.GetNormalOffset();

    if (CMaths::Abs(fDistanceToPlane) > sphere.m_fRadius)
        return false;

    CVector vec1, vec2, vec3;
    DecompressTranslationVector(vec1, aVectors[triangle.m_nIndex1]);
    DecompressTranslationVector(vec2, aVectors[triangle.m_nIndex2]);
    DecompressTranslationVector(vec3, aVectors[triangle.m_nIndex3]);

    CVector vecAxisA = vec2 - vec1;
    float fMagnitude = vecAxisA.Magnitude();
    vecAxisA /= fMagnitude;

    CVector vecAxisB = CrossProduct(vecAxisA, normal);

    float fCoorVec1A = fMagnitude;
    float fCoorVec1B = 0.0f;

    CVector vec = vec3 - vec1;
    float fCoorVec2A = DotProduct(vec, vecAxisA);
    float fCoorVec2B = DotProduct(vec, vecAxisB);

    vec = sphere.m_vecCentre - vec1;
    float fCoorPointA = DotProduct(vec, vecAxisA);
    float fCoorPointB = DotProduct(vec, vecAxisB);

    int32 nNoOfEdgesWithin = 0;
    bool bWithin1 = false;
    bool bWithin2 = false;
    bool bWithin3 = false;

    if ((fCoorVec1A * fCoorPointB - fCoorPointA * fCoorVec1B) >= 0.0f)
    {
        nNoOfEdgesWithin++;
        bWithin1 = true;
    }
    if ((fCoorPointA * fCoorVec2B - fCoorVec2A * fCoorPointB) >= 0.0f)
    {
        nNoOfEdgesWithin++;
        bWithin2 = true;
    }
    if (((fCoorVec2A - fCoorVec1A) * (fCoorPointB - fCoorVec1B) -
         (fCoorVec2B - fCoorVec1B) * (fCoorPointA - fCoorVec1A)) >= 0.0f)
    {
        nNoOfEdgesWithin++;
        bWithin3 = true;
    }

    float fFinalDistance;

    switch (nNoOfEdgesWithin)
    {
    case 3:
        fFinalDistance = CMaths::Abs(fDistanceToPlane);
        break;
    case 2:
        if (!bWithin1)
        {
            float fLengthSqr = fCoorVec1A * fCoorVec1A + fCoorVec1B * fCoorVec1B;
            float fOnAxis = (fCoorVec1A * fCoorPointA + fCoorVec1B * fCoorPointB) / fLengthSqr;

            if (fOnAxis <= 0.0f)
                fFinalDistance = (sphere.m_vecCentre - vec1).Magnitude();
            else if (fOnAxis >= 1.0f)
                fFinalDistance = (sphere.m_vecCentre - vec2).Magnitude();
            else
            {
                float fToLineDist = (fCoorVec1A * fCoorPointB - fCoorPointA * fCoorVec1B) / CMaths::Sqrt(fLengthSqr);
                fFinalDistance = CMaths::Sqrt(CMaths::Sqr(fDistanceToPlane) + fToLineDist * fToLineDist);
            }
        }
        else if (!bWithin2)
        {
            float fLengthSqr = fCoorVec2A * fCoorVec2A + fCoorVec2B * fCoorVec2B;
            float fOnAxis = (fCoorVec2A * fCoorPointA + fCoorVec2B * fCoorPointB) / fLengthSqr;

            if (fOnAxis <= 0.0f)
                fFinalDistance = (sphere.m_vecCentre - vec1).Magnitude();
            else if (fOnAxis >= 1.0f)
                fFinalDistance = (sphere.m_vecCentre - vec3).Magnitude();
            else
            {
                float fToLineDist = (fCoorVec2A * fCoorPointB - fCoorPointA * fCoorVec2B) / CMaths::Sqrt(fLengthSqr);
                fFinalDistance = CMaths::Sqrt(CMaths::Sqr(fDistanceToPlane) + fToLineDist * fToLineDist);
            }
        }
        else
        {
            float fDeltaA = fCoorVec2A - fCoorVec1A;
            float fDeltaB = fCoorVec2B - fCoorVec1B;
            float fLengthSqr = fDeltaA * fDeltaA + fDeltaB * fDeltaB;
            float fOnAxis = (fDeltaA * (fCoorPointA - fCoorVec1A) + fDeltaB * (fCoorPointB - fCoorVec1B)) / fLengthSqr;

            if (fOnAxis <= 0.0f)
                fFinalDistance = (sphere.m_vecCentre - vec2).Magnitude();
            else if (fOnAxis >= 1.0f)
                fFinalDistance = (sphere.m_vecCentre - vec3).Magnitude();
            else
            {
                float fToLineDist = (fDeltaA * (fCoorPointB - fCoorVec1B) - fDeltaB * (fCoorPointA - fCoorVec1A)) /
                                    CMaths::Sqrt(fLengthSqr);
                fFinalDistance = CMaths::Sqrt(CMaths::Sqr(fDistanceToPlane) + fToLineDist * fToLineDist);
            }
        }
        break;
    case 1:
        if (bWithin1)
            fFinalDistance = (sphere.m_vecCentre - vec3).Magnitude();
        else if (bWithin2)
            fFinalDistance = (sphere.m_vecCentre - vec2).Magnitude();
        else
            fFinalDistance = (sphere.m_vecCentre - vec1).Magnitude();
        break;
    case 0:
        return false;
    }

    if (fFinalDistance < sphere.m_fRadius)
        return true;
    return false;
}
#endif
#ifdef NONMATCHING
// The original's frame has one more float (0x1c), a copy of line.m_vecStart in three slots (z, y, x) for its
// squared magnitude, and loads the centre's components before the radius. A local copy of the start got closer
// (184 bytes against 232) but lost the frame's other slots
bool CCollision::TestLineSphere(const CColLine &line, const CColSphere &sphere)
{
    CVector vecDirection = line.m_vecEnd - line.m_vecStart;
    float fMagnitude = vecDirection.Magnitude();

    CVector vec = sphere.m_vecCentre - line.m_vecStart;

    if (fMagnitude < 0.000001f)
    {
        if (vec.MagnitudeSqr() > sphere.m_fRadius * sphere.m_fRadius)
            return false;
        return true;
    }

    float fDistance = DotProduct(vecDirection, vec);

    float b = -2.0f * fDistance;
    float c = sphere.m_vecCentre.MagnitudeSqr() + line.m_vecStart.MagnitudeSqr() -
              2.0f * DotProduct(line.m_vecStart, sphere.m_vecCentre) - sphere.m_fRadius * sphere.m_fRadius;
    float d = b * b - 4.0f * CMaths::Sqr(fMagnitude) * c;
    if (d < 0.0f)
        return false;

    float fRatio = (-b - CMaths::Sqrt(d)) / (2.0f * CMaths::Sqr(fMagnitude));
    if (fRatio < 0.0f || fRatio > 1.0f)
        return false;
    return true;
}
#endif

float CCollision::DistToLine(const CVector *pVecStart, const CVector *pVecEnd, const CVector *pPoint)
{
    CVector vecLine = *pVecEnd - *pVecStart;
    CVector vecPoint = *pPoint - *pVecStart;
    float fDot = DotProduct(vecLine, vecPoint);
    if (fDot <= 0.0f)
        return vecPoint.Magnitude();

    float fLineLengthSqr = vecLine.MagnitudeSqr();
    if (fDot >= fLineLengthSqr)
        return (*pPoint - *pVecEnd).Magnitude();

    // the product in brackets, or cl divides first (docs/decompiling.md, floats)
    float fDistSqr = vecPoint.MagnitudeSqr() - (fDot * fDot) / fLineLengthSqr;
    if (fDistSqr <= 0.0f)
        return 0.0f;
    return CMaths::Sqrt(fDistSqr);
}
#ifdef NONMATCHING
// Android's, untouched: the original's frame is 12 bytes smaller (0x138 against 0x144) and the function 0x4c bytes
// longer, so a CVector local is shared or missing here and something is written out differently; not looked into
// further
bool CCollision::ProcessSphereTriangle(const CColSphere &sphere, const CollisionVector *aVectors,
                                       const CColTriangle &triangle, const CColTrianglePlane &plane,
                                       CColPoint &colPoint, float &fDistanceSqr)
{
    CVector normal;
    plane.GetNormal(normal);

    float fDistanceToPlane = DotProduct(sphere.m_vecCentre, normal) - plane.GetNormalOffset();

    if (CMaths::Abs(fDistanceToPlane) > sphere.m_fRadius || CMaths::Sqr(fDistanceToPlane) > fDistanceSqr)
        return false;

    CVector vec1, vec2, vec3;
    DecompressTranslationVector(vec1, aVectors[triangle.m_nIndex1]);
    DecompressTranslationVector(vec2, aVectors[triangle.m_nIndex2]);
    DecompressTranslationVector(vec3, aVectors[triangle.m_nIndex3]);

    CVector vecAxisA = vec2 - vec1;
    float fMagnitude = vecAxisA.Magnitude();
    vecAxisA /= fMagnitude;

    CVector vecAxisB = CrossProduct(vecAxisA, normal);

    float fCoorVec1A = fMagnitude;
    float fCoorVec1B = 0.0f;

    CVector vec = vec3 - vec1;
    float fCoorVec2A = DotProduct(vec, vecAxisA);
    float fCoorVec2B = DotProduct(vec, vecAxisB);

    vec = sphere.m_vecCentre - vec1;
    float fCoorPointA = DotProduct(vec, vecAxisA);
    float fCoorPointB = DotProduct(vec, vecAxisB);

    int32 nNoOfEdgesWithin = 0;
    bool bWithin1 = false;
    bool bWithin2 = false;
    bool bWithin3 = false;

    if ((fCoorVec1A * fCoorPointB - fCoorPointA * fCoorVec1B) >= 0.0f)
    {
        nNoOfEdgesWithin++;
        bWithin1 = true;
    }
    if ((fCoorPointA * fCoorVec2B - fCoorVec2A * fCoorPointB) >= 0.0f)
    {
        nNoOfEdgesWithin++;
        bWithin2 = true;
    }
    if (((fCoorVec2A - fCoorVec1A) * (fCoorPointB - fCoorVec1B) -
         (fCoorVec2B - fCoorVec1B) * (fCoorPointA - fCoorVec1A)) >= 0.0f)
    {
        nNoOfEdgesWithin++;
        bWithin3 = true;
    }

    float fFinalDistance;
    CVector vecFinalPoint;

    switch (nNoOfEdgesWithin)
    {
    case 3:
        vecFinalPoint = sphere.m_vecCentre - normal * fDistanceToPlane;
        fFinalDistance = CMaths::Abs(fDistanceToPlane);
        break;
    case 2:
        if (!bWithin1)
        {
            float fLengthSqr = fCoorVec1A * fCoorVec1A + fCoorVec1B * fCoorVec1B;
            float fOnAxis = (fCoorVec1A * fCoorPointA + fCoorVec1B * fCoorPointB) / fLengthSqr;

            if (fOnAxis <= 0.0f)
            {
                vecFinalPoint = vec1;
                fFinalDistance = (sphere.m_vecCentre - vec1).Magnitude();
            }
            else if (fOnAxis >= 1.0f)
            {
                vecFinalPoint = vec2;
                fFinalDistance = (sphere.m_vecCentre - vec2).Magnitude();
            }
            else
            {
                float fToLineDist = (fCoorVec1A * fCoorPointB - fCoorPointA * fCoorVec1B) / CMaths::Sqrt(fLengthSqr);
                fFinalDistance = CMaths::Sqrt(CMaths::Sqr(fDistanceToPlane) + fToLineDist * fToLineDist);
                vecFinalPoint = vec1 + (vec2 - vec1) * fOnAxis;
            }
        }
        else if (!bWithin2)
        {
            float fLengthSqr = fCoorVec2A * fCoorVec2A + fCoorVec2B * fCoorVec2B;
            float fOnAxis = (fCoorVec2A * fCoorPointA + fCoorVec2B * fCoorPointB) / fLengthSqr;

            if (fOnAxis <= 0.0f)
            {
                vecFinalPoint = vec1;
                fFinalDistance = (sphere.m_vecCentre - vec1).Magnitude();
            }
            else if (fOnAxis >= 1.0f)
            {
                vecFinalPoint = vec3;
                fFinalDistance = (sphere.m_vecCentre - vec3).Magnitude();
            }
            else
            {
                float fToLineDist = (fCoorVec2A * fCoorPointB - fCoorPointA * fCoorVec2B) / CMaths::Sqrt(fLengthSqr);
                fFinalDistance = CMaths::Sqrt(CMaths::Sqr(fDistanceToPlane) + fToLineDist * fToLineDist);
                vecFinalPoint = vec1 + (vec3 - vec1) * fOnAxis;
            }
        }
        else
        {
            float fDeltaA = fCoorVec2A - fCoorVec1A;
            float fDeltaB = fCoorVec2B - fCoorVec1B;
            float fLengthSqr = fDeltaA * fDeltaA + fDeltaB * fDeltaB;
            float fOnAxis = (fDeltaA * (fCoorPointA - fCoorVec1A) + fDeltaB * (fCoorPointB - fCoorVec1B)) / fLengthSqr;

            if (fOnAxis <= 0.0f)
            {
                vecFinalPoint = vec2;
                fFinalDistance = (sphere.m_vecCentre - vec2).Magnitude();
            }
            else if (fOnAxis >= 1.0f)
            {
                vecFinalPoint = vec3;
                fFinalDistance = (sphere.m_vecCentre - vec3).Magnitude();
            }
            else
            {
                float fToLineDist = (fDeltaA * (fCoorPointB - fCoorVec1B) - fDeltaB * (fCoorPointA - fCoorVec1A)) /
                                    CMaths::Sqrt(fLengthSqr);
                fFinalDistance = CMaths::Sqrt(CMaths::Sqr(fDistanceToPlane) + fToLineDist * fToLineDist);
                vecFinalPoint = vec2 + (vec3 - vec2) * fOnAxis;
            }
        }
        break;
    case 1:
        if (bWithin1)
        {
            vecFinalPoint = vec3;
            fFinalDistance = (sphere.m_vecCentre - vec3).Magnitude();
        }
        else if (bWithin2)
        {
            vecFinalPoint = vec2;
            fFinalDistance = (sphere.m_vecCentre - vec2).Magnitude();
        }
        else
        {
            vecFinalPoint = vec1;
            fFinalDistance = (sphere.m_vecCentre - vec1).Magnitude();
        }
        break;
    default:
        fFinalDistance = fDistanceSqr;
        break;
    }

    float fFinalDistanceSqr = CMaths::Sqr(fFinalDistance);

    if (fFinalDistance < sphere.m_fRadius && fFinalDistanceSqr < fDistanceSqr)
    {
        CVector vecNormal = sphere.m_vecCentre - vecFinalPoint;
        vecNormal.Normalise();
        colPoint.SetPosition(vecFinalPoint);
        colPoint.SetNormal(vecNormal);
        colPoint.SetDataA(sphere.m_data);
        colPoint.SetSurfaceTypeB(triangle.m_nSurfaceType);
        colPoint.SetPieceTypeB(COLPOINT_PIECETYPE_DEFAULT);
        colPoint.SetDepth(sphere.m_fRadius - fFinalDistance);
        fDistanceSqr = fFinalDistanceSqr;
        return true;
    }

    return false;
}
#endif

