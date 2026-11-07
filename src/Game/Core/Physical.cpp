#include <string.h>
#include "Physical.h"
#include "EntryInfoList.h"
#include "EntryInfoNode.h"
#include "PtrList.h"
#include "Sector.h"
#include "World.h"
#include "Timer.h"
#include "../Maths/Maths.h"
#include "../Maths/Rect.h"
#include "../Maths/matrix.h"
#include "../Collision/ColPoint.h"
#include "../Objects/Object.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/WeaponInfo.h"
#include "ModelIndices.h"
#include "SurfaceTable.h"
#include "../Renderer/RealTimeShadow.h"

CPhysical::CPhysical()
{
    UInt32 loop;

    AllocateStaticMatrix();

    m_pMat->SetUnity();

    m_fMass = 1.0f;
    m_fTurnMass = 1.0f;
    m_fMassMultiplier = 1.0f;
    m_fAirResistance = 0.1f;

    m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
    m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
    m_vecMoveFriction = CVector(0.0f, 0.0f, 0.0f);
    m_vecTurnFriction = CVector(0.0f, 0.0f, 0.0f);
    m_vecAverageMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
    m_vecAverageTurnSpeed = CVector(0.0f, 0.0f, 0.0f);

    m_pMovingListNode = NULL;
    m_nNoOfStaticFrames = 0;
    m_nNoOfCollisionRecords = 0;
    // PC leaves m_LastMaterialToHaveBeenStandingOn alone

    for (loop = 0; loop < 6; loop++)
    {
        m_aCollisionRecordPtrs[loop] = NULL;
    }

    m_nDamagedPieceType = 0;
    m_fDamageImpulseMagnitude = 0.0f;
    m_pDamageEntity = NULL;
    m_vecDamageNormal = CVector(0.0f, 0.0f, 0.0f);
    m_vecDamagePos = CVector(0.0f, 0.0f, 0.0f);

    SetUsesCollision(true);

    m_fPrevDistFromCam = 100.0f;

    m_vecCOM = CVector(0.0f, 0.0f, 0.0f);
    m_nPhysicalFlags.bExtraHeavy = false;
    m_nPhysicalFlags.bDoGravity = true;
    m_nPhysicalFlags.bInfiniteMass = false;
    m_nPhysicalFlags.bInfiniteMassFixed = false;
    m_nPhysicalFlags.bPedPhysics = false;
    m_nPhysicalFlags.bDoorPhysics = false;
    m_nPhysicalFlags.bHangingPhysics = false;
    m_nPhysicalFlags.bPoolBallPhysics = false;
    m_nPhysicalFlags.bIsInWater = false;
    m_nPhysicalFlags.bCollidedThisFrame = false;
    m_nPhysicalFlags.bUnFreezable = false;
    m_nPhysicalFlags.bTrainForceCol = false;
    m_nPhysicalFlags.bSkipLineCol = false;
    m_nPhysicalFlags.bCoorsFrozenByScript = false;
    m_nPhysicalFlags.bDontLoadCollision = false;
    m_nPhysicalFlags.bHalfSpeedCollision = false;
    m_fTrueDistanceTravelled = 0.0f;
    m_nPhysicalFlags.bForceHitReturnFalse = false;
    m_nPhysicalFlags.bNotDamagedByBullets = false;
    m_nPhysicalFlags.bNotDamagedByFlames = false;
    m_nPhysicalFlags.bNotDamagedByCollisions = false;
    m_nPhysicalFlags.bNotDamagedByMelee = false;
    m_nPhysicalFlags.bOnlyDamagedByPlayer = false;
    m_nPhysicalFlags.bIgnoresExplosions = false;
    m_nPhysicalFlags.bFlyer = false;
    m_nPhysicalFlags.bNeverGoStatic = false;
    m_nPhysicalFlags.bUsingSpecialColModel = false;
    m_nPhysicalFlags.bForceFullWaterCheck = false;
    m_nPhysicalFlags.bUsesCollisionRecords = false;
    m_nPhysicalFlags.bRenderScorched = false;
    m_nPhysicalFlags.bDoorHitEndStop = false;
    m_nPhysicalFlags.bCarriedByRope = false;
    m_pAttachToEntity = NULL;
    m_pNOCollisionVehicle = NULL;
    m_nPhysicalFlags.bDontProcessCollisionOurSelves = false;

    RtQuatInit(&m_AttachQuat, 0.0f, 0.0f, 0.0f, 0.0f);

    m_lightingFromCollision = 1.0f;
    m_lightingFromPointLights = 0.0f;
    m_pRealTimeShadow = NULL;
}

