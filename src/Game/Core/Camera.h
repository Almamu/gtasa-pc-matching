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

// 0x238 bytes: CCamera::Cams' stride in CCoronas::Update
class CCam
{
public:
    uint8 _pad0[0x7];  // 0x0: not declared yet
    bool LookingBehind;  // 0x7
    bool LookingLeft;  // 0x8
    bool LookingRight;  // 0x9
    uint8 _pada[0x22e];  // 0xa: not declared yet
};

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0x41];  // 0x18: not declared yet
    UInt8 ActiveCam;  // 0x59
    uint8 _pad5a[0x96];  // 0x5a: not declared yet
    float LODDistMultiplier;  // 0xf0
    uint8 _padf4[0x80];  // 0xf4: not declared yet
    CCam Cams[3];  // 0x174
    uint8 _pad81c[0x68];  // 0x81c: not declared yet
    CVector m_vecCutSceneOffset;  // 0x884
    uint8 _pad890[0xd0];  // 0x890: not declared yet
    CCamPathSplines m_arrPathArray[4];  // 0x960
    Bool8 Get_Just_Switched_Status();
    int GetLookDirection();
    void DeleteCutSceneCamDataMemory();
    void LoadPathSplines(int32 fid);
    void RestoreWithJumpCut();
    void SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets);
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
};

extern CCamera TheCamera;
