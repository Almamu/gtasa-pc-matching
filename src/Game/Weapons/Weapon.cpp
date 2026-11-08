#include <string.h>
#include "Weapon.h"
#include "BulletInfo.h"
#include "ShotInfo.h"
#include "WeaponInfo.h"
#include "explosion.h"
#include "../Audio/PC/GameAudioEvents.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Audio/AudioEngine.h"
#include "../Collision/Collision.h"
#include "../Core/Crime.h"
#include "../Core/player.h"
#include "../Event/EventGroup.h"
#include "../Event/Events.h"
#include "../Peds/PedIntelligence.h"
#include "../Renderer/pointlights.h"
#include "../Renderer/specialfx.h"
#include "../Vehicles/WaterLevel.h"
#include "../Control/cheat.h"
#include "../Core/General.h"
#include "../Core/Stats.h"
#include "../Core/SurfaceTable.h"
#include "../Core/World.h"
#include "../Effects/fxUtils.h"
#include "../Renderer/birds.h"
#include "../Renderer/Coronas.h"
#include "../Renderer/Sprite.h"
#include "../Renderer/Shadows.h"
#include "../Core/Camera.h"
#include "../Core/Pools.h"
#include "../Core/Pad.h"
#include "../Core/Timer.h"
#include "../Effects/fx.h"
#include "../Effects/fxManager.h"
#include "../Effects/fxSystem.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"

class CProjectileInfo
{
public:
    static void Initialise();
    static void Shutdown();
    static void Update();
};

bool CWeapon::ms_bPhotographHasBeenTaken;
bool CWeapon::ms_bTakePhoto;
CColModel CWeapon::ms_PelletTestCol;

void CWeapon::InitialiseWeapons()
{
    CWeaponInfo::Initialise();
    CShotInfo::Initialise();
    CExplosion::Initialise();
    CProjectileInfo::Initialise();
    CBulletInfo::Initialise();
    ms_bPhotographHasBeenTaken = false;
    ms_bTakePhoto = false;
}

void CWeapon::ShutdownWeapons()
{
    CWeaponInfo::Shutdown();
    CShotInfo::Shutdown();
    CExplosion::Shutdown();
    CProjectileInfo::Shutdown();
    CBulletInfo::Shutdown();

    ms_PelletTestCol.RemoveCollisionVolumes();
}

void CWeapon::UpdateWeapons()
{
    CShotInfo::Update();
    CExplosion::Update();
    CProjectileInfo::Update();
    CBulletInfo::Update();
}

void CWeapon::Initialise(eWeaponType WeaponType, int32 nAmmoTotal, CPed *pOwnerPed)
{
    m_eWeaponType = WeaponType;
    m_eState = WEAPONSTATE_READY;
    // FAKEMATCH (#804): the original stores the value twice, and these two statements are the only form found that does
    m_nAmmoTotal = nAmmoTotal;
    m_nAmmoTotal = m_nAmmoTotal > 99999 ? 99999 : m_nAmmoTotal;
    m_nAmmoInClip = 0;
    Reload(pOwnerPed);
    m_nTimer = 0;

    int32 id = CWeaponInfo::GetWeaponInfo(m_eWeaponType, 1)->GetModelId();
    int32 id2 = CWeaponInfo::GetWeaponInfo(m_eWeaponType, 1)->GetModelId2();
    if (id != -1)
    {
        CBaseModelInfo *pModelInfo = CModelInfo::GetModelInfo(id);
        pModelInfo->AddRef();
    }
    if (id2 != -1)
    {
        CBaseModelInfo *pModelInfo = CModelInfo::GetModelInfo(id2);
        pModelInfo->AddRef();
    }

    m_pWeaponFxSys = NULL;
    m_bDontPlaceInHand = false;
}

void CWeapon::Shutdown()
{
    int32 id = CWeaponInfo::GetWeaponInfo(m_eWeaponType, 1)->GetModelId();
    if (id != -1)
        CModelInfo::GetModelInfo(id)->RemoveRef();
    id = CWeaponInfo::GetWeaponInfo(m_eWeaponType, 1)->GetModelId2();
    if (id != -1)
        CModelInfo::GetModelInfo(id)->RemoveRef();

    m_eWeaponType = WEAPONTYPE_UNARMED;
    m_eState = WEAPONSTATE_READY;
    m_nAmmoTotal = 0;
    m_nAmmoInClip = 0;
    m_nTimer = 0;
}

