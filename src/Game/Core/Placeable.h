// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwplcore.h>
#include "../Maths/Vector.h"
#include "../Maths/matrix.h"

class CSimpleTransform
{
    CVector m_translate;
    float m_heading;
public:
    void SetTranslate(float x, float y, float z)
    {
        m_translate.x = x;
        m_translate.y = y;
        m_translate.z = z;
    }
    const CVector &GetTranslate() const { return m_translate; }
    CVector &GetTranslate() { return m_translate; }
    float GetHeading() const { return m_heading; }
    void SetHeading(float heading) { m_heading = heading; }
    CVector GetRight() const { return CVector(CMaths::Cos(m_heading), CMaths::Sin(m_heading), 0.0f); }
    CVector GetForward() const { return CVector(-CMaths::Sin(m_heading), CMaths::Cos(m_heading), 0.0f); }
    void UpdateMatrix(CMatrix *pMatrix) const;
    void UpdateRwMatrix(RwMatrix *pMatrix) const;
};

void TransformPoint(RwV3d &result, const CSimpleTransform &t, const RwV3d &v);

// 0x18 bytes
class CPlaceable
{
public:
    CSimpleTransform m_transform;  // 0x04
    CMatrix *m_pMat;  // 0x14
    CPlaceable();
    const CVector &GetPosition() const { return m_pMat ? m_pMat->GetTranslate() : m_transform.GetTranslate(); }
    CVector &GetPosition() { return m_pMat ? m_pMat->GetTranslate() : m_transform.GetTranslate(); }
    // an if and two returns: CProjectileInfo::AddProjectile stores each arm into its local
    float GetHeading() const
    {
        if (m_pMat)
            return CMaths::ATan2(-m_pMat->xy, m_pMat->yy);
        return m_transform.GetHeading();
    }
    void AllocateMatrix();
    // out of line here (41cc70, 50e420), inline in Android's header
    CVector GetRight() const;
    CVector GetUp() const;
    CVector GetForward() const
    {
        if (m_pMat)
            return m_pMat->GetForward();
        return m_transform.GetForward();
    }
    float GetRoll() const
    {
        // the original's copies record fRoll in a block and an inlined Magnitude2D (CClouds::Render, Placeable.h:149-153)
        if (m_pMat)
        {
            float fRoll = m_pMat->GetRight().Magnitude2D();
            if (m_pMat->GetUp().z < 0.0f)
                fRoll *= -1.0f;  // Android negates; this build multiplies by -1 (CClouds::Render)
            return CMaths::ATan2(m_pMat->zx, fRoll);
        }
        return 0.0f;
    }
    CMatrix &GetMatrix()
    {
        if (!m_pMat)
        {
            AllocateMatrix();
            m_transform.UpdateMatrix(m_pMat);
        }
        return *m_pMat;
    }
    void SetPosition(const CVector &vec) { SetPosition(vec.x, vec.y, vec.z); }
    void SetHeading(float new_heading)
    {
        if (m_pMat)
            m_pMat->SetRotateZOnly(new_heading);
        else
            m_transform.SetHeading(new_heading);
    }
    // const callers read the matrix without allocating one (CCarEnterExit::IsPlayerToQuitCarEnter)
    const CMatrix &GetMatrix() const { return *m_pMat; }
    // inline, though PC calls an out-of-line copy (5334f0, among Entity.cpp's)
    void TransformIntoWorldSpace(RwV3d &result, const RwV3d &vec) const
    {
        if (m_pMat)
            result = *m_pMat * vec;
        else
            TransformPoint(result, m_transform, vec);
    }
    virtual ~CPlaceable();  // vtable 0
    void SetMatrix(const CMatrix &mat);
    void SetPosition(float x, float y, float z)
    {
        if (m_pMat)
        {
            m_pMat->tx = x;
            m_pMat->ty = y;
            m_pMat->tz = z;
        }
        else
            m_transform.SetTranslate(x, y, z);
    }
};
