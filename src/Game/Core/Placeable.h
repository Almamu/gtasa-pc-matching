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
    CVector &GetTranslate() { return m_translate; }
    CVector GetForward() const { return CVector(-CMaths::Sin(m_heading), CMaths::Cos(m_heading), 0.0f); }
    void UpdateMatrix(CMatrix *pMatrix) const;
    void UpdateRwMatrix(RwMatrix *pMatrix) const;
};

// 0x18 bytes
class CPlaceable
{
public:
    CSimpleTransform m_transform;  // 0x04
    CMatrix *m_pMat;  // 0x14
    CPlaceable();
    CVector &GetPosition() { return m_pMat ? m_pMat->GetTranslate() : m_transform.GetTranslate(); }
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
    virtual ~CPlaceable();  // vtable 0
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
