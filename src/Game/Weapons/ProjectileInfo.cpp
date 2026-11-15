#include "ProjectileInfo.h"
#include "explosion.h"
#include "../Audio/AudioEngine.h"
#include "../Audio/PC/GameAudioEvents.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColSphere.h"
#include "../Core/Camera.h"
#include "../Core/General.h"
#include "../Core/ModelIndices.h"
#include "../Core/Placeable.h"
#include "../Core/Pools.h"
#include "../Core/SurfaceTable.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Effects/fx.h"
#include "../Effects/fxManager.h"
#include "../Effects/fxSystem.h"
#include "../Effects/fxUtils.h"
#include "../FrontEnd/Radar.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/ObjectData.h"
#include "../Objects/Projectile.h"
#include "../Peds/Ped.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/Streaming.h"
#include "../RwStuff/MemoryMgr.h"
#include "../Vehicles/Vehicle.h"
#include "Weapon.h"

class CReplay
{
public:
    static uint8 Mode;
};

CProjectileInfo gaProjectileInfo[32];
CProjectile *CProjectileInfo::ms_apProjectile[32];

void CProjectileInfo::Initialise()
{
    for (int32 i = 0; i < 32; i++)
    {
        ms_apProjectile[i] = NULL;

        gaProjectileInfo[i].m_eProjectileType = WEAPONTYPE_GRENADE;
        gaProjectileInfo[i].m_pEntProjectileOwner = NULL;
        gaProjectileInfo[i].m_fTimeExpires = 0;
        gaProjectileInfo[i].m_bProjectileActive = false;

        gaProjectileInfo[i].m_fxSystem = NULL;
    }
}

void CProjectileInfo::RemoveFXSystem(bool8 instantly)
{
    if (m_fxSystem)
    {
        if (instantly)
            g_fxMan.DestroyFxSystem(m_fxSystem);
        else
            m_fxSystem->Kill();

        m_fxSystem = NULL;
    }
}

void CProjectileInfo::Shutdown()
{
    for (int32 i = 0; i < 32; i++)
    {
        if (gaProjectileInfo[i].m_fxSystem)
        {
            g_fxMan.DestroyFxSystem(gaProjectileInfo[i].m_fxSystem);
            gaProjectileInfo[i].m_fxSystem = NULL;
        }
    }
}

CProjectileInfo *CProjectileInfo::GetProjectileInfo(int32 i)
{
    return &gaProjectileInfo[i];
}

void CProjectileInfo::RemoveNotAdd(CEntity *pProjOwner, eWeaponType ProjType, CVector vecPosn)
{
    if (ProjType == WEAPONTYPE_GRENADE || ProjType == WEAPONTYPE_REMOTE_SATCHEL_CHARGE)
        CExplosion::AddExplosion(NULL, pProjOwner, EXP_TYPE_GRENADE, vecPosn, 0, true, -1.0f, false);
    else if (ProjType == WEAPONTYPE_MOLOTOV)
        CExplosion::AddExplosion(NULL, pProjOwner, EXP_TYPE_MOLOTOV, vecPosn, 0, true, -1.0f, false);
    else if (ProjType == WEAPONTYPE_ROCKET || ProjType == WEAPONTYPE_ROCKET_HS)
        CExplosion::AddExplosion(NULL, pProjOwner, EXP_TYPE_ROCKET, vecPosn, 0, true, -1.0f, false);
}

