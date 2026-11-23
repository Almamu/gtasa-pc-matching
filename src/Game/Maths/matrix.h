// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwplcore.h>
#include "../Core/dma.h"
#include "Vector.h"

class CQuaternion;

typedef uint32 fakePtr;  // Android's matrix.h:11 and the DWARF's: nothing on PC uses it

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
    // the default lets ProcessCommands1900To1999 pass an RwMatrix * to SetMatrix: an implicit conversion's temporary is
    // pushed with `lea` after its constructor, as the original's are, where `CMatrix(m, false)` pushes the constructor's eax
    CMatrix(RwMatrix *, bool = false);
    explicit CMatrix(float s)
    {
        m_pRwMat = NULL;
        m_owner = false;
        SetScale(s);
    }
    ~CMatrix();

    void Attach(RwMatrix *pRwMat, bool owner);
    void AttachRW(RwMatrix *pRwMat, bool owner);
    void Detach();
    void UpdateRW() const;
    void Update();
    void UpdateRwMatrix(RwMatrix *pRwMatrix) const;
    void UpdateMatrix(RwMatrix *pMatrix);

    const CVector &GetRight() const { return *(const CVector *)&xx; }
    const CVector &GetForward() const { return *(const CVector *)&xy; }
    const CVector &GetUp() const { return *(const CVector *)&xz; }
    CVector &GetRight() { return *(CVector *)&xx; }
    CVector &GetForward() { return *(CVector *)&xy; }
    CVector &GetUp() { return *(CVector *)&xz; }
    const CVector &GetTranslate() const { return *(const CVector *)&tx; }
    CVector &GetTranslate() { return *(CVector *)&tx; }

    void CopyOnlyMatrix(const CMatrix &m);
    void SetUnity();
    void ResetOrientation();
    void SetScale(float s);
    void SetScale(float sx, float sy, float sz);
    void SetScale(const CVector &);  // Android's matrix.h:77 and the DWARF's (with SetRotate's and Scale's): PC has none
    void SetTranslate(float tx, float ty, float tz);
    void SetTranslate(const CVector &v) { SetTranslate(v.x, v.y, v.z); }
    void SetTranslateOnly(float tx, float ty, float tz);
    void SetTranslateOnly(const CVector &v) { SetTranslateOnly(v.x, v.y, v.z); }
    void SetRotateXOnly(float a);
    void SetRotateYOnly(float a);
    void SetRotateZOnly(float a);
    void SetRotateX(float a);
    void SetRotateY(float a);
    void SetRotateZ(float a);
    void SetRotate(float ax, float ay, float az);
    void SetRotate(const CVector &);  // Android's matrix.h:89
    void SetRotate(const CQuaternion &q);

    // Loops over the three axes (right, forward, up), scaling each one's x, y and z. The row index steps by 4 up to 12,
    // as C3dMarkers::DirectionArrowsDraw's inlined copies count it ([esp + eax*4 + 0x40]); a loop over i < 3 with
    // i * 4 unrolls, and an inner loop over the columns walks a pointer with a down-counter there. The original's
    // out-of-line copy (459350) comes out the same either way
    void Scale(float s)
    {
        for (int32 i = 0; i < 12; i += 4)
        {
            (&xx)[i + 0] *= s;
            (&xx)[i + 1] *= s;
            (&xx)[i + 2] *= s;
        }
    }
    // Scale(float)'s loop, one factor per column: ProcObjects.cpp's copy (5a2e60) counts the rows down
    void Scale(float sx, float sy, float sz)
    {
        for (int32 i = 0; i < 12; i += 4)
        {
            (&xx)[i + 0] *= sx;
            (&xx)[i + 1] *= sy;
            (&xx)[i + 2] *= sz;
        }
    }
    void Scale(const CVector &);  // Android's matrix.h:113
    // Scale's loop over all four rows, position included: an inline, as replay.cpp's copy of it (45af40) sits before
    // that file's functions and its callers keep registers across the call
    void ScaleAll(float s)
    {
        for (int32 i = 0; i < 4; i++)
        {
            for (int32 j = 0; j < 3; j++)
                (&xx)[i * 4 + j] *= s;
        }
    }

    void Translate(float tx, float ty, float tz)
    {
        this->tx += tx;
        this->ty += ty;
        this->tz += tz;
    }
    void Translate(const CVector &v) { Translate(v.x, v.y, v.z); }
    void RotateX(float a);
    void RotateY(float a);
    void RotateZ(float a);
    void Rotate(float ax, float ay, float az);
    void Rotate(const CVector &v) { Rotate(v.x, v.y, v.z); }

    void Reorthogonalise();
    void ForceUpVector(CVector NewUp);
    void CheckIntegrity();
    void ConvertToEulerAngles(float &x, float &y, float &z, int32 order);
    void ConvertFromEulerAngles(float x, float y, float z, int32 order);

    RwMatrix *GetRwMatrix() const { return m_pRwMat; }
    RwMatrix *CopyToRwMatrix(RwMatrix *pMatrix) const;

    CMatrix &operator=(const CMatrix &m);
    CMatrix &operator+=(const CMatrix &m);
    CMatrix &operator*=(const CMatrix &m);
};

CMatrix Invert(const CMatrix &m);
CMatrix &Invert(const CMatrix &m, CMatrix &output);
CMatrix operator*(const CMatrix &m1, const CMatrix &m2);
CMatrix operator+(const CMatrix &m1, const CMatrix &m2);
CVector Multiply3x3(const CMatrix &m, const CVector &v);
CVector Multiply3x3(const CVector &v, const CMatrix &m);
CVector operator*(const CMatrix &m, const CVector &v);

// inline: C3dMarkers::DirectionArrowsDraw calls operator* and operator= in its place
inline CMatrix &CMatrix::operator*=(const CMatrix &m)
{
    *this = *this * m;
    return *this;
}

class CCompressedMatrixNotAligned
{
public:
    float CoorX;
    float CoorY;
    float CoorZ;
    Int8 Matrix_xx;
    Int8 Matrix_yx;
    Int8 Matrix_zx;
    Int8 Matrix_xy;
    Int8 Matrix_yy;
    Int8 Matrix_zy;

    void DecompressIntoFullMatrix(CMatrix &Matrix);
    void CompressFromFullMatrix(CMatrix &Matrix);
};

// Android's matrix.h:174 and the DWARF's: nothing on PC uses it (its save structures have the unaligned one)
class CCompressedMatrix : public CCompressedMatrixNotAligned
{
public:
    Int8 Pad1;
    Int8 Pad2;
};
