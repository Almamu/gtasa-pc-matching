#include "TaskCarAccessories.h"
#include "TaskCarUtils.h"
#include "TaskAnims.h"
#include "TaskBasic.h"
#include "TaskCar.h"
#include "TaskTypes.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Control/cheat.h"
#include "../Core/Crime.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Event/EventGroup.h"
#include "../Event/Events.h"
#include "../Maths/matrix.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/PedType.h"
#include "../Peds/pedplacement.h"
#include "../Renderer/HierarchyIds.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/DamageMgr.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/VehicleAnimGroupData.h"

const float CTaskSimpleCarAlign::ms_fMinHeightForJump = 4.4f;

CTaskSimpleCarAlign::CTaskSimpleCarAlign(CVehicle *pTargetVehicle, const CVector &vTargetDoorPos, const int iTargetDoor,
                                         CTaskUtilityLineUpPedWithCar *pUtility)
    : m_bIsFinished(false),
      m_pAnim(NULL),
      m_pTargetVehicle(pTargetVehicle),
      m_vTargetDoorPos(vTargetDoorPos),
      m_iTargetDoor(iTargetDoor),
      m_pUtility(pUtility)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarAlign::~CTaskSimpleCarAlign()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleCarAlign::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
            m_pAnim->SetBlendDelta(-1000.0f);
        return true;
    }
    return false;
}

bool CTaskSimpleCarAlign::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (!m_pTargetVehicle)
        return true;
    if (!m_pAnim)
    {
        FixHeading(pPed);
        StartAnim(pPed);
    }
    return false;
}

bool CTaskSimpleCarAlign::SetPedPosition(CPed *pPed)
{
    CVector realDoorPos = CCarEnterExit::GetPositionToOpenCarDoor(*m_pTargetVehicle, m_iTargetDoor);
    m_pUtility->ProcessPed(pPed, m_pTargetVehicle, m_pAnim);
    return true;
}

void CTaskSimpleCarAlign::FixHeading(CPed *pPed)
{
    if (m_pTargetVehicle && m_pTargetVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
    {
        bool bIsLeftDoor = false;
        if (m_iTargetDoor == CAR_DOOR_LF || m_iTargetDoor == CAR_DOOR_LR)
            bIsLeftDoor = true;
        CVector vCar = m_pTargetVehicle->GetMatrix().GetRight();
        if (bIsLeftDoor)
            vCar *= -1.0f;
        const float fDot = DotProduct(vCar, pPed->GetForward());
        if (fDot > 0.0f && fDot < 0.1f)
        {
            // PC calls GetForward for vPed and drops the result, then calls it again for alpha (Android dots vPed)
            CVector vPed = pPed->GetForward();
            const float alpha = DotProduct(vCar, pPed->GetForward());
            CVector APrime = vCar;
            APrime *= alpha;
            CVector B;
            B.FromSubtract(pPed->GetForward(), APrime);
            CVector vForward;
            vForward.FromSubtract(B, APrime);
            float fDesiredHeading = CGeneral::GetRadianAngleBetweenPoints(vForward.x, vForward.y, 0.0f, 0.0f);
            fDesiredHeading = CGeneral::LimitRadianAngle(fDesiredHeading);
            pPed->SetDesiredHeading(fDesiredHeading);
            pPed->SetCurrentHeading(fDesiredHeading);
        }
    }
}

void CTaskSimpleCarAlign::StartAnim(const CPed *pPed)
{
    const CVector vecDoorPos = CCarEnterExit::GetPositionToOpenCarDoor(*m_pTargetVehicle, m_iTargetDoor);
    float fHeight = vecDoorPos.z - pPed->GetPosition().z;
    // Android's MAX(fHeight, 0.0f) tests fHeight > 0, where PC tests fHeight < 0
    if (fHeight < 0.0f)
        fHeight = 0.0f;
    int animID;
    if (m_iTargetDoor == CAR_DOOR_LF || m_iTargetDoor == CAR_DOOR_LR)
    {
        if (fHeight > ms_fMinHeightForJump)
            animID = ANIM_VEH_ALIGNHI_LHS;
        else
            animID = ANIM_VEH_ALIGN_LHS;
    }
    else
    {
        if (fHeight > ms_fMinHeightForJump)
            animID = ANIM_VEH_ALIGNHI_RHS;
        else
            animID = ANIM_VEH_ALIGN_RHS;
    }
    const int animGroup = CVehicleAnimGroupData::GetAnimGroup(m_pTargetVehicle->pHandling->AnimGroup, animID);
    m_pAnim =
        CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)animGroup, (AnimationId)animID, 4.0f);
    m_pAnim->SetFinishCallback(FinishAnimCarAlignCB, this);
}

void CTaskSimpleCarAlign::FinishAnimCarAlignCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleCarAlign *pTask = (CTaskSimpleCarAlign *)pData;
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

CTaskSimpleCarOpenDoorFromOutside::CTaskSimpleCarOpenDoorFromOutside(CVehicle *pTargetVehicle, const int iTargetDoor,
                                                                     CTaskUtilityLineUpPedWithCar *pUtility,
                                                                     const bool bQuitAfterOpeningDoor)
    : m_bIsFinished(false),
      m_pAnim(NULL),
      m_pTargetVehicle(pTargetVehicle),
      m_iTargetDoor(iTargetDoor),
      m_pUtility(pUtility),
      m_bQuitAfterOpeningDoor(bQuitAfterOpeningDoor),
      m_bHasSetCanPlayerExitCarFlag(false),
      m_fDoorStartRatio(0.0f)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarOpenDoorFromOutside::~CTaskSimpleCarOpenDoorFromOutside()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
    if (m_bHasSetCanPlayerExitCarFlag)
    {
        m_bHasSetCanPlayerExitCarFlag = false;
        FindPlayerPed(-1)->m_nPedFlags.bCanExitCar = true;
    }
}

bool CTaskSimpleCarOpenDoorFromOutside::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
            m_pAnim->SetBlendDelta(-1000.0f);
        if (m_pTargetVehicle)
        {
            int animGroup;
            int animID;
            ComputeAnimID(animGroup, animID);
            m_pTargetVehicle->ProcessOpenDoor(pPed, m_iTargetDoor, animGroup, animID, 1.0f);
        }
        if (m_bHasSetCanPlayerExitCarFlag)
        {
            m_bHasSetCanPlayerExitCarFlag = false;
            FindPlayerPed(-1)->m_nPedFlags.bCanExitCar = true;
        }
        return true;
    }
    return false;
}

