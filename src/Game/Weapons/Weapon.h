// Partial: declarations are added as decompiled units need them.
#pragma once

#include "WeaponInfo.h"
#include "../Core/dma.h"
#include "../Collision/ColModel.h"
#include "../ModelInfo/PedModelInfo.h"

class CVector2D;
class CColModel;
class CEntity;
class FxSystem_c;
class CPed;
class CColPoint;
class CVehicle;
class CMatrix;

enum eWeaponState
{
    WEAPONSTATE_READY,
    WEAPONSTATE_FIRING,
    WEAPONSTATE_RELOADING,
    WEAPONSTATE_OUT_OF_AMMO,
    WEAPONSTATE_MELEE_MADECONTACT,
};

// 0x1c bytes, CPed's constructor builds its 13 m_WeaponSlots with that stride
class CWeapon
{
public:
    eWeaponType m_eWeaponType;  // 0x00
    eWeaponState m_eState;  // 0x04
    int32 m_nAmmoInClip;  // 0x08
    int32 m_nAmmoTotal;  // 0x0c
    uint32 m_nTimer;  // 0x10
    bool m_bFirstPersonWeaponModeSelected;  // 0x14
    bool m_bDontPlaceInHand;  // 0x15
    FxSystem_c *m_pWeaponFxSys;  // 0x18
    // SetFirstPersonWeaponMode(false) in the body, as libGTASA's DWARF has it (inlined in this constructor on its line,
    // Weapon.h:84), where Android's text puts the member in the initialiser list: the original has
    // SetFirstPersonWeaponMode's copy (4411b0) among gamelogic.cpp's, whose SavedWeaponSlots are default-constructed,
    // and nothing else there sets the mode (#3751). The other two stores follow it in the body: with them in the
    // initialiser list, cl stores 0x15 and 0x18 ahead of 0x14, where the original's copy (441e00) goes in member order.
    // With the setter below, as the DWARF has it (Weapon.h:110), savegame_overlay.cpp's CPed::Load and CPlayerPed::Load
    // wait for it and come out last (2 more out of place under LINK); declared above the constructor, they don't
    CWeapon()
    {
        SetFirstPersonWeaponMode(false);
        m_bDontPlaceInHand = false;
        m_pWeaponFxSys = NULL;
    }
    CWeapon(eWeaponType, int32);
    ~CWeapon() {}
    void SetFirstPersonWeaponMode(bool OnOrOff) { m_bFirstPersonWeaponModeSelected = OnOrOff; }
    static bool ms_bPhotographHasBeenTaken;
    static bool ms_bTakePhoto;
    static CColModel ms_PelletTestCol;
    static float ms_fExtinguisherAimAngle;
    void Initialise(eWeaponType WeaponType, int32 nAmmoTotal, CPed *pOwnerPed);
    void Shutdown();
    void Reload(CPed *pOwnerPed);
    bool IsTypeMelee() const;
    bool IsType2Handed();
    bool IsTypeProjectile();
    bool CanBeUsedFor2Player();
    static bool CanBeUsedFor2Player(eWeaponType WeaponType);
    // libGTASA's DWARF declares this (Weapon.h:102); no libGTASA unit defines it
    void SetWeaponState(eWeaponState);
    bool HasWeaponAmmoToBeUsed();
    void StopWeaponEffect();
    void DoWeaponEffect(CVector shotOrigin, CVector shotVector);
    static float TargetWeaponRangeMultiplier(CEntity *pTarget, CEntity *pOwner);
    void DoBulletImpact(CEntity *pEntity, CEntity *pHitEntity, CVector *pShotOrigin, CVector *pShotTarget,
                        CColPoint *pColPoint, int nIncrementalHit);
    void FireInstantHitFromCar2(CVector vecShotOrigin, CVector vecShotTarget, CVehicle *pVehicle, CEntity *pShotOwner);
    bool LaserScopeDot(CVector *ScreenCoords, float *fScale);
    bool FireFromCar(CVehicle *pVehicle, bool LeftIsTrue_FalseIsRight, bool RightIsTrue_ForceForBikes);
    // PC's returns whether it fired (FireFromCar tests it)
    bool FireInstantHitFromCar(CVehicle *pVehicle, bool LeftIsTrue_FalseIsRight, bool RightIsTrue_ForceForBikes);
    static bool ProcessLineOfSight(const CVector &vecShotOrigin, const CVector &vecShotVector, CColPoint &colPoint,
                                   CEntity *&pHitEntity, eWeaponType WeaponType, CEntity *pOwner, bool bCheckBuildings,
                                   bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects, bool bCheckDummies,
                                   bool bSeeThroughStuff, bool bIgnoreSomeObjectsForCamera);
    // three tests here (CPickup::ExtractAmmoFromPickup), where Android has a range
    static bool WeaponGroupSharesAmmo(Int32 nSlot)
    {
        return nSlot == WEAPONSLOT_TYPE_SHOTGUN || nSlot == WEAPONSLOT_TYPE_SMG || nSlot == WEAPONSLOT_TYPE_RIFLE;
    }
    void Update(CPed *pOwnerPed);
    bool Fire(CEntity *pEntity, CVector *pStartPosn, CVector *pBarrelPosn, CEntity *pTargetEnt, CVector *pTargetPosn,
              CVector *pAltPosn);
    eWeaponType GetWeaponType() const { return m_eWeaponType; }
    eWeaponState GetWeaponState() { return m_eState; }
    // libGTASA's DWARF declares these (Weapon.h:95, 173); no libGTASA unit defines them: a payment (#3499)
    void SetWeaponType(eWeaponType);
    static bool WeaponGroupDontCreatePickUpsWithoutAmmo(Int32);
    void SetWeaponAmmoInClip(int32 nAmmoInClip) { m_nAmmoInClip = nAmmoInClip; }
    int32 GetWeaponAmmoInClip() { return m_nAmmoInClip; }
    void SetWeaponAmmoTotal(int32 nAmmoTotal) { m_nAmmoTotal = nAmmoTotal; }
    int32 GetWeaponAmmoTotal() { return m_nAmmoTotal; }
    // libGTASA's DWARF declares these (Weapon.h:108, :109); no libGTASA unit defines them
    void SetTimer(uint32);
    uint32 GetTimer();
    bool GetFirstPersonWeaponMode() { return m_bFirstPersonWeaponModeSelected; }
    static void InitialiseWeapons();
    static void ShutdownWeapons();
    static void UpdateWeapons();
    static bool8 GenerateDamageEvent(CPed *pHitPed, CEntity *pEntity, eWeaponType WeaponType, Int32 WeaponDamage,
                                     ePedPieceTypes PieceType, Int32 dir);
    void AddGunshell(CEntity *pEntity, const CVector &posGunshell, const CVector2D &dirGunshell, float fGunshellSize);
    static void DoTankDoomAiming(CEntity *pTankEntity, CEntity *pDriverEntity, CVector *pShotOrigin,
                                 CVector *pShotTarget);
    bool FireProjectile(CEntity *pEntity, CVector *pPosn, CEntity *pTargetEnt, CVector *pTargetPosn, float fThrowForce);
    bool FireInstantHit(CEntity *pEntity, CVector *pStartPosn, CVector *pBarrelPosn, CEntity *pTargetEnt,
                        CVector *pTargetPosn, CVector *pAltPosn, bool bCrossHairGun, bool bCreateGunFx);
    static CEntity *PickTargetForHeatSeekingMissile(CVector Origin, CVector AimingVector, float Tolerance,
                                                    CEntity *pException, bool bPlanesPriority,
                                                    CEntity *pPreferredExistingTarget);
    static float EvaluateTargetForHeatSeekingMissile(CEntity *pPotentialTarget, CVector &vOrigin,
                                                     CVector &vAimingVector, float fTolerance, bool bPlanesPriority,
                                                     CEntity *pPreferredExistingTarget);
    static CEntity *FindNearestTargetEntityWithScreenCoors(float ScreenX, float ScreenY, float fRange,
                                                           CVector vecSource, float *pTargetScreenX,
                                                           float *pTargetScreenY);
    static void CheckForShootingVehicleOccupant(CEntity **ppHitEntity, CColPoint *pColPoint, eWeaponType nWeaponType,
                                                const CVector &vecShotStart, const CVector &vecShotEnd);
    bool FireAreaEffect(CEntity *pEntity, CVector *pPosn, CEntity *pTargetEnt, CVector *pTargetPosn);
    void SetUpPelletCol(int nNumPellets, CEntity *pEntity, CEntity *pHitEntity, CVector &vecStart, CColPoint &colPoint,
                        CMatrix &testMat);
    bool TakePhotograph(CEntity *pEntity, CVector *cameraPos);
    bool FireSniper(CPed *pEntity, CEntity *pTargetEnt, CVector *pTargetPosn);
    bool FireM16_1stPerson(CPed *pEntity);
    static void DoDoomAiming(CEntity *pEntity, CVector *pShotOrigin, CVector *pShotTarget);
    static void DoDriveByAutoAiming(CEntity *pEntity, CVehicle *pVehicle, CVector *pShotOrigin, CVector *pShotTarget,
                                    bool bDoVehicles);
};

void FireOneInstantHitRound(CVector *pStartCoors, CVector *pEndCoors, Int32 Damage);
