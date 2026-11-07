#include <stdio.h>
#include "Boat.h"
#include "Heli.h"
#include "../Audio/AEVehicleAudioEntity.h"
#include "../Core/Camera.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Effects/fxSystem.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ClumpModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"

float CBoat::MAX_WAKE_LENGTH = 50.0f;
float CBoat::MIN_WAKE_INTERVAL = 2.0f;
float CBoat::WAKE_LIFETIME = 150.0f;
float fShapeLength = 0.4f;
float fShapeTime = 0.05f;
float fRangeMult = 0.6f;

CBoat *CBoat::apFrameWakeGeneratingBoats[4];

CBoat::~CBoat()
{
    if (m_fxSysEngFire)
    {
        m_fxSysEngFire->Kill();
        m_fxSysEngFire = NULL;
    }

    for (int32 i = 0; i < 2; i++)
    {
        if (m_fxSysProp[i])
        {
            m_fxSysProp[i]->Kill();
            m_fxSysProp[i] = NULL;
        }
    }

    m_VehicleAudioEntity.Terminate();
}

void CBoat::SetModelIndex(uint32 index)
{
    CVehicle::SetModelIndex(index);
    SetupModelNodes();
}

void CBoat::SetupModelNodes()
{
    for (int32 i = 0; i < 12; i++)
        m_aBoatNodes[i] = NULL;
    CClumpModelInfo::FillFrameArray((RpClump *)m_pRwObject, m_aBoatNodes);
}

void CBoat::GetComponentWorldPosition(int32 component, CVector &posn)
{
    // FAKEMATCH (#786): Android copies through CVector's RwV3d constructor
    posn = *(CVector *)RwMatrixGetPos(RwFrameGetLTM(m_aBoatNodes[component]));
}

bool CBoat::IsComponentPresent(int32 component) const
{
    return true;
}

void CBoat::DebugCode()
{
    if (FindPlayerVehicle(-1, false) == this && !CPad::GetPad(nPadNum)->GetStart() &&
        CPad::GetPad(0)->DPadLeftJustDown())
    {
        CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
        uint16 nHandlingIndex = pModelInfo->GetHandlingId();
        pHandling = mod_HandlingManager.GetPointer(nHandlingIndex);
        SetupModelNodes();
    }
}

void CBoat::Teleport(CVector NewCoors, Bool8 bClearOrientation)
{
    CWorld::Remove(this);

    SetPosition(NewCoors);
    if (bClearOrientation)
        SetOrientation(0.0f, 0.0f, 0.0f);

    SetMoveSpeed(0.0f, 0.0f, 0.0f);
    m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);

    CWorld::Add(this);
}

void CBoat::DisplayHandlingData()
{
    char szBuffer[64];

    sprintf(szBuffer, "Thrust %3.2f", pHandling->Transmission.m_fEngineAcceleration * pHandling->fMass);

    sprintf(szBuffer, "Rudder Angle  %3.2f", pHandling->fSteeringLock);
}

void CBoat::ModifyHandlingValue(const bool &bPlus)
{
    float fSign = -1.0f;

    if (bPlus)
        fSign = 1.0f;

    switch (nCurrentField)
    {
    case 4:
        pHandling->fSteeringLock += fSign;
        break;
    }
}

void CBoat::PruneWakeTrail()
{
    for (uint16 i = 0; i < 32; i++)
    {
        if (m_fWakePtCounters[i] > 0.0f)
        {
            if (m_fWakePtCounters[i] > CTimer::GetTimeStep())
            {
                m_fWakePtCounters[i] -= CTimer::GetTimeStep();
            }
            else
            {
                m_fWakePtCounters[i] = 0.0f;
                m_nNumWakeCoords = i;
                return;
            }
        }
        else
        {
            m_nNumWakeCoords = i;
            return;
        }
    }
}

