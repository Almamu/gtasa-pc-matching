#include "explosion.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (855920-8559c0, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"
#include "../Audio/AEExplosionAudioEntity.h"

CAEExplosionAudioEntity CExplosion::m_ExplosionAudioEntity;

void CExplosion::Initialise()
{
    ClearAllExplosions();
}

void CExplosion::ClearAllExplosions()
{
    for (int32 i = 0; i < 16; i++)
    {
        gaExplosion[i].m_eExplosionType = EXP_TYPE_GRENADE;
        gaExplosion[i].m_vecExplosionPosition = CVector(0.0f, 0.0f, 0.0f);
        gaExplosion[i].m_fExplosionRadius = 1.0f;
        gaExplosion[i].m_fExplosionForce = 0.0f;
        gaExplosion[i].m_fExplosionPropagationRate = 0.0f;
        gaExplosion[i].m_fGroundZ = 0.0f;
        gaExplosion[i].m_pEntExplosionOwner = NULL;
        gaExplosion[i].m_pExplodingEntity = NULL;
        gaExplosion[i].m_TimeExpires = 0.0f;
        gaExplosion[i].m_cExplosionActive = false;
        gaExplosion[i].m_ParticleTimer = 0.0f;
        gaExplosion[i].m_bMakeSound = true;
        gaExplosion[i].m_fuelTime = 0;

        // this i is the one indexing gaExplosion too, as the strides of 0x88 and 0x80 in the original show
        for (int32 i = 0; i < 3; i++)
        {
            gaExplosion[i].m_fuelDir[i].x = 0.0f;
            gaExplosion[i].m_fuelDir[i].y = 0.0f;
            gaExplosion[i].m_fuelDir[i].z = 0.0f;
            gaExplosion[i].m_fuelOffsetDist[i] = 0.0f;
            gaExplosion[i].m_fuelSpeed[i] = 0.0f;
        }
    }
}

void CExplosion::Shutdown()
{
}

uint8 CExplosion::GetExplosionActiveCounter(uint8 i)
{
    return gaExplosion[i].m_nTriggerExplosionSfx;
}

void CExplosion::ResetExplosionActiveCounter(uint8 i)
{
    gaExplosion[i].m_nTriggerExplosionSfx = 0;
}

bool8 CExplosion::DoesExplosionMakeSound(uint8 i)
{
    return gaExplosion[i].m_bMakeSound;
}

eExplosionType CExplosion::GetExplosionType(uint8 i)
{
    return gaExplosion[i].m_eExplosionType;
}

CVector &CExplosion::GetExplosionPosition(uint8 i)
{
    return gaExplosion[i].m_vecExplosionPosition;
}

bool CExplosion::TestForExplosionInArea(int32 TestExplosionType, float MinX, float MaxX, float MinY, float MaxY,
                                        float MinZ, float MaxZ)
{
    for (int32 i = 0; i < 16; i++)
    {
        if (gaExplosion[i].m_cExplosionActive)
        {
            if (gaExplosion[i].m_eExplosionType == TestExplosionType || TestExplosionType == -1)
            {
                if (gaExplosion[i].m_vecExplosionPosition.x >= MinX && gaExplosion[i].m_vecExplosionPosition.x <= MaxX)
                {
                    if (gaExplosion[i].m_vecExplosionPosition.y >= MinY &&
                        gaExplosion[i].m_vecExplosionPosition.y <= MaxY)
                    {
                        if (gaExplosion[i].m_vecExplosionPosition.z >= MinZ &&
                            gaExplosion[i].m_vecExplosionPosition.z <= MaxZ)
                            return true;
                    }
                }
            }
        }
    }
    return false;
}

void CExplosion::RemoveAllExplosionsInArea(CVector Centre, float Radius)
{
    int32 i;
    float DistSqr;

    for (i = 0; i < 16; i++)
    {
        if (gaExplosion[i].m_cExplosionActive)
        {
            DistSqr = (Centre.x - gaExplosion[i].m_vecExplosionPosition.x) *
                          (Centre.x - gaExplosion[i].m_vecExplosionPosition.x) +
                      (Centre.y - gaExplosion[i].m_vecExplosionPosition.y) *
                          (Centre.y - gaExplosion[i].m_vecExplosionPosition.y) +
                      (Centre.z - gaExplosion[i].m_vecExplosionPosition.z) *
                          (Centre.z - gaExplosion[i].m_vecExplosionPosition.z);

            if (DistSqr < Radius * Radius)
                gaExplosion[i].m_cExplosionActive = false;
        }
    }
}