CPhysical::~CPhysical()
{
    if (m_pRealTimeShadow)
        g_realTimeShadowMan.ReturnRealTimeShadow(m_pRealTimeShadow);
}

void CPhysical::Remove()
{
    if (m_nFlags.bIsBIGBuilding)
    {
        CEntity::Remove();
        return;
    }

    CEntryInfoNode *pInfoNode = m_listEntryInfo.GetHeadPtr();
    while (pInfoNode)
    {
        CPtrListDoubleLink *pList = pInfoNode->GetListPtr();
        CPtrNodeDoubleLink *pNode = pInfoNode->GetNodePtr();
        pNode->Remove(*pList);
        delete pNode;

        CEntryInfoNode *pOldInfoNode = pInfoNode;
        pInfoNode = pInfoNode->GetNextPtr();
        pOldInfoNode->Remove(m_listEntryInfo);
        delete pOldInfoNode;
    }
}

void CPhysical::RemoveAndAdd()
{
    if (m_nFlags.bIsBIGBuilding)
    {
        CEntity::Remove();
        CEntity::Add();
        return;
    }

    CEntryInfoNode *pOldInfoNode = m_listEntryInfo.GetHeadPtr();
    CEntryInfoNode *pInfoNode;
    CPtrListDoubleLink *pList, *pOldList;
    CPtrNodeDoubleLink *pNode;

    CRect rect = GetBoundRect();

    int32 nLeft = CMaths::Floor(rect.left / 50.0f + 60.0f);
    int32 nBottom = CMaths::Floor(rect.bottom / 50.0f + 60.0f);
    int32 nRight = CMaths::Floor(rect.right / 50.0f + 60.0f);
    int32 nTop = CMaths::Floor(rect.top / 50.0f + 60.0f);

    for (int32 y = nBottom; y <= nTop; y++)
    {
        for (int32 x = nLeft; x <= nRight; x++)
        {
            CRepeatSector &rsector = CWorld::GetRepeatSector(x, y);

            switch (m_info.nType)
            {
            case ENTITY_TYPE_VEHICLE:
                pList = &rsector.GetOverlapVehiclePtrList();
                break;
            case ENTITY_TYPE_PED:
                pList = &rsector.GetOverlapPedPtrList();
                break;
            case ENTITY_TYPE_OBJECT:
                pList = &rsector.GetOverlapObjectPtrList();
                break;
            }

            if (pOldInfoNode)
            {
                pNode = pOldInfoNode->GetNodePtr();
                pOldList = pOldInfoNode->GetListPtr();
                pNode->Remove(*pOldList);
                pNode->Add(*pList);
                pOldInfoNode->SetSectorPtr(&rsector);
                pOldInfoNode->SetListPtr(pList);
                pOldInfoNode = pOldInfoNode->GetNextPtr();
            }
            else
            {
                pNode = new CPtrNodeDoubleLink(this);
                pNode->Add(*pList);
                pInfoNode = new CEntryInfoNode(&rsector, pList, pNode);
                pInfoNode->Add(m_listEntryInfo);
            }
        }
    }

    pInfoNode = pOldInfoNode;
    while (pInfoNode)
    {
        pList = pInfoNode->GetListPtr();
        pNode = pInfoNode->GetNodePtr();
        pNode->Remove(*pList);
        delete pNode;

        CEntryInfoNode *pNodeToDelete = pInfoNode;
        pInfoNode = pInfoNode->GetNextPtr();
        pNodeToDelete->Remove(m_listEntryInfo);
        delete pNodeToDelete;
    }
}

void CPhysical::AddToMovingList()
{
    if (!m_pMovingListNode && !m_nFlags.bIsStaticWaitingForCollision)
    {
        m_pMovingListNode = new CPtrNodeDoubleLink(this);
        m_pMovingListNode->Add(CWorld::ms_listMovingEntityPtrs);
    }
}

