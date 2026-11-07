// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Maths/Vector.h"
#include "dma.h"

class CEntity;
class CObject;
class CPhysical;

// 0x328 bytes: CObject::GetRopeHeight's stride
class CRope
{
public:
    CVector aCoors[32];
    CVector aSpeeds[32];
    uint32 ID;
    float GroundHeight;
    float m_RopeLength;
    float m_SegmentLength;
    CPhysical *pConnectedTo;
    CObject *m_pWinchHookObject;
    CPhysical *m_pWinchCarriedObject;
    float m_fWinchHeight;
    UInt32 TimeToBeKeptAliveTill;
    UInt8 FixedAtNode;
    UInt8 RopeType;
    UInt8 m_WinchDisabled;
    UInt8 bUpdatedThisFrame : 1;
    UInt8 bWeightInRope : 1;
    UInt8 bSitOnGround : 1;
    void ReleasePickedUpObject();
};

class CRopes
{
public:
    static CRope aRopes[8];
    static void Shutdown();
    static Int32 FindRope(uint32 ID);
    static float FindPickUpHeight(CEntity *pCarried);
};
