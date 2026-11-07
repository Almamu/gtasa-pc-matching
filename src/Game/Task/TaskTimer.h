// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CTaskTimer
{
    int m_iStartTime;
    int m_iDuration;
    uint8 m_bIsActive;
    uint8 m_bIsStopped;
public:
    CTaskTimer()
    {
        m_iStartTime = 0;
        m_iDuration = 0;
        m_bIsActive = false;
        m_bIsStopped = false;
    }
};
