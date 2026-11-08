// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "CompressedFloat.h"

class CColLine;
class CColPoint;
class CMatrix;
class CColModel;
class CColBox;
class CColSphere;
class CBox;
class CCollisionData;
class CSphere;
class CColTriangle;
class CColTrianglePlane;
class CStoredCollPoly;
class CVector;

class CCollision
{
public:
    static void CalculateTrianglePlanes(CColModel *pModel);
    static bool TestSphereBox(const CSphere &sphere, const CBox &box);
    static bool TestSphereTriangle(const CColSphere &sphere, const CollisionVector *aVectors,
                                   const CColTriangle &triangle, const CColTrianglePlane &plane);
    static bool TestLineSphere(const CColLine &line, const CColSphere &sphere);
    static void RemoveTrianglePlanes(CCollisionData *pColData);
    static float DistToLine(const CVector *pLineStart, const CVector *pLineEnd, const CVector *pPoint);
    static bool CheckCameraCollisionBuildings(int32 X, int32 Y, CColBox *pBox, CColSphere *pSph, CColSphere *pA,
                                              CColSphere *pB);
    static void SortOutCollisionAfterLoad();
    static uint32 ms_iProcessLineNumCrossings;
    static bool ProcessSphereBox(const CColSphere &sphere, const CColBox &box, CColPoint &colPoint,
                                 float &fDistanceSqr);
    static bool TestLineOfSight(const CColLine &line, const CMatrix &mat, CColModel &colModel, bool bSeeThroughStuff,
                                bool bShootThroughStuff);
    static bool ProcessLineOfSight(const CColLine &line, const CMatrix &mat, CColModel &colModel, CColPoint &colPoint,
                                   float &fCollisionRatio, bool bSeeThroughStuff, bool bShootThroughStuff);
    static bool ProcessVerticalLine(const CColLine &Line, const CMatrix &mat, CColModel &colModel, CColPoint &colPoint,
                                    float &fCollisionRatio, bool bSeeThroughStuff, bool bShootThroughStuff,
                                    CStoredCollPoly *pStoredPoly);
    static int32 ProcessColModels(const CMatrix &matA, CColModel &colModelA, const CMatrix &matB, CColModel &colModelB,
                                  CColPoint *aColPoints, CColPoint *aLineColPoints, float *aLineRatios,
                                  bool bReturnAllCollisions);
};
