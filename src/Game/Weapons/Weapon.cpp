#include "Weapon.h"
#include "BulletInfo.h"
#include "ShotInfo.h"
#include "WeaponInfo.h"
#include "explosion.h"
#include "../Core/Camera.h"
#include "../Effects/fxSystem.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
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
