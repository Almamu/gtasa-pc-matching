#include "script.h"
#include "../Core/Entity.h"
#include "../Core/Timer.h"
#include "../Maths/matrix.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Renderer/specialfx.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskCar.h"
#include "../Task/TaskGoTo.h"
#include "../Task/TaskSeekEntity.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/Heli.h"

// CTaskComplexSeekEntity's members, from Android's TaskSeekEntity.h: this file's copies of the
// CEntitySeekPosCalculatorRadiusAngleOffset instance are the original's (see the comment on the class)
template <typename T>
CTaskComplexSeekEntity<T>::CTaskComplexSeekEntity(CEntity *pEntity, const int iMaxSeekTime, const int iPeriod,
                                                  const float fTargetRadius, const float fSlowDownDistance,
                                                  const float fFollowNodeThresholdHeightChange,
                                                  const bool8 bPlayTiredAnim, const bool8 bFaceEntityWhenDone)
    : m_pEntity(pEntity),
      m_iMaxSeekTime(iMaxSeekTime),
      m_iPeriod(iPeriod),
      m_fTargetRadius(fTargetRadius),
      m_fSlowDownDistance(fSlowDownDistance),
      m_fGoToPointDistance(0.0f),
      m_fFollowNodeThresholdHeightChange(fFollowNodeThresholdHeightChange),
      m_bPlayTiredAnim(bPlayTiredAnim),
      m_bFaceEntityWhenDone(bFaceEntityWhenDone),
      m_bAchievedSeekEntity(false),
      m_bTrackingEntity(false)
{
    m_iMoveState = PEDMOVE_RUN;
    if (m_pEntity)
    {
        m_pEntity->RegisterReference(&m_pEntity);
    }
}

template <typename T>
CTaskComplexSeekEntity<T>::~CTaskComplexSeekEntity()
{
    if (m_pEntity)
    {
        m_pEntity->CleanUpOldReference(&m_pEntity);
    }
}

template <typename T>
int CTaskComplexSeekEntity<T>::GetTaskType() const
{
    return CTaskTypes::TASK_COMPLEX_SEEK_ENTITY;
}

template <typename T>
CTask *CTaskComplexSeekEntity<T>::Clone() const
{
    CTask *p = new CTaskComplexSeekEntity<T>(m_pEntity, m_iMaxSeekTime, m_iPeriod, m_fTargetRadius, m_fSlowDownDistance,
                                             m_fFollowNodeThresholdHeightChange, m_bPlayTiredAnim);
    ((CTaskComplexSeekEntity<T> *)p)->m_entitySeekPosCalculator = m_entitySeekPosCalculator;
    ((CTaskComplexSeekEntity<T> *)p)->m_iMoveState = m_iMoveState;
    ((CTaskComplexSeekEntity<T> *)p)->SetTrackingEntity(m_bTrackingEntity);
    ((CTaskComplexSeekEntity<T> *)p)->SetGoToPointDistance(m_fGoToPointDistance);
    ((CTaskComplexSeekEntity<T> *)p)->SetMaximumMoveState(m_iMoveState);
    return p;
}

template <typename T>
bool CTaskComplexSeekEntity<T>::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_LEISURE)
    {
        m_iMaxSeekTime = -1;
        m_seekTimer.Set(CTimer::GetTimeInMilliseconds(), m_iMaxSeekTime);
    }
    bool bAbort = m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    if (bAbort)
    {
        m_scanTimer.Set(CTimer::GetTimeInMilliseconds(), 0);
    }
    return bAbort;
}