bool CTaskSimpleCarOpenDoorFromOutside::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (!m_pTargetVehicle)
        return true;
    if (!CVehicleAnimGroupData::DoOpenDoorBeforeGettingIn(m_pTargetVehicle->pHandling->AnimGroup))
    {
        int animGroupId, animId;
        ComputeAnimID(animGroupId, animId);
        m_pTargetVehicle->ProcessOpenDoor(pPed, m_iTargetDoor, animGroupId, animId, 1.0f);
        return true;
    }
    if (!m_pAnim)
    {
        m_fDoorStartRatio = m_pTargetVehicle->GetDooorAngleOpenRatio((uint32)m_iTargetDoor);
        StartAnim(pPed);
        // PC tests pPed, where Android doesn't
        if (m_pTargetVehicle && m_pTargetVehicle->pDriver && m_pTargetVehicle->pDriver->IsPlayer() &&
            m_bQuitAfterOpeningDoor && pPed && pPed->GetPedType() == PEDTYPE_COP)
        {
            m_pTargetVehicle->pDriver->m_nPedFlags.bCanExitCar = false;
            m_bHasSetCanPlayerExitCarFlag = true;
        }
    }
    float fTimeToBeginOpenDoor;
    float fTimeToEndOpenDoor;
    CVehicleAnimGroupData::ComputeProcessDoorTimes(m_pTargetVehicle->pHandling->AnimGroup, 0, fTimeToBeginOpenDoor,
                                                   fTimeToEndOpenDoor);
    const float fCurrTime = m_pAnim->GetCurrentTime();
    if (fCurrTime < fTimeToBeginOpenDoor && m_pTargetVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
    {
        eDoors DoorId;
        switch (m_iTargetDoor)
        {
        case CAR_DOOR_LF:
            DoorId = FRONT_LEFT_DOOR;
            break;
        case CAR_DOOR_LR:
            DoorId = REAR_LEFT_DOOR;
            break;
        case CAR_DOOR_RF:
            DoorId = FRONT_RIGHT_DOOR;
            break;
        case CAR_DOOR_RR:
            DoorId = REAR_RIGHT_DOOR;
            break;
        }
        const float fRatio = (1.0f - fCurrTime / fTimeToBeginOpenDoor) * m_fDoorStartRatio;
        m_pTargetVehicle->OpenDoor(pPed, m_iTargetDoor, DoorId, fRatio, false);
    }
    else
    {
        const int animGroup =
            CVehicleAnimGroupData::GetAnimGroup(m_pTargetVehicle->pHandling->AnimGroup, m_pAnim->GetAnimId());
        m_pTargetVehicle->ProcessOpenDoor(pPed, m_iTargetDoor, animGroup, m_pAnim->GetAnimId(),
                                          m_pAnim->GetCurrentTime());
    }
    return false;
}

bool CTaskSimpleCarOpenDoorFromOutside::SetPedPosition(CPed *pPed)
{
    m_pUtility->ProcessPed(pPed, m_pTargetVehicle, m_pAnim);
    return true;
}

void CTaskSimpleCarOpenDoorFromOutside::ComputeAnimID(int &animGroup, int &animID) const
{
    switch (m_iTargetDoor)
    {
    case CAR_DOOR_LF:
        animID = ANIM_VEH_OPEN_OUTSIDE_FRONT_LHS;
        break;
    case CAR_DOOR_LR:
        animID = ANIM_VEH_OPEN_OUTSIDE_REAR_LHS;
        break;
    case CAR_DOOR_RF:
        animID = ANIM_VEH_OPEN_OUTSIDE_FRONT_RHS;
        break;
    case CAR_DOOR_RR:
        animID = ANIM_VEH_OPEN_OUTSIDE_REAR_RHS;
        break;
    }
    animGroup = CVehicleAnimGroupData::GetAnimGroup(m_pTargetVehicle->pHandling->AnimGroup, animID);
}

void CTaskSimpleCarOpenDoorFromOutside::StartAnim(const CPed *pPed)
{
    int animGroup;
    int animID;
    ComputeAnimID(animGroup, animID);
    m_pAnim =
        CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)animGroup, (AnimationId)animID, 4.0f);
    m_pAnim->SetFinishCallback(FinishAnimCarOpenDoorFromOutsideCB, this);
}

void CTaskSimpleCarOpenDoorFromOutside::FinishAnimCarOpenDoorFromOutsideCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleCarOpenDoorFromOutside *pTask = (CTaskSimpleCarOpenDoorFromOutside *)pData;
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
    int animGroup;
    int animID;
    pTask->ComputeAnimID(animGroup, animID);
    pTask->m_pTargetVehicle->ProcessOpenDoor(NULL, pTask->m_iTargetDoor, animGroup, animID, 1.0f);
}

CTaskSimpleCarOpenLockedDoorFromOutside::CTaskSimpleCarOpenLockedDoorFromOutside(CVehicle *pTargetVehicle,
                                                                                 const int iTargetDoor,
                                                                                 CTaskUtilityLineUpPedWithCar *pUtility)
    : m_bIsFinished(false),
      m_pAnim(NULL),
      m_pTargetVehicle(pTargetVehicle),
      m_iTargetDoor(iTargetDoor),
      m_pUtility(pUtility)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarOpenLockedDoorFromOutside::~CTaskSimpleCarOpenLockedDoorFromOutside()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleCarOpenLockedDoorFromOutside::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
            m_pAnim->SetBlendDelta(-1000.0f);
        return true;
    }
    return false;
}

bool CTaskSimpleCarOpenLockedDoorFromOutside::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (!m_pTargetVehicle)
        return true;
    if (!m_pAnim)
        StartAnim(pPed);
    return false;
}

bool CTaskSimpleCarOpenLockedDoorFromOutside::SetPedPosition(CPed *pPed)
{
    m_pUtility->ProcessPed(pPed, m_pTargetVehicle, m_pAnim);
    return true;
}

void CTaskSimpleCarOpenLockedDoorFromOutside::StartAnim(const CPed *pPed)
{
    int animID;
    if (m_iTargetDoor == CAR_DOOR_LF || m_iTargetDoor == CAR_DOOR_LR)
        animID = ANIM_VEH_OPEN_OUTSIDE_LOCKED_LHS;
    else
        animID = ANIM_VEH_OPEN_OUTSIDE_LOCKED_RHS;
    int animGroup = CVehicleAnimGroupData::GetAnimGroup(m_pTargetVehicle->pHandling->AnimGroup, animID);
    m_pAnim =
        CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)animGroup, (AnimationId)animID, 4.0f);
    m_pAnim->SetFinishCallback(FinishAnimCarOpenLockedDoorFromOutsideCB, this);
}