void CWeapon::Reload(CPed *pOwnerPed)
{
    if (m_nAmmoTotal == 0)
        return;

    uint32 nClipSize =
        pOwnerPed ? (int32)CWeaponInfo::GetWeaponInfo(m_eWeaponType, pOwnerPed->GetWeaponSkill(m_eWeaponType))->GetWeaponAmmo()
                  : (int32)CWeaponInfo::GetWeaponInfo(m_eWeaponType, 1)->GetWeaponAmmo();

    if ((uint32)m_nAmmoTotal < nClipSize)
        m_nAmmoInClip = m_nAmmoTotal;
    else
        m_nAmmoInClip = nClipSize;
}

bool CWeapon::IsTypeMelee() const
{
    return CWeaponInfo::GetWeaponInfo(m_eWeaponType, 1)->GetWeaponFireType() == FIRETYPE_MELEE;
}

bool CWeapon::IsType2Handed()
{
    if (m_eWeaponType == WEAPONTYPE_M4 || m_eWeaponType == WEAPONTYPE_AK47 || m_eWeaponType == WEAPONTYPE_SPAS12_SHOTGUN ||
        m_eWeaponType == WEAPONTYPE_SHOTGUN || m_eWeaponType == WEAPONTYPE_SNIPERRIFLE ||
        m_eWeaponType == WEAPONTYPE_FLAMETHROWER || m_eWeaponType == WEAPONTYPE_COUNTRYRIFLE)
        return true;

    return false;
}

bool CWeapon::IsTypeProjectile()
{
    if (m_eWeaponType == WEAPONTYPE_GRENADE || m_eWeaponType == WEAPONTYPE_REMOTE_SATCHEL_CHARGE ||
        m_eWeaponType == WEAPONTYPE_TEARGAS || m_eWeaponType == WEAPONTYPE_MOLOTOV ||
        m_eWeaponType == WEAPONTYPE_FREEFALL_BOMB)
        return true;

    return false;
}

bool CWeapon::CanBeUsedFor2Player()
{
    return CanBeUsedFor2Player(m_eWeaponType);
}

bool CWeapon::CanBeUsedFor2Player(eWeaponType WeaponType)
{
    switch (WeaponType)
    {
    case WEAPONTYPE_CHAINSAW:
    case WEAPONTYPE_SNIPERRIFLE:
    case WEAPONTYPE_ROCKETLAUNCHER:
    case WEAPONTYPE_PARACHUTE:
        return false;
    default:
        return true;
    }
}

bool CWeapon::HasWeaponAmmoToBeUsed()
{
    switch (m_eWeaponType)
    {
    case WEAPONTYPE_UNARMED:
    case WEAPONTYPE_BRASSKNUCKLE:
    case WEAPONTYPE_GOLFCLUB:
    case WEAPONTYPE_NIGHTSTICK:
    case WEAPONTYPE_KNIFE:
    case WEAPONTYPE_BASEBALLBAT:
    case WEAPONTYPE_KATANA:
    case WEAPONTYPE_CHAINSAW:
    case WEAPONTYPE_DILDO1:
    case WEAPONTYPE_DILDO2:
    case WEAPONTYPE_VIBE1:
    case WEAPONTYPE_VIBE2:
    case WEAPONTYPE_FLOWERS:
    case WEAPONTYPE_PARACHUTE:
        return true;
    default:
        return m_nAmmoTotal;
    }
}

void CWeapon::StopWeaponEffect()
{
    if (m_pWeaponFxSys && m_eWeaponType != WEAPONTYPE_MOLOTOV)
    {
        m_pWeaponFxSys->Kill();
        m_pWeaponFxSys = NULL;
    }
}

CWeapon::CWeapon(eWeaponType WeaponType, int32 nAmmoTotal)
{
    m_eWeaponType = WeaponType;
    m_eState = WEAPONSTATE_READY;
    // FAKEMATCH (#962): stored twice, as in Initialise (#804)
    m_nAmmoTotal = nAmmoTotal;
    m_nAmmoTotal = m_nAmmoTotal > 99999 ? 99999 : m_nAmmoTotal;
    m_nAmmoInClip = 0;
    Reload(NULL);
    m_nTimer = 0;
    SetFirstPersonWeaponMode(false);
    m_pWeaponFxSys = NULL;
    m_bDontPlaceInHand = false;
}