template <typename T>
CTask *CTaskComplexSeekEntity<T>::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    if (m_pEntity == NULL)
    {
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    }
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
            if (pPed->m_nPedFlags.bInVehicle)
                pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            else
                pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE:
        case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        {
            CVector vDiff;
            vDiff.FromSubtract(pPed->GetPosition(), ComputeSeekPos(pPed));
            vDiff.z = 0.0f;
            const float fDistSqr = vDiff.MagnitudeSqr();
            if (fDistSqr > m_fTargetRadius * m_fTargetRadius)
            {
                if (m_fGoToPointDistance != 0.0f)
                {
                    if (fDistSqr > m_fGoToPointDistance * m_fGoToPointDistance)
                        pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
                    else
                        pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL, pPed);
                }
                else
                    pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
            }
            else
            {
                m_bAchievedSeekEntity = true;
                pNextSubTask = CreateSubTask(!m_bFaceEntityWhenDone ? CTaskTypes::TASK_FINISHED
                                                                    : CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY,
                                             pPed);
            }
            break;
        }
        case CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY:
        case CTaskTypes::TASK_COMPLEX_SEQUENCE:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_SIMPLE_TIRED:
        {
            CTaskSimpleStandStill standStill(-1, false, false, 8.0f);
            standStill.ProcessPed(pPed);
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        }
        case CTaskTypes::TASK_SIMPLE_STAND_STILL:
            if (pPed->m_pAttachToEntity)
            {
                pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
            }
            else
            {
                pNextSubTask = CreateFirstSubTask(pPed);
            }
            break;
        case CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED:
            pNextSubTask = CreateFirstSubTask(pPed);
            break;
        }
    }
    return pNextSubTask;
}

template <typename T>
CTask *CTaskComplexSeekEntity<T>::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask;
    m_scanTimer.Set(CTimer::GetTimeInMilliseconds(), m_iPeriod);
    if (m_iMaxSeekTime != -1)
        m_seekTimer.Set(CTimer::GetTimeInMilliseconds(), m_iMaxSeekTime);
    if (m_pEntity == NULL)
    {
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_TIRED, pPed);
    }
    else if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
    {
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    }
    else
    {
        CVector vSeekPos = ComputeSeekPos(pPed);
        CVector vecDiff;
        vecDiff.FromSubtract(pPed->GetPosition(), vSeekPos);
        vecDiff.z = 0.0f;
        const float f2 = vecDiff.MagnitudeSqr();
        if (f2 < m_fTargetRadius * m_fTargetRadius)
        {
            m_bAchievedSeekEntity = true;
            pPed->SetMoveState(PEDMOVE_STILL);
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEQUENCE, pPed);
        }
        else if (m_fGoToPointDistance != 0.0f)
        {
            if (f2 > m_fGoToPointDistance * m_fGoToPointDistance)
                pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
            else
                pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL, pPed);
        }
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
    }
    return pFirstSubTask;
}

template <typename T>
CTask *CTaskComplexSeekEntity<T>::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

