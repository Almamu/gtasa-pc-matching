// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "CompressedFloat.h"

class CColLine;
class CColModel;
class CColSphere;
class CCollisionData;
class CColTriangle;
class CColTrianglePlane;

class CCollision
{
public:
    static void CalculateTrianglePlanes(CColModel *pModel);
    static bool TestSphereTriangle(const CColSphere &sphere, const CollisionVector *aVectors,
                                   const CColTriangle &triangle, const CColTrianglePlane &plane);
    static bool TestLineSphere(const CColLine &line, const CColSphere &sphere);
    static void RemoveTrianglePlanes(CCollisionData *pColData);
};
