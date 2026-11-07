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
    const CVector &GetTranslate() const { return m_translate; }
    CVector GetRight() const { return CVector(CMaths::Cos(m_heading), CMaths::Sin(m_heading), 0.0f); }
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
    const CVector &GetPosition() const { return m_pMat ? m_pMat->GetTranslate() : m_transform.GetTranslate(); }
    CVector &GetPosition() { return m_pMat ? m_pMat->GetTranslate() : m_transform.GetTranslate(); }
    void AllocateMatrix();
    CVector GetRight() const { return m_pMat ? *(CVector *)&m_pMat->xx : m_transform.GetRight(); }
    CVector GetForward() const
    {
        if (m_pMat)
            return m_pMat->GetForward();
        return m_transform.GetForward();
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