float CWeapon::TargetWeaponRangeMultiplier(CEntity *pTarget, CEntity *pOwner)
{
    if (pTarget && pOwner)
    {
        if (pTarget->GetIsTypeVehicle())
        {
            CVehicle *pVeh = (CVehicle *)pTarget;
            if (pVeh->GetBaseVehicleType() != VEHICLE_TYPE_BIKE)
                return 3.0f;
        }
        if (pTarget->GetType() == ENTITY_TYPE_PED)
        {
            CPed *pPed = (CPed *)pTarget;
            if (pPed->m_pMyVehicle)
            {
                if (pPed->m_pMyVehicle->GetBaseVehicleType() != VEHICLE_TYPE_BIKE)
                    return 3.0f;
            }
            if (pPed->m_pAttachToEntity && pPed->m_pAttachToEntity->GetIsTypeVehicle())
            {
                CVehicle *pVeh = (CVehicle *)pPed->m_pAttachToEntity;
                if (pVeh->GetBaseVehicleType() != VEHICLE_TYPE_BIKE)
                    return 3.0f;
            }
        }

        if (pOwner->GetIsTypePed() && ((CPed *)pOwner)->IsPlayer())
        {
            // two ifs here, where Android has one ?: (and the ped test isn't an else): the 3.0f returns share one block
            if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_TWOPLAYER_IN_CAR_AND_SHOOTING)
                return 2.0f;
            if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_HELICANNON_1STPERSON)
                return 3.0f;
        }
    }
    return 1.0f;
}

void CVehicle::DoFixedMachineGuns()
{
    if (TheCamera.Cams[TheCamera.ActiveCam].DirectionWasLooking == LOOKING_FORWARD)
    {
        CPad *pPad = CPad::GetPad(0);
        if (pDriver && pDriver->GetPedType() == PEDTYPE_PLAYER2)
            pPad = CPad::GetPad(1);

        if (pPad->GetCarGunFired() && !m_nVehicleFlags.bGunSwitchedOff)
            FireFixedMachineGuns();
        else
        {
            if (CTimer::GetTimeInMilliseconds() > TimeOfLastShotFired + 1400)
                AmmoInClip = 20;
        }
    }
}

float CWeapon::EvaluateTargetForHeatSeekingMissile(CEntity *pPotentialTarget, CVector &vOrigin, CVector &vAimingVector,
                                                   float fTolerance, bool bPlanesPriority,
                                                   CEntity *pPreferredExistingTarget)
{
    float Distance = (pPotentialTarget->GetPosition() - vOrigin).Magnitude();
    CVector EndOfTestLine = vOrigin + 250.0f * vAimingVector;
    CVector TestPos = pPotentialTarget->GetPosition();
    float DistanceFromLine = CCollision::DistToLine(&vOrigin, &EndOfTestLine, &TestPos);
    float TestVal = DistanceFromLine / Distance + CMaths::Sqrt(Distance) * 0.1f;

    if (DistanceFromLine * fTolerance < Distance)
    {
        if (bPlanesPriority && pPotentialTarget->GetType() == ENTITY_TYPE_VEHICLE)
        {
            CVehicle *pVehicle = (CVehicle *)pPotentialTarget;
            if (pVehicle->GetVehicleType() == VEHICLE_TYPE_HELI || pVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE)
            {
                TestVal *= 0.25f;
            }
        }

        if (pPreferredExistingTarget && pPreferredExistingTarget == pPotentialTarget)
        {
            TestVal *= 0.25f;
        }
        return TestVal;
    }
    return -1.0f;
}

CEntity *CWeapon::PickTargetForHeatSeekingMissile(CVector Origin, CVector AimingVector, float Tolerance,
                                                  CEntity *pException, bool bPlanesPriority,
                                                  CEntity *pPreferredExistingTarget)
{
    CEntity *pResult = NULL;
    float BestValSoFar = 99999.9f, TestVal;

    Origin += AimingVector * 5.0f;

    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    Int32 i = VehiclePool.GetSize();

    while (i--)
    {
        pVehicle = VehiclePool.GetSlot(i);
        if (pVehicle && pVehicle != pException && pVehicle->m_nVehicleFlags.bVehicleCanBeTargettedByHS &&
            pVehicle->m_nHealth > 0.0f)
        {
            TestVal = EvaluateTargetForHeatSeekingMissile(pVehicle, Origin, AimingVector, Tolerance, bPlanesPriority,
                                                          pPreferredExistingTarget);

            if (TestVal >= 0.0f)
            {
                if (TestVal < BestValSoFar)
                {
                    BestValSoFar = TestVal;
                    pResult = pVehicle;
                }
            }
        }
    }
    return pResult;
}

