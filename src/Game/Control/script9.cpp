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

#ifdef NONMATCHING
// cl inlines CreateSubTask at the calls whose constant type folds its switch (the logging compiler scores them -76 to
// 9), and the original calls it at each; the original inlines ComputeSeekPos here, which cl's default limits refuse
// (weighted 102). The rest is the original's: PC creates TASK_FINISHED's (NULL) subtask where Android leaves NULL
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
            CVector vSeekPos = ComputeSeekPos(pPed);
            CVector vDiff;
            vDiff.FromSubtract(pPed->GetPosition(), vSeekPos);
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
#endif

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

#ifdef NONMATCHING
// matches with /d2inlS100: the original inlines CTaskSimpleCarDriveTimed's constructor and ComputeSeekPos, which the
// default limits refuse (weighted 80 and 393 against 74); it then needs ebx for 0 and a bigger frame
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
#endif

template <typename T>
CVector CTaskComplexSeekEntity<T>::ComputeSeekPos(const CPed *pPed) const
{
    CVector vSeekPos;
    m_entitySeekPosCalculator.ComputeEntitySeekPos(*pPed, *m_pEntity, vSeekPos);
    return vSeekPos;
}

// stand-ins for ProcessCommands1700To1799's uses, while that's in asm: its new instantiates the vtable's members, and
// it calls these two inlines. The constructor also brings CEntitySeekPosCalculatorRadiusAngleOffset's default
// constructor and destructor out of line, as the original's copies at 492f20 and 492f60 are
template CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CTaskComplexSeekEntity(
    CEntity *, const int, const int, const float, const float, const float, const bool8, const bool8);
template CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::~CTaskComplexSeekEntity();
template CTask *CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::Clone() const;
template int CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::GetTaskType() const;
template bool CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::MakeAbortable(CPed *, const int,
                                                                                                const CEvent *);
#ifdef NONMATCHING
template CTask *CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CreateNextSubTask(CPed *);
#endif
template CTask *CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CreateFirstSubTask(CPed *);
template void CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::SetMoveState(const int);
template void CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::SetEntitySeekPosCalculator(
    const CEntitySeekPosCalculatorRadiusAngleOffset &);

#ifdef NONMATCHING
// the original pads the loop with the 3-byte lea esp, [esp] (8d 24 24) where cl writes the 4-byte form (8d 64 24 00),
// one of the copy protection's rewrites, so every later byte is one off. The rest is the same
int32 CTheScripts::AddScriptEffectSystem(FxSystem_c *pNewFXSystem)
{
    UInt32 Index = 0;

    // the slot search has no found test: a full array writes past its end
    while ((ScriptEffectSystemArray[Index].bUsed) && (Index < 32))
    {
        Index++;
    }

    ScriptEffectSystemArray[Index].bUsed = TRUE;
    ScriptEffectSystemArray[Index].pFXSystem = pNewFXSystem;

    return GetNewUniqueScriptThingIndex(Index, SCRIPT_THING_EFFECT_SYSTEM);
}
#endif

void CTheScripts::RemoveScriptEffectSystem(int32 ScriptEffectSystemIndex)
{
    int32 ActualIndex;

    ActualIndex = GetActualScriptThingIndex(ScriptEffectSystemIndex, SCRIPT_THING_EFFECT_SYSTEM);

    if (ActualIndex != -1)
    {
        ScriptEffectSystemArray[ActualIndex].bUsed = FALSE;
        ScriptEffectSystemArray[ActualIndex].pFXSystem = NULL;
    }
}