template <typename T>
CTask *CTaskComplexSeekEntity<T>::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pSubTask = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
        break;
    case CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE:
        pSubTask =
            new CTaskComplexFollowNodeRoute(m_iMoveState, ComputeSeekPos(pPed), m_fTargetRadius, m_fSlowDownDistance,
                                            m_fFollowNodeThresholdHeightChange, false, -1, true);
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        pSubTask = new CTaskComplexGoToPointAndStandStill(m_iMoveState, ComputeSeekPos(pPed), m_fTargetRadius,
                                                          m_fSlowDownDistance, false, false);
        ((CTaskComplexGoToPointAndStandStill *)pSubTask)->SetTrackingEntity(m_bTrackingEntity);
        break;
    case CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY:
        pSubTask =
            new CTaskComplexTurnToFaceEntityOrCoord(m_pEntity, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                    CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pSubTask = new CTaskSimpleStandStill(2000, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_COMPLEX_SEQUENCE:
        pSubTask = new CTaskComplexSequence();
        if (m_bFaceEntityWhenDone)
        {
            ((CTaskComplexSequence *)pSubTask)
                ->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(m_pEntity,
                                                                  CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                                  CTaskSimpleAchieveHeading::ms_fHeadingTolerance));
        }
        ((CTaskComplexSequence *)pSubTask)->AddTask(new CTaskSimpleStandStill(100, false, false, 8.0f));
        break;
    case CTaskTypes::TASK_SIMPLE_TIRED:
        pSubTask = new CTaskSimpleTired(1000);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED:
        pSubTask = new CTaskSimpleCarDriveTimed(pPed->m_pMyVehicle, 2000);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

template <typename T>
CVector CTaskComplexSeekEntity<T>::ComputeSeekPos(const CPed *pPed) const
{
    CVector vSeekPos;
    m_entitySeekPosCalculator.ComputeEntitySeekPos(*pPed, *m_pEntity, vSeekPos);
    return vSeekPos;
}

template class CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>;

Bool8 CTheScripts::IsEntityWithinSearchLight(int32 ScriptSearchLightIndex, CEntity *pEntityToCheck)
{
    int32 ActualIndex;

    ActualIndex = GetActualScriptThingIndex(ScriptSearchLightIndex, SCRIPT_THING_SEARCHLIGHT);

    if (ActualIndex >= 0)
    {
        CVector EntityPos = pEntityToCheck->GetPosition();

        if (IsPointWithinSearchLight(EntityPos, ActualIndex))
        {
            return TRUE;
        }
    }

    return FALSE;
}

Bool8 CTheScripts::IsEntityWithinAnySearchLight(CEntity *pEntityToCheck, Int32 *pSearchLightIndex)
{
    Int32 ArrayIndex;

    *pSearchLightIndex = -1;

    CVector EntityPos = pEntityToCheck->GetPosition();

    for (ArrayIndex = 0; ArrayIndex < 8; ArrayIndex++)
    {
        if (ScriptSearchLightArray[ArrayIndex].bUsed)
        {
            if (IsPointWithinSearchLight(EntityPos, ArrayIndex))
            {
                *pSearchLightIndex = (ScriptSearchLightArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
                return TRUE;
            }
        }
    }

    return FALSE;
}

void CTheScripts::ProcessAllSearchLights()
{
    UInt8 loop;
    script_searchlight_struct *pSearchLight;
    CVector vecDiff, vecTranslation;
    float DistanceToPoint;

    for (loop = 0; loop < 8; loop++)
    {
        pSearchLight = &ScriptSearchLightArray[loop];
        if (pSearchLight->bUsed)
        {
            if (pSearchLight->SearchLightState & 0x80)
            {
                switch (pSearchLight->SearchLightState & ~0x80)
                {
                case SEARCHLIGHT_STATIONARY:
                    break;
                case SEARCHLIGHT_MOVING_TOWARDS_POINT1:
                    vecDiff = pSearchLight->SearchLightPoint1 - pSearchLight->SearchLightPointAt;
                    DistanceToPoint = vecDiff.Magnitude();
                    if (DistanceToPoint <= pSearchLight->MoveSpeed)
                    {
                        pSearchLight->SearchLightPointAt = pSearchLight->SearchLightPoint1;
                        pSearchLight->SearchLightState = 0x80 | SEARCHLIGHT_MOVING_TOWARDS_POINT2;
                    }
                    else
                    {
                        vecDiff.Normalise();
                        vecDiff *= pSearchLight->MoveSpeed;
                        pSearchLight->SearchLightPointAt += vecDiff;
                    }
                    break;
                case SEARCHLIGHT_MOVING_TOWARDS_POINT2:
                    vecDiff = pSearchLight->SearchLightPoint2 - pSearchLight->SearchLightPointAt;
                    DistanceToPoint = vecDiff.Magnitude();
                    if (DistanceToPoint <= pSearchLight->MoveSpeed)
                    {
                        pSearchLight->SearchLightPointAt = pSearchLight->SearchLightPoint2;
                        pSearchLight->SearchLightState = 0x80 | SEARCHLIGHT_MOVING_TOWARDS_POINT1;
                    }
                    else
                    {
                        vecDiff.Normalise();
                        vecDiff *= pSearchLight->MoveSpeed;
                        pSearchLight->SearchLightPointAt += vecDiff;
                    }
                    break;
                case SEARCHLIGHT_MOVING_TOWARDS_TARGET_ENTITY:
                    vecDiff = pSearchLight->pSearchLightTargetEntity->GetPosition() - pSearchLight->SearchLightPointAt;
                    DistanceToPoint = vecDiff.Magnitude();
                    if (DistanceToPoint <= pSearchLight->MoveSpeed)
                    {
                        pSearchLight->SearchLightPointAt = pSearchLight->pSearchLightTargetEntity->GetPosition();
                    }
                    else
                    {
                        vecDiff.Normalise();
                        vecDiff *= pSearchLight->MoveSpeed;
                        pSearchLight->SearchLightPointAt += vecDiff;
                    }
                    break;
                case SEARCHLIGHT_MOVING_TOWARDS_POINT1_TO_STOP:
                    vecDiff = pSearchLight->SearchLightPoint1 - pSearchLight->SearchLightPointAt;
                    DistanceToPoint = vecDiff.Magnitude();
                    if (DistanceToPoint <= pSearchLight->MoveSpeed)
                    {
                        pSearchLight->SearchLightPointAt = pSearchLight->SearchLightPoint1;
                        pSearchLight->SearchLightState = 0x80 | SEARCHLIGHT_STATIONARY;
                        pSearchLight->SearchLightPoint1.Set(0.0f, 0.0f, 0.0f);
                        pSearchLight->MoveSpeed = 0.0f;
                    }
                    else
                    {
                        vecDiff.Normalise();
                        vecDiff *= pSearchLight->MoveSpeed;
                        pSearchLight->SearchLightPointAt += vecDiff;
                    }
                    break;
                }

                if (pSearchLight->pSearchLightBulb)
                {
                    vecDiff = pSearchLight->SearchLightPointAt - pSearchLight->pSearchLightBulb->GetPosition();
                    vecDiff.Normalise();

                    float fRotZ = CMaths::ATan2(-vecDiff.x, vecDiff.y);
                    float fRotX = CMaths::ATan2(vecDiff.z, vecDiff.Magnitude2D());

                    // PC reads m_pMat without GetMatrix()'s allocation, here and below
                    vecTranslation = pSearchLight->pSearchLightBulb->m_pMat->GetTranslate();

                    pSearchLight->pSearchLightBulb->m_pMat->SetRotateX(fRotX);
                    pSearchLight->pSearchLightBulb->m_pMat->RotateZ(fRotZ);
                    pSearchLight->pSearchLightBulb->m_pMat->Translate(vecTranslation);
                    pSearchLight->pSearchLightBulb->UpdateRwMatrix();
                    pSearchLight->pSearchLightBulb->UpdateRwFrame();

                    pSearchLight->pSearchLightHousing->m_pMat->SetRotateX(fRotX);
                    pSearchLight->pSearchLightHousing->m_pMat->RotateZ(fRotZ);
                    pSearchLight->pSearchLightHousing->m_pMat->Translate(vecTranslation);
                    pSearchLight->pSearchLightHousing->UpdateRwMatrix();
                    pSearchLight->pSearchLightHousing->UpdateRwFrame();
                }
            }
        }
    }
}

void CTheScripts::RenderAllSearchLights()
{
    UInt8 loop;
    CEntity *pLightSource;

    for (loop = 0; loop < 8; loop++)
    {
        if (ScriptSearchLightArray[loop].bUsed)
        {
            pLightSource = ScriptSearchLightArray[loop].pSearchLightSourceEntity;
            if (pLightSource == NULL)
            {
                pLightSource = ScriptSearchLightArray[loop].pSearchLightBulb;
            }

            if (pLightSource == NULL)
            {
                CHeli::SearchLightCone(
                    534 + loop, ScriptSearchLightArray[loop].SearchLightSource,
                    ScriptSearchLightArray[loop].SearchLightPointAt, ScriptSearchLightArray[loop].Radius, 1.0f,
                    ScriptSearchLightArray[loop].bClipIfColliding, ScriptSearchLightArray[loop].bRenderGroundLight,
                    &ScriptSearchLightArray[loop].vecEllipseCentre, &ScriptSearchLightArray[loop].vecEllipseForward,
                    &ScriptSearchLightArray[loop].vecEllipseSide, true, ScriptSearchLightArray[loop].SourceRadius, 0.0f,
                    0.0f, 1.0f);
            }
            else
            {
                CVector vecSearchLightSource;
                vecSearchLightSource = ScriptSearchLightArray[loop].SearchLightSource;
                vecSearchLightSource = Multiply3x3(pLightSource->GetMatrix(), vecSearchLightSource);
                vecSearchLightSource += pLightSource->GetPosition();

                CHeli::SearchLightCone(
                    534 + loop, vecSearchLightSource, ScriptSearchLightArray[loop].SearchLightPointAt,
                    ScriptSearchLightArray[loop].Radius, 1.0f, ScriptSearchLightArray[loop].bClipIfColliding,
                    ScriptSearchLightArray[loop].bRenderGroundLight, &ScriptSearchLightArray[loop].vecEllipseCentre,
                    &ScriptSearchLightArray[loop].vecEllipseForward, &ScriptSearchLightArray[loop].vecEllipseSide, true,
                    ScriptSearchLightArray[loop].SourceRadius, 0.0f, 0.0f, 1.0f);
            }
        }
    }
}

int32 CTheScripts::AddScriptCheckpoint(float NewX, float NewY, float NewZ, float PointAtX, float PointAtY,
                                       float PointAtZ, float Size, int32 CheckpointType)
{
    UInt32 Index = 0, UniqueIndex;
    CVector vecSource, vecPointAt;
    UInt8 red, green, blue, alpha;

    // as in AddScriptEffectSystem, no found test: a full array writes past its end
    while ((ScriptCheckpointArray[Index].bUsed) && (Index < 20))
    {
        Index++;
    }

    ScriptCheckpointArray[Index].bUsed = TRUE;

    UniqueIndex = GetNewUniqueScriptThingIndex(Index, SCRIPT_THING_CHECKPOINT);

    vecSource = CVector(NewX, NewY, NewZ);
    vecPointAt = CVector(PointAtX, PointAtY, PointAtZ);

    // types 0-2 are tubes, 3-8 tori (drawn more transparent). PC's tube is (255, 0, 0, 32), where Android's
    // COLMISSIONTUBE has an alpha of 100
    switch (CheckpointType)
    {
    case 0:
    case 1:
    case 2:
        red = 255;
        green = 0;
        blue = 0;
        alpha = 32;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        red = 255;
        green = 0;
        blue = 0;
        alpha = 96;
        break;
    }

    CCheckpoint *pNewCheckpoint = CCheckpoints::PlaceMarker(UniqueIndex, CheckpointType, vecSource, vecPointAt, Size,
                                                            red, green, blue, alpha, 1024, 0.075f, 0);

    ScriptCheckpointArray[Index].pCheckpoint = pNewCheckpoint;

    NumberOfScriptCheckpoints++;

    return UniqueIndex;
}

void CTheScripts::RemoveScriptCheckpoint(int32 ScriptCheckpointIndex)
{
    int32 ActualIndex;

    ActualIndex = GetActualScriptThingIndex(ScriptCheckpointIndex, SCRIPT_THING_CHECKPOINT);

    if (ActualIndex != -1)
    {
        ScriptCheckpointArray[ActualIndex].bUsed = FALSE;

        if (ScriptCheckpointArray[ActualIndex].pCheckpoint)
        {
            CCheckpoints::DeleteCP(ScriptCheckpointArray[ActualIndex].pCheckpoint->m_nIdentifier,
                                   ScriptCheckpointArray[ActualIndex].pCheckpoint->m_nType);
        }
        ScriptCheckpointArray[ActualIndex].pCheckpoint = NULL;

        NumberOfScriptCheckpoints--;
    }
}

