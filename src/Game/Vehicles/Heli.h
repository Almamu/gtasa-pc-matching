// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Automobile.h"

class CColModel;
class CEntity;
class CPed;
class FxSystem_c;

struct HeliSearchLight
{
    CVector vecSourcePosition;
    CVector vecTargetPosition;
    float radius;
    float brightness;
    UInt32 UniqueID;
    bool8 ClipIfColliding;
    bool8 bRenderGroundLight;
    CVector vecEllipseCentre;
    CVector vecEllipseForward;
    CVector vecEllipseSide;
};

// 0xa18 bytes, the vehicle pool's stride: the vehicle pool's storage is sized by CHeli (Pools.h)
class CHeli : public CAutomobile
{
public:
    static CHeli *pHelis[2];
    static HeliSearchLight HeliSearchLights[4];
    static UInt32 NumberOfSearchLights;
    static UInt32 TestForNewRandomHelisTimer;
    static bool bPoliceHelisAllowed;
    static bool bHeliControlsCheat;
    struct CHeliFlags
    {
        UInt8 bStopFlyingForAWhile : 1;
        UInt8 bUseSearchLightOnTarget : 1;
        UInt8 bWarnTarger : 1;
    };
    CHeli::CHeliFlags m_nHeliFlags;  // 0x988
    float m_fYawControl;  // 0x98c
    float m_fPitchControl;  // 0x990
    float m_fRollControl;  // 0x994
    float m_fThrottleControl;  // 0x998
    float m_fEngineSpeed;  // 0x99c
    float m_fMainRotorAngle;  // 0x9a0
    float m_fRearRotorAngle;  // 0x9a4
    float m_LowestFlightHeight;  // 0x9a8
    float m_DesiredHeight;  // 0x9ac
    float m_MinHeightAboveTerrain;  // 0x9b0
    float m_FlightDirection;  // 0x9b4
    bool m_bStopFlyingForAWhile;  // 0x9b8
    UInt8 m_nSwatOnBoard;  // 0x9b9
    UInt8 m_SwatRopeActive[4];  // 0x9ba
    float m_OldSearchLightX[6];  // 0x9c0
    float m_OldSearchLightY[6];  // 0x9d8
    UInt32 m_LastSearchLightSample;  // 0x9f0
    float m_SearchLightX;  // 0x9f4
    float m_SearchLightY;  // 0x9f8
    float m_SearchLightZ;  // 0x9fc
    float m_LightBrightness;  // 0xa00
    UInt32 m_LastTimeSearchLightWasTooFarAwayToShoot;  // 0xa04
    UInt32 m_nNextTalkTimer;  // 0xa08
    FxSystem_c **m_GunflashFxPtrs;  // 0xa0c
    uint8 m_FiringRateMultiplier;  // 0xa10
    bool8 m_bSearchLightOn;  // 0xa11
    float m_crashAndBurnTurnSpeed;  // 0xa14

    CHeli(int, UInt8);
    // the virtuals are in the order of _ZTV5CHeli
    virtual ~CHeli();  // vtable 0
    virtual void ProcessControl();  // vtable 10
    virtual void PreRender();  // vtable 17
    virtual void Render();  // vtable 18
    virtual void ProcessControlInputs(uint8 CtrlNum);  // vtable 24
    virtual void BlowUpCar(CEntity *pCulprit, Bool8 bInACutscene);  // vtable 41
    virtual bool SetUpWheelColModel(CColModel *pColModel) { return false; }  // vtable 43
    virtual bool BurstTyre(uint8 nWheelPieceType, bool bApplyForce) { return false; }  // vtable 44
    virtual void Fix();  // vtable 50
    virtual void SetupDamageAfterLoad();  // vtable 51
    virtual void ProcessFlyingCarStuff();  // vtable 68
    bool SendDownSwat();
    CVector FindSwatPositionRelativeToHeli(Int32 SwatNumber);
    static void InitHelis();
    static void UpdateHelis();
    static void AddHeliSearchLight(const CVector &vecSource, const CVector &vecDest, const float radius,
                                   const float brightness, UInt32 UniqueID, bool8 clipIfColliding,
                                   bool8 bRenderGroundLight);
    static void SearchLightCone(Int32 UniqueID, CVector position, CVector targetPos, float radius, float brightness,
                                bool8 clipIfColliding, bool8 doGroundLight, CVector *pVecEllipseCentre,
                                CVector *pVecEllipseForward, CVector *pVecEllipseSide, bool bFromScript,
                                float topRadius, float normalX, float normalY, float normalZ);
    static void Pre_SearchLightCone();
    static void Post_SearchLightCone();
    static void RenderAllHeliSearchLights();
    // libGTASA's DWARF declares this (Heli.h:122); no libGTASA unit defines it. Android's header has this body
    static UInt32 GetNumberOfHeliSearchLights() { return NumberOfSearchLights; }
    static CHeli *GenerateHeli(CPed *pTargetPed, bool bNewsHeli);
    static bool TestSniperCollision(CVector *pStartCoors, CVector *pEndCoors);
    static void SwitchPoliceHelis(bool bSwitch);
    // Android has no such function, only PC's label names it. Static: CRenderer::PreRender calls it with nothing in ecx
    static void SpecialHeliPreRender();
};
