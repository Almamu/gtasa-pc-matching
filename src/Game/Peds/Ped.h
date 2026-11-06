// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"

class CPed
{
public:
    static void RestoreHeadingRateCB(CAnimBlendAssociation *pAnim, void *pData);
    static void FinishJumpCB(CAnimBlendAssociation *pAnim, void *pData);
};

// an out-of-line copy lands where its address is taken (NetMessages.cpp's CBArray)
inline void CPed::FinishJumpCB(CAnimBlendAssociation *pAnim, void *pData)
{
}