bool CProjectileInfo::AddProjectile(CEntity *pEntProjOwner, eWeaponType ProjType, CVector vecInitialPosition,
                                    float ThrowForce, CVector *pFireDirn, CEntity *pTargetEntity)
{
    float fHeading;
    float fSpeed;
    CMatrix mat;
    CVector vecMoveSpeed;
    UInt32 TimeExpires;
    float Elasticity = 0.75f;
    bool bDoGravity = true;
    UInt8 CollisionSpecial = 0;

    switch (ProjType)
    {
    case WEAPONTYPE_TEARGAS:
        TimeExpires = CTimer::GetTimeInMilliseconds() + 20000;

        if (ThrowForce == 0.0f)
            fSpeed = 0.0f;
        else
            fSpeed = ThrowForce * 0.22f + 0.15f;

        fHeading = pEntProjOwner->GetHeading();
        mat.SetTranslate(0.0f, 0.0f, 0.0f);
        mat.RotateZ(fHeading);
        mat.Translate(vecInitialPosition);

        vecMoveSpeed = CVector(CMaths::Sin(fHeading) * fSpeed * -1.0f, CMaths::Cos(fHeading) * fSpeed,
                               fSpeed * ((ThrowForce + 1.0f) * 0.4f));
        CollisionSpecial = OB_COL_GRENADE;
        Elasticity = 0.5f;
        break;
    case WEAPONTYPE_GRENADE:
    case WEAPONTYPE_REMOTE_SATCHEL_CHARGE:
        TimeExpires = CTimer::GetTimeInMilliseconds() + 2000;

        if (ThrowForce == 0.0f)
            fSpeed = 0.0f;
        else
            fSpeed = ThrowForce * 0.22f + 0.15f;

        if (ProjType == WEAPONTYPE_REMOTE_SATCHEL_CHARGE)
            fSpeed *= 0.5f;

        fHeading = pEntProjOwner->GetHeading();
        if (pEntProjOwner->GetIsTypeVehicle())
            fHeading = CGeneral::LimitRadianAngle(fHeading + PI);

        mat.SetTranslate(0.0f, 0.0f, 0.0f);
        mat.RotateZ(fHeading);
        mat.Translate(vecInitialPosition);

        vecMoveSpeed = CVector(CMaths::Sin(fHeading) * fSpeed * -1.0f, CMaths::Cos(fHeading) * fSpeed,
                               fSpeed * ((ThrowForce + 1.0f) * 0.4f));
        if (pEntProjOwner->GetModelIndex() == 405)
            vecMoveSpeed += ((CPhysical *)pEntProjOwner)->m_vecMoveSpeed;

        CollisionSpecial = OB_COL_GRENADE;
        Elasticity = 0.5f;
        if (ProjType == WEAPONTYPE_REMOTE_SATCHEL_CHARGE)
            Elasticity = 0.03f;
        break;
    case WEAPONTYPE_MOLOTOV:
        TimeExpires = CTimer::GetTimeInMilliseconds() + 2000;

        fSpeed = ThrowForce * 0.22f + 0.15f;

        if (fSpeed < 0.2f)
            fSpeed = 0.2f;
        fHeading = pEntProjOwner->GetHeading();

        mat.SetTranslate(0.0f, 0.0f, 0.0f);
        mat.RotateZ(fHeading);
        mat.Translate(vecInitialPosition);

        vecMoveSpeed = CVector(CMaths::Sin(fHeading) * fSpeed * -1.0f, CMaths::Cos(fHeading) * fSpeed,
                               (0.4f + 0.2f * ThrowForce) * fSpeed);
        break;
    case WEAPONTYPE_ROCKET:
    case WEAPONTYPE_ROCKET_HS:
        if (ProjType == WEAPONTYPE_ROCKET)
        {
            TimeExpires = CTimer::GetTimeInMilliseconds() + 3000;
            fSpeed = 0.4f;
        }
        else
        {
            TimeExpires = CTimer::GetTimeInMilliseconds() + 10000;
            fSpeed = 0.2f;
        }

        if (pEntProjOwner->GetIsTypeVehicle())
        {
            mat = pEntProjOwner->GetMatrix();
            mat.GetTranslate() = vecInitialPosition;
            fSpeed += ((CPhysical *)pEntProjOwner)->m_vecMoveSpeed.Magnitude();
        }
        else if (pEntProjOwner->GetIsTypePed() && ((CPed *)pEntProjOwner)->IsPlayer())
        {
            int TempActiveCam = TheCamera.ActiveCam;
            CVector Right;
            mat.xy = TheCamera.Cams[TempActiveCam].Front.x;
            mat.xz = TheCamera.Cams[TempActiveCam].Up.x;
            mat.yy = TheCamera.Cams[TempActiveCam].Front.y;
            mat.yz = TheCamera.Cams[TempActiveCam].Up.y;
            mat.zy = TheCamera.Cams[TempActiveCam].Front.z;
            mat.zz = TheCamera.Cams[TempActiveCam].Up.z;
            Right = CrossProduct(TheCamera.Cams[TempActiveCam].Up, TheCamera.Cams[TempActiveCam].Front);
            mat.xx = Right.x;
            mat.yx = Right.y;
            mat.zx = Right.z;
            mat.GetTranslate() = vecInitialPosition;
        }
        else if (pFireDirn)
        {
            mat.GetForward() = *pFireDirn;
            mat.GetRight() = pEntProjOwner->GetMatrix().GetRight();
            mat.GetUp() = CrossProduct(mat.GetRight(), mat.GetForward());
            mat.GetTranslate() = vecInitialPosition;
        }
        else
            mat = pEntProjOwner->GetMatrix();

        vecMoveSpeed = Multiply3x3(mat, CVector(0.0f, fSpeed, 0.0f));
        bDoGravity = false;
        break;
    case WEAPONTYPE_FREEFALL_BOMB:
        TimeExpires = CTimer::GetTimeInMilliseconds() + 2000000;
        if (pEntProjOwner->GetIsPhysical())
            vecMoveSpeed = ((CPhysical *)pEntProjOwner)->m_vecMoveSpeed;
        else
            vecMoveSpeed.x = vecMoveSpeed.y = vecMoveSpeed.z = 0.0f;
        mat = pEntProjOwner->GetMatrix();
        mat.GetTranslate() = vecInitialPosition;
        break;
    case WEAPONTYPE_FLARE:
        CStreaming::RequestModel(MI_FLARE, 0);
        TimeExpires = CTimer::GetTimeInMilliseconds() + 10000;
        if (pEntProjOwner->GetIsPhysical())
            vecMoveSpeed = ((CPhysical *)pEntProjOwner)->m_vecMoveSpeed;
        else
            vecMoveSpeed.x = vecMoveSpeed.y = vecMoveSpeed.z = 0.0f;
        mat = pEntProjOwner->GetMatrix();
        mat.GetTranslate() = vecInitialPosition;
        break;
    default:
        break;
    }

    // original bug: tests the slot before the bound, so a full table reads gaProjectileInfo[32]
    int32 i = 0;
    while (gaProjectileInfo[i].m_bProjectileActive && i < 32)
    {
        i++;
    }

    if (i == 32)
        return false;

    switch (ProjType)
    {
    case WEAPONTYPE_GRENADE:
    case WEAPONTYPE_TEARGAS:
    case WEAPONTYPE_MOLOTOV:
    case WEAPONTYPE_REMOTE_SATCHEL_CHARGE:
        ms_apProjectile[i] = new CProjectile(CWeaponInfo::GetWeaponInfo(ProjType, WEAPONSKILL_STD)->GetModelId());
        if (ms_apProjectile[i])
        {
            CColModel &colModel = CModelInfo::GetModelInfo(ms_apProjectile[i]->GetModelIndex())->GetColModel();
            CCollisionData *pColData = colModel.GetCollisionData();
            // a thrown weapon collides as one sphere, three quarters of its model's bounding sphere
            if (!pColData)
            {
                colModel.AllocateData(1, 0, 0, 0, 0, false);
                colModel.GetCollisionData()->m_pSphereArray[0].Set(colModel.GetBoundSphere().m_fRadius * 0.75f,
                                                                   colModel.GetBoundSphere().m_vecCentre,
                                                                   SURFACE_TYPE_GIRDER, 0, 255);
            }
            else if (pColData->m_nNoOfSpheres == 0 && pColData->m_pSphereArray == NULL)
            {
                pColData->m_nNoOfSpheres = 1;
                pColData->m_pSphereArray = (CColSphere *)CMemoryMgr::Malloc(sizeof(CColSphere), 0);
                pColData->m_pSphereArray[0].Set(colModel.GetBoundSphere().m_fRadius * 0.75f,
                                                colModel.GetBoundSphere().m_vecCentre, SURFACE_TYPE_GIRDER, 0, 255);
            }
        }
        break;
    case WEAPONTYPE_ROCKET:
    case WEAPONTYPE_ROCKET_HS:
        ms_apProjectile[i] = new CProjectile(CWeaponInfo::GetWeaponInfo(ProjType, WEAPONSKILL_STD)->GetModelId());
        break;
    case WEAPONTYPE_FREEFALL_BOMB:
        ms_apProjectile[i] = new CProjectile(CWeaponInfo::GetWeaponInfo(ProjType, WEAPONSKILL_STD)->GetModelId());
        break;
    case WEAPONTYPE_FLARE:
        ms_apProjectile[i] = new CProjectile(MI_FLARE);
        if (ms_apProjectile[i])
            ms_apProjectile[i]->SetAirResistance(0.9f);
        break;
    }

    if (!ms_apProjectile[i])
        return false;

    gaProjectileInfo[i].m_eProjectileType = ProjType;
    gaProjectileInfo[i].m_pEntProjectileOwner = pEntProjOwner;
    pEntProjOwner->RegisterReference(&gaProjectileInfo[i].m_pEntProjectileOwner);
    ms_apProjectile[i]->SetMatrix(mat);
    ms_apProjectile[i]->SetMoveSpeed(vecMoveSpeed);
    ms_apProjectile[i]->m_nPhysicalFlags.bDoGravity = bDoGravity;
    gaProjectileInfo[i].m_fTimeExpires = TimeExpires;
    ms_apProjectile[i]->m_fElasticity = Elasticity;

    // object info 4 is the built-in grenade entry (collision special OB_COL_GRENADE)
    if (CollisionSpecial == OB_COL_GRENADE)
        ms_apProjectile[i]->m_pObjectInfo = &CObjectData::ms_aObjectInfo[4];

    gaProjectileInfo[i].m_pTargetEntity = pTargetEntity;
    if (pTargetEntity)
        pTargetEntity->RegisterReference(&gaProjectileInfo[i].m_pTargetEntity);

    gaProjectileInfo[i].m_bProjectileActive = true;
    CWorld::Add(ms_apProjectile[i]);
    ms_apProjectile[i]->RegisterReference((CEntity **)&ms_apProjectile[i]);
    gaProjectileInfo[i].OldCoors = ms_apProjectile[i]->GetPosition();

    if (ProjType == WEAPONTYPE_ROCKET || ProjType == WEAPONTYPE_ROCKET_HS)
    {
    }
    else if (ProjType == WEAPONTYPE_TEARGAS)
    {
        RwV3d offset = {0.0f, 0.0f, 0.0f};
        RwMatrix *pParentMat = ms_apProjectile[i]->GetRwMatrix();
        if (pParentMat)
        {
            gaProjectileInfo[i].m_fxSystem = g_fxMan.CreateFxSystem("teargasAD", &offset, pParentMat, false);
            if (gaProjectileInfo[i].m_fxSystem)
                gaProjectileInfo[i].m_fxSystem->Play();
        }
    }

    CPhysical *physical = ms_apProjectile[i];
    physical->m_pNOCollisionVehicle = pEntProjOwner;
    physical->SetUsesCollisionRecords(true);

    // original bug (probably): the owner is made to ignore collisions with itself rather than with the projectile
    if (pEntProjOwner)
        switch (pEntProjOwner->GetType())
        {
        case ENTITY_TYPE_OBJECT:
            if (!((CPhysical *)pEntProjOwner)->m_pNOCollisionVehicle)
                ((CPhysical *)pEntProjOwner)->m_pNOCollisionVehicle = pEntProjOwner;
            break;
        case ENTITY_TYPE_VEHICLE:
            if (!((CPhysical *)pEntProjOwner)->m_pNOCollisionVehicle)
                ((CPhysical *)pEntProjOwner)->m_pNOCollisionVehicle = pEntProjOwner;
            break;
        case ENTITY_TYPE_PED:
            if (!((CPhysical *)pEntProjOwner)->m_pNOCollisionVehicle)
                ((CPhysical *)pEntProjOwner)->m_pNOCollisionVehicle = pEntProjOwner;
            break;
        default:
            break;
        }

    if (ProjType == WEAPONTYPE_ROCKET_HS)
    {
        Int32 Blip = CRadar::SetEntityBlip(BLIPTYPE_OBJECT, CPools::GetObjectPool().GetIndex(ms_apProjectile[i]),
                                           0xff0000ff, BLIPDISPLAY_BLIPONLY, "CODEPRJ");
        CRadar::ChangeBlipScale(Blip, 1);
        if (pEntProjOwner == FindPlayerPed(-1) || pEntProjOwner == FindPlayerVehicle(-1, false))
            CRadar::ChangeBlipColour(Blip, 0xffffffff);
        else
            CRadar::ChangeBlipColour(Blip, 0xff0000ff);
    }

    AudioEngine.ReportWeaponEvent(AUDIO_EVENT_PROJECTILE_FIRE, ProjType, ms_apProjectile[i]);

    return true;
}

