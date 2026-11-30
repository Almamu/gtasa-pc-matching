// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "WeaponInfo.h"

class CEntity;

// gaBulletInfo's bullets in flight at once, how long one flies (milliseconds), and the x and y past which it's dropped.
// Real names unknown: Android has the literals
#define MAX_BULLETS 8  // real name unknown
#define BULLET_LIFETIME 1000  // real name unknown
#define BULLET_WORLD_LIMIT 3000.0f  // real name unknown

class CBulletInfo
{
public:
    eWeaponType m_eBulletType;
    CEntity *m_pEntBulletOwner;
    float m_fTimeExpires;
    bool m_bBulletActive;
    CVector m_vecPosition;
    CVector m_vecVelocity;
    Int16 m_nBulletDamage;
    static void Initialise();
    static void Shutdown();
    static void Update();
    static bool AddBullet(CEntity *pEntBulletOwner, eWeaponType BulletType, CVector vecInitialPosition,
                          CVector vecInitialVelocity);
};
