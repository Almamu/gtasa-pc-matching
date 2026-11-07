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

// 0x238 bytes: Render2dStuff and RenderScene index Cams with that stride
class CCam
{
public:
    uint8 _pad00[0xc];  // 0x00: not declared yet
    Int16 Mode;  // 0x0c
    uint8 _pad0e[0x190 - 0xe];  // 0x0e: not declared yet
    CVector Front;  // 0x190
    uint8 _pad19c[0x238 - 0x19c];  // 0x19c: not declared yet
};

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0x3d - 0x18];  // 0x18: not declared yet
    bool8 m_WideScreenOn;  // 0x3d
    uint8 _pad3e[0x55 - 0x3e];  // 0x3e: not declared yet
    bool8 m_FadeTargetIsSplashScreen;  // 0x55
    uint8 _pad56[0x59 - 0x56];  // 0x56: not declared yet
    UInt8 ActiveCam;  // 0x59
    uint8 _pad5a[0x90 - 0x5a];  // 0x5a: not declared yet
    int32 m_BlurType;  // 0x90
    uint8 _pad94[0xf0 - 0x94];  // 0x94: not declared yet
    float LODDistMultiplier;  // 0xf0
    uint8 _padf4[0x144 - 0xf4];  // 0xf4: not declared yet
    float m_ScreenReductionPercentage;  // 0x144
    uint8 _pad148[0x174 - 0x148];  // 0x148: not declared yet
    CCam Cams[3];  // 0x174
    uint8 _pad81c[0x884 - 0x81c];  // 0x81c: not declared yet
    CVector m_vecCutSceneOffset;  // 0x884
    uint8 _pad890[0xc4];  // 0x890: not declared yet
    RwCamera *m_pRwCamera;  // 0x954
    uint8 _pad958[0x8];  // 0x958: not declared yet
    CCamPathSplines m_arrPathArray[4];  // 0x960
    uint8 _pad970[0xa04 - 0x970];  // 0x970: not declared yet
    CMatrix m_viewMatrix;  // 0xa04
    Bool8 Get_Just_Switched_Status();
    void DeleteCutSceneCamDataMemory();
    void LoadPathSplines(int32 fid);
    void RestoreWithJumpCut();
    void SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets);
    void DrawBordersForWideScreen();
    void Fade(float fDuration, Int16 Direction);
    Int32 GetFadeStage();
    void Init();
    void Process();
    void ProcessFade();
    void ProcessMusicFade();
    void RenderMotionBlur();
    void SetFadeColour(UInt8 r, UInt8 g, UInt8 b);
    void SetMotionBlurAlpha(Int32 Alpha);
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
};

extern CCamera TheCamera;