void CPhysical::RemoveFromMovingList()
{
    if (m_pMovingListNode)
    {
        m_pMovingListNode->Remove(CWorld::ms_listMovingEntityPtrs);
        delete m_pMovingListNode;
        m_pMovingListNode = NULL;
    }
}

void CPhysical::SetDamagedPieceRecord(float fImpulseMagnitude, CEntity *pEntity, CColPoint &colPoint,
                                      float fReverseNormal)
{
    if (fImpulseMagnitude > m_fDamageImpulseMagnitude)
    {
        m_nDamagedPieceType = colPoint.GetPieceTypeA();
        m_fDamageImpulseMagnitude = fImpulseMagnitude;
        if (m_pDamageEntity)
            m_pDamageEntity->CleanUpOldReference(&m_pDamageEntity);
        m_pDamageEntity = pEntity;
        pEntity->RegisterReference(&m_pDamageEntity);
        m_vecDamagePos = colPoint.GetPosition();
        m_vecDamageNormal = fReverseNormal * colPoint.GetNormal();

        if (GetIsTypeObject() && colPoint.GetSurfaceTypeB() == SURFACE_TYPE_CAR_MOVINGCOMPONENT)
            ((CObject *)this)->m_nObjectFlags.bLandedOnMovingCol = true;
        else if (pEntity->GetIsTypeObject() && colPoint.GetSurfaceTypeA() == SURFACE_TYPE_CAR_MOVINGCOMPONENT)
            ((CObject *)pEntity)->m_nObjectFlags.bLandedOnMovingCol = true;
    }

    if (m_nPhysicalFlags.bPoolBallPhysics && pEntity->GetModelIndex() == MI_POOL_CUE_BALL && GetIsTypeObject())
        ((CObject *)this)->LastDamagedWeaponType =
            ((CObject *)this)->LastDamagedWeaponType == -1 ? WEAPONTYPE_DROWNING : WEAPONTYPE_RUNOVERBYCAR;
}

void CPhysical::ApplyMoveForce(CVector vecForce)
{
    if (m_nPhysicalFlags.bDoorPhysics || m_nPhysicalFlags.bHangingPhysics)
        return;

    if (m_nPhysicalFlags.bPoolBallPhysics)
        vecForce.z = 0.0f;

    vecForce /= m_fMass;
    m_vecMoveSpeed += vecForce;
}

void CPhysical::ApplyTurnForce(CVector vecForce, CVector vecOffset)
{
    if (m_nPhysicalFlags.bPedPhysics)
        return;

    CVector vecCOM(0.0f, 0.0f, 0.0f);
    if (!m_nPhysicalFlags.bHangingPhysics)
        vecCOM = Multiply3x3(GetMatrix(), m_vecCOM);

    if (m_nPhysicalFlags.bDoorPhysics)
    {
        vecForce.z = 0.0f;
        vecOffset.z = 0.0f;
    }

    vecForce = CrossProduct(vecOffset - vecCOM, vecForce) / m_fTurnMass;
    m_vecTurnSpeed += vecForce;
}

void CPhysical::ApplyForce(CVector vecForce, CVector vecOffset, bool bValidTorque)
{
    CVector vecTempForce = vecForce;
    if (m_nPhysicalFlags.bPoolBallPhysics)
        vecTempForce.z = 0.0f;

    if (!m_nPhysicalFlags.bDoorPhysics && !m_nPhysicalFlags.bHangingPhysics)
    {
        vecTempForce /= m_fMass;
        m_vecMoveSpeed += vecTempForce;
    }

    if (!m_nPhysicalFlags.bPedPhysics && bValidTorque)
    {
        CVector vecCOM(0.0f, 0.0f, 0.0f);
        float fTurnMass = m_fTurnMass;
        if (m_nPhysicalFlags.bHangingPhysics)
            fTurnMass += m_vecCOM.z * m_fMass * m_vecCOM.z * 0.5f;
        else
            vecCOM = Multiply3x3(GetMatrix(), m_vecCOM);

        if (m_nPhysicalFlags.bDoorPhysics)
        {
            vecForce.z = 0.0f;
            vecOffset.z = 0.0f;
        }

        vecForce = CrossProduct(vecOffset - vecCOM, vecForce) / fTurnMass;
        m_vecTurnSpeed += vecForce;
    }
}