void CTaskSimpleCarOpenLockedDoorFromOutside::FinishAnimCarOpenLockedDoorFromOutsideCB(CAnimBlendAssociation *pAnim,
                                                                                       void *pData)
{
    CTaskSimpleCarOpenLockedDoorFromOutside *pTask = (CTaskSimpleCarOpenLockedDoorFromOutside *)pData;
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

CTaskSimplePickUpBike::CTaskSimplePickUpBike(CVehicle *pTargetVehicle, const int iTargetDoor,
                                             CTaskUtilityLineUpPedWithCar *pUtility)
    : m_bIsFinished(false),
      m_pAnim(NULL),
      m_pTargetVehicle(pTargetVehicle),
      m_iTargetDoor(iTargetDoor),
      m_pUtility(pUtility)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimplePickUpBike::~CTaskSimplePickUpBike()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimplePickUpBike::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
            m_pAnim->SetBlendDelta(-1000.0f);
        ((CBike *)m_pTargetVehicle)->m_nBikeFlags.bGettingPickedUp = false;
        return true;
    }
    return false;
}

bool CTaskSimplePickUpBike::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (!m_pTargetVehicle)
        return true;
    if (!m_pAnim)
        StartAnim(pPed);
    if (!((CBike *)m_pTargetVehicle)->m_nBikeFlags.bGettingPickedUp && m_pAnim)
    {
        if ((m_pAnim->GetAnimId() == ANIM_VEH_ALIGN_LHS || m_pAnim->GetAnimId() == ANIM_VEH_ALIGN_RHS) &&
            m_pAnim->GetCurrentTime() > 0.4667f)
            ((CBike *)m_pTargetVehicle)->m_nBikeFlags.bGettingPickedUp = true;
        else if ((m_pAnim->GetAnimId() == ANIM_VEH_ALIGNHI_LHS || m_pAnim->GetAnimId() == ANIM_VEH_ALIGNHI_RHS) &&
                 m_pAnim->GetCurrentTime() > 0.4667f)
            ((CBike *)m_pTargetVehicle)->m_nBikeFlags.bGettingPickedUp = true;
    }
    return false;
}

bool CTaskSimplePickUpBike::SetPedPosition(CPed *pPed)
{
    m_pUtility->ProcessPed(pPed, m_pTargetVehicle, m_pAnim);
    return true;
}

void CTaskSimplePickUpBike::StartAnim(const CPed *pPed)
{
    int animID;
    if (m_iTargetDoor == CAR_DOOR_LF || m_iTargetDoor == CAR_DOOR_LR)
    {
        if (m_pTargetVehicle->GetMatrix().GetRight().z > 0.0f)
            animID = ANIM_VEH_ALIGN_LHS;
        else
            animID = ANIM_VEH_ALIGNHI_LHS;
    }
    else
    {
        if (m_pTargetVehicle->GetMatrix().GetRight().z < 0.0f)
            animID = ANIM_VEH_ALIGN_RHS;
        else
            animID = ANIM_VEH_ALIGNHI_RHS;
    }
    int animGroup = CVehicleAnimGroupData::GetAnimGroup(m_pTargetVehicle->pHandling->AnimGroup, animID);
    m_pAnim =
        CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)animGroup, (AnimationId)animID, 8.0f);
    m_pAnim->SetFinishCallback(FinishAnimPickUpBikeCB, this);
}

void CTaskSimplePickUpBike::FinishAnimPickUpBikeCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimplePickUpBike *pTask = (CTaskSimplePickUpBike *)pData;
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

CTaskSimpleCarCloseDoorFromInside::CTaskSimpleCarCloseDoorFromInside(CVehicle *pTargetVehicle, const int iTargetDoor,
                                                                     CTaskUtilityLineUpPedWithCar *pUtility)
    : m_bIsFinished(false),
      m_pAnim(NULL),
      m_pTargetVehicle(pTargetVehicle),
      m_iTargetDoor(iTargetDoor),
      m_pUtility(pUtility)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarCloseDoorFromInside::~CTaskSimpleCarCloseDoorFromInside()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleCarCloseDoorFromInside::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
            m_pAnim->SetBlendDelta(-1000.0f);
        if (m_pTargetVehicle)
        {
            int animGroup;
            int animID;
            ComputeAnimID(animGroup, animID);
            m_pTargetVehicle->ProcessOpenDoor(pPed, m_iTargetDoor, animGroup, animID, 1.0f);
        }
    }
    return false;
}

bool CTaskSimpleCarCloseDoorFromInside::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (!m_pTargetVehicle)
        return true;
    if (!CVehicleAnimGroupData::DoCloseDoorAfterGettingIn(m_pTargetVehicle->pHandling->AnimGroup))
    {
        int animGroupId, animId;
        ComputeAnimID(animGroupId, animId);
        m_pTargetVehicle->ProcessOpenDoor(pPed, m_iTargetDoor, animGroupId, animId, 1.0f);
        return true;
    }
    if (!m_pAnim)
    {
        if (pPed->GetPedState() == PED_ARRESTED)
            return true;
        StartAnim(pPed);
    }
    const int animGroupId =
        CVehicleAnimGroupData::GetAnimGroup(m_pTargetVehicle->pHandling->AnimGroup, m_pAnim->GetAnimId());
    m_pTargetVehicle->ProcessOpenDoor(pPed, m_iTargetDoor, animGroupId, m_pAnim->GetAnimId(),
                                      m_pAnim->GetCurrentTime());
    return false;
}

bool CTaskSimpleCarCloseDoorFromInside::SetPedPosition(CPed *pPed)
{
    m_pUtility->ProcessPed(pPed, m_pTargetVehicle, m_pAnim);
    return true;
}

void CTaskSimpleCarCloseDoorFromInside::ComputeAnimID(int &animGroupId, int &animId) const
{
    switch (m_iTargetDoor)
    {
    case CAR_DOOR_LF:
        animId = ANIM_VEH_CLOSE_INSIDE_FRONT_LHS;
        break;
    case CAR_DOOR_LR:
        animId = ANIM_VEH_CLOSE_INSIDE_REAR_LHS;
        break;
    case CAR_DOOR_RF:
        animId = ANIM_VEH_CLOSE_INSIDE_FRONT_RHS;
        break;
    case CAR_DOOR_RR:
        animId = ANIM_VEH_CLOSE_INSIDE_REAR_RHS;
        break;
    }
    animGroupId = CVehicleAnimGroupData::GetAnimGroup(m_pTargetVehicle->pHandling->AnimGroup, animId);
}

