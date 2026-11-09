// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CAEExplosionAudioEntity;
class CEntity;

enum eExplosionType
{
    EXP_TYPE_GRENADE,
    EXP_TYPE_MOLOTOV,
    EXP_TYPE_ROCKET,
    EXP_TYPE_ROCKET_WEAK,
    EXP_TYPE_CAR,
    EXP_TYPE_CAR_QUICK,
    EXP_TYPE_BOAT,
    EXP_TYPE_HELI,
    EXP_TYPE_MINE,
    EXP_TYPE_OBJECT,
    EXP_TYPE_TANK_GRENADE,
    EXP_TYPE_SMALL,
    EXP_TYPE_TINY,
    EXP_LAST_EXPLOSIONTYPE,
};

class CExplosion
{
public:
    eExplosionType m_eExplosionType;
    CVector m_vecExplosionPosition;
    float m_fExplosionRadius;
    float m_fExplosionPropagationRate;
    CEntity *m_pEntExplosionOwner;
    CEntity *m_pExplodingEntity;
    float m_TimeExpires;
    float m_DamagePercentage;
    uint8 m_cExplosionActive;
    uint8 m_nTriggerExplosionSfx;
    bool8 m_bMakeSound;
    float m_ParticleTimer;
    uint32 m_ActivationTime;
    float m_fExplosionForce;
    float m_fGroundZ;
    uint32 m_fuelTime;
    CVector m_fuelDir[3];
    float m_fuelOffsetDist[3];
    float m_fuelSpeed[3];
    static CAEExplosionAudioEntity m_ExplosionAudioEntity;
    static void Initialise();
    static void ClearAllExplosions();
    static void Shutdown();
    static bool AddExplosion(CEntity *pExplodingEntity, CEntity *pEntExplosionOwner, eExplosionType ExplosionType,
                             CVector vecExplosionPosition, uint32 ActivationDelay, bool8 bMakeSound, float fCamShake,
                             bool8 noDamage);
    static void Update();
    static uint8 GetExplosionActiveCounter(uint8 i);
    static void ResetExplosionActiveCounter(uint8 i);
    static bool8 DoesExplosionMakeSound(uint8 i);
    static eExplosionType GetExplosionType(uint8 i);
    static CVector &GetExplosionPosition(uint8 i);
    static bool TestForExplosionInArea(int32 TestExplosionType, float MinX, float MaxX, float MinY, float MaxY,
                                       float MinZ, float MaxZ);
    static void RemoveAllExplosionsInArea(CVector Centre, float Radius);
};

// static in the original: its definition needs a dynamic initialiser, as CVector has a constructor
extern CExplosion gaExplosion[16];