#ifdef NONMATCHING
// the original encodes cmp al, bl as 38 d8 where cl writes 3a c3, one of the copy protection's rewrites. The rest
// is the same
int32 CTheScripts::AddScriptSearchLight(float NewSourceX, float NewSourceY, float NewSourceZ, CEntity *pSourceEntity,
                                        float NewPointAtX, float NewPointAtY, float NewPointAtZ, float NewRadius,
                                        float NewSourceRadius)
{
    UInt32 Index = 0;

    // as in AddScriptEffectSystem, no found test: a full array writes past its end
    while ((ScriptSearchLightArray[Index].bUsed) && (Index < 8))
    {
        Index++;
    }

    ScriptSearchLightArray[Index].bUsed = TRUE;
    ScriptSearchLightArray[Index].bClipIfColliding = FALSE;
    ScriptSearchLightArray[Index].bRenderGroundLight = TRUE;
    ScriptSearchLightArray[Index].SearchLightState = 0x80 | SEARCHLIGHT_STATIONARY;
    ScriptSearchLightArray[Index].SearchLightSource.Set(NewSourceX, NewSourceY, NewSourceZ);
    ScriptSearchLightArray[Index].SearchLightPointAt.Set(NewPointAtX, NewPointAtY, NewPointAtZ);
    ScriptSearchLightArray[Index].Radius = NewRadius;
    ScriptSearchLightArray[Index].SourceRadius = NewSourceRadius;
    ScriptSearchLightArray[Index].SearchLightPoint1.Set(0.0f, 0.0f, 0.0f);
    ScriptSearchLightArray[Index].SearchLightPoint2.Set(0.0f, 0.0f, 0.0f);
    ScriptSearchLightArray[Index].MoveSpeed = 0.0f;

    if (ScriptSearchLightArray[Index].pSearchLightTargetEntity)
    {
        ScriptSearchLightArray[Index].pSearchLightTargetEntity->CleanUpOldReference(
            &ScriptSearchLightArray[Index].pSearchLightTargetEntity);
    }
    ScriptSearchLightArray[Index].pSearchLightTargetEntity = NULL;

    if (ScriptSearchLightArray[Index].pSearchLightSourceEntity)
    {
        ScriptSearchLightArray[Index].pSearchLightSourceEntity->CleanUpOldReference(
            &ScriptSearchLightArray[Index].pSearchLightSourceEntity);
    }
    ScriptSearchLightArray[Index].pSearchLightSourceEntity = pSourceEntity;
    if (pSourceEntity)
    {
        pSourceEntity->RegisterReference(&ScriptSearchLightArray[Index].pSearchLightSourceEntity);
    }

    if (ScriptSearchLightArray[Index].pSearchLightBase)
    {
        ScriptSearchLightArray[Index].pSearchLightBase->CleanUpOldReference(
            (CEntity **)&ScriptSearchLightArray[Index].pSearchLightBase);
    }
    ScriptSearchLightArray[Index].pSearchLightBase = NULL;
    if (ScriptSearchLightArray[Index].pSearchLightHousing)
    {
        ScriptSearchLightArray[Index].pSearchLightHousing->CleanUpOldReference(
            (CEntity **)&ScriptSearchLightArray[Index].pSearchLightHousing);
    }
    ScriptSearchLightArray[Index].pSearchLightHousing = NULL;
    if (ScriptSearchLightArray[Index].pSearchLightBulb)
    {
        ScriptSearchLightArray[Index].pSearchLightBulb->CleanUpOldReference(
            (CEntity **)&ScriptSearchLightArray[Index].pSearchLightBulb);
    }
    ScriptSearchLightArray[Index].pSearchLightBulb = NULL;

    NumberOfScriptSearchLights++;

    return GetNewUniqueScriptThingIndex(Index, SCRIPT_THING_SEARCHLIGHT);
}
#endif

