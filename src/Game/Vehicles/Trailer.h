#pragma once

#include "../Collision/ColPoint.h"
#include "../Core/dma.h"
#include "Automobile.h"

class CColPoint;
class CEntity;
class CVector;
class CVehicle;

// 0x9f4 bytes
class CTrailer : public CAutomobile
{
public:
    CColPoint m_aSupportColPoints[2];  // 0x988
    float m_aSupportRatios[2];  // 0x9e0
    float m_fSupportStartZ;  // 0x9e8
    float m_fSupportExtension;  // 0x9ec
    float m_fSupportMinRatio;  // 0x9f0
    static float m_fTrailerSuspensionForce;
    static float m_fTrailerDampingForce;
    CTrailer(int, UInt8);
    virtual ~CTrailer();  // vtable 0
    virtual void SetupSuspensionLines();  // vtable 48
    virtual void ProcessControl();  // vtable 10
    virtual bool ProcessAI(uint32 &nProcContFlags);  // vtable 66
    virtual void ProcessSuspension();  // vtable 70
    virtual void PreRender();  // vtable 17
    virtual void ResetSuspension();  // vtable 67
    virtual bool GetTowHitchPos(CVector &vecResult, bool bGenericPosOk, CVehicle *pVeh);  // vtable 59
    virtual bool GetTowBarPos(CVector &vecResult, bool bGenericPosOk, CVehicle *pVeh);  // vtable 60
    virtual bool SetTowLink(CVehicle *pTractor, bool bWarpPosition);  // vtable 61
    virtual bool BreakTowLink();  // vtable 62
    void ScanForTowLink();
    // out of line here (6d0af0, among CAEVehicleAudioEntity's): CVehicle::UpdateTrailerLink calls it
    bool NoSupportRequired()
    {
        if (m_fSupportExtension == -1000.0f)
            return true;
        return false;
    }
protected:
    virtual int32 ProcessEntityCollision(CEntity *pEntity, CColPoint *aColPoints);  // vtable 22
};
