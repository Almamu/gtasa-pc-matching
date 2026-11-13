#include <stdio.h>
#include <rwcore.h>
#include <rpworld.h>
#include <rphanim.h>
#include "Ped.h"
#include "../Animation/AnimBlendClumpData.h"
#include "../Collision/ColPoint.h"
#include "../Core/localisation.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (851030-8510d0, #383)
#include "../Vehicles/handlingMgr.h"
// for KillPedWithCar, a draft compiled for its inline copies
#include "PedIntelligence.h"
#include "../Collision/ColModel.h"
#include "../Core/Crime.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/player.h"
#include "../Core/Timer.h"
#include "../Audio/PC/GameAudioEvents.h"
#include "../Audio/PC/GlobalSpeechContexts.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
#include "../Task/TaskAttack.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Vehicle.h"

// CCollisionEventScanner's inline (Android's PedIntelligence.h), defined where its copy is (5f0030)
inline void CCollisionEventScanner::SetHitByCar()
{
    m_bAlreadyHitByCar = true;
}

// CPedIntelligence's (Android's PedIntelligence.h declares it), defined where its copy is (5f0040)
inline CCollisionEventScanner *CPedIntelligence::GetCollisionScanner()
{
    return &m_collisionEventScanner;
}

class CVisibilityPlugins
{
public:
    static void SetAtomicRenderCallback(RpAtomic *pAtomic, RpAtomicCallBackRender renderCB);
};

RpHAnimHierarchy *GetAnimHierarchyFromSkinClump(RpClump *pClump);

// unconfirmed: not in the DWARF; the index the original reads
enum
{
    PED_FRAME_HEAD = 2,
};

RpClump *pNastyClump;

RwObject *SetPedAtomicVisibilityCB(RwObject *pObject, void *pData)
{
    if (pData == NULL)
        rwObjectSetFlags(pObject, 0);
    return pObject;
}

RwFrame *RecurseFrameChildrenVisibilityCB(RwFrame *pFrame, void *pData)
{
    RwFrameForAllObjects(pFrame, SetPedAtomicVisibilityCB, pData);
    RwFrameForAllChildren(pFrame, RecurseFrameChildrenVisibilityCB, NULL);
    return pFrame;
}

RwObject *CloneAtomicToFrameCB(RwObject *pObject, void *pData)
{
    RpAtomic *pCurrentAtomic = RpAtomicClone((RpAtomic *)pObject);
    RpAtomicSetFrame(pCurrentAtomic, (RwFrame *)pData);
    RpClumpAddAtomic(pNastyClump, pCurrentAtomic);
    CVisibilityPlugins::SetAtomicRenderCallback(pCurrentAtomic, NULL);
    return pObject;
}

RwFrame *RecurseFrameChildrenToCloneCB(RwFrame *pFrame, void *pData)
{
    RwFrame *pParentCloneFrame = (RwFrame *)pData;
    RwFrame *pNewCloneFrame = RwFrameCreate();
    RwFrameAddChild(pParentCloneFrame, pNewCloneFrame);
    RwMatrix *pMatrix = RwFrameGetMatrix(pFrame);
    RwFrameTransform(pNewCloneFrame, pMatrix, rwCOMBINEREPLACE);
    RwFrameForAllObjects(pFrame, CloneAtomicToFrameCB, pNewCloneFrame);
    RwFrameForAllChildren(pFrame, RecurseFrameChildrenToCloneCB, pNewCloneFrame);
    return pNewCloneFrame;
}

void CPed::RemoveBodyPart(int32 index, int8 dirn)
{
    if (m_aPedFrames[index]->pFrame == NULL)
    {
        printf("Trying to remove ped component");
        return;
    }

    if (CLocalisation::ShootLimbs())
    {
        m_nPedFlags.bRemoveHead = true;
        m_nLimbRemoveIndex = index;
    }
}

void CPed::SpawnFlyingComponent(int32 index, int8 dirn)
{
}

uint8 CPed::DoesLOSBulletHitPed(CColPoint &colPoint)
{
    CVector vec(0.0f, 0.0f, 0.0f);
    RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)m_pRwObject);
    int32 bone = RpHAnimIDGetIndex(pHierarchy, m_aPedFrames[PED_FRAME_HEAD]->boneTag);
    RwMatrix *pMatrix = RpHAnimHierarchyGetMatrixArray(pHierarchy) + bone;
    RwV3dTransformPoints((RwV3d *)&vec, (RwV3d *)&vec, 1, pMatrix);

    if (m_nPedState == PED_FALL || colPoint.GetPosition().z < vec.z)
        return 1;
    if (vec.z + 0.2f > colPoint.GetPosition().z)
        return 2;
    return 0;
}