void CProjectileInfo::RemoveDetonatorProjectiles()
{
    int32 i;

    for (i = 0; i < 32; i++)
    {
        if (gaProjectileInfo[i].m_bProjectileActive)
        {
            CProjectile *pProj = ms_apProjectile[i];
            CProjectileInfo *pProjInfo = &gaProjectileInfo[i];

            if (pProjInfo->m_eProjectileType == WEAPONTYPE_REMOTE_SATCHEL_CHARGE)
            {
                CExplosion::AddExplosion(NULL, pProjInfo->m_pEntProjectileOwner, EXP_TYPE_GRENADE, pProj->GetPosition(),
                                         0, true, -1.0f, false);

                pProjInfo->m_bProjectileActive = false;
                pProjInfo->RemoveFXSystem(false);

                pProj->m_nFlags.bRemoveFromWorld = true;
            }
        }
    }
}

void CProjectileInfo::RemoveProjectile(CProjectileInfo *pProjInfo, CProjectile *pProj)
{
    // an if chain, where Android has a switch: the original tests the types one by one
    if (pProjInfo->m_eProjectileType == WEAPONTYPE_GRENADE)
        CExplosion::AddExplosion(NULL, pProjInfo->m_pEntProjectileOwner, EXP_TYPE_GRENADE, pProj->GetPosition(), 0,
                                 true, -1.0f, false);
    else if (pProjInfo->m_eProjectileType == WEAPONTYPE_MOLOTOV)
    {
        CExplosion::AddExplosion(NULL, pProjInfo->m_pEntProjectileOwner, EXP_TYPE_MOLOTOV, pProj->GetPosition(), 0,
                                 true, -1.0f, false);
        AudioEngine.ReportObjectDestruction(pProj);
    }
    else if (pProjInfo->m_eProjectileType == WEAPONTYPE_ROCKET)
    {
        if (pProjInfo->m_pEntProjectileOwner && pProjInfo->m_pEntProjectileOwner->GetType() == ENTITY_TYPE_VEHICLE)
            CExplosion::AddExplosion(NULL, ((CVehicle *)pProjInfo->m_pEntProjectileOwner)->pDriver, EXP_TYPE_ROCKET,
                                     pProj->GetPosition(), 0, true, -1.0f, false);
        else
            CExplosion::AddExplosion(NULL, pProjInfo->m_pEntProjectileOwner, EXP_TYPE_ROCKET, pProj->GetPosition(), 0,
                                     true, -1.0f, false);
    }
    else if (pProjInfo->m_eProjectileType == WEAPONTYPE_ROCKET_HS)
    {
        if (pProjInfo->m_pEntProjectileOwner == FindPlayerPed(-1))
            CExplosion::AddExplosion(NULL, pProjInfo->m_pEntProjectileOwner, EXP_TYPE_ROCKET, pProj->GetPosition(), 0,
                                     true, -1.0f, false);
        else
            CExplosion::AddExplosion(NULL, pProjInfo->m_pEntProjectileOwner, EXP_TYPE_ROCKET_WEAK, pProj->GetPosition(),
                                     0, true, -1.0f, false);
    }
    else if (pProjInfo->m_eProjectileType == WEAPONTYPE_FREEFALL_BOMB)
        CExplosion::AddExplosion(NULL, pProjInfo->m_pEntProjectileOwner, EXP_TYPE_GRENADE, pProj->GetPosition(), 0,
                                 true, -1.0f, false);

    pProjInfo->m_bProjectileActive = false;
    pProjInfo->RemoveFXSystem(false);

    CRadar::ClearBlipForEntity(BLIPTYPE_OBJECT, CPools::GetObjectPool().GetIndex(pProj));

    CWorld::Remove(pProj);

    delete pProj;
}

