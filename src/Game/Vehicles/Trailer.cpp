#include "Trailer.h"
#include "../Collision/ColLine.h"
#include "../Collision/ColModel.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../RwStuff/MemoryMgr.h"
#include "handlingMgr.h"

class CVehicleRecording
{
public:
    static bool IsPlaybackGoingOnForCar(CVehicle *pCar);
};

class CCollision
{
public:
    static int32 ProcessColModels(const CMatrix &matA, CColModel &colModelA, const CMatrix &matB, CColModel &colModelB,
                                  CColPoint *aColPoints, CColPoint *aLineColPoints, float *aLineRatios,
                                  bool bReturnAllCollisions);
};

// 0.04f / 10.0f in Android
extern float unk_c1cb28;

// Android has literals, but these are constants of this file: other files' 0.002f, 1.0f and so on are elsewhere, and two of
// these hold the same value
const float unk_871c10 = 1.0f;
const float unk_871c14 = 0.002f;
const float unk_871c18 = 0.002f;
const float unk_871c1c = 0.0005f;
const float unk_871c20 = -0.05f;

float CTrailer::m_fTrailerSuspensionForce = 1.5f;
float CTrailer::m_fTrailerDampingForce = 0.1f;

CTrailer::CTrailer(int nModelIndex, UInt8 CreatedBy)
    : CAutomobile(nModelIndex, CreatedBy, false)
{
    m_vehicleType = VEHICLE_TYPE_TRAILER;

    m_aSupportRatios[0] = 1.0f;
    m_aSupportRatios[1] = 1.0f;
    m_fSupportExtension = 1.0f;
    m_fSupportMinRatio = 1.0f;

    if (GetModelIndex() == 606 || GetModelIndex() == 607)
    {
        m_fSupportExtension = -1000.0f;
    }

    SetupSuspensionLines();

    SetStatus(STATUS_ABANDONED);
}

CTrailer::~CTrailer()
{
}

float TRAILER_TOWED_MINRATIO = 0.9f;


void CTrailer::ProcessControl()
{
    CAutomobile::ProcessControl();

    if (GetWasPostponed())
    {
        return;
    }

    if (m_fSupportExtension == -1000.0f)
    {
        return;
    }

    if (m_pTowingVehicle && m_fSupportExtension > 0.0f)
    {
        m_fSupportExtension = CMaths::Max(0.0f, m_fSupportExtension - CTimer::GetTimeStep() * unk_871c14);
    }
    else if (!m_pTowingVehicle && m_fSupportExtension < 1.0f)
    {
        if (m_fSupportExtension > 0.1f)
        {
            m_fSupportExtension = CMaths::Min(1.0f, m_fSupportExtension + CTimer::GetTimeStep() * unk_871c18);
        }
        else
        {
            m_fSupportExtension += CTimer::GetTimeStep() * unk_871c1c;
        }

        m_nNoOfStaticFrames = 0;
    }

    if (GetStatus() == 10 || GetStatus() == 11)
    {
        m_fSupportMinRatio = MAX(TRAILER_TOWED_MINRATIO, m_fSupportExtension);
    }
    else
    {
        m_fSupportMinRatio = m_fSupportExtension;
    }

    m_aSupportRatios[0] = m_fSupportMinRatio;
    m_aSupportRatios[1] = m_fSupportMinRatio;
}

void CTrailer::ResetSuspension()
{
    CAutomobile::ResetSuspension();

    m_aSupportRatios[0] = 1.0f;
    m_aSupportRatios[1] = 1.0f;

    if (m_pTowingVehicle && m_fSupportExtension > -1000.0f)
    {
        m_fSupportExtension = 0.0f;
    }
    else
    {
        m_fSupportExtension = 1.0f;
    }
}

bool CTrailer::GetTowHitchPos(CVector &vecResult, bool bGenericPosOk, CVehicle *pVeh)
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());

    vecResult = pModelInfo->GetPosnOnVehicle(VEHICLE_HOOKUP_POSN);

    if (pVeh && pVeh->GetModelIndex() == 525)
    {
        return false;
    }

    if (vecResult.x != 0.0f || vecResult.y != 0.0f || vecResult.z != 0.0f)
    {
        vecResult = GetMatrix() * vecResult;

        return true;
    }

    if (bGenericPosOk)
    {
        vecResult.x = 0.0f;
        vecResult.y = pModelInfo->GetColModel().GetBoundBoxMax().y + 1.0f;
        vecResult.z = 0.5f - m_fHeightAboveRoad;

        vecResult = GetMatrix() * vecResult;

        return true;
    }

    return false;
}