uint8 CPed::IsPedHeadAbovePos(float fTestHeight)
{
    CVector vec(0.0f, 0.0f, 0.0f);
    RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)m_pRwObject);
    int32 bone = RpHAnimIDGetIndex(pHierarchy, m_aPedFrames[PED_FRAME_HEAD]->boneTag);
    RwMatrix *pMatrix = RpHAnimHierarchyGetMatrixArray(pHierarchy) + bone;
    RwV3dTransformPoints((RwV3d *)&vec, (RwV3d *)&vec, 1, pMatrix);

    if (vec.z > GetPosition().z + fTestHeight)
        return true;
    return false;
}

void CPed::RemoveWeaponAnims(int32 nWeaponType, float fBlendDelta)
{
    CAnimBlendAssociation *pAnim;
    bool bFoundNonPartial = false;

    for (int32 i = 0; i < 34; i++)
    {
        pAnim = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_WEAPON_ATTACK);
        if (pAnim)
        {
            pAnim->SetFlag(ASSOC_DELETEFADEDOUT);
            if (pAnim->IsPartial())
                pAnim->SetBlendDelta(fBlendDelta);
            else
                bFoundNonPartial = true;
        }
    }

    if (bFoundNonPartial)
        CAnimManager::BlendAnimation((RpClump *)m_pRwObject, m_motionAnimGroup, ANIM_STD_IDLE, -fBlendDelta);
}