void CTaskSimpleCarCloseDoorFromInside::StartAnim(const CPed *pPed)
{
    int animGroupID;
    int animID;
    ComputeAnimID(animGroupID, animID);
    m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)animGroupID, (AnimationId)animID,
                                           1000.0f);
    m_pAnim->SetFinishCallback(FinishAnimCarCloseDoorFromInsideCB, this);
}

void CTaskSimpleCarCloseDoorFromInside::FinishAnimCarCloseDoorFromInsideCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleCarCloseDoorFromInside *pTask = (CTaskSimpleCarCloseDoorFromInside *)pData;
    pTask->m_bIsFinished = true;
    if (pTask->m_pTargetVehicle)
    {
        int animGroup;
        int animID;
        pTask->ComputeAnimID(animGroup, animID);
        pTask->m_pTargetVehicle->ProcessOpenDoor(NULL, pTask->m_iTargetDoor, animGroup, animID, 1.0f);
    }
    if (pTask->m_pAnim)
        pTask->m_pAnim->SetBlendDelta(-1000.0f);
    pTask->m_pAnim = NULL;
}

CTaskSimpleCarCloseDoorFromOutside::CTaskSimpleCarCloseDoorFromOutside(CVehicle *pTargetVehicle, const int iTargetDoor,
                                                                       CTaskUtilityLineUpPedWithCar *pUtility)
    : m_bIsFinished(false),
      m_pAnim(NULL),
      m_pTargetVehicle(pTargetVehicle),
      m_iTargetDoor(iTargetDoor),
      m_pUtility(pUtility)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarCloseDoorFromOutside::~CTaskSimpleCarCloseDoorFromOutside()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleCarCloseDoorFromOutside::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
            m_pAnim->SetBlendDelta(-1000.0f);
        if (m_pTargetVehicle)
        {
            int animGroup;
            int animID;
            ComputeAnimID(animGroup, animID);
            m_pTargetVehicle->ProcessOpenDoor(pPed, m_iTargetDoor, animGroup, animID, 1.0f);
        }
        return true;
    }
    return false;
}

bool CTaskSimpleCarCloseDoorFromOutside::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (!m_pTargetVehicle)
        return true;
    if (!CVehicleAnimGroupData::DoCloseDoorAfterGettingOut(m_pTargetVehicle->pHandling->AnimGroup))
        return true;
    if (!m_pAnim)
    {
        StartAnim(pPed);
        if (!m_pAnim)
            return true;
    }
    int animGroupId, animId;
    ComputeAnimID(animGroupId, animId);
    m_pTargetVehicle->ProcessOpenDoor(pPed, m_iTargetDoor, animGroupId, animId, m_pAnim->GetCurrentTime());
    return false;
}

bool CTaskSimpleCarCloseDoorFromOutside::SetPedPosition(CPed *pPed)
{
    m_pUtility->ProcessPed(pPed, m_pTargetVehicle, m_pAnim);
    return true;
}

void CTaskSimpleCarCloseDoorFromOutside::StartAnim(const CPed *pPed)
{
    CVector vecRoadHeight = pPed->GetPosition();
    CPedPlacement::FindZCoorForPed(&vecRoadHeight);
    if (vecRoadHeight.z < pPed->GetPosition().z - 1.0f)
    {
        m_bIsFinished = true;
        return;
    }
    m_pTargetVehicle->m_nNoOfStaticFrames = 0;
    m_pTargetVehicle->m_vecMoveSpeed += CVector(0.001f, 0.001f, 0.001f);
    m_pTargetVehicle->m_vecTurnSpeed += CVector(0.001f, 0.001f, 0.001f);
    if (pPed->IsPlayer())
    {
        CPad *pPad;
        switch (pPed->GetPedType())
        {
        case PEDTYPE_PLAYER1:
            pPad = CPad::GetPad(0);
            break;
        case PEDTYPE_PLAYER2:
            pPad = CPad::GetPad(1);
            break;
        }
        // no default: Android sets pPad to NULL, and PC reads an unset stack slot
        // declared here, not at the top as in Android: PC clears it after picking the pad, and tests >= 225, not > 224
        bool bEngineOnFire = false;
        if (m_pTargetVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
        {
            if (((CAutomobile *)m_pTargetVehicle)->Damage.GetEngineStatus() >= 225)
                bEngineOnFire = true;
        }
        if ((!pPad->IsDisabled() && m_pTargetVehicle->m_eDoorLockState != CARLOCK_FORCE_SHUT_DOORS &&
             (pPad->GetTarget() || pPad->GetLeftStickX() || pPad->GetLeftStickY() || pPad->GetDPadUp() ||
              pPad->GetDPadDown() || pPad->GetDPadLeft() || pPad->GetDPadRight())) ||
            m_pTargetVehicle->m_pFire || bEngineOnFire)
        {
            if (m_pTargetVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
            {
                if (((CAutomobile *)m_pTargetVehicle)->Damage.GetDoorStatus(m_iTargetDoor) == DT_DOOR_INTACT ||
                    ((CAutomobile *)m_pTargetVehicle)->Damage.GetDoorStatus(m_iTargetDoor) == DT_DOOR_BASHED)
                {
                    // the door now swings free (DT_DOOR_SWINGING_FREE or DT_DOOR_BASHED_AND_SWINGING_FREE)
                    uint32 nStatus = ((CAutomobile *)m_pTargetVehicle)->Damage.GetDoorStatus(m_iTargetDoor) + 1;
                    ((CAutomobile *)m_pTargetVehicle)->Damage.SetDoorStatus(m_iTargetDoor, nStatus);
                }
            }
            m_bIsFinished = true;
            return;
        }
    }
    int animGroupId, animId;
    ComputeAnimID(animGroupId, animId);
    m_pAnim = CAnimManager::AddAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)animGroupId, (AnimationId)animId);
    m_pAnim->SetFinishCallback(FinishAnimCarCloseDoorFromOutsideCB, this);
}

void CTaskSimpleCarCloseDoorFromOutside::ComputeAnimID(int &animGroupId, int &animId)
{
    switch (m_iTargetDoor)
    {
    case CAR_DOOR_LF:
        animId = ANIM_VEH_CLOSE_OUTSIDE_FRONT_LHS;
        break;
    case CAR_DOOR_LR:
        animId = ANIM_VEH_CLOSE_OUTSIDE_REAR_LHS;
        break;
    case CAR_DOOR_RF:
        animId = ANIM_VEH_CLOSE_OUTSIDE_FRONT_RHS;
        break;
    case CAR_DOOR_RR:
        animId = ANIM_VEH_CLOSE_OUTSIDE_REAR_RHS;
        break;
    }
    animGroupId = CVehicleAnimGroupData::GetAnimGroup(m_pTargetVehicle->pHandling->AnimGroup, animId);
}