CVector CPhysical::GetSpeed(CVector vecOffset)
{
    CVector vecCOM(0.0f, 0.0f, 0.0f);
    if (!m_nPhysicalFlags.bHangingPhysics)
        vecCOM = Multiply3x3(GetMatrix(), m_vecCOM);

    return CrossProduct(m_vecTurnSpeed + m_vecTurnFriction, vecOffset - vecCOM) + m_vecMoveSpeed + m_vecMoveFriction;
}

void CPhysical::ApplyMoveSpeed()
{
    if (m_nPhysicalFlags.bCoorsFrozenByScript || m_nPhysicalFlags.bDoorPhysics)
    {
        m_vecMoveSpeed.x = m_vecMoveSpeed.y = m_vecMoveSpeed.z = 0.0f;
    }
    else
    {
        GetMatrix().tx += m_vecMoveSpeed.x * CTimer::GetTimeStep();
        GetMatrix().ty += m_vecMoveSpeed.y * CTimer::GetTimeStep();
        GetMatrix().tz += m_vecMoveSpeed.z * CTimer::GetTimeStep();
    }
}

void CPhysical::ApplyTurnSpeed()
{
    if (m_nPhysicalFlags.bCoorsFrozenByScript)
    {
        m_vecTurnSpeed.x = m_vecTurnSpeed.y = m_vecTurnSpeed.z = 0.0f;
    }
    else
    {
        CVector vecTurnSpeed = m_vecTurnSpeed * CTimer::GetTimeStep();

        CVector vec = CrossProduct(vecTurnSpeed, GetMatrix().GetRight());
        GetMatrix().xx += vec.x;
        GetMatrix().yx += vec.y;
        GetMatrix().zx += vec.z;

        vec = CrossProduct(vecTurnSpeed, GetMatrix().GetForward());
        GetMatrix().xy += vec.x;
        GetMatrix().yy += vec.y;
        GetMatrix().zy += vec.z;

        vec = CrossProduct(vecTurnSpeed, GetMatrix().GetUp());
        GetMatrix().xz += vec.x;
        GetMatrix().yz += vec.y;
        GetMatrix().zz += vec.z;

        if (!m_nPhysicalFlags.bDoorPhysics && !m_nPhysicalFlags.bHangingPhysics)
        {
            vec = CrossProduct(vecTurnSpeed, Multiply3x3(GetMatrix(), -m_vecCOM));
            GetMatrix().tx += vec.x;
            GetMatrix().ty += vec.y;
            GetMatrix().tz += vec.z;
        }
    }
}

void CPhysical::ApplyGravity()
{
    if (m_nPhysicalFlags.bDoGravity && !m_nPhysicalFlags.bDoorPhysics)
    {
        if (m_nPhysicalFlags.bHangingPhysics)
        {
            CVector vecGrav(0.0f, 0.0f, CTimer::GetTimeStep() * m_fMass * -0.008f);
            CVector vecPos = Multiply3x3(GetMatrix(), m_vecCOM);
            ApplyForce(vecGrav, vecPos, true);
        }
        else if (GetUsesCollision())
            m_vecMoveSpeed.z -= CTimer::GetTimeStep() * 0.008f;
    }
}

void CPhysical::ApplyFrictionMoveForce(CVector vecForce)
{
    if (m_nPhysicalFlags.bDoorPhysics || m_nPhysicalFlags.bHangingPhysics)
        return;

    if (m_nPhysicalFlags.bPoolBallPhysics)
        vecForce.z = 0.0f;

    vecForce /= m_fMass;
    m_vecMoveFriction += vecForce;
}

void CPhysical::ApplyFrictionTurnForce(CVector vecForce, CVector vecOffset)
{
    if (m_nPhysicalFlags.bPedPhysics)
        return;

    CVector vecCOM(0.0f, 0.0f, 0.0f);
    float fTurnMass = m_fTurnMass;
    if (m_nPhysicalFlags.bHangingPhysics)
        fTurnMass += m_vecCOM.z * m_fMass * m_vecCOM.z * 0.5f;
    else
        vecCOM = Multiply3x3(GetMatrix(), m_vecCOM);

    if (m_nPhysicalFlags.bDoorPhysics)
    {
        vecForce.z = 0.0f;
        vecOffset.z = 0.0f;
    }

    vecForce = CrossProduct(vecOffset - vecCOM, vecForce) / fTurnMass;
    m_vecTurnFriction += vecForce;
}