bool CTrailer::BreakTowLink()
{
    if (m_pTowingVehicle)
    {
        m_pTowingVehicle->m_VehicleAudioEntity.AddAudioEvent(114, 0.0f);
    }

    if (m_pTowingVehicle)
    {
        if (m_pTowingVehicle->m_pVehicleBeingTowed)
        {
            m_pTowingVehicle->m_pVehicleBeingTowed->CleanUpOldReference(
                (CEntity **)&m_pTowingVehicle->m_pVehicleBeingTowed);
            m_pTowingVehicle->m_pVehicleBeingTowed = NULL;
        }

        m_pTowingVehicle->CleanUpOldReference((CEntity **)&m_pTowingVehicle);
        m_pTowingVehicle = NULL;
    }

    if (GetStatus() == 10 || GetStatus() == 11)
    {
        SetStatus(STATUS_ABANDONED);

        return true;
    }

    return false;
}

float RELINK_TRAILER_DIFF_LIMIT_XY = 0.4f;
float RELINK_TRAILER_DIFF_LIMIT_Z = 1.0f;

void CTrailer::ScanForTowLink()
{
    if (m_pTowingVehicle)
    {
        return;
    }

    if (CVehicleRecording::IsPlaybackGoingOnForCar(this))
    {
        return;
    }

    if (GetModelIndex() == 610)
    {
        return;
    }

    CVector vecTowBarPos(0.0f, 0.0f, 0.0f), vecTowHitchPos(0.0f, 0.0f, 0.0f);

    if (GetTowHitchPos(vecTowHitchPos, false, this))
    {
        CEntity *ppResults[16];
        Int16 nNum, i;

        CWorld::FindObjectsInRange(vecTowHitchPos, 10.0f, true, &nNum, 16, ppResults, false, true, false, false, false);

        for (i = 0; i < nNum; i++)
        {
            CVehicle *pVehicle = (CVehicle *)ppResults[i];

            if (pVehicle != this && pVehicle->GetTowBarPos(vecTowBarPos, false, this))
            {
                CVector vecDiff = vecTowHitchPos - vecTowBarPos;

                if (vecDiff.Magnitude2D() < RELINK_TRAILER_DIFF_LIMIT_XY &&
                    CMaths::Abs(vecDiff.z) < RELINK_TRAILER_DIFF_LIMIT_Z)
                {
                    SetTowLink(pVehicle, false);

                    return;
                }
            }
        }
    }
}

bool CTrailer::ProcessAI(uint32 &nProcContFlags)
{
    bool nReturnValue = CAutomobile::ProcessAI(nProcContFlags);

    if (GetStatus() == STATUS_ABANDONED && (m_fSupportExtension > 0.5f || m_fSupportExtension == -1000.0f))
    {
        ScanForTowLink();
    }
    else if (GetStatus() == STATUS_TRAILER && m_pTowingVehicle)
    {
        if (m_fSupportExtension == -1000.0f)
        {
            float fHeadingDiff = m_pTowingVehicle->GetHeading();
            float fThisHeading = GetHeading();

            if (fHeadingDiff > fThisHeading + PI)
            {
                fHeadingDiff -= TWOPI;
            }
            else if (fHeadingDiff < fThisHeading - PI)
            {
                fHeadingDiff += TWOPI;
            }

            fHeadingDiff -= fThisHeading;
            SetSteerAngle(fHeadingDiff);
        }
        else
        {
            SetBrakePedal(m_pTowingVehicle->GetBrakePedal());
        }
    }

    return nReturnValue;
}

bool CTrailer::GetTowBarPos(CVector &vecResult, bool bGenericPosOk, CVehicle *pVeh)
{
    if (bGenericPosOk || GetModelIndex() == 606 || GetModelIndex() == 607)
    {
        vecResult.x = 0.0f;
        vecResult.y = CModelInfo::GetModelInfo(GetModelIndex())->GetColModel().GetBoundBoxMin().y - unk_871c20;
        vecResult.z = 0.5f - m_fHeightAboveRoad;

        vecResult = GetMatrix() * vecResult;

        return true;
    }

    return false;
}

