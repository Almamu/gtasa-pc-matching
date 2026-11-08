// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CVector;
class CVehicle;

class CTrainDoor
{
public:
    float fMaxTrans;
    float fMinTrans;
    bool bPositive;
    UInt8 m_nDoorState;
    uint8 nAxes;
    float m_fTrans;
    float m_fPrevTrans;
    float m_fTransVel;
    void Open(float fRatio);
    float RetDoorTrans() const { return m_fTrans; }
    float RetTranslationWhenClosed() const;
    float RetTranslationWhenOpen() const;
    bool IsClosed() const;
    bool IsFullyOpen() const;
    bool IsInUse();
};

class CDoor
{
public:
    // a van's rear doors keep the extra wheels' ratios in their angles (ProcessEntityCollision)
    void SetExtraWheelPositions(float fWheel1, float fWheel2, float fWheel3, float fWheel4)
    {
        m_fOpenAngle = fWheel1;
        m_fClosedAngle = fWheel2;
        m_fAngle = fWheel3;
        m_fPrevAngle = fWheel4;
    }
    float m_fOpenAngle;
    float m_fClosedAngle;
    uint16 m_nDirn;
    uint8 m_nAxis;
    uint8 m_nDoorState;
    float m_fAngle;
    float m_fPrevAngle;
    float m_fAngVel;
    static float DOOR_SPEED_MAX_CAPPED;
    void Init(float fOpen, float fClosed, uint8 nDirn, uint8 nAxis, uint16 nExtraFlags)
    {
        m_fOpenAngle = fOpen;
        m_fClosedAngle = fClosed;
        m_nAxis = nAxis;
        m_nDirn = nDirn | nExtraFlags;
    }
    bool Process(CVehicle *pVehicle, CVector &vecOldMoveSpeed, CVector &vecOldTurnSpeed, CVector &vecOffset);
    bool ProcessImpact(CVehicle *pVehicle, CVector &vecOldMoveSpeed, CVector &vecOldTurnSpeed, CVector &vecOffset);
    void Open(float fAngRatio);
    float RetDoorAngle() const { return m_fAngle; }
    float RetAngleWhenClosed() const { return m_fClosedAngle; }
    float RetAngleWhenOpen() const { return m_fOpenAngle; }
    float GetAngleOpenRatio() const;
    void GetExtraWheelPositions(float &fWheel1, float &fWheel2, float &fWheel3, float &fWheel4)
    {
        fWheel1 = m_fOpenAngle;
        fWheel2 = m_fClosedAngle;
        fWheel3 = m_fAngle;
        fWheel4 = m_fPrevAngle;
    }
    bool IsClosed() const;
    bool IsFullyOpen() const;
};

class CBouncingPanel
{
public:
    int16 m_nComponentIndex;
    int16 m_nBounceAxis;
    float m_fBounceApplyMult;
    CVector m_vecBounceAngle;
    CVector m_vecBounceTurnSpeed;
    static float BOUNCE_SPRING_DAMP_MULT;
    static float BOUNCE_SPRING_RETURN_MULT;
    static float BOUNCE_VEL_CHANGE_LIMIT;
    static float BOUNCE_HANGING_DAMP_MULT;
    static float BOUNCE_HANGING_RETURN_MULT;
    void ResetPanel();
    void SetPanel(int16 nIndex, int16 nAxis, float fMult);
    int16 GetCompIndex() const { return m_nComponentIndex; }
    void ProcessPanel(CVehicle *pVehicle, RwFrame *pNode, CVector vecOldMoveSpeed, CVector vecOldTurnSpeed,
                      float fReturnMult, float fDampMult);
};
