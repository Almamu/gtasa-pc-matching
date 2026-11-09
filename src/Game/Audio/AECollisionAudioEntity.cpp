#include "AECollisionAudioEntity.h"
#include "AEAudioHardware.h"
#include "AEAudioUtility.h"
#include "AESoundManager.h"
#include "../Core/Entity.h"
#include "../Core/SurfaceTable.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../Maths/Vector.h"
#include "../Vehicles/Vehicle.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84c370-84c410, #383)
#include "../Core/Camera.h"

enum
{
    AE_COLLISION_SURFACE_FIRST_SOUND_ID,
    AE_COLLISION_SURFACE_LAST_SOUND_ID,
    AE_COLLISION_SURFACE_MAX_START_PERCENTAGE,
    AE_COLLISION_SURFACE_HARDNESS,
};

// one row per surface: first sound ID, last sound ID, max start percentage, hardness
// clang-format off
int gCollisionLookup[195][4] = {
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {-1, -1, 0, 20},
    {-1, -1, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {35, 37, 90, 50},
    {33, 33, 0, 50},
    {40, 40, 60, 40},
    {-1, -1, 0, 30},
    {-1, -1, 0, 30},
    {-1, -1, 0, 30},
    {-1, -1, 0, 0},
    {-1, -1, 0, 0},
    {46, 46, 90, 80},
    {65, 65, 60, 100},
    {62, 62, 80, 100},
    {32, 32, 40, 100},
    {69, 71, 80, 40},
    {69, 71, 80, 40},
    {65, 65, 60, 100},
    {54, 54, 50, 100},
    {30, 30, 60, 100},
    {38, 38, 70, 60},
    {60, 60, 0, 30},
    {12, 14, 0, 40},
    {-1, -1, 0, 20},
    {20, 28, 90, 100},
    {20, 28, 90, 100},
    {20, 28, 90, 100},
    {-1, -1, 1, 20},
    {60, 60, 0, 30},
    {4, 4, 60, 30},
    {34, 34, 70, 100},
    {19, 19, 80, 50},
    {31, 31, 0, 20},
    {33, 33, 0, 50},
    {33, 33, 0, 50},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {33, 33, 0, 50},
    {33, 33, 0, 50},
    {33, 33, 0, 50},
    {33, 33, 0, 50},
    {33, 33, 0, 50},
    {33, 33, 0, 50},
    {-1, -1, 0, 20},
    {-1, -1, 0, 20},
    {-1, -1, 0, 20},
    {-1, -1, 0, 20},
    {-1, -1, 0, 20},
    {34, 34, 70, 100},
    {33, 33, 0, 50},
    {34, 34, 70, 100},
    {33, 33, 0, 50},
    {33, 33, 0, 50},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {33, 33, 0, 50},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {31, 31, 0, 20},
    {-1, -1, 0, 20},
    {-1, -1, 0, 20},
    {-1, -1, 0, 20},
    {31, 31, 0, 20},
    {33, 33, 0, 70},
    {4, 4, 60, 30},
    {31, 31, 0, 20},
    {34, 34, 70, 100},
    {65, 65, 60, 100},
    {31, 31, 0, 20},
    {65, 65, 60, 100},
    {34, 34, 70, 100},
    {10, 10, 40, 10},
    {63, 64, 50, 80},
    {55, 55, 60, 80},
    {59, 59, 30, 20},
    {4, 4, 60, 30},
    {39, 39, 50, 80},
    {45, 45, 70, 40},
    {40, 40, 70, 50},
    {40, 40, 70, 50},
    {51, 51, 30, 50},
    {52, 52, 50, 20},
    {47, 49, 30, 20},
    {65, 65, 60, 100},
    {-1, -1, 0, 0},
    {-1, -1, 0, 0},
    {-1, -1, 0, 0},
    {-1, -1, 0, 0},
    {-1, -1, 0, 0},
    {-1, -1, 0, 0},
    {-1, -1, 0, 0},
    {-1, -1, 0, 0},
    {-1, -1, 0, 0},
    {5, 9, 90, 60},
    {11, 11, 0, 30},
    {61, 61, 0, 40},
    {50, 50, 0, 30},
    {0, 2, 0, 70},
    {0, 2, 0, 30},
    {4, 6, 0, 40},
};
// clang-format on

void CAECollisionAudioEntity::Reset()
{
    for (int CollisionIndex = 0; CollisionIndex < 300; CollisionIndex++)
    {
        if (m_CollisionSoundList[CollisionIndex].SoundStatus == COLLISION_SOUND_LOOPING)
        {
            if (m_CollisionSoundList[CollisionIndex].pSound)
                m_CollisionSoundList[CollisionIndex].pSound->StopSoundAndForget();

            m_CollisionSoundList[CollisionIndex].pEntityA = NULL;
            m_CollisionSoundList[CollisionIndex].pEntityB = NULL;
            m_CollisionSoundList[CollisionIndex].SurfaceA = 195;
            m_CollisionSoundList[CollisionIndex].SurfaceB = 195;
            m_CollisionSoundList[CollisionIndex].pSound = NULL;

            m_CollisionSoundList[CollisionIndex].SoundStatus = COLLISION_SOUND_INACTIVE;

            m_nActiveCollisionSounds--;
        }
    }
}

void CAECollisionAudioEntity::UpdateParameters(CAESound *pSound, Int16 PlayTime)
{
    switch (pSound->GetAudioEvent())
    {
    case 128:
        if (PlayTime >= 0)
        {
            if (CTimer::GetTimeInMilliseconds() >= (UInt32)pSound->GetClientVariable())
                pSound->SetRelativeFrequency(0.56f);
        }
        break;
    case 1:
        break;
    case 2:
        if (PlayTime >= 0)
        {
            if (CTimer::GetTimeInMilliseconds() >= (UInt32)pSound->GetClientVariable())
                pSound->SetRelativeFrequency(1.26f);
        }
        break;
    case 3:
        if (PlayTime >= 0)
        {
            if (CTimer::GetTimeInMilliseconds() >= (UInt32)pSound->GetClientVariable())
                pSound->SetRelativeFrequency(0.94f);
        }
        break;
    default:
        if (PlayTime == -1)
        {
            for (int CollisionIndex = 0; CollisionIndex < 300; CollisionIndex++)
            {
                if (m_CollisionSoundList[CollisionIndex].pSound == pSound)
                {
                    m_CollisionSoundList[CollisionIndex].pEntityA = NULL;
                    m_CollisionSoundList[CollisionIndex].pEntityB = NULL;
                    m_CollisionSoundList[CollisionIndex].SurfaceA = 195;
                    m_CollisionSoundList[CollisionIndex].SurfaceB = 195;
                    m_CollisionSoundList[CollisionIndex].pSound = NULL;

                    m_CollisionSoundList[CollisionIndex].SoundStatus = COLLISION_SOUND_INACTIVE;

                    m_nActiveCollisionSounds--;
                    return;
                }
            }
        }
        break;
    }
}

float CAECollisionAudioEntity::GetSurfaceHardnessVolumeOffset(UInt8 Surface)
{
    return CMaths::Log10(gCollisionLookup[Surface][AE_COLLISION_SURFACE_HARDNESS] / 100.0f) * 20.0f;
}

void CAECollisionAudioEntity::PlayBulletHitCollisionSound(UInt8 HitSurface, CVector &vPosition, float fAngleOfIncidence)
{
    short SoundID;
    float fRolloff = 1.5f;
    float fVolume;
    CAESound newSound;

    if (HitSurface >= 195)
        return;

    fVolume = m_pAudioEventVolumes[117];

    if (HitSurface == 62)
    {
        do
            SoundID = CAEAudioUtility::GetRandomNumberInRange(7, 9);
        while (SoundID == m_nLastBulletHitSoundID);
    }
    else if (g_surfaceInfos.IsAudioWater(HitSurface))
    {
        do
            SoundID = CAEAudioUtility::GetRandomNumberInRange(16, 18);
        while (SoundID == m_nLastBulletHitSoundID);
        fVolume += 6.0f;
        fRolloff = 2.0f;
    }
    else if (g_surfaceInfos.IsAudioWood(HitSurface))
    {
        do
            SoundID = CAEAudioUtility::GetRandomNumberInRange(19, 21);
        while (SoundID == m_nLastBulletHitSoundID);
    }
    else if (g_surfaceInfos.IsAudioMetal(HitSurface))
    {
        if (CAEAudioUtility::ResolveProbability((90.0f - fAngleOfIncidence) / 180.0f))
        {
            do
                SoundID = CAEAudioUtility::GetRandomNumberInRange(10, 12);
            while (SoundID == m_nLastBulletHitSoundID);
        }
        else
        {
            do
                SoundID = CAEAudioUtility::GetRandomNumberInRange(4, 6);
            while (SoundID == m_nLastBulletHitSoundID);
        }
    }
    else if (g_surfaceInfos.IsAudioConcrete(HitSurface) || g_surfaceInfos.IsAudioGravel(HitSurface) ||
             g_surfaceInfos.IsAudioTile(HitSurface))
    {
        do
            SoundID = CAEAudioUtility::GetRandomNumberInRange(13, 15);
        while (SoundID == m_nLastBulletHitSoundID);
    }
    else
    {
        do
            SoundID = CAEAudioUtility::GetRandomNumberInRange(1, 3);
        while (SoundID == m_nLastBulletHitSoundID);
    }

    if (SoundID >= 0)
    {
        newSound.Initialise(3, SoundID, this, vPosition, fVolume, fRolloff, 1.0f, 1.0f, 0, 0, 0.02f, 0);
        AESoundManager.RequestNewSound(&newSound);
        m_nLastBulletHitSoundID = SoundID;
    }
}

void CAECollisionAudioEntity::ReportBulletHit(CEntity *pHitEntity, UInt8 HitSurface, CVector &vPosition,
                                              float fAngleOfIncidence)
{
    if (!AEAudioHardware.IsSoundBankLoaded(27, 3))
        return;

    if (pHitEntity && pHitEntity->GetIsTypeVehicle())
    {
        CVehicle *pVehicle = (CVehicle *)pHitEntity;

        HitSurface = pVehicle->GetVehicleType() != 10 ? 63 : 188;
    }

    PlayBulletHitCollisionSound(HitSurface, vPosition, fAngleOfIncidence);
}

Int8 CAECollisionAudioEntity::GetCollisionSoundStatus(CEntity *pEntityA, CEntity *pEntityB, UInt8 SurfaceA,
                                                      UInt8 SurfaceB, int *pCollisionIndex)
{
    Int8 SoundStatus = COLLISION_SOUND_INACTIVE;
    int CollisionIndex;

    for (CollisionIndex = 0; CollisionIndex < 300; CollisionIndex++)
    {
        if ((m_CollisionSoundList[CollisionIndex].pEntityA == pEntityA &&
             m_CollisionSoundList[CollisionIndex].pEntityB == pEntityB) ||
            (m_CollisionSoundList[CollisionIndex].pEntityA == pEntityB &&
             m_CollisionSoundList[CollisionIndex].pEntityB == pEntityA))
        {
            SoundStatus = m_CollisionSoundList[CollisionIndex].SoundStatus;
            if (SoundStatus == COLLISION_SOUND_LOOPING)
                break;
        }
    }

    *pCollisionIndex = CollisionIndex;
    return SoundStatus;
}

short CAECollisionAudioEntity::ChooseCollisionSoundID(UInt8 Surface)
{
    short SoundID;

    if (gCollisionLookup[Surface][AE_COLLISION_SURFACE_FIRST_SOUND_ID] ==
        gCollisionLookup[Surface][AE_COLLISION_SURFACE_LAST_SOUND_ID])
        return gCollisionLookup[Surface][AE_COLLISION_SURFACE_FIRST_SOUND_ID];

    do
        SoundID = CAEAudioUtility::GetRandomNumberInRange(gCollisionLookup[Surface][AE_COLLISION_SURFACE_FIRST_SOUND_ID],
                                                          gCollisionLookup[Surface][AE_COLLISION_SURFACE_LAST_SOUND_ID]);
    while (SoundID == m_CollisionSoundIDHistory[Surface]);

    return SoundID;
}

void CAECollisionAudioEntity::AddCollisionSoundIDToHistory(UInt8 Surface, short SoundID)
{
    m_CollisionSoundIDHistory[Surface] = SoundID;
}

void CAECollisionAudioEntity::AddCollisionSoundToList(CEntity *pEntityA, CEntity *pEntityB, UInt8 SurfaceA,
                                                      UInt8 SurfaceB, CAESound *pSound, int SoundStatus)
{
    for (int CollisionIndex = 0; CollisionIndex < 300; CollisionIndex++)
    {
        if (m_CollisionSoundList[CollisionIndex].pSound == NULL)
        {
            m_CollisionSoundList[CollisionIndex].pEntityA = pEntityA;
            m_CollisionSoundList[CollisionIndex].pEntityB = pEntityB;
            m_CollisionSoundList[CollisionIndex].SurfaceA = SurfaceA;
            m_CollisionSoundList[CollisionIndex].SurfaceB = SurfaceB;
            m_CollisionSoundList[CollisionIndex].pSound = pSound;
            m_CollisionSoundList[CollisionIndex].SoundStatus = SoundStatus;

            if (SoundStatus == COLLISION_SOUND_LOOPING)
                m_CollisionSoundList[CollisionIndex].LoopStopTimeMs = CTimer::GetTimeInMilliseconds() + 100;
            else
                m_CollisionSoundList[CollisionIndex].LoopStopTimeMs = 0;

            m_nActiveCollisionSounds++;
            return;
        }
    }
}