void CWeapon::DoWeaponEffect(CVector shotOrigin, CVector shotVector)
{
    char fxName[32];
    bool8 createFx = false;
    eWeaponType weaponType = GetWeaponType();

    if (weaponType == WEAPONTYPE_FLAMETHROWER)
    {
        strcpy(fxName, "flamethrower");
        createFx = true;
    }
    else if (weaponType == WEAPONTYPE_SPRAYCAN)
    {
        strcpy(fxName, "spraycan");
        createFx = true;
    }
    else if (weaponType == WEAPONTYPE_EXTINGUISHER)
    {
        strcpy(fxName, "extinguisher");
        createFx = true;
    }

    if (createFx)
    {
        if (m_pWeaponFxSys == NULL)
        {
            RwMatrix *pAimMat = RwMatrixCreate();
            g_fx.CreateMatFromVec(pAimMat, &shotOrigin, &shotVector);
            CVector offset(0.0f, 0.0f, 0.0f);
            m_pWeaponFxSys = g_fxMan.CreateFxSystem(fxName, (RwV3d *)&offset, pAimMat, false);

            if (m_pWeaponFxSys)
            {
                m_pWeaponFxSys->CopyParentMatrix();
                m_pWeaponFxSys->Play();
                m_pWeaponFxSys->SetMustCreatePrts(true);
                m_pWeaponFxSys->SetConstTime(true, 1.0f);
            }
            RwMatrixDestroy(pAimMat);
        }
        else
        {
            RwMatrix *pAimMat = RwMatrixCreate();
            g_fx.CreateMatFromVec(pAimMat, &shotOrigin, &shotVector);
            m_pWeaponFxSys->SetMatrix(pAimMat);
            m_pWeaponFxSys->SetConstTime(true, 1.0f);
            RwMatrixDestroy(pAimMat);
        }
    }
    else
        StopWeaponEffect();
}

void CWeapon::AddGunshell(CEntity *pEntity, const CVector &posGunshell, const CVector2D &dirGunshell,
                          float fGunshellSize)
{
    if (pEntity == NULL)
        return;

    if (!pEntity->GetIsOnScreen())
        return;

    CVector vec = TheCamera.GetPosition() - pEntity->GetPosition();
    if (vec.MagnitudeSqr() > 100.0f)
        return;

    CVector gunshellSpeed;
    gunshellSpeed.x = dirGunshell.x * 20.0f * 0.05f;
    gunshellSpeed.y = dirGunshell.y * 20.0f * 0.05f;
    gunshellSpeed.z = CGeneral::GetRandomNumberInRange(0.02f, 0.08f) * 20.0f;

    const int32 rot_spd = CGeneral::GetRandomNumberInRange(-20, 20);

    FxPrtMult_c fxMults(0.5f, 0.5f, 0.5f, 1.0f, fGunshellSize, 1.0f, 1.0f);
    if (m_eWeaponType == WEAPONTYPE_SHOTGUN || m_eWeaponType == WEAPONTYPE_SPAS12_SHOTGUN)
    {
        fxMults.m_red = 0.6f;
        fxMults.m_green = 0.1f;
        fxMults.m_blue = 0.1f;
    }

    g_fx.m_fxSysGunshell->AddParticle((RwV3d *)&posGunshell, (RwV3d *)&gunshellSpeed, 0.0f, &fxMults, -1.0f, 1.2f, 0.6f,
                                      0);
}

bool CWeapon::ProcessLineOfSight(const CVector &vecShotOrigin, const CVector &vecShotVector, CColPoint &colPoint,
                                 CEntity *&pHitEntity, eWeaponType WeaponType, CEntity *pOwner, bool bCheckBuildings,
                                 bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects, bool bCheckDummies,
                                 bool bSeeThroughStuff, bool bIgnoreSomeObjectsForCamera)
{
    CBirds::HandleGunShot(&vecShotOrigin, &vecShotVector);
    CShadows::GunShotSetsOilOnFire(&vecShotOrigin, &vecShotVector);

    return CWorld::ProcessLineOfSight(vecShotOrigin, vecShotVector, colPoint, pHitEntity, bCheckBuildings,
                                      bCheckVehicles, bCheckPeds, bCheckObjects, bCheckDummies, false,
                                      bIgnoreSomeObjectsForCamera, true);
}

