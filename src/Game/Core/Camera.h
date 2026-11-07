// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"

struct RwCamera;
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
    uint8 _pad18[0xd8];  // 0x18: not declared yet
    float LODDistMultiplier;  // 0xf0
    uint8 _padf4[0x790];  // 0xf4: not declared yet
    CVector m_vecCutSceneOffset;  // 0x884
    uint8 _pad890[0xc4];  // 0x890: not declared yet
    RwCamera *m_pRwCamera;  // 0x954
    uint8 _pad958[0x8];  // 0x958: not declared yet
    CCamPathSplines m_arrPathArray[4];  // 0x960
    void Init();
    void Process();
    void ProcessFade();
    void SetFadeColour(UInt8 r, UInt8 g, UInt8 b);
    void SetRwCamera(RwCamera *pCamera);
    Bool8 Get_Just_Switched_Status();
    void DeleteCutSceneCamDataMemory();
    void LoadPathSplines(int32 fid);
    void RestoreWithJumpCut();
    void SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets);
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
};

extern CCamera TheCamera;
