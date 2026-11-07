// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"
#include "ColBox.h"
#include "ColSphere.h"
#include "../Maths/Vector.h"
#include "CompressedFloat.h"

class CColBox;
class CColLine;
class CColSphere;
class CColTriangle;
class CColTrianglePlane;
template <class T>
class CLink;

class CCollisionData
{
public:
    int16 m_nNoOfSpheres;  // 0x00
    int16 m_nNoOfBoxes;  // 0x02
    int16 m_nNoOfTriangles;  // 0x04
    int8 m_nNoOfLines;  // 0x06
    uint8 m_useDisksNotLines : 1;  // 0x07
    uint8 m_useColModelSections : 1;
    uint8 m_hasShadowTris : 1;
    CColSphere *m_pSphereArray;  // 0x08
    CColBox *m_pBoxArray;  // 0x0c
    CColLine *m_pLineArray;  // 0x10
    CollisionVector *m_pTriCompressedVectorArray;  // 0x14
    CColTriangle *m_pTriangleArray;  // 0x18
    CColTrianglePlane *m_pTrianglePlaneArray;  // 0x1c
    int32 m_nNoOfShadTriangles;  // 0x20
    int32 m_nNoOfShadTriangleVerts;  // 0x24
    CollisionVector *m_pTriCompressedShadVectorArray;  // 0x28
    CColTriangle *m_pShadTriangleArray;  // 0x2c
    CCollisionData();
    CLink<CCollisionData *> *GetLinkPtr();
    // a static function taking the data in Android (GetNumOfShadTriangleVerts); here it takes it in ecx
    uint32 GetNumOfShadTriangleVerts() const;
};

class CBoundingBox
{
    CBox m_boxBound;
    CSphere m_sphereBound;

public:
    CBoundingBox();
    CSphere &GetBoundSphere() { return m_sphereBound; }
    CBox &GetBoundBox() { return m_boxBound; }
    float GetBoundRadius() const { return m_sphereBound.m_fRadius; }
    const CVector &GetBoundBoxMin() const { return m_boxBound.m_vecMin; }
    const CVector &GetBoundBoxMax() const { return m_boxBound.m_vecMax; }
};

class CColModel : public CBoundingBox
{
public:
    // what new CColModel asks for: 0x30 bytes, starting with the bounding box
    uint8 m_level;  // 0x28
    uint8 m_hasCollisionVolumes : 1;  // 0x29
    uint8 m_useSingleAlloc : 1;
    uint8 m_deleteUncompressed : 1;
    CCollisionData *m_pColData;  // 0x2c
    CCollisionData *GetCollisionData() { return m_pColData; }
    void SetLevel(uint8 level) { m_level = level; }
    CColModel();
    ~CColModel();
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    void AllocateData(int32 numSpheres, int32 numBoxes, int32 numLines, int32 numVertices, int32 numTriangles,
                      bool bUseDisksNotLines);
    void MakeMultipleAlloc();
    void RemoveCollisionVolumes();
};