void CTaskSimpleCarCloseDoorFromOutside::FinishAnimCarCloseDoorFromOutsideCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleCarCloseDoorFromOutside *pTask = (CTaskSimpleCarCloseDoorFromOutside *)pData;
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

CTaskSimpleCarGetIn::CTaskSimpleCarGetIn(CVehicle *pTargetVehicle, const int iTargetDoor,
                                         CTaskUtilityLineUpPedWithCar *pUtility)
    : m_bIsFinished(false),
      m_pAnim(NULL),
      m_pTargetVehicle(pTargetVehicle),
      m_iTargetDoor(iTargetDoor),
      m_pUtility(pUtility)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarGetIn::~CTaskSimpleCarGetIn()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleCarGetIn::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
            m_pAnim->SetBlendDelta(-1000.0f);
        return true;
    }
    return false;
}

// Defined here in the original (DWARF lines 1948-1949), which sets their place in .data's $d order.
float BMX_PUSHOFF_FORCE_MULT = 0.01f;
float BMX_PUSHOFF_START_FRAME = 10.0f;

bool CTaskSimpleCarGetIn::ProcessPed(CPed *pPed)
{
    if (!m_pTargetVehicle)
        return true;
    if (m_bIsFinished)
    {
        pPed->RemoveWeaponWhenEnteringVehicle(0);
        if (CCheat::IsCheatActive(CCheat::VEHICLEOFDEATH_CHEAT) && pPed->IsPlayer() && m_pTargetVehicle)
        {
            m_pTargetVehicle->m_nPhysicalFlags.bIgnoresExplosions = true;
            m_pTargetVehicle->m_nPhysicalFlags.bNotDamagedByBullets = true;
            m_pTargetVehicle->m_nVehicleFlags.bCanBeDamaged = false;
        }
        return true;
    }
    if (!m_pAnim)
        StartAnim(pPed);
    if (m_pTargetVehicle->GetVehicleType() == VEHICLE_TYPE_BMX && m_pAnim && m_pAnim->IsFlagSet(ASSOC_RUNNING) &&
        (m_pAnim->GetAnimId() == ANIM_VEH_GETIN_FRONT_LHS || m_pAnim->GetAnimId() == ANIM_VEH_GETIN_FRONT_RHS ||
         m_pAnim->GetAnimId() == ANIM_VEH_GETIN_REAR_LHS || m_pAnim->GetAnimId() == ANIM_VEH_GETIN_REAR_RHS) &&
        m_pAnim->GetCurrentTime() > BMX_PUSHOFF_START_FRAME / 30.0f)
    {
        float fPushForce = BMX_PUSHOFF_FORCE_MULT * m_pTargetVehicle->m_fMass * CTimer::GetTimeStep();
        m_pTargetVehicle->ApplyMoveForce(fPushForce * m_pTargetVehicle->GetMatrix().GetForward());
    }
    return false;
}

bool CTaskSimpleCarGetIn::SetPedPosition(CPed *pPed)
{
    m_pUtility->ProcessPed(pPed, m_pTargetVehicle, m_pAnim);
    return true;
}

void CTaskSimpleCarGetIn::StartAnim(const CPed *pPed)
{
    // Android starts from ANIM_VEH_GETIN_FRONT_LHS; PC has a case for the left front door instead and no default, so
    // the default path reads an unset stack slot (the case blocks are in this order)
    int animID;
    switch (m_iTargetDoor)
    {
    case CAR_DOOR_LF:
        animID = ANIM_VEH_GETIN_FRONT_LHS;
        break;
    case CAR_DOOR_LR:
        animID = ANIM_VEH_GETIN_REAR_LHS;
        break;
    case CAR_DOOR_RF:
        animID = ANIM_VEH_GETIN_FRONT_RHS;
        break;
    case CAR_DOOR_RR:
        animID = ANIM_VEH_GETIN_REAR_RHS;
        break;
    case CAR_WINDSCREEN:
        animID = ANIM_VEH_GETIN_WINDOW;
        break;
    }
    int animGroup = CVehicleAnimGroupData::GetAnimGroup(m_pTargetVehicle->pHandling->AnimGroup, animID);
    if (animGroup == ANIM_VEH_CONVERTIBLE && m_iTargetDoor == CAR_DOOR_LF &&
        (m_pTargetVehicle->IsDoorMissing((uint32)m_iTargetDoor) ||
         !m_pTargetVehicle->IsDoorClosed((uint32)m_iTargetDoor)))
        animGroup = ANIM_VEH_STD;
    m_pAnim =
        CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)animGroup, (AnimationId)animID, 4.0f);
    m_pAnim->SetFinishCallback(FinishAnimCarGetInCB, this);
}

float CTaskSimpleCarGetIn::GetPositionInAnim()
{
    if (m_bIsFinished)
        return 1.0f;
    if (m_pAnim)
        return m_pAnim->GetCurrentTime() / m_pAnim->GetTotalTime();
    return 0.0f;
}

void CTaskSimpleCarGetIn::FinishAnimCarGetInCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleCarGetIn *pTask = (CTaskSimpleCarGetIn *)pData;
    pTask->m_bIsFinished = true;
    if (pTask->m_pAnim)
        pTask->m_pAnim->SetBlendDelta(-1000.0f);
    pTask->m_pAnim = NULL;
}

CTaskSimpleCarShuffle::CTaskSimpleCarShuffle(CVehicle *pTargetVehicle, const int iTargetDoor,
                                             CTaskUtilityLineUpPedWithCar *pUtility)
    : m_bIsFinished(false),
      m_pAnim(NULL),
      m_pTargetVehicle(pTargetVehicle),
      m_iTargetDoor(iTargetDoor),
      m_pUtility(pUtility)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarShuffle::~CTaskSimpleCarShuffle()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleCarShuffle::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
            m_pAnim->SetBlendDelta(-1000.0f);
        return true;
    }
    return false;
}

bool CTaskSimpleCarShuffle::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (!m_pTargetVehicle)
        return true;
    if (!m_pAnim)
        StartAnim(pPed);
    return false;
}

bool CTaskSimpleCarShuffle::SetPedPosition(CPed *pPed)
{
    if (pPed->m_nPedFlags.bInVehicle)
    {
        if (m_pAnim && m_pAnim->GetBlendAmount() > 0.9f)
            m_pUtility->ProcessPed(pPed, m_pTargetVehicle, m_pAnim);
        else
            pPed->SetPedPositionInCar();
    }
    else
        m_pUtility->ProcessPed(pPed, m_pTargetVehicle, m_pAnim);
    return true;
}

