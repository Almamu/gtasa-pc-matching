// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwplcore.h>
#include "Vector.h"

class CMatrix
{
public:
    float xx, yx, zx, pad1;  // right
    float xy, yy, zy, pad2;  // forward
    float xz, yz, zz, pad3;  // up
    float tx, ty, tz, pad4;  // translation
    RwMatrix *m_pRwMat;  // 0x40
    uint32 m_owner;  // 0x44

    CMatrix()
    {
        m_pRwMat = NULL;
        m_owner = false;
    }
    CMatrix(RwMatrix *, bool);
    ~CMatrix();
    CMatrix &operator=(const CMatrix &m);

    CVector &GetForward() { return *(CVector *)&xy; }
    CVector &GetTranslate() { return *(CVector *)&tx; }
    void UpdateRwMatrix(RwMatrix *pRwMatrix) const;
    void ConvertToEulerAngles(float &x, float &y, float &z, int32 order);
    void ConvertFromEulerAngles(float x, float y, float z, int32 order);
    void SetRotateX(float Angle);
    void SetRotateY(float Angle);
    void SetRotateZ(float Angle);
};

CMatrix operator*(const CMatrix &m1, const CMatrix &m2);
CVector operator*(const CMatrix &m, const CVector &v);
