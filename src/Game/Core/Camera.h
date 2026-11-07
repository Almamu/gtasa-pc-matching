// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"

class CEntity;
class CVector;

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0xcc];  // 0x18: the members before DistanceToWater, not declared yet
    float DistanceToWater;  // 0xe4
    float HeightOfNearestWater;  // 0xe8
    uint8 _padec[0x4];  // 0xec: not declared yet
    float LODDistMultiplier;  // 0xf0
    uint8 _padf4[0x880];  // 0xf4: not declared yet
    CMatrix m_cameraMatrix;  // 0x974
    CMatrix &GetMatrix() { return m_cameraMatrix; }
    Bool8 Get_Just_Switched_Status();
    void RestoreWithJumpCut();
    void SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets);
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
};

extern CCamera TheCamera;
