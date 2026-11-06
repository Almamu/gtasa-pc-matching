// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CDoor
{
public:
    float m_fOpenAngle;
    float m_fClosedAngle;
    uint16 m_nDirn;
    uint8 m_nAxis;
    uint8 m_nDoorState;
    float m_fAngle;
    float m_fPrevAngle;
    float m_fAngVel;
    void Open(float fRatio);
};
