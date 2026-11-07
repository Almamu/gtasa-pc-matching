// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"

class CEntity;
class CVector;

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0x25];  // 0x18: not declared yet
    Bool8 m_WideScreenOn;  // 0x3d
    uint8 _pad3e[0xb2];  // 0x3e: not declared yet
    float LODDistMultiplier;  // 0xf0
    Bool8 Get_Just_Switched_Status();
    void RestoreWithJumpCut();
    void SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets);
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
};

extern CCamera TheCamera;