bool CBoat::IsSectorAffectedByWake(CVector2D CentreCoords, float SemiSize, CBoat **apBoatList)
{
    UInt8 nFoundBoats = 0;
    CBoat *pBoat;
    float fRadius;

    if (apFrameWakeGeneratingBoats[0] == NULL)
        return false;

    for (int16 i = 0; i < 4; i++)
    {
        pBoat = apFrameWakeGeneratingBoats[i];
        if (pBoat == NULL)
            break;

        for (int16 j = 0; j < pBoat->m_nNumWakeCoords; j++)
        {
            fRadius = fShapeLength * j + fShapeTime * (WAKE_LIFETIME - pBoat->m_fWakePtCounters[j]);
            fRadius += SemiSize;
            if (CMaths::Abs(pBoat->m_vecWakeCoords[j].x - CentreCoords.x) < fRadius &&
                CMaths::Abs(pBoat->m_vecWakeCoords[j].y - CentreCoords.y) < fRadius)
            {
                apBoatList[nFoundBoats] = pBoat;
                // FAKEMATCH (#786): Android's has ++, and the original sets it to 1
                nFoundBoats = 1;
                break;
            }
        }
    }

    return nFoundBoats;
}

#ifdef NONMATCHING
// the two `x` factors of the distance are loaded the other way round: `[edx]`, then `[edi]`, where this has `[edi]` first
void CBoat::AddWakePoint(CVector pos)
{
    uint8 boatSpeed = m_vecMoveSpeed.Magnitude() * 100.0f;

    if (m_fWakePtCounters[0] <= 0.0f)
    {
        m_vecWakeCoords[0].x = pos.x;
        m_vecWakeCoords[0].y = pos.y;
        m_fWakeBoatSpeed[0] = boatSpeed;
        m_fWakePtCounters[0] = WAKE_LIFETIME;
        m_nNumWakeCoords = 1;
    }
    else if ((GetPosition().x - m_vecWakeCoords[0].x) * (GetPosition().x - m_vecWakeCoords[0].x) +
                 (GetPosition().y - m_vecWakeCoords[0].y) * (GetPosition().y - m_vecWakeCoords[0].y) >
             MIN_WAKE_INTERVAL * MIN_WAKE_INTERVAL)
    {
        uint16 i;
        if (GetStatus() == STATUS_PLAYER)
            i = MIN(m_nNumWakeCoords, 31);
        else if (VehicleCreatedBy == 2)
            i = MIN(m_nNumWakeCoords, 20);
        else
            i = MIN(m_nNumWakeCoords, 15);

        for (; i != 0; i--)
        {
            m_vecWakeCoords[i] = m_vecWakeCoords[i - 1];
            m_fWakePtCounters[i] = m_fWakePtCounters[i - 1];
            m_fWakeBoatSpeed[i] = m_fWakeBoatSpeed[i - 1];
        }

        m_vecWakeCoords[0].x = pos.x;
        m_vecWakeCoords[0].y = pos.y;
        m_fWakePtCounters[0] = WAKE_LIFETIME;
        m_fWakeBoatSpeed[0] = boatSpeed;

        if (m_nNumWakeCoords < 32)
            m_nNumWakeCoords++;
    }
}
#endif

#ifdef NONMATCHING
// the original clears the list with a zero in eax ahead of everything else, and is 0xf0 bytes shorter: not worked out yet
void CBoat::FillBoatList()
{
    int16 nBoats = 0;

    for (int32 i = 0; i < 4; i++)
        apFrameWakeGeneratingBoats[i] = NULL;

    float fCamX = TheCamera.GetPosition().x;
    float fCamY = TheCamera.GetPosition().y;

    float fFwdX = TheCamera.m_cameraMatrix.GetForward().x;
    float fFwdY = TheCamera.m_cameraMatrix.GetForward().y;
    float fFwdLen = CMaths::Sqrt(fFwdX * fFwdX + fFwdY * fFwdY);
    if (fFwdLen > 0.0f)
    {
        fFwdX /= fFwdLen;
        fFwdY /= fFwdLen;
    }

    int32 i = CPools::GetVehiclePool().GetSize();
    while (i--)
    {
        CVehicle *pVehicle = CPools::GetVehiclePool().GetSlot(i);

        if (pVehicle && pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BOAT && ((CBoat *)pVehicle)->m_nNumWakeCoords)
        {
            float dx = pVehicle->GetPosition().x - fCamX;
            float dy = pVehicle->GetPosition().y - fCamY;
            float fDot = fFwdX * dx + fFwdY * dy;

            if (fDot <= 100.0f && fDot >= -15.0f && dx * dx + dy * dy <= 6400.0f)
            {
                if (nBoats < 4)
                {
                    apFrameWakeGeneratingBoats[nBoats] = (CBoat *)pVehicle;
                    nBoats++;
                }
                else
                {
                    int32 nClosest = -1;
                    float fClosest = 999999.9f;

                    for (int32 j = 0; j < 4; j++)
                    {
                        float dxj = apFrameWakeGeneratingBoats[j]->GetPosition().x - fCamX;
                        float dyj = apFrameWakeGeneratingBoats[j]->GetPosition().y - fCamY;
                        float fDist = dxj * dxj + dyj * dyj;
                        if (fDist < fClosest)
                        {
                            fClosest = fDist;
                            nClosest = j;
                        }
                    }

                    if (nClosest != -1 && (dx * dx + dy * dy < fClosest || pVehicle->GetStatus() == STATUS_PLAYER))
                        apFrameWakeGeneratingBoats[nClosest] = (CBoat *)pVehicle;
                }
            }
        }
    }
}
#endif