bool CTrailer::SetTowLink(CVehicle *pTractor, bool bWarpPosition)
{
    if (!pTractor)
    {
        return false;
    }

    // the tow link inside the status test, with one `return false` after it: that keeps the original's copy of the
    // return where the status test fails, which the tractor's test and the hitch and tow bar's failures jump to
    if (GetStatus() == STATUS_PHYSICS || GetStatus() == 10 || GetStatus() == STATUS_ABANDONED)
    {
        SetStatus(10);

        m_pTowingVehicle = pTractor;
        m_pTowingVehicle->RegisterReference((CEntity **)&m_pTowingVehicle);

        pTractor->m_pVehicleBeingTowed = this;
        RegisterReference((CEntity **)&pTractor->m_pVehicleBeingTowed);

        RemoveFromMovingList();
        pTractor->RemoveFromMovingList();

        AddToMovingList();
        pTractor->AddToMovingList();

        if (bWarpPosition)
        {
            if (m_fSupportExtension > -1000.0f)
            {
                m_fSupportExtension = 0.0f;
            }

            SetHeading(pTractor->GetHeading());

            CVector vecTowBarPos(0.0f, 0.0f, 0.0f), vecTowHitchPos(0.0f, 0.0f, 0.0f);

            if (GetTowHitchPos(vecTowHitchPos, true, this) && pTractor->GetTowBarPos(vecTowBarPos, true, this))
            {
                vecTowHitchPos -= GetPosition();

                SetPosition(vecTowBarPos - vecTowHitchPos);

                SetMoveSpeed(pTractor->GetMoveSpeed());

                PlaceOnRoadProperly();
            }
            else
            {
                return false;
            }
        }
        else
        {
            pTractor->UpdateTractorLink(true, false);
        }

        pTractor->m_VehicleAudioEntity.AddAudioEvent(113, 0.0f);

        return true;
    }

    return false;
}