void CTheScripts::RemoveScriptSearchLight(int32 ScriptSearchLightIndex)
{
    int32 ActualIndex;

    ActualIndex = GetActualScriptThingIndex(ScriptSearchLightIndex, SCRIPT_THING_SEARCHLIGHT);

    if (ActualIndex != -1)
    {
        ScriptSearchLightArray[ActualIndex].bUsed = FALSE;
        ScriptSearchLightArray[ActualIndex].bClipIfColliding = FALSE;
        ScriptSearchLightArray[ActualIndex].bRenderGroundLight = TRUE;
        ScriptSearchLightArray[ActualIndex].SearchLightState = 0;
        ScriptSearchLightArray[ActualIndex].SearchLightSource.Set(0.0f, 0.0f, 0.0f);
        ScriptSearchLightArray[ActualIndex].SearchLightPointAt.Set(0.0f, 0.0f, 0.0f);
        ScriptSearchLightArray[ActualIndex].Radius = 0.0f;
        ScriptSearchLightArray[ActualIndex].SourceRadius = 0.0f;
        ScriptSearchLightArray[ActualIndex].SearchLightPoint1.Set(0.0f, 0.0f, 0.0f);
        ScriptSearchLightArray[ActualIndex].SearchLightPoint2.Set(0.0f, 0.0f, 0.0f);
        ScriptSearchLightArray[ActualIndex].MoveSpeed = 0.0f;

        if (ScriptSearchLightArray[ActualIndex].pSearchLightTargetEntity)
        {
            ScriptSearchLightArray[ActualIndex].pSearchLightTargetEntity->CleanUpOldReference(
                &ScriptSearchLightArray[ActualIndex].pSearchLightTargetEntity);
        }
        ScriptSearchLightArray[ActualIndex].pSearchLightTargetEntity = NULL;
        if (ScriptSearchLightArray[ActualIndex].pSearchLightSourceEntity)
        {
            ScriptSearchLightArray[ActualIndex].pSearchLightSourceEntity->CleanUpOldReference(
                &ScriptSearchLightArray[ActualIndex].pSearchLightSourceEntity);
        }
        ScriptSearchLightArray[ActualIndex].pSearchLightSourceEntity = NULL;
        if (ScriptSearchLightArray[ActualIndex].pSearchLightBase)
        {
            ScriptSearchLightArray[ActualIndex].pSearchLightBase->CleanUpOldReference(
                (CEntity **)&ScriptSearchLightArray[ActualIndex].pSearchLightBase);
        }
        ScriptSearchLightArray[ActualIndex].pSearchLightBase = NULL;
        if (ScriptSearchLightArray[ActualIndex].pSearchLightHousing)
        {
            ScriptSearchLightArray[ActualIndex].pSearchLightHousing->CleanUpOldReference(
                (CEntity **)&ScriptSearchLightArray[ActualIndex].pSearchLightHousing);
        }
        ScriptSearchLightArray[ActualIndex].pSearchLightHousing = NULL;
        if (ScriptSearchLightArray[ActualIndex].pSearchLightBulb)
        {
            ScriptSearchLightArray[ActualIndex].pSearchLightBulb->CleanUpOldReference(
                (CEntity **)&ScriptSearchLightArray[ActualIndex].pSearchLightBulb);
        }
        ScriptSearchLightArray[ActualIndex].pSearchLightBulb = NULL;

        NumberOfScriptSearchLights--;
    }
}

Bool8 CTheScripts::IsPointWithinSearchLight(CVector &Position, Int32 ActualSearchlightIndex)
{
    CVector ForwardEllipseUnitVector, SideEllipseUnitVector, vecCentreOfEllipseToPoint;
    float fLengthOfForwardVector, fLengthOfSideVector;
    float ComponentOfVectorAlongForward, ComponentOfVectorAlongSide;

    Bool8 ReturnValue = FALSE;

    ForwardEllipseUnitVector = ScriptSearchLightArray[ActualSearchlightIndex].vecEllipseForward;
    SideEllipseUnitVector = ScriptSearchLightArray[ActualSearchlightIndex].vecEllipseSide;

    fLengthOfForwardVector = ForwardEllipseUnitVector.NormaliseAndMag();
    fLengthOfSideVector = SideEllipseUnitVector.NormaliseAndMag();

    vecCentreOfEllipseToPoint = Position - ScriptSearchLightArray[ActualSearchlightIndex].vecEllipseCentre;
    ComponentOfVectorAlongForward = DotProduct(vecCentreOfEllipseToPoint, ForwardEllipseUnitVector);
    ComponentOfVectorAlongSide = DotProduct(vecCentreOfEllipseToPoint, SideEllipseUnitVector);

    ComponentOfVectorAlongForward /= fLengthOfForwardVector;
    ComponentOfVectorAlongSide /= fLengthOfSideVector;

    if (ComponentOfVectorAlongForward * ComponentOfVectorAlongForward +
            ComponentOfVectorAlongSide * ComponentOfVectorAlongSide <=
        1.0f)
    {
        ReturnValue = TRUE;
    }

    return ReturnValue;
}