bool CWeapon::FireFromCar(CVehicle *pVehicle, bool LeftIsTrue_FalseIsRight, bool RightIsTrue_ForceForBikes)
{
    if (m_eState != WEAPONSTATE_READY && m_eState != WEAPONSTATE_FIRING)
        return false;

    if (m_nAmmoInClip <= 0)
        return false;

    // PC's FireInstantHitFromCar says whether it fired, and nothing else happens when it didn't (no haptics either)
    if (!FireInstantHitFromCar(pVehicle, LeftIsTrue_FalseIsRight, RightIsTrue_ForceForBikes))
        return true;

    if (pVehicle->pDriver)
        pVehicle->pDriver->m_PedWeaponAudioEntity.AddAudioEvent(AUDIO_EVENT_WEAPON_FIRE);

    if (!CCheat::IsCheatActive(CCheat::AMMO_CHEAT))
    {
        if (m_nAmmoInClip > 0)
            m_nAmmoInClip--;
        if (m_nAmmoTotal < 25000 && m_nAmmoTotal > 0 &&
            (pVehicle->GetStatus() != STATUS_PLAYER || CStats::GetPercentageProgress() < 100.0f))
            m_nAmmoTotal--;
    }

    m_eState = WEAPONSTATE_FIRING;
    if (m_nAmmoInClip == 0)
    {
        if (m_nAmmoTotal == 0)
            return true;
        m_eState = WEAPONSTATE_RELOADING;
        m_nTimer = CTimer::GetTimeInMilliseconds() +
                   CWeaponInfo::GetWeaponInfo(m_eWeaponType, WEAPONSKILL_STD)->GetWeaponReloadTime();
        return true;
    }
    m_nTimer = CTimer::GetTimeInMilliseconds() + 1000;
    return true;
}

bool CWeapon::LaserScopeDot(CVector *ScreenCoords, float *fScale)
{
    CVector vecShotVector, vecShotOrigin, vecPos;
    CColPoint colPoint;
    CEntity *pHitEntity = NULL;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(m_eWeaponType, WEAPONSKILL_STD);
    float fRange = pWeaponInfo->GetWeaponRange();

    vecShotOrigin = TheCamera.Cams[TheCamera.ActiveCam].Front * 0.5f + TheCamera.Cams[TheCamera.ActiveCam].Source;
    vecShotVector = TheCamera.Cams[TheCamera.ActiveCam].Front;
    vecShotVector.Normalise();
    vecShotVector *= fRange;
    vecShotVector += vecShotOrigin;

    if (CWorld::ProcessLineOfSight(vecShotOrigin, vecShotVector, colPoint, pHitEntity, true, true, true, true, false,
                                   false, false, false))
    {
        RwV3d ScreenPos = colPoint.GetPosition();
        float ScaleX, ScaleY;

        if (CSprite::CalcScreenCoors(colPoint.GetPosition(), &ScreenPos, &ScaleX, &ScaleY, true, true))
        {
            ScreenCoords->x = ScreenPos.x;
            ScreenCoords->y = ScreenPos.y;
            ScreenCoords->z = ScreenPos.z;
            *fScale = ScaleX / 20.0f;

            CCoronas::RegisterCorona((UInt32)this + 7, NULL, 128, 0, 0, 255, colPoint.GetPosition(), 1.2f, 50.0f,
                                     CCoronas::CORONATYPE_SHINYSTAR, CCoronas::FLARETYPE_NONE, CCoronas::CORREFL_SIMPLE,
                                     CCoronas::LOSCHECK_OFF, CCoronas::TRAIL_ON, 0.0f, false, 1.5f, false, 15.0f, false,
                                     false);
            return true;
        }
    }
    return false;
}