#ifdef NONMATCHING
// (colgap, 2026-11-15) Not a priority gap. tv684's free set is only ebx/ebp (visit free=50: rep movsd takes
// esi/edi/ecx, the loop's calls eax/ecx/edx), and `this` (316) and pColData (300) take both first, so it is dropped
// at 31 whatever its priority short of +270 - and kept in a register it would have no store at all, where the
// original stores it. The second pass's piece (id 50, prio 24, eax) covers the test's block and the if's block (pass
// 1, blk15-16), the memory part the loop, exactly as the original's code needs; only the store's place differs (at
// the def here, at the end of the register piece there). So the lever is how colour_spill_dropped_ranges (1074d99c)
// places a split range's store, not a use, def or block weight.
// (sweep10, 2026-11-15) Register model (#2451) on the colour log: tv684 (the test's load, which copy propagation makes
// one range with pParentFrame, the matrix copy and the parent's read) is dropped in the first round (prio 31, behind
// this and pColData) and coloured again as a split piece (id 50, prio 24, eax) over the if's own uses; its memory home
// is stored at its def, the test's block. The original's store comes after the parent's load, so its home is a range
// DEFINED in the if's block: a second range, not tv684's spill. None of the copies that could start one survives
// propagation: pParentFrame assigned after the parent's read (with the matrix and the parent read through
// m_aCarNodes[20]), set only when the parent is non-NULL, initialised from the member while the reads go through
// m_aCarNodes[20], or set again from it before the loop: all 25 bytes. The scheduler isn't it either (the store is
// already last in its region in both).
// (idasched, 2026-11-14) Not the scheduler's: a jump ends its region and is in it (C2 1075f2df), so nothing crosses
// the `je`; the store's block is decided before scheduling (ch21's spill below).
// (x8g, 2026-11-14) The matrix copy is RwMatrixCopy: the original's row for it (195) is one column at the statement's
// start, a macro's (W3), where `tempNodeMatrx = *RwFrameGetMatrix(...)` has two; same code, still 25 bytes. X7(c) has
// nothing to move here: tempNodeMatrx, the block's one escaping local, is declared first (190), ahead of pFrame (191)
// and pParentFrame (192). The DWARF lists no GetWheelScale in the last loop (Android's text calls it).
// (solo11, 2026-11-14) Written as the original's DWARF has it, still 25 bytes: one function-level `int16 i` (156,
// no lexical block, so not declared in either for) serves both loops, and in the support-frame block pParentFrame
// (192) holds m_aCarNodes[20] (r11 from the test's load on) while pFrame (191, r6) walks the parents (196 and 201
// read `pFrame = RwFrameGetParent(...)` by their columns): the other way round from Android's names here.
// (osched, 2026-11-13) Also 25 bytes: pFrame declared at the top of the function (with or without `= NULL`) and set
// in the if, the matrix copied from m_aCarNodes[20] before pFrame is set, pFrame and the parent declared before the
// matrix.
// (tinyV, 2026-11-12) Also no change: pFrame set after the parent is read (just ahead of the while), the matrix copy-
// initialised, the copy or the parent read through m_aCarNodes[20], a for with pFrame set in its init, #2019's
// bracketed Magnitude, and the statement generators (gp3b gen.py: brk, noret, isplit, ijoin, case, sink, hoist, tailin,
// tailout, else, flip, swap, lone, loopinc, move).
// the same but for one store's place (25 bytes): the original stores pFrame's slot just before the `je` of the while,
// after loading the parent, where this does it in the `if` above. A separate copy of pFrame, pParentFrame declared
// where it's set or set to NULL at its declaration, the parent read before the matrix copy, a for loop, `!= NULL` and
// 0 to 8 valued-local probes didn't move it. The Abs's sum in parentheses puts `pop edi` after `fsub st(3)` and
// `mov ecx, 4` after the `fld` of m_fTrailerSuspensionForce, as the original has them (38 bytes without)
// Also tried (2026-11-12): the loop with a break, as a for, as a do-while inside an if, with the pFrame test in its
// condition; pFrame set after the matrix copy or ahead of the if and tested there; brackets round every call of each
// inline in turn; a parentheses search with product terms (nr2/pg3.py): no change.
// (rgn, 2026-11-13) Not a scheduler region: the store of the tractor's pointer to [esp+1c] sits before the je in this
// build and after the rep movsd in the original, a move across a branch, and that block isn't capped.
// (ch21, 2026-11-13) The allocator log has the stored value as `tv684`, C2's shared copy of m_aCarNodes[20] (test,
// matrix, parent and pFrame are one range), spilled where it's loaded, so its store is in the test's block. The
// original's is in the next block, after the parent's load, so there the stored thing was defined inside the `if`.
// No change with the matrix and the parent both read through m_aCarNodes[20], or pFrame set after them (25); the loop's
// compare against m_aCarNodes[20] reloads the member each turn (416), so the original compares with a local.
void CTrailer::SetupSuspensionLines()
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
    CColModel &colModel = GetColModel();
    CCollisionData *pColData = colModel.GetCollisionData();

    if (m_fSupportExtension == -1000.0f)
    {
        CAutomobile::SetupSuspensionLines();
        return;
    }

    if (pColData->m_pLineArray == NULL)
    {
        pColData->m_nNoOfLines = 6;
        pColData->m_pLineArray = (CColLine *)CMemoryMgr::Malloc(6 * sizeof(CColLine), 0);
    }

    CVector posn;
    Int16 i;

    for (i = 0; i < 4; i++)
    {
        pModelInfo->GetWheelPosn(i, posn, false);

        m_aWheelSuspensionHeights[i] = posn.z;

        posn.z += pHandling->fSuspensionUpperLimit;
        pColData->m_pLineArray[i].m_vecStart = posn;

        posn.z += pHandling->fSuspensionLowerLimit - pHandling->fSuspensionUpperLimit - pModelInfo->m_wheelScale * 0.5f;
        pColData->m_pLineArray[i].m_vecEnd = posn;

        m_fSuspensionLength[i] = pHandling->fSuspensionUpperLimit - pHandling->fSuspensionLowerLimit;
        m_fLineLength[i] = pColData->m_pLineArray[i].m_vecStart.z - pColData->m_pLineArray[i].m_vecEnd.z;
    }

    if (pColData->m_pLineArray[0].m_vecEnd.z < colModel.GetBoundBox().m_vecMin.z)
    {
        colModel.GetBoundBox().m_vecMin.z = pColData->m_pLineArray[0].m_vecEnd.z;
    }

    float fMaxDist = MAX(colModel.GetBoundBox().m_vecMin.Magnitude(), colModel.GetBoundBox().m_vecMax.Magnitude());

    if (colModel.GetBoundRadius() < fMaxDist)
    {
        colModel.SetBoundRadius(fMaxDist);
    }

    if (m_aCarNodes[20])
    {
        RwMatrix tempNodeMatrx;
        RwFrame *pFrame;
        RwFrame *pParentFrame = m_aCarNodes[20];

        RwMatrixCopy(&tempNodeMatrx, RwFrameGetMatrix(pParentFrame));

        pFrame = RwFrameGetParent(pParentFrame);
        while (pFrame)
        {
            RwMatrixTransform(&tempNodeMatrx, RwFrameGetMatrix(pFrame), rwCOMBINEPOSTCONCAT);

            pFrame = RwFrameGetParent(pFrame);
            if (pFrame == pParentFrame)
            {
                pFrame = NULL;
            }
        }

        posn = CVector(tempNodeMatrx.pos);

        m_fSupportStartZ = posn.z;

        posn = colModel.GetBoundBox().m_vecMax;
    }
    else
    {
        posn = colModel.GetBoundBox().m_vecMax;
    }

    posn.x = colModel.GetBoundBox().m_vecMin.x;
    posn.z = colModel.GetBoundBox().m_vecMax.z;
    pColData->m_pLineArray[4].m_vecStart = posn;

    posn.z = colModel.GetBoundBox().m_vecMin.z;
    pColData->m_pLineArray[4].m_vecEnd = posn;

    posn.x = -1.0f * posn.x;
    posn.z = colModel.GetBoundBox().m_vecMax.z;
    pColData->m_pLineArray[5].m_vecStart = posn;

    posn.z = colModel.GetBoundBox().m_vecMin.z;
    pColData->m_pLineArray[5].m_vecEnd = posn;

    float fStart = pColData->m_pLineArray[0].m_vecStart.z;
    float fLength = m_fSuspensionLength[0];

    float fFracOnWheels =
        CMaths::Abs((pColData->m_pLineArray[0].m_vecStart.y + pColData->m_pLineArray[1].m_vecStart.y)) * 0.5f;
    fFracOnWheels = CMaths::Abs(pColData->m_pLineArray[4].m_vecStart.y) /
                    (CMaths::Abs(pColData->m_pLineArray[4].m_vecStart.y) + fFracOnWheels);

    m_fHeightAboveRoad = fLength * (1.0f - fFracOnWheels / (pHandling->fSuspensionForce * 4.0f)) +
                         (pModelInfo->m_wheelScale * 0.5f - fStart);

    m_fRearHeightAboveRoad = m_fHeightAboveRoad;

    fStart = pColData->m_pLineArray[4].m_vecStart.z;
    pColData->m_pLineArray[4].m_vecEnd.z =
        fStart - (fStart + m_fHeightAboveRoad) / (1.0f - (1.0f - fFracOnWheels) / (m_fTrailerSuspensionForce * 2.0f));
    pColData->m_pLineArray[5].m_vecEnd.z = pColData->m_pLineArray[4].m_vecEnd.z;

    for (i = 0; i < 4; i++)
    {
        m_aWheelSuspensionHeights[i] = pModelInfo->m_wheelScale * 0.5f - m_fHeightAboveRoad;
    }
}
#endif