// A draft, compiled outside NONMATCHING (its asm is still what links) so that this file emits the inline copies only
// it uses, as the original does: CTaskComplexDestroyCarMelee::GetVehicle (5f0020) and CCollisionEventScanner::SetHitByCar (5f0030).
// (orret, 2026-11-12) The boat/plane `else if (... && (A || B)) return;` nested with one return per operand, the
// standing-on-a-boat and IsPlayer returns merged into one `||`, dropping returns, and greedy rounds of gen.py's
// generators (isplit/ijoin, swap, flip, sink, tail, lone brackets) changed nothing: 9 normalised instructions, the
// extra slot unchanged.
// Draft, 0xfc4 bytes against the original's 0xfc0, the same code but for one more stack slot (sub esp, 0xcc), which
// moves most [esp+N], and one spot of scheduling in ApplyForce's arguments (the original stores the first argument's y
// before it loads [esp+48]). Written from Android's, with what this binary does differently: the task type is read into
// a local first and tested after the if (cl threads the test where there's no task, which weighs on every inline after it:
// MagnitudeSqr, the Min calls, the products and DotProduct are called as in the original only with it); the knocked-up
// arm's three cases of the forward vector's z, the sums built as pos + top * up (+ end * forward) and a separate local
// for the rise distance; nHitType set before the audio in each run-over arm and not set again where it's still
// RAMMEDBYCAR, so the arms share their tails as the original's do; rand() & 255; the direction turned with += 2 and
// -= 4; the side test's ABS and the forward test's fabs swapped; a double 1.0 for the play speed; vecTrainMove * dot; the
// bike's scale as an if. Putting nHitType = WEAPONTYPE_RAMMEDBYCAR back after the bounce's audio gives the original's
// frame, with that one extra store, so the extra slot is probably cl's symbol numbering (unconfirmed); moving fDist's
// declaration or using fVehicleFront for it left the slot.
// (nearmiss3: the parentheses search over the ApplyForce block changed nothing.)
// Also tried (nslot, 2026-11-12): every block-scope local declared at the top (all at once and one at a time),
// function-scope locals moved into the blocks that use them, class-type locals declared and then assigned, and named or
// inlined forms of the shake's frequency: no change. Moving fAnimPlaySpeed into the AffectsPed block gives the
// original's 0xc8 frame and 0xfc0 size, but loses the 1.0f the original stores up front (at [esp+0x70], next to
// vecDelta's setup), so it stays at function scope.
// (ch4, 2026-11-13) The extra slot is the pVehicle->GetPosition() pointer of the first forward-z arm ($T31043, alone at
// -116): the original keeps it at [esp+14h], its lowest slot, where this has fVehicleRear, fCarRightSize, fDamage and
// fImpactSpeed, and has fVehicleRear at [esp+28h]. So the low slots are assigned another way round (ours to the
// original's: 0x18 to 0x28, 0x1c to 0x18, 0x20 to 0x1c, 0x24 to 0x20, 0x28 to 0x24) and the extra slot follows from it.
// A scratch copy of the ApplyForce call gives this draft's order of the argument stores for the scalar in a local, the
// float first, the offset in a local and vecImpact at function scope.
void CPed::KillPedWithCar(CVehicle *pVehicle, float fImpulse, bool bAddAnims)
{
    int nActiveTaskType = CTaskTypes::TASK_NONE;
    if (GetPedIntelligence()->GetTaskActiveSimplest())
        nActiveTaskType = GetPedIntelligence()->GetTaskActiveSimplest()->GetTaskType();

    if (nActiveTaskType == CTaskTypes::TASK_SIMPLE_FALL || nActiveTaskType == CTaskTypes::TASK_SIMPLE_DIE)
    {
        if (m_pNOCollisionVehicle == NULL || pVehicle->GetStatus() == STATUS_PLAYER)
            m_pNOCollisionVehicle = pVehicle;
        return;
    }
    else if (nActiveTaskType == CTaskTypes::TASK_SIMPLE_DEAD)
        return;

    if (m_pEntityStandingOn && m_pEntityStandingOn->GetIsTypeVehicle())
    {
        if (((CVehicle *)m_pEntityStandingOn)->GetBaseVehicleType() == VEHICLE_TYPE_BOAT)
            return;
        if (IsPlayer())
            return;
    }
    else if (m_pMyVehicle && m_pMyVehicle == pVehicle &&
             (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BOAT || pVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE))
        return;

    CTaskComplexDestroyCarMelee *taskDestroyCar =
        (CTaskComplexDestroyCarMelee *)GetPedIntelligence()->FindTaskActiveByType(
            CTaskTypes::TASK_COMPLEX_DESTROY_CAR_MELEE);
    if (taskDestroyCar)
    {
        if (taskDestroyCar->GetVehicle() == pVehicle)
        {
            CVector moveSpeed = pVehicle->m_vecMoveSpeed;
            if (moveSpeed.MagnitudeSqr() < 0.0225f)
                return;
        }
    }

    CVector vecDelta = GetPosition() - pVehicle->GetPosition();
    AnimationId nAnim = ANIM_STD_NUM;
    float fAnimBlendSpeed = 8.0f;
    float fAnimPlaySpeed = 1.0f;
    bool bApplyForceToVehicle = false;

    if (fImpulse > 12.0f && !IsPlayer())
    {
        uint8 nUDLR = 0;
        uint8 nForceUD = CGeneral::GetRandomNumber() & 3;
        eWeaponType nHitType = WEAPONTYPE_RAMMEDBYCAR;

        if (pVehicle == FindPlayerVehicle(-1, false))
        {
            uint8 nFreq = MIN(250.0f, pVehicle->m_vecMoveSpeed.Magnitude() * 100.0f * 2000.0f / pVehicle->m_fMass +
                                          80.0f);
            uint16 nLength = 40000 / nFreq;
            CPad::GetPad(0)->StartShake(nLength, nFreq, 0);
        }

        SetIsStanding(false);

        CVector2D dir2d(-pVehicle->m_vecMoveSpeed.x, -pVehicle->m_vecMoveSpeed.y);
        int32 dirOffset = GetLocalDirection(dir2d);

        float fCarRightSize = pVehicle->GetColModel().GetBoundBox().m_vecMax.x;
        float fPedSidePos = DotProduct(vecDelta, pVehicle->GetMatrix().GetRight());
        float fPedRelativeHeight = DotProduct(vecDelta, pVehicle->GetMatrix().GetUp());

        if (pVehicle->GetVehicleType() == VEHICLE_TYPE_TRAIN)
        {
            nUDLR = 2;
            nHitType = WEAPONTYPE_RUNOVERBYCAR;
            m_vecMoveSpeed = pVehicle->m_vecMoveSpeed * 0.9f;
            m_vecMoveSpeed.z = 0.0f;
            if (dirOffset == 1 || dirOffset == 3)
                dirOffset = 2;
            if (CLocalisation::KnockDownPeds())
                pVehicle->m_VehicleAudioEntity.AddAudioEvent(AUDIO_EVENT_PED_CRUNCH, 0.0f);
        }
        else if (DotProduct(pVehicle->m_vecMoveSpeed, pVehicle->GetMatrix().GetForward()) < 0.0f)
        {
            if (CLocalisation::KnockDownPeds())
                pVehicle->m_VehicleAudioEntity.AddAudioEvent(AUDIO_EVENT_PED_CRUNCH, 0.0f);
        }
        else
        {
            if (ABS(fPedSidePos) > fCarRightSize * 0.99f)
            {
                if (fPedSidePos > 0.0f)
                    nUDLR = 4;
                else
                    nUDLR = 3;

                if (CMaths::Abs(DotProduct(vecDelta, pVehicle->GetMatrix().GetForward())) <
                    pVehicle->GetColModel().GetBoundBox().m_vecMax.y * 0.85f)
                {
                    nHitType = WEAPONTYPE_RUNOVERBYCAR;
                    m_vecMoveSpeed = pVehicle->m_vecMoveSpeed * 0.9f;
                    m_vecMoveSpeed.z = 0.0f;
                    if (dirOffset == 1 || dirOffset == 3)
                        dirOffset = 2;
                }

                if (CLocalisation::KnockDownPeds())
                    pVehicle->m_VehicleAudioEntity.AddAudioEvent(AUDIO_EVENT_PED_CRUNCH, 0.0f);
            }
            else if ((nForceUD == 0 || (fPedRelativeHeight > 0.1f && nForceUD > 1)) &&
                     !(pVehicle->pHandling->mFlags & 8))
            {
                nUDLR = 1;
                float fVehicleFront = pVehicle->GetColModel().GetBoundBox().m_vecMax.y;
                float fVehicleRear = pVehicle->GetColModel().GetBoundBox().m_vecMin.y;
                float fVehicleTop = pVehicle->GetColModel().GetBoundBox().m_vecMax.z;
                float fDist; // placeholder name: the original keeps it apart from fVehicleFront, as the
                             // middle arm copies one to the other

                if (pVehicle->GetMatrix().GetForward().z < -0.2f)
                {
                    fPedRelativeHeight = (pVehicle->GetPosition() + fVehicleTop * pVehicle->GetMatrix().GetUp() +
                                          fVehicleRear * pVehicle->GetMatrix().GetForward())
                                             .z;
                    fDist = fVehicleFront - fVehicleRear;
                }
                else if (pVehicle->GetMatrix().GetForward().z > 0.1f)
                {
                    fPedRelativeHeight = (pVehicle->GetPosition() + fVehicleTop * pVehicle->GetMatrix().GetUp() +
                                          fVehicleFront * pVehicle->GetMatrix().GetForward())
                                             .z;
                    fDist = fVehicleFront;
                    if (fPedRelativeHeight - GetPosition().z > 0.0f)
                    {
                        GetMatrix().tz += (fPedRelativeHeight - GetPosition().z) * 0.5f;
                        fPedRelativeHeight += (fPedRelativeHeight - GetPosition().z) * 0.25f;
                    }
                }
                else
                {
                    fPedRelativeHeight = (pVehicle->GetPosition() + fVehicleTop * pVehicle->GetMatrix().GetUp()).z;
                    fDist = pVehicle->GetColModel().GetBoundBox().m_vecMax.y;
                }

                float fRiseTime = fDist / pVehicle->m_vecMoveSpeed.Magnitude();
                float fReqRiseSpeed = (fPedRelativeHeight - GetPosition().z) / fRiseTime;
                fReqRiseSpeed *= (CGeneral::GetRandomNumber() & 255) * 0.002 + 1.5;
                vecDelta = pVehicle->GetMoveSpeed();
                vecDelta.Normalise();
                vecDelta = fReqRiseSpeed * 0.2f * vecDelta;
                vecDelta.z += fReqRiseSpeed;
                m_vecMoveSpeed = vecDelta;

                dirOffset += 2;
                if (dirOffset > 3)
                    dirOffset -= 4;

                if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
                {
                    CPhysical *pBonnet = ((CAutomobile *)pVehicle)->RemoveBonnetInPedCollision();
                    if (pBonnet)
                    {
                        if (CGeneral::GetRandomNumber() & 1)
                            pBonnet->SetMoveSpeed(GetMoveSpeed() + 0.1f * pVehicle->GetMatrix().GetRight() +
                                                  0.5f * pVehicle->GetMatrix().GetUp());
                        else
                            pBonnet->SetMoveSpeed(GetMoveSpeed() - 0.1f * pVehicle->GetMatrix().GetRight() +
                                                  0.5f * pVehicle->GetMatrix().GetUp());
                        pBonnet->ApplyTurnForce(10.0f * pVehicle->GetMatrix().GetUp(),
                                                pVehicle->GetMatrix().GetForward());
                    }
                }

                vecDelta = GetPosition() - pVehicle->GetPosition();
                if (CLocalisation::KnockDownPeds())
                    pVehicle->m_VehicleAudioEntity.AddAudioEvent(AUDIO_EVENT_PED_BOUNCE, 0.0f);
            }
            else
            {
                nUDLR = 2;
                nHitType = WEAPONTYPE_RUNOVERBYCAR;
                m_vecMoveSpeed = pVehicle->m_vecMoveSpeed * 0.9f;
                m_vecMoveSpeed.z = 0.0f;
                if (dirOffset == 1 || dirOffset == 3)
                    dirOffset = 2;
                if (CLocalisation::KnockDownPeds())
                    pVehicle->m_VehicleAudioEntity.AddAudioEvent(AUDIO_EVENT_PED_CRUNCH, 0.0f);
            }
        }

        if (pVehicle->pDriver)
        {
            if (GetPedType() == PEDTYPE_COP)
                CCrime::ReportCrime(CRIME_RUNOVER_COP, this, pVehicle->pDriver);
            else
                CCrime::ReportCrime(CRIME_RUNOVER_PED, this, pVehicle->pDriver);
        }

        CPedDamageResponseCalculator damageResponseCalculator(pVehicle, 1000.0f, nHitType, PED_SPHERE_CHEST, false);
        CEventDamage event(pVehicle, CTimer::GetTimeInMilliseconds(), nHitType, PED_SPHERE_CHEST, dirOffset, false,
                           m_nPedFlags.bInVehicle);

        uint8 nRand = CGeneral::GetRandomNumber() & 3;
        switch (dirOffset)
        {
        case 0:
            if (nUDLR == 3 && nRand > 1)
                nAnim = ANIM_STD_HIGHIMPACT_LEFT;
            else if (nUDLR == 4 && nRand > 1)
                nAnim = ANIM_STD_HIGHIMPACT_RIGHT;
            else
                nAnim = ANIM_STD_HIGHIMPACT_FRONT;
            break;
        case 1:
            nAnim = ANIM_STD_SPINFORWARD_LEFT;
            break;
        case 2:
            if (nUDLR == 3 && nRand > 1)
                nAnim = ANIM_STD_SPINFORWARD_LEFT;
            else if (nUDLR == 4 && nRand > 1)
                nAnim = ANIM_STD_SPINFORWARD_RIGHT;
            else
                nAnim = ANIM_STD_HIGHIMPACT_BACK;
            break;
        case 3:
            nAnim = ANIM_STD_SPINFORWARD_RIGHT;
            break;
        }

        if (event.AffectsPed(this))
        {
            if (nHitType == WEAPONTYPE_RAMMEDBYCAR)
                fAnimBlendSpeed = pVehicle->m_vecMoveSpeed.Magnitude() * 8.0f + 4.0f;
            else
            {
                fAnimBlendSpeed = pVehicle->m_vecMoveSpeed.Magnitude() * 12.0f + 4.0f;
                fAnimPlaySpeed = pVehicle->m_vecMoveSpeed.Magnitude() * 16.0f + 1.0;
            }

            damageResponseCalculator.ComputeDamageResponse(this, event.GetDamageResponseData(), true);
            event.SetAnimInfo(ANIM_STD_PED, nAnim, fAnimBlendSpeed, fAnimPlaySpeed);
            if (bAddAnims)
            {
                CAnimBlendAssociation *pAnim =
                    CAnimManager::BlendAnimation((RpClump *)m_pRwObject, ANIM_STD_PED, nAnim, fAnimBlendSpeed);
                pAnim->SetSpeed(fAnimPlaySpeed);
                event.SetAnimAdded();
            }
            GetPedIntelligence()->AddEvent(event, false);

            if (m_pNOCollisionVehicle == NULL)
                m_pNOCollisionVehicle = pVehicle;

            if (nUDLR == 1)
                m_nPedFlags.bKnockedUpIntoAir = true;
            else
                m_nPedFlags.bKnockedUpIntoAir = false;

            GetPedIntelligence()->GetCollisionScanner()->SetHitByCar();
        }
        else
            m_nPedFlags.bKnockedUpIntoAir = false;

        Say(CONTEXT_GLOBAL_PAIN_DEATH_HIGH, 0, 1.0f, false, false, false);
        bApplyForceToVehicle = true;
    }
    else if ((m_vecDamageNormal.z < -0.8f && fImpulse > 3.0f) || (fImpulse > 6.0f && (!IsPlayer() || fImpulse > 10.0f)))
    {
        SetIsStanding(false);

        CVector2D dir2d(-pVehicle->m_vecMoveSpeed.x, -pVehicle->m_vecMoveSpeed.y);
        int32 dirOffset = GetLocalDirection(dir2d);

        float fDamage = 30.0f;
        if (IsPlayer() && pVehicle->GetVehicleType() == VEHICLE_TYPE_TRAIN)
            fDamage = 150.0f;

        CPedDamageResponseCalculator damageResponseCalculator(pVehicle, fDamage, WEAPONTYPE_RAMMEDBYCAR,
                                                              PED_SPHERE_CHEST, false);
        CEventDamage event(pVehicle, CTimer::GetTimeInMilliseconds(), WEAPONTYPE_RAMMEDBYCAR, PED_SPHERE_CHEST,
                           dirOffset, false, m_nPedFlags.bInVehicle);
        nAnim = (AnimationId)(ANIM_STD_HIGHIMPACT_FRONT + dirOffset);

        if (event.AffectsPed(this))
        {
            damageResponseCalculator.ComputeDamageResponse(this, event.GetDamageResponseData(), true);
            event.SetAnimInfo(ANIM_STD_PED, nAnim, 8.0f, 1.0f);
            if (bAddAnims)
            {
                CAnimBlendAssociation *pAnim =
                    CAnimManager::BlendAnimation((RpClump *)m_pRwObject, ANIM_STD_PED, nAnim, 8.0f);
                pAnim->SetSpeed(1.0f);
                event.SetAnimAdded();
            }
            GetPedIntelligence()->AddEvent(event, false);

            if (!IsPlayer() || m_nFlags.bHasHitWall || pVehicle->GetVehicleType() == VEHICLE_TYPE_TRAIN ||
                m_vecDamageNormal.z < -0.8f)
                m_pNOCollisionVehicle = pVehicle;
            GetPedIntelligence()->GetCollisionScanner()->SetHitByCar();
        }

        m_nPedFlags.bKnockedUpIntoAir = false;

        if (pVehicle->GetVehicleType() == VEHICLE_TYPE_TRAIN)
        {
            if (m_nFlags.bHasHitWall)
                m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
            else
            {
                CVector vecTrainMove = pVehicle->GetMoveSpeed();
                vecTrainMove.Normalise();
                m_vecMoveSpeed -= vecTrainMove * DotProduct(vecTrainMove, m_vecMoveSpeed);
                m_vecMoveSpeed += pVehicle->m_vecMoveSpeed * 0.3f;
            }
        }
        else if (!m_nFlags.bHasHitWall)
            m_vecMoveSpeed = pVehicle->m_vecMoveSpeed * 0.75f;
        m_vecMoveSpeed.z = 0.0f;

        if (CLocalisation::KnockDownPeds())
            pVehicle->m_VehicleAudioEntity.AddAudioEvent(AUDIO_EVENT_PED_KNOCK_DOWN, 0.0f);

        Say(CONTEXT_GLOBAL_PAIN_LOW, 0, 1.0f, false, false, false);
        bApplyForceToVehicle = true;
    }

    static float fScaleMass = 1600.0f;
    static float fScaleOffset = 0.25f;
    static float fScaleImpact = -0.5f;
    static float fScaleImpactBikes = -0.75f;

    if (bApplyForceToVehicle)
    {
        vecDelta -= DotProduct(vecDelta, pVehicle->GetMatrix().GetUp()) * pVehicle->GetMatrix().GetUp();
        CVector vecImpact = vecDelta;
        vecImpact.Normalise();
        float fImpactSpeed = DotProduct(vecImpact, pVehicle->m_vecMoveSpeed);
        if (!m_nPedFlags.bKnockedUpIntoAir)
            vecImpact.z -= 0.2f;

        if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
            fImpactSpeed *= fScaleImpactBikes;
        else
            fImpactSpeed *= fScaleImpact;
        pVehicle->ApplyForce(vecImpact * (CMaths::Min(pVehicle->m_fMass, fScaleMass) * fImpactSpeed *
                                          CMaths::Min(1.0f, pVehicle->m_fMass / fScaleMass)),
                             vecDelta * fScaleOffset, true);
    }
}
