// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwplcore.h>
#include "../Core/dma.h"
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
    CMatrix(const CMatrix &);
    CMatrix(RwMatrix *, bool);
    ~CMatrix();
    CMatrix &operator=(const CMatrix &m);

    const CVector &GetRight() const { return *(const CVector *)&xx; }
    const CVector &GetForward() const { return *(const CVector *)&xy; }
    const CVector &GetUp() const { return *(const CVector *)&xz; }
    CVector &GetForward() { return *(CVector *)&xy; }
    const CVector &GetTranslate() const { return *(const CVector *)&tx; }
    CVector &GetTranslate() { return *(CVector *)&tx; }
    void UpdateRW() const;
    void Update();
    void SetTranslate(float tx, float ty, float tz);
    void SetTranslate(const CVector &v) { SetTranslate(v.x, v.y, v.z); }
    void UpdateRwMatrix(RwMatrix *pRwMatrix) const;
    void CopyToRwMatrix(RwMatrix *pRwMatrix) const;
    void ConvertToEulerAngles(float &x, float &y, float &z, int32 order);
    void ConvertFromEulerAngles(float x, float y, float z, int32 order);
    void SetRotateX(float Angle);
    void SetRotateY(float Angle);
    void SetRotateZ(float Angle);
    void SetRotateZOnly(float a);
    void Attach(RwMatrix *pMat, bool bOwnMatrix);
    void Translate(const CVector &vec) { GetTranslate() += vec; }
};

CMatrix operator*(const CMatrix &m1, const CMatrix &m2);
CMatrix &Invert(const CMatrix &src, CMatrix &dst);
CVector Multiply3x3(const CMatrix &m, const CVector &v);
CVector Multiply3x3(const CVector &v, const CMatrix &m);
CVector operator*(const CMatrix &m, const CVector &v);