void CTaskSimpleCarShuffle::StartAnim(const CPed *pPed)
{
    const int animId = ANIM_VEH_SHUFFLE_RHS;
    const int animGroupId = CVehicleAnimGroupData::GetAnimGroup(m_pTargetVehicle->pHandling->AnimGroup, animId);
    m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)animGroupId, (AnimationId)animId,
                                           1000.0f);
    m_pAnim->SetFinishCallback(FinishAnimCarShuffleCB, this);
}

void CTaskSimpleCarShuffle::FinishAnimCarShuffleCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleCarShuffle *pTask = (CTaskSimpleCarShuffle *)pData;
    if (pTask->m_pAnim)
        pTask->m_pAnim->SetBlendDelta(-1000.0f);
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

CTaskSimpleCarWaitToSlowDown::CTaskSimpleCarWaitToSlowDown(CVehicle *pTargetVehicle, const int iSlowType)
    : m_pTargetVehicle(pTargetVehicle),
      m_iSlowType(iSlowType)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarWaitToSlowDown::~CTaskSimpleCarWaitToSlowDown()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
}

bool CTaskSimpleCarWaitToSlowDown::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
        return true;
    if (iPriority == ABORT_PRIORITY_URGENT && pEvent && pEvent->GetEventType() == CEventTypes::EVENT_DAMAGE &&
        ((CEventDamage *)pEvent)->HasKilledPed() && ((CEventDamage *)pEvent)->m_bWitnessedFirstHand)
        return true;
    m_iSlowType = DONT_WAIT;
    return false;
}

bool CTaskSimpleCarWaitToSlowDown::SetPedPosition(CPed *pPed)
{
    if (m_pTargetVehicle)
        pPed->SetPedPositionInCar();
    return true;
}

bool CTaskSimpleCarWaitToSlowDown::ProcessPed(CPed *pPed)
{
    if (!m_pTargetVehicle)
        return true;
    if (m_iSlowType == DONT_WAIT)
        return true;
    // pPed first: PC compares `cmp edi, [eax + 0x460]`
    if (m_pTargetVehicle->pDriver && !m_pTargetVehicle->pDriver->IsPlayer() && pPed == m_pTargetVehicle->pDriver)
    {
        m_pTargetVehicle->AutoPilot.CruiseSpeed = 0;
        m_pTargetVehicle->AutoPilot.Mission = 0;
    }
    bool bReturnValue = false;
    switch (m_iSlowType)
    {
    case SLOW_ENOUGH_TO_STEP_OR_JUMP:
        bReturnValue = m_pTargetVehicle->CanPedStepOutCar(false) || m_pTargetVehicle->CanPedJumpOutCar(pPed);
        break;
    case SLOW_ENOUGH_TO_STEP:
        bReturnValue = m_pTargetVehicle->CanPedStepOutCar(false);
        break;
    }
    return bReturnValue;
}

CTaskSimpleCarWaitForDoorNotToBeInUse::CTaskSimpleCarWaitForDoorNotToBeInUse(CVehicle *pTargetVehicle,
                                                                             const int iTargetDoor,
                                                                             const int iTargetDoorOpposite)
    : m_pTargetVehicle(pTargetVehicle),
      m_iTargetDoor(iTargetDoor),
      m_iTargetDoorOpposite(iTargetDoorOpposite)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarWaitForDoorNotToBeInUse::~CTaskSimpleCarWaitForDoorNotToBeInUse()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
}

bool CTaskSimpleCarWaitForDoorNotToBeInUse::IsValidTargetDoor(const int iTargetDoor)
{
    // PC compares LR, RR, LF, RF, where Android has RF, RR, LF, LR
    return iTargetDoor == CAR_DOOR_LR || iTargetDoor == CAR_DOOR_RR || iTargetDoor == CAR_DOOR_LF ||
           iTargetDoor == CAR_DOOR_RF || iTargetDoor == CAR_WINDSCREEN;
}

bool CTaskSimpleCarWaitForDoorNotToBeInUse::ProcessPed(CPed *pPed)
{
    if (!m_pTargetVehicle)
        return true;
    // Android's `return !IsCarDoorInUse(...)` gives `sbb eax, eax; inc eax`, where PC has `sbb al, al; inc al`
    return CCarEnterExit::IsCarDoorInUse(*m_pTargetVehicle, m_iTargetDoor, m_iTargetDoorOpposite) ? false : true;
}

