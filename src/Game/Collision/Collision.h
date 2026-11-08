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
    static float DistAlongLine2D(float LineStartX, float LineStartY, float LineDirX, float LineDirY, float PointX,
                                 float PointY);
    static int32 ProcessColModels(const CMatrix &matA, CColModel &colModelA, const CMatrix &matB, CColModel &colModelB,
                                  CColPoint *aColPoints, CColPoint *aLineColPoints, float *aLineRatios,
                                  bool bReturnAllCollisions);
    static bool Test2DLineAgainst2DLine(float Start1X, float Start1Y, float Delta1X, float Delta1Y, float Start2X,
                                        float Start2Y, float Delta2X, float Delta2Y);
    static float DistToMathematicalLine(const CVector *pVecStart, const CVector *pVecEnd, const CVector *pPoint);
};