void CTrailer::ProcessSuspension()
{
    CAutomobile::ProcessSuspension();

    if (m_fSupportExtension == -1000.0f)
    {
        return;
    }

    float aWheelSpringForces[2];
    CVector aSpeeds[2];
    CVector aOffsets[2];
    int i;

    for (i = 0; i < 2; i++)
    {
        aWheelSpringForces[i] = 0.0f;
        aSpeeds[i] = CVector(0.0f, 0.0f, 0.0f);
        aOffsets[i] = CVector(0.0f, 0.0f, 0.0f);
    }

    for (i = 0; i < 2; i++)
    {
        if (m_aSupportRatios[i] < m_fSupportMinRatio && m_fSupportMinRatio > 0.1f)
        {
            float fTempSupportRatio = m_aSupportRatios[i] / m_fSupportMinRatio;

            CVector vecDirn = -1.0f * GetMatrix().GetUp();

            aOffsets[i] = m_aSupportColPoints[i].GetPosition() - GetPosition();

            ApplySpringCollisionAlt(m_fTrailerSuspensionForce, vecDirn, aOffsets[i], fTempSupportRatio, 1.0f,
                                    m_aSupportColPoints[i].GetNormal(), aWheelSpringForces[i]);
        }
    }

    for (i = 0; i < 2; i++)
    {
        if (m_aSupportRatios[i] < m_fSupportMinRatio && m_fSupportMinRatio > 0.1f)
        {
            aSpeeds[i] = GetSpeed(aOffsets[i]);
        }
    }

    for (i = 0; i < 2; i++)
    {
        if (m_aSupportRatios[i] < m_fSupportMinRatio && m_fSupportMinRatio > 0.1f)
        {
            CVector vecDirn = -1.0f * GetMatrix().GetUp();

            if (m_aSupportColPoints[i].GetNormal().z > 0.35f)
            {
                vecDirn = -m_aSupportColPoints[i].GetNormal();
            }

            ApplySpringDampening(m_fTrailerDampingForce, aWheelSpringForces[i], vecDirn, aOffsets[i], aSpeeds[i]);
        }
    }

    if (GetStatus() != 10 && GetStatus() != 11)
    {
        uint8 tempWheelState[2];

        for (int i = 0; i < 2; i++)
        {
            tempWheelState[i] = Damage.GetWheelStatus(i);

            if (m_aSupportRatios[i] < m_fSupportMinRatio && m_fSupportMinRatio > 0.1f)
            {
                aSpeeds[i] = GetSpeed(aOffsets[i]);
                Damage.SetWheelStatus(i, 0);
            }
            else
            {
                Damage.SetWheelStatus(i, 2);
            }
        }

        float fAdhesiveScalar = unk_c1cb28 * pHandling->fTractionMultiplier * 0.25f;

        ProcessCarWheelPair(0, 1, 0.0f, aSpeeds, aOffsets, fAdhesiveScalar, 0.0f, 1000.0f, true);

        Damage.SetWheelStatus(0, tempWheelState[0]);
        Damage.SetWheelStatus(1, tempWheelState[1]);
    }
}