bool CTaskSimpleCarWaitForDoorNotToBeInUse::SetPedPosition(CPed *pPed)
{
    if (m_pTargetVehicle && m_pTargetVehicle == pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
        pPed->SetPedPositionInCar();
    return true;
}

void CTaskSimpleCarWaitForDoorNotToBeInUse::CheckDoorsFreeOfPeds(const CVehicle &vehicle, const int iTargetDoor,
                                                                 bool &bQuit, bool &bWait)
{
    switch (iTargetDoor)
    {
    case CAR_DOOR_LF:
        if (vehicle.m_nGettingInFlags & 1)
            bQuit = true;
        if (vehicle.m_nGettingOutFlags & 1)
            bWait = true;
        break;
    case CAR_DOOR_LR:
        if (vehicle.m_nGettingInFlags & 2)
            bQuit = true;
        if (vehicle.m_nGettingOutFlags & 2)
            bWait = true;
        break;
    case CAR_DOOR_RF:
        if (vehicle.m_nGettingInFlags & 4)
            bQuit = true;
        if (vehicle.m_nGettingOutFlags & 4)
            bWait = true;
        break;
    case CAR_DOOR_RR:
        if (vehicle.m_nGettingInFlags & 8)
            bQuit = true;
        if (vehicle.m_nGettingOutFlags & 8)
            bWait = true;
        break;
    }
}

CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse(
    CVehicle *pTargetVehicle, const int iTargetDoor, const CVector &vTarget, const int iMoveState)
    : m_pTaskGoToPoint(new CTaskSimpleGoToPoint(iMoveState, vTarget, CTaskSimpleGoTo::ms_fTargetRadius, false, false)),
      m_pTaskWaitForDoor(new CTaskSimpleCarWaitForDoorNotToBeInUse(pTargetVehicle, iTargetDoor, 0))
{
}

CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::~CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse()
{
    if (m_pTaskGoToPoint)
        delete m_pTaskGoToPoint;
    if (m_pTaskWaitForDoor)
        delete m_pTaskWaitForDoor;
}

CTask *CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::Clone() const
{
    return new CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse(
        m_pTaskWaitForDoor->GetTargetVehicle(), m_pTaskWaitForDoor->GetTargetDoor(), m_pTaskGoToPoint->GetTarget(),
        m_pTaskGoToPoint->GetMoveState());
}

bool CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::ProcessPed(CPed *pPed)
{
    CVector vTarget;
    ComputeTarget(vTarget);
    m_pTaskGoToPoint->SetTarget(vTarget, CTaskSimpleGoTo::ms_fTargetRadius, false);
    if (m_pTaskGoToPoint->ProcessPed(pPed))  // Android's `== true` gives `cmp al, 1`
    {
        CTaskSimpleStandStill taskStandStill(-1, false, false, 8.0f);
        taskStandStill.ProcessPed(pPed);
        return true;
    }
    // PC tests the result again (`test al, al; setne al`), where Android returns it
    if (m_pTaskWaitForDoor->ProcessPed(pPed))
        return true;
    return false;
}

void CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::ComputeTarget(CVector &vTarget) const
{
    const CVector vPosToOpenDoor = CCarEnterExit::GetPositionToOpenCarDoor(*m_pTaskWaitForDoor->GetTargetVehicle(),
                                                                           m_pTaskWaitForDoor->m_iTargetDoor);
    const CVector vVehiclePos = m_pTaskWaitForDoor->GetTargetVehicle()->GetPosition();
    CVector vDir;
    vDir.FromSubtract(vPosToOpenDoor, vVehiclePos);
    vDir *= 2.0f;
    vTarget.FromAdd(vVehiclePos, vDir);
}

CTaskSimpleCarSetPedInAsPassenger::CTaskSimpleCarSetPedInAsPassenger(CVehicle *pTargetVehicle, const int iTargetDoor,
                                                                     CTaskUtilityLineUpPedWithCar *pUtility)
    : m_bIsFinished(false),
      m_pAnim(NULL),
      m_pTargetVehicle(pTargetVehicle),
      m_iTargetDoor(iTargetDoor),
      m_pUtility(pUtility),
      m_bWarpingInToCar(false),
      m_nDoorFlagsToClear(0),
      m_nNumGettingInToClear(0)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarSetPedInAsPassenger::~CTaskSimpleCarSetPedInAsPassenger()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
}

bool CTaskSimpleCarSetPedInAsPassenger::ProcessPed(CPed *pPed)
{
    if (pPed->m_nPedFlags.bInVehicle)
    {
        if (GetParent())
            GetParent()->GetTaskType();
    }
    if (pPed->m_pMyVehicle)
        pPed->m_pMyVehicle->CleanUpOldReference((CEntity **)&pPed->m_pMyVehicle);
    pPed->m_pMyVehicle = m_pTargetVehicle;
    pPed->m_pMyVehicle->RegisterReference((CEntity **)&pPed->m_pMyVehicle);
    pPed->m_nPedFlags.bInVehicle = true;
    pPed->SetDesiredHeading(pPed->GetCurrentHeading());
    if (pPed->IsPlayer())
    {
        pPed->GetPlayerData()->m_playersGangActive = true;
        ((CPlayerPed *)pPed)->ClearAdrenaline();
    }
    if (pPed->IsPlayer() && !m_pTargetVehicle->m_nVehicleFlags.bHasBeenOwnedByPlayer)
    {
        m_pTargetVehicle->m_nVehicleFlags.bHasBeenOwnedByPlayer = true;
        CCrime::ReportCrime(CRIME_STEAL_CAR, m_pTargetVehicle, FindPlayerPed(-1));
    }
    int32 iSeat;
    if (m_pTargetVehicle->m_nVehicleFlags.bIsBus)
        iSeat = -1;
    else
    {
        iSeat = CCarEnterExit::ComputePassengerIndexFromCarDoor(*m_pTargetVehicle, m_iTargetDoor);
        if (iSeat != -1 && m_pTargetVehicle->pPassengers[iSeat] != pPed && m_pTargetVehicle->pPassengers[iSeat] &&
            !m_pTargetVehicle->pPassengers[iSeat]->GetPedIntelligence()->FindTaskActiveByType(
                CTaskTypes::TASK_COMPLEX_LEAVE_CAR) &&
            !m_pTargetVehicle->pPassengers[iSeat]->GetPedIntelligence()->FindTaskActiveByType(
                CTaskTypes::TASK_COMPLEX_CAR_SLOW_BE_DRAGGED_OUT_AND_STAND_UP) &&
            !m_pTargetVehicle->pPassengers[iSeat]->GetPedIntelligence()->FindTaskActiveByType(
                CTaskTypes::TASK_COMPLEX_LEAVE_CAR_AND_DIE) &&
            !m_pTargetVehicle->pPassengers[iSeat]->GetPedIntelligence()->FindTaskActiveByType(
                CTaskTypes::TASK_SIMPLE_BIKE_JACKED))
        {
            CTaskSimpleCarSetPedOut taskSetPedOut(
                m_pTargetVehicle,
                CCarEnterExit::ComputeTargetDoorToExit(*m_pTargetVehicle, *m_pTargetVehicle->pPassengers[iSeat]), true);
            taskSetPedOut.SetIsWarpingPedOutOfCar();
            taskSetPedOut.ProcessPed(m_pTargetVehicle->pPassengers[iSeat]);
        }
    }
    if (m_bWarpingInToCar)
        pPed->SetPosition(m_pTargetVehicle->GetPosition());
    bool bAddedToCar;
    if (iSeat != -1)
        bAddedToCar = m_pTargetVehicle->AddPassenger(pPed, (uint8)iSeat);
    else
        bAddedToCar = m_pTargetVehicle->AddPassenger(pPed);
    pPed->UpdateStatEnteringVehicle();
    pPed->SetMoveState(PEDMOVE_NONE);
    pPed->SetMoveAnim();
    pPed->SetUsesCollision(false);
    // 0xffff: an armed alarm (a generated car's); getting in sets it off for 15 seconds
    if (m_pTargetVehicle->CarAlarmState == 0xffff)
        m_pTargetVehicle->CarAlarmState = 15000;
    pPed->SetPedState(PED_DRIVING);
    if (m_nDoorFlagsToClear)
        m_pTargetVehicle->ClearGettingInFlags(m_nDoorFlagsToClear);
    if (m_nNumGettingInToClear)
        m_pTargetVehicle->m_nNumGettingIn -= m_nNumGettingInToClear;
    pPed->RemoveWeaponWhenEnteringVehicle(0);
    if (m_pTargetVehicle->m_nVehicleFlags.bIsBus)
        pPed->m_nPedFlags.bRenderPedInCar = false;
    else
        pPed->m_nPedFlags.bRenderPedInCar = true;
    CCarEnterExit::RemoveGetInAnims(*pPed);
    CCarEnterExit::AddInCarAnim(*m_pTargetVehicle, pPed, false);
    if (!m_bWarpingInToCar)
        m_pUtility->ProcessPed(pPed, m_pTargetVehicle, NULL);
    pPed->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(m_pTargetVehicle, m_pUtility, false), false);
    return true;
}