#ifdef NONMATCHING
// (ivsr, 2026-11-15) Not a loop-optimiser gap: this loop spans more than 100 blocks, and C2 runs no loop optimisation
// (no strength reduction, no counter replacement) on a loop over its -Loop# limit (100, loop_opt_walk_loops 1074b10b),
// in the original as here. The i * 9 scaled by 4 in both addresses is the shape cl gives when the active test reads
// through the element pointer (Android's `pProjInfo->m_bProjectileActive`): the pointer's sum is folded into both
// addresses and only i * 9 is a temporary (tiny cases t3 V3/V4). Reading `gaProjectileInfo[i]` makes i * 36 a shared
// temporary (lea; shl 2), as here. With Android's test in this function the top is the original's shape and i is in
// eax, but pProjInfo then lives in ebx with no stack slot (the original stores it to [esp+30h] before the je), the
// frame is 4 bytes smaller and the read happens through ebx after the lea: 15 -> 211 masked. So the requirement is
// Android's test plus pProjInfo spilled to its own slot at its definition.
// (tg738, 2026-11-15) 22 -> 18 masked (rank-drafts; 2818 -> 2756 bytes, 3395 -> 3369 against 3379): the teargas arm's
// body is in an `if (1) { ... }`, so GetRandomNumberInRange(0, 100) is called, as in the original (its hunks at
// 738c17/738c1c are gone). Logging cl 13: early 43, weighted 56 -> 76 against inlT 74 (one more halving, f 0.3125 ->
// 0.156). A bare `{ }` block in the same place leaves it at 56, so only an `if` does it; `if (1)`, `if (true)` and the
// `if` wrapping only the time test all give 76 and the same 18. What the rows say (line-diff with r15c on each text):
// every one of these puts 847, 849 and 850 at libGTASA's columns (10, 11 and 8 for the time test, the random test and
// SetPedsChoking, one tab deeper), where Android's text is one character short, and none gives a row to the
// new line, as libGTASA has none on 840-846. The line numbers fit `if (1)` and `{` on 841-842 with fx..fz on 843-845
// and three closing braces on 851-853 (the rocket test is 854). But a `{` block fits the rows just as well, and the
// same "+1 character" is on the rocket arm's lines (857-882) and the satchel test (892, 894), where 891 leaves room
// for a `{` and nothing else; so the extra character may be the original's whitespace, not a level. The `if` rests on
// the asm's call, not on the rows: if this function ever matches with it, it's a FAKEMATCH. Also seen on 847: the
// member's column is one later than Android's text gives and the `-` the same (e.g. `> (pProjInfo->m_fTimeExpires-
// 17500)`); it's an integer compare, not tried. Left: the loop's top (i * 9 scaled in both addresses, i in eax),
// moveVec's Magnitude (the original stores x*x with fstp and reloads it after y*y; ours keeps it with fst), i's
// register at the loop's end, and two alignment pads (ours is 10 bytes short).
// (fresh3, 2026-11-15) Android's `{ CVector vecTestPos = ...; ... }` block round the rest of the loop body and the
// teargas arm's `float fx, fy, fz = 0.0f` are back: line-diff flagged their absence as ours alone (every line from the
// elasticity test down sat two characters short of libGTASA's columns; similarity 0.818 -> 0.888, 84 -> 32 hunks of
// ours alone, the rest being PC's heat-seeker code and the gaProjectileInfo[i] active test), and the DWARF lists all
// four (vecTestPos at 819 without a location, row 819:56; fx/fy/fz at 843-845). They are numbered locals, so the
// code moves: 2837 -> 2818 bytes, 18 -> 22 masked (either one alone gives the same 2818; the braces alone change
// nothing). The scores below were tuned without them. libGTASA's teargas test (839) and time test (847) also show
// the time test one character deeper than Android's text puts it; whether that is one more nesting level (which
// would be the halving GetRandomNumberInRange's verdict needs, ch14) can't be told from the rows: lines 840-846 have
// none, and the mobile code goes straight from the type test to the time test.
// (wl10, 2026-11-15) 158 -> 15 masked lines (mrank). The super missiles' `Accel = A;` comes BEFORE D's Pow call: the
// original copies the static A into Accel's slot through edx ahead of the call (7395c7) and loads the slot after it;
// with the assignment after the call cl loads A straight into the x87. That one edx is what turned every scratch
// register after it (the matrix's VisualForward stores and the heat seeker's collision test were "a turn of eax, ecx,
// edx off"): with it, those, the ebx/ebp target and matrix, the flare's loads and moveVec's x, z, y Magnitude all come
// out as the original's. The molotov's distance test is `!(... < 2.0f)` (test ah, 5; jnp, symptom 2026-11-08-1940).
// Left: the loop's top (the original keeps i * 9 in ebx and scales it by 4 in both addresses, i in eax), the inlined
// GetRandomNumberInRange(0, 100) (called in the original; see ch14/solo51 below) and the two alignment pads and i's
// reload position at the loop's end that follow from the sizes. Retried and worse: Android's `bool bCollided; if
// (!flag) {...} else bCollided = true;` in both rocket copies (37). The notes below are from before this change.
// (ddiff, 2026-11-13) Android's vecTestPos, fx/fy/fz and bCollided (unused here, as in Android) change nothing or make
// it worse (239 -> 241); its Dist doesn't fit the draft's code. Class-type locals split or joined change nothing.
// Draft: the same logic and calls as the original, 0xda3 bytes against its 0xd40 (0xd2f with the collision test
// written once, which is 0x74 bytes of the second copy the original merges away), but
// - the loop computes &gaProjectileInfo[i] with a shl and keeps it in ebx, where the original scales i * 9 in each
//   address and keeps pProjInfo in [esp + 0x30] (reloading it in the heat seeker's part, where ebx is the target);
// - CGeneral::GetRandomNumberInRange(0, 100) is inlined here, and called (407180) in the original: the logging
//   compiler scores it early=43 weighted=56 against inlT=74. One more test ahead of it (`true && ...`) gives 76;
//   the loop as a while (with or without the continue), the teargas test as a switch or nested in the
//   satchel/grenade/teargas test (59), Android's dead vecTestPos and fx/fy/fz, and the time test turned round don't;
//   (docs/symptoms/2026-11-11-1540-a-calls-inline-weight-follows-the-loops-and-branches-ahead-of-it.md)
// - the rockets' collision test is in both rocket cases, as Android has it (ch10, 2026-11-13): the original's copy is
//   in two pieces, its head after the heat seeker's code (7396bb) and its line-of-sight call after the rocket's
//   (73904b), which is what's left of two copies merged from both ends. Ours don't merge yet: the rocket's copy has
//   the original's registers and the heat seeker's is a turn of eax, ecx, edx off, from the differences ahead of it;
// - bSuperMissiles is set by an `if` (the original stores 0, then 1 behind the plane test: `mov byte [esp+13h], 1`),
//   where Android assigns the comparison (a sete here); its slot is the collision test's bCollided's too;
// - in the heat seeker's part ebx and ebp hold the target and its matrix the other way round, and the flare's stop
//   and SetPosition schedule their loads differently;
// - moveVec's Magnitude sums x, z, y in the original and z, y, x here (the split vector's numbering, symptom
//   2026-11-13-0440), and the original copies the static A into a stack slot before D's Pow call where ours reads it
//   after.
//   (symnum, 2026-11-15) On current main the commute log already sums x, z, y, the original's order: x is $639 (given
//   at its first use in pass 1, #2565), y and z $1293/$1295 (split later), ranks efd0, e5d0, e510. Only the static A's
//   copy is left of this point.
// With GetRandomNumberInRange(0, 100) forced out of line (`true &&`, not kept) and these, the mnemonics differ in
// about 100 lines where they did in 146. Its weight is the same 56 with the loop's body in an `if` for the continue,
// with the replay test wrapping the loop, and with both.
// (ch14, 2026-11-13) By the weight's formula (symptom 2026-11-13-0801) the call's block has frequency 0.52 of the
// function's top (weighted 56 for early 43) and the original's verdict needs 0.316 or less: one more `if` level or
// early exit ahead of the call. Each level is worth about 0.63 here whatever it tests: without the replay return or
// without the continue the weight is 46, and `if (1)` in place of the teargas or the time test leaves it at 56, so
// only the count of levels matters. Unchanged at 56: the three tests as one `&&`, as two, the call's result in a
// local, `!(type != TEARGAS)`, `== false` in the continue, the time test as a sum or a signed difference, the outer
// loop as a while, and the water, owner and elasticity tests taken away. No level the asm doesn't show was found
// (ch25, 2026-11-13) ch23's count-lowering variant, the particle `for` as a `while` (or with `i++` as the body's last
// statement), read against the asm: not the form. The loop itself compiles the same either way (the entry test and
// the hoisted `(float)numParticles` are in both). What the change moves is the inline weights behind it: the flare's
// `SetPosition(pProjInfo->OldCoors)` becomes a call (push edi; mov ecx, esi; call) where the original has it inline
// (fld [edi+8]; ... fstp [eax+30h] at 73916a), and GetRandomNumberInRange(0, 100), the one call that has to change,
// stays inline. The count fell because ours got 56 instructions shorter. It does put moveVec's Magnitude in the
// original's x, z, y order, which says that order follows the loop's shape as well as the vector's numbering. The
// flare loop's variant (204 to 199) wasn't read.
// pProjInfo is now assigned ahead of the active test, as Android has it: the original works it out and stores it to
// its slot before the `je` (lea ebx, [ebx*4+gaProjectileInfo]; mov [esp+30h], ebx; je), and so does this. The test
// still reads through gaProjectileInfo[i]: through pProjInfo cl reads [ebx+10h] and never stores the pointer, where
// the original reads [i*9*4 + gaProjectileInfo.m_bProjectileActive]. Left at the top: the original scales i * 9 by 4
// in both addresses, ours shifts it (lea eax, [ecx+ecx*8]; shl eax, 2).
// (dl2, 2026-11-14) Read against the DWARF's locals: the only ones the draft lacks are Android's dropped block
// `{ CVector vecTestPos = pProj->GetPosition() + pProj->m_vecMoveSpeed; ... }` round the type tests and the teargas
// arm's unused `float fx = 0.0f, fy, fz`; each, and both, leave the code unchanged (2922 bytes, masked 167). No
// inlined helper's local is missing (dconst/inl.py). The block is no `if` level, so it doesn't touch ch14's weight.
// (solo51, 2026-11-14) ch14's weight worked out with C2's estimator (docs/symptoms/2026-11-14-1115-*, 1116): the replay
// return halves the top (0.5); the `for` with an increment is irreducible, so its header has 10 times that and its
// body half of it (2.5); the `continue` halves it (1.25), the three tests that join give it back, and the teargas and
// time tests halve it twice: 0.3125. With c = early = 43 that's (6c + c/f) / 7 = 56, as logged. The original's call
// needs 74 or more: f at most 0.165, one more halving ahead of the call, or c at least 57 here, and c is General.h's
// inline, which every other caller matches with. ch14's teargas test nested in the satchel/grenade/teargas `||` (59)
// is the same rule: the chain's three entries add to 1.09, and two tests leave 0.27. A one-case `switch` on the type
// for the teargas test also leaves it at 56. So there's still no level the asm shows that ours lacks.
void CProjectileInfo::Update()
{
    if (CReplay::Mode == 1)
        return;

    for (int32 i = 0; i < 32; i++)
    {
        CProjectile *pProj = ms_apProjectile[i];

        CProjectileInfo *pProjInfo = &gaProjectileInfo[i];

        if (!gaProjectileInfo[i].m_bProjectileActive)
            continue;

        if (pProj->m_nPhysicalFlags.bIsInWater)
            gaProjectileInfo[i].RemoveFXSystem(false);

        if (pProjInfo->m_pEntProjectileOwner && pProjInfo->m_pEntProjectileOwner->GetType() == ENTITY_TYPE_PED &&
            !((CPed *)pProjInfo->m_pEntProjectileOwner)->IsPointerValid())
            pProjInfo->m_pEntProjectileOwner = NULL;

        if ((pProjInfo->m_eProjectileType == WEAPONTYPE_REMOTE_SATCHEL_CHARGE ||
             pProjInfo->m_eProjectileType == WEAPONTYPE_GRENADE || pProjInfo->m_eProjectileType == WEAPONTYPE_TEARGAS) &&
            pProj->m_fElasticity > 0.1f && CMaths::Abs(pProj->m_vecMoveSpeed.x) < 0.05f &&
            CMaths::Abs(pProj->m_vecMoveSpeed.y) < 0.05f && CMaths::Abs(pProj->m_vecMoveSpeed.z) < 0.05f)
            pProj->m_fElasticity = 0.03f;

        {
            CVector vecTestPos = pProj->GetPosition() + pProj->m_vecMoveSpeed;

            if (pProjInfo->m_eProjectileType == WEAPONTYPE_TEARGAS)
            {
                if (1)
                {
                    float fx = 0.0f;
                    float fy = 0.0f;
                    float fz = 0.0f;

                    // the gas chokes peds once the canister has been out 2.5 s (it lasts 20 s, AddProjectile)
                    if (CTimer::GetTimeInMilliseconds() > pProjInfo->m_fTimeExpires - 17500)
                    {
                        if (CGeneral::GetRandomNumberInRange(0, 100) < 10)
                            CWorld::SetPedsChoking(pProj->GetPosition().x, pProj->GetPosition().y,
                                                   pProj->GetPosition().z, 6.0f, pProjInfo->m_pEntProjectileOwner);
                    }
                }
            }

            if (pProjInfo->m_eProjectileType == WEAPONTYPE_ROCKET ||
                pProjInfo->m_eProjectileType == WEAPONTYPE_ROCKET_HS)
            {
                FxPrtMult_c fxMults(0.3f, 0.3f, 0.3f, 0.3f, 0.5f, 1.0f, 0.08f);
                CVector moveVec = pProj->m_vecMoveSpeed * CTimer::GetTimeStep();
                float rocketSpeed = moveVec.Magnitude();
                int32 numParticles = MAX(1, (int32)rocketSpeed);

                for (int32 i = 0; i < numParticles; i++)
                {
                    fxMults.m_red = fxMults.m_green = fxMults.m_blue = CGeneral::GetRandomNumberInRange(0.25f, 0.5f);
                    fxMults.m_life = CGeneral::GetRandomNumberInRange(0.08f, 0.12f);

                    CVector pos = pProj->GetPosition() - moveVec * (1.0f - (float)i / numParticles);

                    CVector vecRand;
                    vecRand.x = CGeneral::GetRandomNumberInRange(-1.0f, 1.0f);
                    vecRand.y = CGeneral::GetRandomNumberInRange(-1.0f, 1.0f);
                    vecRand.z = CGeneral::GetRandomNumberInRange(-1.0f, 1.0f);
                    vecRand.Normalise();
                    CVector projVel = pProj->m_vecMoveSpeed;
                    projVel.Normalise();

                    CVector vel;
                    vel = CrossProduct(projVel, vecRand);
                    vel *= 1.5f;

                    g_fx.m_fxSysSmokeHuge->AddParticle(&pos, &vel, 0.0f, &fxMults, -1.0f, 1.2f, 0.6f, 0);
                }
            }

            if (CTimer::GetTimeInMilliseconds() > pProjInfo->m_fTimeExpires && pProjInfo->m_fTimeExpires > 0)
            {
                // a satchel charge never goes off by itself: past its time it waits for the detonator, and when the
                // player has no detonator left its time is cleared, so it's updated as a plain projectile again
                if (pProjInfo->m_eProjectileType == WEAPONTYPE_REMOTE_SATCHEL_CHARGE)
                {
                    if (pProjInfo->m_pEntProjectileOwner->GetIsTypePed() &&
                        ((CPed *)pProjInfo->m_pEntProjectileOwner)->IsPlayer())
                    {
                        CPed *pDetonatorPed = (CPed *)pProjInfo->m_pEntProjectileOwner;

                        if (pDetonatorPed->m_WeaponSlots[pDetonatorPed->GetWeaponSlot(WEAPONTYPE_DETONATOR)]
                                    .m_eWeaponType != WEAPONTYPE_DETONATOR ||
                            pDetonatorPed->m_WeaponSlots[pDetonatorPed->GetWeaponSlot(WEAPONTYPE_DETONATOR)]
                                    .m_nAmmoTotal == 0)
                            pProjInfo->m_fTimeExpires = 0;
                    }
                }
                else
                    RemoveProjectile(pProjInfo, pProj);
            }
            else
            {
                // an if chain, where Android has a switch: the original tests rocket, flare, molotov and bomb, heat
                // seeker, satchel
                if (pProjInfo->m_eProjectileType == WEAPONTYPE_ROCKET)
                {
                    pProj->m_vecMoveSpeed += CTimer::GetTimeStep() * 0.008f * pProj->GetMatrix().GetForward();

                    float Speed = pProj->m_vecMoveSpeed.Magnitude();
                    if (Speed > 9.9f)
                        pProj->m_vecMoveSpeed *= 9.9f / Speed;

                    bool bCollided = pProj->m_nPhysicalFlags.bCollidedThisFrame;
                    if (!bCollided)
                    {
                        CWorld::pIgnoreEntity = pProjInfo->m_pEntProjectileOwner;
                        pProj->SetUsesCollision(false);

                        bCollided = !CWorld::GetIsLineOfSightClear(pProjInfo->OldCoors, pProj->GetPosition(), true,
                                                                   true, true, true, false, false, false);

                        CWorld::pIgnoreEntity = NULL;
                        pProj->SetUsesCollision(true);
                        pProj->m_pNOCollisionVehicle = pProjInfo->m_pEntProjectileOwner;
                    }

                    if (bCollided)
                    {
                        if (!pProj->m_nNoOfCollisionRecords || !pProj->m_aCollisionRecordPtrs[0] ||
                            (pProj->m_aCollisionRecordPtrs[0] != pProjInfo->m_pEntProjectileOwner &&
                             pProj->m_aCollisionRecordPtrs[0]->GetModelIndex() != 345))
                            RemoveProjectile(pProjInfo, pProj);
                    }
                }
                else if (pProjInfo->m_eProjectileType == WEAPONTYPE_FLARE)
                {
                    pProj->SetUsesCollision(false);
                    CWorld::pIgnoreEntity = pProjInfo->m_pEntProjectileOwner;

                    bool bCollided = !CWorld::GetIsLineOfSightClear(pProjInfo->OldCoors, pProj->GetPosition(), true,
                                                                    true, true, true, false, false, false);

                    pProj->SetUsesCollision(true);
                    CWorld::pIgnoreEntity = NULL;

                    if (bCollided)
                    {
                        pProj->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                        pProj->SetPosition(pProjInfo->OldCoors);
                    }
                }
                else if (pProjInfo->m_eProjectileType == WEAPONTYPE_MOLOTOV ||
                         pProjInfo->m_eProjectileType == WEAPONTYPE_FREEFALL_BOMB)
                {
                    CVector Temp = pProj->GetPosition();

                    CWorld::pIgnoreEntity = pProjInfo->m_pEntProjectileOwner;
                    pProj->SetUsesCollision(false);

                    if (!pProjInfo->m_pEntProjectileOwner ||
                        !((pProjInfo->OldCoors - pProjInfo->m_pEntProjectileOwner->GetPosition()).MagnitudeSqr() <
                          2.0f))
                    {
                        if (pProj->m_nPhysicalFlags.bCollidedThisFrame ||
                            !CWorld::GetIsLineOfSightClear(pProjInfo->OldCoors, Temp, true, true, true, true, false,
                                                           false, false))
                            RemoveProjectile(pProjInfo, pProj);
                    }

                    CWorld::pIgnoreEntity = NULL;
                    pProj->SetUsesCollision(true);
                }
                else if (pProjInfo->m_eProjectileType == WEAPONTYPE_ROCKET_HS)
                {
                    if (pProjInfo->m_pTargetEntity)
                    {
                        if (pProjInfo->m_pTargetEntity == FindPlayerVehicle(-1, false))
                            AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_MISSILE_LOCK, 0.0f, 1.0f);

                        CVector vAimingVector = pProj->GetMatrix().GetForward();
                        CVector vOrigin = pProj->GetPosition();
                        vOrigin += vAimingVector * 1.0f;

                        float fTargetValue = CWeapon::EvaluateTargetForHeatSeekingMissile(
                            pProjInfo->m_pTargetEntity, vOrigin, vAimingVector, 1.2f, true, NULL);
                        float fBestFlareValue = 0.0f;
                        CEntity *pBestFlare = NULL;

                        for (int32 f = 0; f < 32; f++)
                        {
                            CProjectile *pFlare = ms_apProjectile[f];
                            CProjectileInfo *pFlareInfo = &gaProjectileInfo[f];

                            if (pFlareInfo->m_eProjectileType == WEAPONTYPE_FLARE && pFlareInfo->m_bProjectileActive)
                            {
                                float fFlareValue = CWeapon::EvaluateTargetForHeatSeekingMissile(
                                    pFlare, vOrigin, vAimingVector, 1.2f, true, NULL);
                                if (fFlareValue >= fBestFlareValue)
                                {
                                    fBestFlareValue = fFlareValue;
                                    pBestFlare = pFlare;
                                }
                            }
                        }

                        CEntity *pMissileTarget;
                        if (pBestFlare && fBestFlareValue > fTargetValue)
                            pMissileTarget = pBestFlare;
                        else
                            pMissileTarget = pProjInfo->m_pTargetEntity;

                        // the player's heat seekers fired at a plane steer hard and aim straight at it
                        bool bSuperMissiles = false;
                        if (pMissileTarget->GetIsTypeVehicle())
                        {
                            CVehicle *pVeh = (CVehicle *)pMissileTarget;

                            if (pProjInfo->m_pEntProjectileOwner == FindPlayerPed(-1) ||
                                pProjInfo->m_pEntProjectileOwner == FindPlayerVehicle(-1, false))
                            {
                                if (pVeh->GetVehicleType() == VEHICLE_TYPE_PLANE)
                                    bSuperMissiles = true;
                            }
                        }

                        CVector OurPosInFuture = pProj->GetPosition() + 100.0f * pProj->m_vecMoveSpeed;
                        if (bSuperMissiles)
                            OurPosInFuture = pProj->GetPosition();

                        float Dist = (pProj->GetPosition() - pMissileTarget->GetPosition()).Magnitude();
                        float PredictTarget = CMaths::Min(Dist, 50.0f);
                        if (bSuperMissiles)
                            PredictTarget = CMaths::Min(Dist, 1.5f);

                        CVector PredictedTargetPos = pMissileTarget->GetPosition() +
                                                     PredictTarget * ((CPhysical *)pMissileTarget)->m_vecMoveSpeed;
                        CVector Forward = PredictedTargetPos - OurPosInFuture;

                        CVector VisualForward = pProj->m_vecMoveSpeed;
                        VisualForward.Normalise();
                        float DotPr = DotProduct(VisualForward, Forward);
                        if (DotPr < 0.0f)
                            Forward -= VisualForward * DotPr;
                        Forward.Normalise();

                        float Accel = 0.009f;
                        float Friction = 1.0f;
                        if (pProjInfo->m_pEntProjectileOwner == FindPlayerPed(-1) ||
                            pProjInfo->m_pEntProjectileOwner == FindPlayerVehicle(-1, false))
                            Accel *= 1.3f;

                        if (((CPhysical *)pMissileTarget)->m_vecMoveSpeed.Magnitude() > 0.8f)
                            Accel *= 1.2f;
                        if (bSuperMissiles)
                        {
                            // statics in .data (unk_8d6108 and unk_8d6104, last declared first), Android's unused A
                            // and D
                            static float A = 0.15f;
                            static float D = 0.95f;
                            Accel = A;
                            Friction = CMaths::Pow(D, CTimer::GetTimeStep());
                        }

                        pProj->m_vecMoveSpeed *= Friction;
                        pProj->m_vecMoveSpeed += Forward * (Accel * CTimer::GetTimeStep());

                        float Speed = pProj->m_vecMoveSpeed.Magnitude();
                        if (Speed > 9.9f)
                            pProj->m_vecMoveSpeed *= 9.9f / Speed;

                        pProj->GetMatrix().xy = VisualForward.x;
                        pProj->GetMatrix().yy = VisualForward.y;
                        pProj->GetMatrix().zy = VisualForward.z;
                    }

                    bool bCollided = pProj->m_nPhysicalFlags.bCollidedThisFrame;
                    if (!bCollided)
                    {
                        CWorld::pIgnoreEntity = pProjInfo->m_pEntProjectileOwner;
                        pProj->SetUsesCollision(false);

                        bCollided = !CWorld::GetIsLineOfSightClear(pProjInfo->OldCoors, pProj->GetPosition(), true,
                                                                   true, true, true, false, false, false);

                        CWorld::pIgnoreEntity = NULL;
                        pProj->SetUsesCollision(true);
                        pProj->m_pNOCollisionVehicle = pProjInfo->m_pEntProjectileOwner;
                    }

                    if (bCollided)
                    {
                        if (!pProj->m_nNoOfCollisionRecords || !pProj->m_aCollisionRecordPtrs[0] ||
                            (pProj->m_aCollisionRecordPtrs[0] != pProjInfo->m_pEntProjectileOwner &&
                             pProj->m_aCollisionRecordPtrs[0]->GetModelIndex() != 345))
                            RemoveProjectile(pProjInfo, pProj);
                    }
                }
                else if (pProjInfo->m_eProjectileType == WEAPONTYPE_REMOTE_SATCHEL_CHARGE)
                {
                    if (pProj->GetDamageImpulseMagnitude() > 0.0f && pProj->GetDamageEntity() &&
                        !pProj->m_pAttachToEntity)
                    {
                        pProj->AttachEntityToEntity(pProj->GetDamageEntity(), NULL, NULL);
                        pProj->SetUsesCollision(false);
                    }
                }

            }

            pProjInfo->OldCoors = pProj->GetPosition();
        }
    }
}
#endif

