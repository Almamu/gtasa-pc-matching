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
    uint8 _pad18[0x3d - 0x18];  // 0x18: not declared yet
    bool8 m_WideScreenOn;  // 0x3d
    uint8 _pad3e[0xf0 - 0x3e];  // 0x3e: not declared yet
    float LODDistMultiplier;  // 0xf0
    uint8 _padf4[0x790];  // 0xf4: not declared yet
    CVector m_vecCutSceneOffset;  // 0x884
    uint8 _pad890[0xd0];  // 0x890: not declared yet
    CCamPathSplines m_arrPathArray[4];  // 0x960
    Bool8 Get_Just_Switched_Status();
    void DeleteCutSceneCamDataMemory();
    void LoadPathSplines(int32 fid);
    void RestoreWithJumpCut();
    void SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets);
    void DrawBordersForWideScreen();
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
};

extern CCamera TheCamera;