CTaskSimpleCarSetPedInAsDriver::CTaskSimpleCarSetPedInAsDriver(CVehicle *pTargetVehicle,
                                                               CTaskUtilityLineUpPedWithCar *pUtility)
    : m_bIsFinished(false),
      m_pAnim(NULL),
      m_pTargetVehicle(pTargetVehicle),
      m_pUtility(pUtility),
      m_bWarpingInToCar(false),
      m_nDoorFlagsToClear(0),
      m_nNumGettingInToClear(0)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskSimpleCarSetPedInAsDriver::~CTaskSimpleCarSetPedInAsDriver()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
}

bool CTaskSimpleCarSetPedInAsDriver::ProcessPed(CPed *pPed)
{
    if (pPed->m_pMyVehicle)
        pPed->m_pMyVehicle->CleanUpOldReference((CEntity **)&pPed->m_pMyVehicle);
    pPed->m_pMyVehicle = m_pTargetVehicle;
    pPed->m_pMyVehicle->RegisterReference((CEntity **)&pPed->m_pMyVehicle);
    if (m_pTargetVehicle->pDriver != pPed && m_pTargetVehicle->pDriver &&
        !m_pTargetVehicle->pDriver->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_LEAVE_CAR) &&
        !m_pTargetVehicle->pDriver->GetPedIntelligence()->FindTaskActiveByType(
            CTaskTypes::TASK_COMPLEX_CAR_SLOW_BE_DRAGGED_OUT_AND_STAND_UP) &&
        !m_pTargetVehicle->pDriver->GetPedIntelligence()->FindTaskActiveByType(
            CTaskTypes::TASK_COMPLEX_LEAVE_CAR_AND_DIE) &&
        !m_pTargetVehicle->pDriver->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_SIMPLE_BIKE_JACKED))
    {
        CTaskSimpleCarSetPedOut taskSetPedOut(
            m_pTargetVehicle, CCarEnterExit::ComputeTargetDoorToExit(*m_pTargetVehicle, *m_pTargetVehicle->pDriver),
            true);
        taskSetPedOut.SetIsWarpingPedOutOfCar();
        taskSetPedOut.ProcessPed(m_pTargetVehicle->pDriver);
    }
    pPed->SetDesiredHeading(pPed->GetCurrentHeading());
    if (m_bWarpingInToCar)
        pPed->SetPosition(m_pTargetVehicle->GetPosition());
    CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
    if (pPedGroup && pPedGroup->GetGroupMembership()->IsLeader(pPed) &&
        !pPedGroup->GetGroupIntelligence()->GetCurrentEvent())
    {
        CEventLeaderEnteredCarAsDriver *pEventLeaderEnteredCarAsDriver =
            new CEventLeaderEnteredCarAsDriver(m_pTargetVehicle);
        CEventGroupEvent eventGroupEvent(pPed, pEventLeaderEnteredCarAsDriver);
        const bool b = pPedGroup->GetGroupIntelligence()->AddEvent(eventGroupEvent);
    }
    m_pTargetVehicle->SetDriver(pPed);
    pPed->m_nPedFlags.bInVehicle = true;
    if (pPed->IsPlayer())
    {
        pPed->GetPlayerData()->m_playersGangActive = true;
        ((CPlayerPed *)pPed)->ClearAdrenaline();
    }
    if (pPed->IsPlayer() && !m_pTargetVehicle->m_nVehicleFlags.bHasBeenOwnedByPlayer)
    {
        m_pTargetVehicle->m_nVehicleFlags.bHasBeenOwnedByPlayer = true;
        CCrime::ReportCrime(CRIME_STEAL_CAR, m_pTargetVehicle, FindPlayerPed(-1));
    }
    pPed->UpdateStatEnteringVehicle();
    pPed->SetMoveState(PEDMOVE_NONE);
    pPed->SetMoveAnim();
    pPed->SetUsesCollision(false);
    // 0xffff: an armed alarm (a generated car's); getting in sets it off for 15 seconds
    if (m_pTargetVehicle->CarAlarmState == 0xffff)
        m_pTargetVehicle->CarAlarmState = 15000;
    m_pTargetVehicle->SetEngineOn(true);
    pPed->SetPedState(PED_DRIVING);
    if (pPed->IsPlayer())
        m_pTargetVehicle->SetStatus(STATUS_PLAYER);
    else if (m_pTargetVehicle->GetStatus() != STATUS_SIMPLE || pPed->GetCharCreatedBy() == MISSION_CHAR)
    {
        if (m_pTargetVehicle->GetVehicleType() == VEHICLE_TYPE_TRAIN)
            m_pTargetVehicle->SetStatus(STATUS_TRAIN_NOT_MOVING);
        else
            m_pTargetVehicle->SetStatus(STATUS_PHYSICS);
    }
    if (m_nDoorFlagsToClear)
        m_pTargetVehicle->ClearGettingInFlags(m_nDoorFlagsToClear);
    if (m_nNumGettingInToClear)
        m_pTargetVehicle->m_nNumGettingIn -= m_nNumGettingInToClear;
    CCarEnterExit::RemoveGetInAnims(*pPed);
    CCarEnterExit::AddInCarAnim(*m_pTargetVehicle, pPed, true);
    pPed->RemoveWeaponWhenEnteringVehicle(0);
    if (m_pTargetVehicle->m_nVehicleFlags.bIsBus && m_pTargetVehicle->GetModelIndex() != 431)  // the bus model
        pPed->m_nPedFlags.bRenderPedInCar = false;
    else
        pPed->m_nPedFlags.bRenderPedInCar = true;
    if (!m_bWarpingInToCar)
        pPed->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(m_pTargetVehicle, m_pUtility, false), false);
    else
        pPed->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(m_pTargetVehicle, NULL, false), false);
    if (pPed->IsPlayer() && m_pTargetVehicle && m_pTargetVehicle->IsLawEnforcementVehicle())
    {
        CEventCopCarBeingStolen event(pPed, m_pTargetVehicle);
        GetEventGlobalGroup()->Add(event, false);
    }
    return true;
}
