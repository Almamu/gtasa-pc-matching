// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"

class CEntity;
class CVector;

class CCamPathSplines
{
public:
    float *m_arr_PathData;
};

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0xcc];  // 0x18: the members before DistanceToWater, not declared yet
    float DistanceToWater;  // 0xe4
    float HeightOfNearestWater;  // 0xe8
    uint8 _padec[0x4];  // 0xec: not declared yet
    float LODDistMultiplier;  // 0xf0
    uint8 _padf4[0x5c];  // 0xf4: not declared yet
    float Orientation;  // 0x150
    uint8 _pad154[0x730];  // 0x154: not declared yet
    CVector m_vecCutSceneOffset;  // 0x884
    uint8 _pad890[0xd0];  // 0x890: not declared yet
    CCamPathSplines m_arrPathArray[4];  // 0x960
    uint8 _pad970[0x4];  // 0x970: not declared yet
    CMatrix m_cameraMatrix;  // 0x974
    CMatrix &GetMatrix() { return m_cameraMatrix; }
    Bool8 Get_Just_Switched_Status();
    void DeleteCutSceneCamDataMemory();
    void LoadPathSplines(int32 fid);
    void RestoreWithJumpCut();
    void SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets);
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
};

extern CCamera TheCamera;