bool CProjectileInfo::IsProjectileInRange(float MinX, float MaxX, float MinY, float MaxY, float MinZ, float MaxZ,
                                          bool bRemoveThem)
{
    bool bReturnVal = false;

    for (int32 i = 0; i < 32; i++)
    {
        CProjectile *pProj = ms_apProjectile[i];
        CProjectileInfo *pProjInfo = &gaProjectileInfo[i];

        if (pProjInfo->m_bProjectileActive)
        {
            // the types one by one, from the last, where Android tests a range: the original compares 19, 20, 18, 17, 16
            if (pProjInfo->m_eProjectileType == WEAPONTYPE_ROCKET || pProjInfo->m_eProjectileType == WEAPONTYPE_ROCKET_HS ||
                pProjInfo->m_eProjectileType == WEAPONTYPE_MOLOTOV || pProjInfo->m_eProjectileType == WEAPONTYPE_TEARGAS ||
                pProjInfo->m_eProjectileType == WEAPONTYPE_GRENADE)
            {
                if (pProj->GetPosition().x >= MinX && pProj->GetPosition().x <= MaxX &&
                    pProj->GetPosition().y >= MinY && pProj->GetPosition().y <= MaxY &&
                    pProj->GetPosition().z >= MinZ && pProj->GetPosition().z <= MaxZ)
                {
                    bReturnVal = true;

                    if (bRemoveThem)
                    {
                        pProjInfo->m_bProjectileActive = false;
                        pProjInfo->RemoveFXSystem(false);

                        CRadar::ClearBlipForEntity(BLIPTYPE_OBJECT, CPools::GetObjectPool().GetIndex(pProj));

                        CWorld::Remove(pProj);

                        delete pProj;
                    }
                }
            }
        }
    }

    return bReturnVal;
}