float CVehicle::GetHeightAboveRoad() const
{
    return -1.0f * CModelInfo::GetModelInfo(GetModelIndex())->GetColModel().GetBoundBoxMin().z;
}

float fTimeMult = 1.2f / CBoat::WAKE_LIFETIME;
static int16 nWakeSkipCounters[4];
static int16 nWakeSkipCounterVertex[4];

float CBoat::IsVertexAffectedByWake(CVector Coords, CBoat *pBoat, int16 nWakeQuadrant, bool bForceCheck)
{
    float fRadius, fRadiusSqr;
    float xdiff, ydiff;
    float fRangeSqr;
    float fRangeDiffApprox;

    if (bForceCheck)
    {
        nWakeSkipCounters[nWakeQuadrant] = 0;
        nWakeSkipCounterVertex[nWakeQuadrant] = 8;
    }
    else if (nWakeSkipCounters[nWakeQuadrant] > 0)
    {
        return 0.0f;
    }

    for (int16 j = 0; j < pBoat->m_nNumWakeCoords; j++)
    {
        fRadius = fShapeLength * j + fShapeTime * (WAKE_LIFETIME - pBoat->m_fWakePtCounters[j]);
        fRadiusSqr = fRadius * fRadius;

        xdiff = pBoat->m_vecWakeCoords[j].x - Coords.x;
        ydiff = pBoat->m_vecWakeCoords[j].y - Coords.y;

        fRangeSqr = xdiff * xdiff + ydiff * ydiff;
        if (fRangeSqr < fRadiusSqr)
        {
            nWakeSkipCounterVertex[nWakeQuadrant] = 0;
            return 1.0f - CMaths::Min(1.0f, CMaths::Sqrt(fRangeSqr / fRadiusSqr) * fRangeMult +
                                  fTimeMult * (WAKE_LIFETIME - pBoat->m_fWakePtCounters[j]));
        }

        fRangeDiffApprox = fRangeSqr - fRadiusSqr;
        if (fRangeDiffApprox > 20.0f)
            nWakeSkipCounterVertex[nWakeQuadrant] =
                nWakeSkipCounterVertex[nWakeQuadrant] > 3 ? 3 : nWakeSkipCounterVertex[nWakeQuadrant];
        else if (fRangeDiffApprox > 10.0f)
            nWakeSkipCounterVertex[nWakeQuadrant] =
                nWakeSkipCounterVertex[nWakeQuadrant] > 2 ? 2 : nWakeSkipCounterVertex[nWakeQuadrant];
    }

    return 0.0f;
}

void CBoat::CheckForSkippingCalculations()
{
    for (int16 i = 0; i < 4; i++)
    {
        if (nWakeSkipCounterVertex[i] > 0 && nWakeSkipCounterVertex[i] < 8)
        {
            nWakeSkipCounters[i] = MAX(nWakeSkipCounterVertex[i], nWakeSkipCounters[i] - 1);
        }
        else if (nWakeSkipCounters[i] > 0)
        {
            nWakeSkipCounters[i] -= 1;
        }

        nWakeSkipCounterVertex[i] = 8;
    }
}