#ifdef NONMATCHING
// the original loads x, y and z of the position before storing them, and encodes [esp] without a displacement
// byte; cl stores y before loading z, and writes [esp + 0]. The rest is the same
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
#endif

#ifdef NONMATCHING
// the original loads x, y and z of the position before storing any (into the variable whose address goes to
// IsPointWithinSearchLight); cl stores each as it loads it. The rest is the same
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
#endif

#ifdef NONMATCHING
// the original stores SearchLightPoint2.y two instructions earlier, ahead of the faddp and fxch of the second distance;
// the rest is the same. Setting the points before working out the distances is further off
void CTheScripts::MoveSearchLightBetweenTwoPoints(int32 ScriptSearchLightIndex, float X1, float Y1, float Z1, float X2,
                                                  float Y2, float Z2, float Speed)
{
    int32 ActualIndex;
    script_searchlight_struct *pSearchLight;
    float XDiff, YDiff, DistanceToPoint1Sqr, DistanceToPoint2Sqr;

    ActualIndex = GetActualScriptThingIndex(ScriptSearchLightIndex, SCRIPT_THING_SEARCHLIGHT);

    if (ActualIndex >= 0)
    {
        pSearchLight = &ScriptSearchLightArray[ActualIndex];

        XDiff = pSearchLight->SearchLightPointAt.x - X1;
        YDiff = pSearchLight->SearchLightPointAt.y - Y1;
        DistanceToPoint1Sqr = XDiff * XDiff + YDiff * YDiff;

        XDiff = pSearchLight->SearchLightPointAt.x - X2;
        YDiff = pSearchLight->SearchLightPointAt.y - Y2;
        DistanceToPoint2Sqr = XDiff * XDiff + YDiff * YDiff;

        pSearchLight->SearchLightPoint1.Set(X1, Y1, Z1);
        pSearchLight->SearchLightPoint2.Set(X2, Y2, Z2);

        if (DistanceToPoint1Sqr <= DistanceToPoint2Sqr)
        {
            pSearchLight->SearchLightState = 0x80 | SEARCHLIGHT_MOVING_TOWARDS_POINT1;
        }
        else
        {
            pSearchLight->SearchLightState = 0x80 | SEARCHLIGHT_MOVING_TOWARDS_POINT2;
        }

        pSearchLight->MoveSpeed = Speed;

        if (pSearchLight->pSearchLightTargetEntity)
        {
            pSearchLight->pSearchLightTargetEntity->CleanUpOldReference(&pSearchLight->pSearchLightTargetEntity);
        }
        pSearchLight->pSearchLightTargetEntity = NULL;
    }
}
#endif

void CTheScripts::MoveSearchLightToEntity(int32 ScriptSearchLightIndex, CEntity *pNewSearchLightTargetEntity,
                                          float Speed)
{
    int32 ActualIndex;
    script_searchlight_struct *pSearchLight;

    ActualIndex = GetActualScriptThingIndex(ScriptSearchLightIndex, SCRIPT_THING_SEARCHLIGHT);

    if (ActualIndex >= 0)
    {
        pSearchLight = &ScriptSearchLightArray[ActualIndex];

        pSearchLight->SearchLightState = 0x80 | SEARCHLIGHT_MOVING_TOWARDS_TARGET_ENTITY;
        pSearchLight->SearchLightPoint1.Set(0.0f, 0.0f, 0.0f);
        pSearchLight->SearchLightPoint2.Set(0.0f, 0.0f, 0.0f);
        pSearchLight->MoveSpeed = Speed;

        if (pSearchLight->pSearchLightTargetEntity)
        {
            pSearchLight->pSearchLightTargetEntity->CleanUpOldReference(&pSearchLight->pSearchLightTargetEntity);
        }
        pSearchLight->pSearchLightTargetEntity = pNewSearchLightTargetEntity;
        pNewSearchLightTargetEntity->RegisterReference(&pSearchLight->pSearchLightTargetEntity);
    }
}

