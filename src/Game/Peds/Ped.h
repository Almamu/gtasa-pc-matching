// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Core/Physical.h"

class CPlayerPedData;

class CPed : public CPhysical
{
public:
    uint8 _pad28[0x458];  // 0x28: CPhysical's members and CPed's first ones, not declared yet
protected:
    CPlayerPedData *m_pPlayerData;  // 0x480
public:
    static void RestoreHeadingRateCB(CAnimBlendAssociation *pAnim, void *pData);
    static void FinishJumpCB(CAnimBlendAssociation *pAnim, void *pData);
    CPlayerPedData *GetPlayerData() const { return m_pPlayerData; }
};

// an out-of-line copy lands where its address is taken (NetMessages.cpp's CBArray)
inline void CPed::FinishJumpCB(CAnimBlendAssociation *pAnim, void *pData)
{
}