void CTrailer::PreRender()
{
    CAutomobile::PreRender();

    CColModel &colModel = CModelInfo::GetModelInfo(GetModelIndex())->GetColModel();
    CCollisionData *pColData = colModel.GetCollisionData();
    CMatrix matrix;
    CVector posn;

    if (m_aCarNodes[20] && pColData->m_nNoOfLines > 4 &&
        (m_vecMoveSpeed.x != 0.0f || m_vecMoveSpeed.y != 0.0f || m_vecMoveSpeed.z != 0.0 || m_vecTurnSpeed.x != 0.0f ||
         m_vecTurnSpeed.y != 0.0f || m_vecTurnSpeed.z != 0.0f || !m_nNoOfStaticFrames))
    {
        matrix.Attach(RwFrameGetMatrix(m_aCarNodes[20]), false);

        posn = matrix.GetTranslate();

        float fAveSupportRatio = 0.5f * (m_aSupportRatios[0] + m_aSupportRatios[1]);
        if (fAveSupportRatio > m_fSupportExtension)
        {
            fAveSupportRatio = m_fSupportExtension;
        }

        float fAvePosY = posn.y / pColData->m_pLineArray[4].m_vecStart.y;

        posn.z = pColData->m_pLineArray[4].m_vecStart.z +
                 fAveSupportRatio * (pColData->m_pLineArray[4].m_vecEnd.z - pColData->m_pLineArray[4].m_vecStart.z);
        posn.z = fAvePosY * posn.z - (1.0f - fAvePosY) * m_fHeightAboveRoad;

        if (posn.z > m_fSupportStartZ)
        {
            posn.z = m_fSupportStartZ;
        }

        matrix.SetTranslate(posn);
        matrix.UpdateRW();
    }

    if (GetModelIndex() == 610)
    {
        float fRotCarbAngle;

        if (PropRotate > TWOPI)
        {
            PropRotate -= TWOPI;
        }

        // One statement, as the original's line table has it (Trailer.cpp:453: PropRotate's store at column 30, the
        // subtraction at 43, the MAX's compare and the time step's product on the same line), with fRotCarbAngle
        // declared on its own line ahead of the TWOPI test (450) and passed as the angle
        fRotCarbAngle = PropRotate = PropRotate - MAX(0.0f, MIN(0.1f, DotProduct(m_vecMoveSpeed, GetMatrix().GetForward())))
                                                      * CTimer::GetTimeStep();
        SetComponentRotation(m_aCarNodes[21], 0, fRotCarbAngle, true);
    }
}