void CProjectileInfo::RemoveAllProjectiles()
{
    int32 i;

    for (i = 0; i < 32; i++)
    {
        CProjectile *pProj = ms_apProjectile[i];
        CProjectileInfo *pProjInfo = &gaProjectileInfo[i];

        if (pProjInfo->m_bProjectileActive)
        {
            pProjInfo->m_bProjectileActive = false;
            pProjInfo->RemoveFXSystem(true);

            CRadar::ClearBlipForEntity(BLIPTYPE_OBJECT, CPools::GetObjectPool().GetIndex(pProj));

            CWorld::Remove(pProj);

            delete pProj;
        }
    }
}

bool CProjectileInfo::RemoveIfThisIsAProjectile(CObject *pObject)
{
    for (Int32 C = 0; C < 32; C++)
    {
        if (ms_apProjectile[C] == pObject && gaProjectileInfo[C].m_bProjectileActive)
        {
            gaProjectileInfo[C].m_bProjectileActive = false;
            gaProjectileInfo[C].RemoveFXSystem(false);

            CRadar::ClearBlipForEntity(BLIPTYPE_OBJECT, CPools::GetObjectPool().GetIndex(ms_apProjectile[C]));

            CWorld::Remove(ms_apProjectile[C]);
            delete ms_apProjectile[C];
            ms_apProjectile[C] = NULL;

            return true;
        }
    }

    return false;
}