void CTheScripts::MoveSearchLightToPointAndStop(int32 ScriptSearchLightIndex, float X1, float Y1, float Z1, float Speed)
{
    int32 ActualIndex;
    script_searchlight_struct *pSearchLight;

    ActualIndex = GetActualScriptThingIndex(ScriptSearchLightIndex, SCRIPT_THING_SEARCHLIGHT);

    if (ActualIndex >= 0)
    {
        pSearchLight = &ScriptSearchLightArray[ActualIndex];

        pSearchLight->SearchLightPoint1.Set(X1, Y1, Z1);
        pSearchLight->SearchLightPoint2.Set(0.0f, 0.0f, 0.0f);
        pSearchLight->SearchLightState = 0x80 | SEARCHLIGHT_MOVING_TOWARDS_POINT1_TO_STOP;
        pSearchLight->MoveSpeed = Speed;

        if (pSearchLight->pSearchLightTargetEntity)
        {
            pSearchLight->pSearchLightTargetEntity->CleanUpOldReference(&pSearchLight->pSearchLightTargetEntity);
        }
        pSearchLight->pSearchLightTargetEntity = NULL;
    }
}

void CTheScripts::AttachSearchlightToSearchlightObject(int32 ScriptSearchLightIndex, CObject *pBaseObject,
                                                       CObject *pHousingObject, CObject *pBulbObject, float OffsetX,
                                                       float OffsetY, float OffsetZ)
{
    int32 ActualIndex;
    script_searchlight_struct *pSearchLight;

    ActualIndex = GetActualScriptThingIndex(ScriptSearchLightIndex, SCRIPT_THING_SEARCHLIGHT);

    if (ActualIndex >= 0)
    {
        pSearchLight = &ScriptSearchLightArray[ActualIndex];

        pSearchLight->SearchLightSource.Set(OffsetX, OffsetY, OffsetZ);

        if (pSearchLight->pSearchLightSourceEntity)
        {
            pSearchLight->pSearchLightSourceEntity->CleanUpOldReference(&pSearchLight->pSearchLightSourceEntity);
        }
        pSearchLight->pSearchLightSourceEntity = NULL;

        if (pSearchLight->pSearchLightBase)
        {
            pSearchLight->pSearchLightBase->CleanUpOldReference((CEntity **)&pSearchLight->pSearchLightBase);
        }
        pSearchLight->pSearchLightBase = pBaseObject;
        if (pBaseObject)
        {
            pBaseObject->RegisterReference((CEntity **)&pSearchLight->pSearchLightBase);
        }

        if (pSearchLight->pSearchLightHousing)
        {
            pSearchLight->pSearchLightHousing->CleanUpOldReference((CEntity **)&pSearchLight->pSearchLightHousing);
        }
        pSearchLight->pSearchLightHousing = pHousingObject;
        if (pHousingObject)
        {
            pHousingObject->RegisterReference((CEntity **)&pSearchLight->pSearchLightHousing);
        }

        if (pSearchLight->pSearchLightBulb)
        {
            pSearchLight->pSearchLightBulb->CleanUpOldReference((CEntity **)&pSearchLight->pSearchLightBulb);
        }
        pSearchLight->pSearchLightBulb = pBulbObject;
        if (pBulbObject)
        {
            pBulbObject->RegisterReference((CEntity **)&pSearchLight->pSearchLightBulb);
        }
    }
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

#ifdef NONMATCHING
// the original stores the source's x, y and z before reading pLightSource's matrix pointer; cl stores z, reads
// it and then stores x and y. The rest is the same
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
                CVector vecSearchLightSource = ScriptSearchLightArray[loop].SearchLightSource;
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
#endif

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

