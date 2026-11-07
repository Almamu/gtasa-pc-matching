// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "ColBox.h"
#include "ColSphere.h"

class CBoundingBox
{
    CBox m_boxBound;
    CSphere m_sphereBound;
public:
    CBoundingBox();
    CSphere &GetBoundSphere() { return m_sphereBound; }
    CBox &GetBoundBox() { return m_boxBound; }
    const CVector &GetBoundBoxMin() const { return m_boxBound.m_vecMin; }
};

// Partial: the counts before the spheres aren't used yet
class CCollisionData
{
    char m_pad0[8];
public:
    CColSphere *m_pSphereArray;
};

// what new CColModel asks for: 0x30 bytes
class CColModel : public CBoundingBox
{
public:
    uint8 m_level;
    uint8 m_hasCollisionVolumes : 1;
    uint8 m_useSingleAlloc : 1;
    uint8 m_deleteUncompressed : 1;
    CCollisionData *m_pColData;
    CColModel();
    ~CColModel();
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    void AllocateData(int32 numSpheres, int32 numBoxes, int32 numLines, int32 numVertices, int32 numTriangles,
                      bool bUseDisksNotLines);
    void MakeMultipleAlloc();
    void RemoveCollisionVolumes();
    CCollisionData *GetCollisionData() { return m_pColData; }
};
