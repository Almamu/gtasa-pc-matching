// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "WeaponInfo.h"

class CEntity;
class CObject;
class CProjectile;
class FxSystem_c;

// 0x24 bytes: gaProjectileInfo's stride (CProjectileInfo::Initialise)
class CProjectileInfo
{
public:
    eWeaponType m_eProjectileType;  // 0x00
    CEntity *m_pEntProjectileOwner;  // 0x04
    CEntity *m_pTargetEntity;  // 0x08
    UInt32 m_fTimeExpires;  // 0x0c
    bool m_bProjectileActive;  // 0x10
    CVector OldCoors;  // 0x14
    FxSystem_c *m_fxSystem;  // 0x20
    static CProjectile *ms_apProjectile[32];
    static void Initialise();
    static void Shutdown();
    static CProjectileInfo *GetProjectileInfo(int32 i);
    void RemoveFXSystem(bool8 instantly);
    static bool AddProjectile(CEntity *pEntProjOwner, eWeaponType ProjType, CVector vecInitialPosition,
                              float ThrowForce, CVector *pFireDirn, CEntity *pTargetEntity);
    static void RemoveProjectile(CProjectileInfo *pProjInfo, CProjectile *pProj);
    static void RemoveNotAdd(CEntity *pProjOwner, eWeaponType ProjType, CVector vecPosn);
    static void Update();
    static bool IsProjectileInRange(float MinX, float MaxX, float MinY, float MaxY, float MinZ, float MaxZ,
                                    bool bRemoveThem);
    static void RemoveDetonatorProjectiles();
    static void RemoveAllProjectiles();
    static bool RemoveIfThisIsAProjectile(CObject *pObject);
};

extern CProjectileInfo gaProjectileInfo[32];
