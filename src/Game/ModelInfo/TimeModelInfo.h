// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CTimeInfo
{
protected:
    uint8 m_on;
    uint8 m_off;
    int16 m_otherModel;
public:
    int32 GetTimeOn() { return m_on; }
    int32 GetTimeOff() { return m_off; }
    int32 GetOtherTimeModel() { return m_otherModel; }
    CTimeInfo *FindOtherTimeModel(const char *pName);
};
