// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "Placeable.h"
#include "dma.h"

class CEntity;
class CVector;

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0x39];  // 0x18: not declared yet
    bool m_bFading;  // 0x51
    uint8 _pad52[0x9e];  // 0x52: not declared yet
    float LODDistMultiplier;  // 0xf0
    uint8 _padf4[0x860];  // 0xf4: not declared yet
    RwCamera *m_pRwCamera;  // 0x954
    operator RwCamera *() { return m_pRwCamera; }
    CVector *GetGameCamPosition();
    Bool8 Get_Just_Switched_Status();
    void SetFadeColour(UInt8 RedFade, UInt8 GreenFade, UInt8 BlueFade);
    void Fade(float FadeOutTime, Int16 OutOrIn);
    void RestoreWithJumpCut();
    void SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets);
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
};

extern CCamera TheCamera;
