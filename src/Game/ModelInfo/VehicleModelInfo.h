// Partial: declarations are added as decompiled units need them.
#pragma once

#include "BaseModelInfo.h"

class CVehicleModelInfo : public CBaseModelInfo
{
public:
    uint8 _pad20[0x3c - sizeof(CBaseModelInfo)];  // not declared yet
    int32 m_vehicleType;  // 0x3c

    int32 GetVehicleClass() const { return m_vehicleType; }
};
