#include "BulletInfo.h"
#include "../Core/Timer.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (855860-855900, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"

static CBulletInfo gaBulletInfo[8];

void CBulletInfo::Initialise()
{
    for (int32 i = 0; i < 8; i++)
    {
        gaBulletInfo[i].m_bBulletActive = false;
        gaBulletInfo[i].m_eBulletType = WEAPONTYPE_PISTOL;
        gaBulletInfo[i].m_fTimeExpires = 0.0f;
        gaBulletInfo[i].m_pEntBulletOwner = NULL;
    }
}

void CBulletInfo::Shutdown()
{
}

bool CBulletInfo::AddBullet(CEntity *pEntBulletOwner, eWeaponType BulletType, CVector vecInitialPosition,
                            CVector vecInitialVelocity)
{
    int32 i = 0;

    while (gaBulletInfo[i].m_bBulletActive && i < 8)
    {
        i++;
    }

    if (i == 8)
        return false;

    gaBulletInfo[i].m_pEntBulletOwner = pEntBulletOwner;
    gaBulletInfo[i].m_eBulletType = BulletType;
    gaBulletInfo[i].m_nBulletDamage = CWeaponInfo::GetWeaponInfo(BulletType, 1)->m_nDamage;
    gaBulletInfo[i].m_vecPosition = vecInitialPosition;
    gaBulletInfo[i].m_vecVelocity = vecInitialVelocity;
    gaBulletInfo[i].m_fTimeExpires = (int32)(CTimer::GetTimeInMilliseconds() + 1000);
    gaBulletInfo[i].m_bBulletActive = true;

    return true;
}
