// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Maths/Vector.h"

typedef struct
{
    float m_quatRotation[4];
    float m_fDeltaTime;
    CVector m_vecTranslation;
} CAnimBlendKeyFrame;

typedef struct
{
    float m_quatRotation[4];
    float m_fDeltaTime;
} CAnimBlendKeyFrameNoTrans;
