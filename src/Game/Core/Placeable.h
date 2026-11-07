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
    CVector &GetTranslate() { return m_translate; }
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
};