void FireOneInstantHitRound(CVector *pStartCoors, CVector *pEndCoors, Int32 Damage)
{
    CColPoint colPoint;
    CEntity *pHitEntity = NULL;
    CPed *pHitPed;

    CVector Temp;

    CPointLights::AddLight(CPointLights::PLTYPE_POINTLIGHT, *pStartCoors, CVector(0.0f, 0.0f, 0.0f), 3.0f, 0.25f, 0.22f,
                           0.0f, CPointLights::FOGEFF_OFF, false, NULL);

    CWorld::ProcessLineOfSight(*pStartCoors, *pEndCoors, colPoint, pHitEntity, true, true, true, true, true, true,
                               false, false);

    if (pHitEntity)
        CBulletTraces::AddTrace(pStartCoors, &colPoint.GetPosition(), 0.02f, 750, 150);
    else
        CBulletTraces::AddTrace(pStartCoors, pEndCoors, 0.02f, 750, 150);

    if (pHitEntity)
    {
        if (pHitEntity->GetIsTypePed())
        {
            pHitPed = (CPed *)pHitEntity;
            int32 nPedState = pHitPed->GetPedState();
            if (!(nPedState == PED_DIE || nPedState == PED_DEAD))
            {
                CVector vecSpatter;
                CVector vecTarget = pHitPed->GetPosition();
                CVector2D vec2DPedDist(pStartCoors->x - vecTarget.x, pStartCoors->y - vecTarget.y);
                int32 dir = pHitPed->GetLocalDirection(vec2DPedDist);
                CAnimBlendAssociation *pNewAnim;

                pNewAnim = CAnimManager::AddAnimation((RpClump *)pHitPed->m_pRwObject, ANIM_STD_PED,
                                                      (AnimationId)(ANIM_STD_HITBYGUN_FRONT + dir));
                pNewAnim->SetBlendAmount(0.0f);
                pNewAnim->SetBlendDelta(8.0f);

                CWeapon::GenerateDamageEvent(pHitPed, NULL, WEAPONTYPE_UZI_DRIVEBY, Damage,
                                             (ePedPieceTypes)colPoint.GetPieceTypeB(), dir);
            }
        }
        else if (pHitEntity->GetIsTypeVehicle())
        {
            ((CVehicle *)pHitEntity)
                ->InflictDamage(NULL, WEAPONTYPE_MICRO_UZI, (float)Damage, CVector(0.0f, 0.0f, 0.0f));
        }

        {
            CVector vBulletPath = *pEndCoors - *pStartCoors;
            vBulletPath.Normalise();
            float fDotP = DotProduct(vBulletPath, colPoint.GetNormal());
            if (fDotP < 0.0f)
            {
                float fAngleOfIncidence = CMaths::ASin(-fDotP) * 180.0f / PI;
                AudioEngine.ReportBulletHit(pHitEntity, colPoint.GetSurfaceTypeB(), colPoint.GetPosition(),
                                            fAngleOfIncidence);
            }
        }
    }
    else
    {
        float WaterLevel;
        CVector SplashPoint;
        if (CWaterLevel::GetWaterLevel(pEndCoors->x, pEndCoors->y, pEndCoors->z + 10.0f, &WaterLevel, true, NULL))
        {
            SplashPoint = *pEndCoors;
            SplashPoint.z = WaterLevel;
            AudioEngine.ReportBulletHit(NULL, SURFACE_TYPE_WATER_SHALLOW, SplashPoint, 0.0f);
        }
    }
}

void CWeapon::FireInstantHitFromCar2(CVector vecShotOrigin, CVector vecShotTarget, CVehicle *pVehicle,
                                     CEntity *pShotOwner)
{
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(m_eWeaponType, WEAPONSKILL_STD);
    CEntity *pHitEntity = NULL;

    CColPoint colPoint;

    CCrime::ReportCrime(CRIME_POSSESSION_GUN, FindPlayerPed(-1), FindPlayerPed(-1));

    CEventGunShot eventGunShot(pShotOwner ? pShotOwner : pVehicle, vecShotOrigin, vecShotTarget,
                               m_eWeaponType == WEAPONTYPE_PISTOL_SILENCED || m_eWeaponType == WEAPONTYPE_TEARGAS);
    GetEventGlobalGroup()->Add(eventGunShot, false);

    g_InterestingEvents.Add(CInterestingEvents::EGunshotFired, pShotOwner);

    CPointLights::AddLight(CPointLights::PLTYPE_POINTLIGHT, vecShotOrigin, CVector(0.0f, 0.0f, 0.0f), 3.0f, 0.25f,
                           0.22f, 0.0f, CPointLights::FOGEFF_OFF, false, NULL);

    CWorld::bIncludeBikers = true;
    CWorld::pIgnoreEntity = pVehicle;
    ProcessLineOfSight(vecShotOrigin, vecShotTarget, colPoint, pHitEntity, m_eWeaponType, pShotOwner, true, true, true,
                       true, true, false, false);
    CWorld::ResetLineTestOptions();

    DoBulletImpact(pShotOwner, pHitEntity, &vecShotOrigin, &vecShotTarget, &colPoint, 0);
}
