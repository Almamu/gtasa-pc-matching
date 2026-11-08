// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "CompressedFloat.h"
#include "../Core/Game.h"
#include "../Templates/LinkList.h"

class CColLine;
class CColPoint;
class CMatrix;
class CColModel;
class CColBox;
class CColPoint;
class CColSphere;
class CBox;
class CCollisionData;
class CSphere;
class CColTriangle;
class CColTrianglePlane;
class CVector;
class CStoredCollPoly;

class CCollision
{
public:
    static uint32 ms_iProcessLineNumCrossings;

protected:
    // its constructor makes it a global with an initialiser, so it's only declared here (unk_96592c)
    static CLinkList<CCollisionData *> ms_colModelCache;
    static eLevelName ms_collisionInMemory;

public:
    static void Init();
    static void Shutdown();
    static void Update();
    static bool TestLineOfSight(const CColLine &line, const CMatrix &mat, CColModel &colModel,
                                bool bSeeThroughStuff, bool bShootThroughStuff);
    static bool ProcessVerticalLine(const CColLine &Line, const CMatrix &mat, CColModel &colModel,
                                    CColPoint &colPoint, float &fCollisionRatio, bool bSeeThroughStuff,
                                    bool bShootThroughStuff, CStoredCollPoly *pStoredPoly);
    static void CalculateTrianglePlanes(CColModel *pModel);
    static void RemoveTrianglePlanes(CColModel *pModel);
    static void CalculateTrianglePlanes(CCollisionData *pColData);
    static bool TestSphereSphere(const CColSphere &sphereA, const CColSphere &sphereB);
    static bool ProcessSphereSphere(const CColSphere &sphereA, const CColSphere &sphereB, CColPoint &colPoint,
                                    float &fDistanceSqr);
    static bool TestSphereBox(const CSphere &sphere, const CBox &box);
    static bool ProcessSphereBox(const CColSphere &sphere, const CColBox &box, CColPoint &colPoint,
                                 float &fDistanceSqr);
    static bool TestSphereTriangle(const CColSphere &sphere, const CollisionVector *aVectors,
                                   const CColTriangle &triangle, const CColTrianglePlane &plane);
    static bool ProcessLineSphere(const CColLine &line, const CColSphere &sphere, CColPoint &colPoint,
                                  float &fCollisionRatio);
    static bool TestLineBox_DW(const CColLine &line, const CBox &box);
    static bool TestLineBox(const CColLine &line, const CBox &box);
    static bool TestVerticalLineBox(const CColLine &Line, const CBox &box);
    static bool ProcessLineBox(const CColLine &line, const CColBox &box, CColPoint &colPoint, float &fCollisionRatio);
    static bool Test2DLineAgainst2DLine(float Start1X, float Start1Y, float Delta1X, float Delta1Y, float Start2X,
                                        float Start2Y, float Delta2X, float Delta2Y);
    static bool TestLineTriangle(const CColLine &line, const CollisionVector *aVectors, const CColTriangle &triangle,
                                 const CColTrianglePlane &plane);
    static bool ProcessLineTriangle(const CColLine &line, const CollisionVector *aVectors, const CColTriangle &triangle,
                                    const CColTrianglePlane &plane, CColPoint &colPoint, float &fCollisionRatio,
                                    CStoredCollPoly *pStoredPoly);
    static bool ProcessVerticalLineTriangle(const CColLine &line, const CollisionVector *aVectors,
                                            const CColTriangle &triangle, const CColTrianglePlane &plane,
                                            CColPoint &colPoint, float &fCollisionRatio, CStoredCollPoly *pStoredPoly);
    static bool ProcessSphereTriangle(const CColSphere &sphere, const CollisionVector *aVectors,
                                      const CColTriangle &triangle, const CColTrianglePlane &plane, CColPoint &colPoint,
                                      float &fDistanceSqr);
    static bool TestLineSphere(const CColLine &line, const CColSphere &sphere);
    static void RemoveTrianglePlanes(CCollisionData *pColData);
    static float DistToLine(const CVector *pLineStart, const CVector *pLineEnd, const CVector *pPoint);
    static float DistToLineSqr(const CVector *pVecStart, const CVector *pVecEnd, const CVector *pPoint);
    static float DistToMathematicalLine(const CVector *pVecStart, const CVector *pVecEnd, const CVector *pPoint);
    static float DistToMathematicalLine2D(float LineStartX, float LineStartY, float LineDirX, float LineDirY,
                                          float PointX, float PointY);
    static float DistAlongLine2D(float LineStartX, float LineStartY, float LineDirX, float LineDirY, float PointX,
                                 float PointY);
    bool PointInTriangle(const CVector &testPoint, const CVector *triPts);
    static bool CheckCameraCollisionBuildings(int32 X, int32 Y, CColBox *pBox, CColSphere *pSph, CColSphere *pA,
                                              CColSphere *pB);
    static void SortOutCollisionAfterLoad();
    static int32 ProcessColModels(const CMatrix &matA, CColModel &colModelA, const CMatrix &matB, CColModel &colModelB,
                                  CColPoint *aColPoints, CColPoint *aLineColPoints, float *aLineRatios,
                                  bool bReturnAllCollisions);
    static bool CameraConeCastVsWorldCollision(CColSphere *pA, CColSphere *pB, float *pDist, float minDist);
};