void CPhysical::ApplyFrictionForce(CVector vecForce, CVector vecOffset)
{
    CVector vecTempForce = vecForce;
    if (m_nPhysicalFlags.bPoolBallPhysics)
        vecTempForce.z = 0.0f;

    if (!m_nPhysicalFlags.bDoorPhysics && !m_nPhysicalFlags.bHangingPhysics)
    {
        vecTempForce /= m_fMass;
        m_vecMoveFriction += vecTempForce;
    }

    if (!m_nPhysicalFlags.bPedPhysics)
    {
        CVector vecCOM(0.0f, 0.0f, 0.0f);
        float fTurnMass = m_fTurnMass;
        if (m_nPhysicalFlags.bHangingPhysics)
            fTurnMass += m_vecCOM.z * m_fMass * m_vecCOM.z * 0.5f;
        else
            vecCOM = Multiply3x3(GetMatrix(), m_vecCOM);

        if (m_nPhysicalFlags.bDoorPhysics)
        {
            vecForce.z = 0.0f;
            vecOffset.z = 0.0f;
        }

        vecForce = CrossProduct(vecOffset - vecCOM, vecForce) / fTurnMass;
        m_vecTurnFriction += vecForce;
    }
}

void CPhysical::SkipPhysics()
{
    if (!GetIsTypePed() && m_info.nType != ENTITY_TYPE_VEHICLE)
        m_nPhysicalFlags.bIsInWater = false;
    SetHasContacted(false);
    m_nFlags.bIsInSafePosition = false;
    m_nFlags.bWasPostponed = false;
    SetHasHitWall(false);

    if (m_info.nStatus != STATUS_SIMPLE)
    {
        m_nPhysicalFlags.bCollidedThisFrame = false;
        FlushCollisionRecords();
        FlushDamagedPieceRecord();
        m_vecTurnFriction = CVector(0.0f, 0.0f, 0.0f);
        m_vecMoveFriction = CVector(0.0f, 0.0f, 0.0f);
    }
}

void CPhysical::AddCollisionRecord(CEntity *pEntity)
{
    m_nPhysicalFlags.bCollidedThisFrame = true;
    m_LastCollisionTime = CTimer::GetTimeInMilliseconds();

    // a car crash sets off an armed car alarm (0xffff: armed, not sounding) for 15 seconds
    if (GetType() == ENTITY_TYPE_VEHICLE && pEntity->GetType() == ENTITY_TYPE_VEHICLE)
    {
        if (((CVehicle *)this)->CarAlarmState == 0xffff)
            ((CVehicle *)this)->CarAlarmState = 15000;
        if (((CVehicle *)pEntity)->CarAlarmState == 0xffff)
            ((CVehicle *)pEntity)->CarAlarmState = 15000;
    }

    if (GetUsesCollisionRecords())
    {
        for (int32 i = 0; i < m_nNoOfCollisionRecords; i++)
        {
            if (m_aCollisionRecordPtrs[i] == pEntity)
                return;
        }

        if (m_nNoOfCollisionRecords < 6)
        {
            m_aCollisionRecordPtrs[m_nNoOfCollisionRecords] = pEntity;
            m_nNoOfCollisionRecords++;
        }
    }
}

bool CPhysical::GetHasCollidedWith(CEntity *pEntity)
{
    if (!GetUsesCollisionRecords())
        return false;

    for (int32 i = 0; i < m_nNoOfCollisionRecords; i++)
    {
        if (m_aCollisionRecordPtrs[i] == pEntity)
            return true;
    }

    return false;
}

bool CPhysical::GetHasCollidedWithAnyObject()
{
    if (!GetUsesCollisionRecords())
        return false;

    for (int32 i = 0; i < m_nNoOfCollisionRecords; i++)
    {
        if (m_aCollisionRecordPtrs[i] && m_aCollisionRecordPtrs[i]->GetIsTypeObject())
            return true;
    }

    return false;
}