int32 CTrailer::ProcessEntityCollision(CEntity *pEntity, CColPoint *aColPoints)
{
    if (m_fSupportExtension == -1000.0f)
    {
        return CAutomobile::ProcessEntityCollision(pEntity, aColPoints);
    }

    if (GetStatus() != STATUS_SIMPLE)
    {
        m_nVehicleFlags.bVehicleColProcessed = true;
    }

    CColModel &colModel = GetColModel();
    CCollisionData *pColData = colModel.GetCollisionData();

    int32 nNoOfCollisions;
    int32 nNoOfWheelCollisions = 0;

    float aWheelRatios[6] = {m_aWheelRatios[0], m_aWheelRatios[1],   m_aWheelRatios[2],
                             m_aWheelRatios[3], m_aSupportRatios[0], m_aSupportRatios[1]};

    CColPoint aWheelColPoints[6];

    if (m_nPhysicalFlags.bSkipLineCol || m_nPhysicalFlags.bHalfSpeedCollision || pEntity->GetIsTypePed() ||
        pEntity->GetIsTypeVehicle())
    {
        pColData->m_nNoOfLines = 0;
    }

    int32 nNoOfTris = -1;
    int32 nOtherNoOfTris = -1;

    if (m_pTowingVehicle == pEntity || m_pVehicleBeingTowed == pEntity)
    {
        nNoOfTris = pColData->m_nNoOfTriangles;
        pColData->m_nNoOfTriangles = 0;

        nOtherNoOfTris = pEntity->GetColModel().GetCollisionData()->m_nNoOfTriangles;
        pEntity->GetColModel().GetCollisionData()->m_nNoOfTriangles = 0;
    }

    nNoOfCollisions = CCollision::ProcessColModels(GetMatrix(), colModel, pEntity->GetMatrix(), pEntity->GetColModel(),
                                                   aColPoints, aWheelColPoints, aWheelRatios, false);

    if (nNoOfTris >= 0)
    {
        pColData->m_nNoOfTriangles = nNoOfTris;
    }

    if (nOtherNoOfTris >= 0)
    {
        pEntity->GetColModel().GetCollisionData()->m_nNoOfTriangles = nOtherNoOfTris;
    }

    if (pColData->m_nNoOfLines == 0)
    {
        pColData->m_nNoOfLines = 6;
    }
    else
    {
        for (int32 i = 0; i < 4; i++)
        {
            if (aWheelRatios[i] < unk_871c10 && aWheelRatios[i] < m_aWheelRatios[i])
            {
                nNoOfWheelCollisions++;

                m_aWheelRatios[i] = aWheelRatios[i];
                m_aWheelColPoints[i] = aWheelColPoints[i];
                m_storedCollisionLighting[i] = m_aWheelColPoints[i].GetLightingB();

                if (pEntity->GetIsTypeVehicle() || pEntity->GetIsTypeObject())
                {
                    m_aGroundPhysicalPtrs[i] = (CPhysical *)pEntity;
                    pEntity->RegisterReference((CEntity **)&m_aGroundPhysicalPtrs[i]);

                    m_aGroundOffsets[i] = m_aWheelColPoints[i].GetPosition() - pEntity->GetPosition();
                }

                m_LastMaterialToHaveBeenStandingOn = m_aWheelColPoints[i].GetSurfaceTypeB();

                if (pEntity->GetIsTypeBuilding())
                {
                    pEntityWeAreOnForVisibilityCheck = pEntity;
                    m_nFlags.bTunnel = pEntity->m_nFlags.bTunnel;
                    m_nFlags.bTunnelTransition = pEntity->m_nFlags.bTunnelTransition;
                }
            }
        }

        // the support lines are 4 and 5
        for (int i = 0; i < 2; i++)
        {
            if (aWheelRatios[i + 4] < unk_871c10 && aWheelRatios[i + 4] < m_aSupportRatios[i])
            {
                nNoOfWheelCollisions++;

                m_aSupportRatios[i] = aWheelRatios[i + 4];
                m_aSupportColPoints[i] = aWheelColPoints[i + 4];
            }
        }
    }

    if (nNoOfCollisions > 0 || nNoOfWheelCollisions > 0)
    {
        AddCollisionRecord(pEntity);

        if (!pEntity->GetIsTypeBuilding())
        {
            ((CPhysical *)pEntity)->AddCollisionRecord(this);
        }

        if (nNoOfCollisions > 0)
        {
            if (pEntity->GetIsTypeBuilding() ||
                (pEntity->GetIsTypeObject() && ((CPhysical *)pEntity)->m_nPhysicalFlags.bInfiniteMass))
            {
                SetHasHitWall(true);
            }
        }
    }

    return nNoOfCollisions;
}
