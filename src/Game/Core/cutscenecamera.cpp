#include "Camera.h"
#include "FileLoader.h"
#include "Timer.h"
#include "../Maths/Maths.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

float MAX_CUTJUMP_TIME = 32.0f;

void CCamera::LoadPathSplines(int32 fid)
{
    DeleteCutSceneCamDataMemory();

    int32 loading = -1;
    bool finished = true;
    int32 num = 0;
    float *pData;
    char *pLine;
    char *pToken;

    while ((pLine = CFileLoader::LoadLine(fid)) != NULL)
    {
        if (*pLine == '#' || *pLine == '\0')
            continue;

        if (num == 0)
        {
            if (finished)
            {
                loading++;
                if (loading > 3)
                    break;

                sscanf(pLine, "%d", &num);
                if (loading == 0 || loading == 1)
                    m_arrPathArray[loading].m_arr_PathData = new float[num * 4 + 1];
                else
                    m_arrPathArray[loading].m_arr_PathData = new float[num * 10 + 1];

                m_arrPathArray[loading].m_arr_PathData[0] = num;
                pData = &m_arrPathArray[loading].m_arr_PathData[1];
                finished = false;
            }
            else
            {
                if (*pLine == ';')
                    finished = true;
            }
        }
        else
        {
            num--;

            pToken = strtok(pLine, ", \t");
            while (pToken)
            {
                *pData = atof(pToken);
                pData++;
                pToken = strtok(NULL, ", \t");
            }
        }
    }
}

void FindSplinePathPositionVector(CVector *pResult, float *pPath, float Timer, UInt32 &ArrayMarker)
{
    float TimerFraction;
    float PsuedoTime;
    UInt32 PointsInPath = pPath[0];
    CVector VectorDiff;

    float TimeBetClosestPoints = (pPath[ArrayMarker] - pPath[ArrayMarker - 10]) * 1000.0f;
    float TotalFinishTime = pPath[PointsInPath * 10 - 9] * 1000.0f;

    if (Timer < TotalFinishTime)
    {
        bool NotAtEnd = true;
        if ((ArrayMarker - 1) / 10 > PointsInPath)
        {
            NotAtEnd = false;
            ArrayMarker = (PointsInPath - 1) * 10 + 1;
        }

        if (TimeBetClosestPoints <= MAX_CUTJUMP_TIME && NotAtEnd == true)
        {
            ArrayMarker += 10;
            if ((ArrayMarker - 1) / 10 > PointsInPath)
                ArrayMarker = (PointsInPath - 1) * 10 + 1;
        }
    }

    PsuedoTime = pPath[ArrayMarker - 10] * 1000.0f;
    TimerFraction = (Timer - PsuedoTime) / TimeBetClosestPoints;
    if (TimerFraction > 1.0f)
        TimerFraction = 1.0f;
    else if (TimerFraction < 0.0f)
        TimerFraction = 0.0f;

    if (Timer > TotalFinishTime)
        TimerFraction = 1.0f;

    CVector VPrev;
    VPrev.x = pPath[ArrayMarker - 9];
    VPrev.y = pPath[ArrayMarker - 8];
    VPrev.z = pPath[ArrayMarker - 7];

    CVector VCurr;
    VCurr.x = pPath[ArrayMarker + 1];
    VCurr.y = pPath[ArrayMarker + 2];
    VCurr.z = pPath[ArrayMarker + 3];

    CVector VP2;
    VP2.x = pPath[ArrayMarker - 3];
    VP2.y = pPath[ArrayMarker - 2];
    VP2.z = pPath[ArrayMarker - 1];

    CVector VP3;
    VP3.x = pPath[ArrayMarker + 4];
    VP3.y = pPath[ArrayMarker + 5];
    VP3.z = pPath[ArrayMarker + 6];

    bool UseConstantVelocity = false;

    float t = TimerFraction;

    if (VP2.x == VPrev.x && VP2.y == VPrev.y && VP2.z == VPrev.z)
        UseConstantVelocity = true;

    if (UseConstantVelocity == false)
    {
        float t2 = t * t;
        float t3 = t * t2;
        float OMT = 1.0f - t;
        float OMT2 = OMT * OMT;
        float OMT3 = OMT * OMT2;

        pResult->x = OMT3 * VPrev.x + 3.0f * t * OMT2 * VP2.x + 3.0f * t2 * VP3.x * OMT + t3 * VCurr.x;
        pResult->y = OMT3 * VPrev.y + 3.0f * t * OMT2 * VP2.y + 3.0f * t2 * VP3.y * OMT + t3 * VCurr.y;
        pResult->z = OMT3 * VPrev.z + 3.0f * t * OMT2 * VP2.z + 3.0f * t2 * VP3.z * OMT + t3 * VCurr.z;
    }
    else
    {
        pResult->x = VPrev.x + t * (VCurr.x - VPrev.x);
        pResult->y = VPrev.y + t * (VCurr.y - VPrev.y);
        pResult->z = VPrev.z + t * (VCurr.z - VPrev.z);
    }

    *pResult += TheCamera.m_vecCutSceneOffset;
}

#ifdef NONMATCHING
// the Horner form of the blend starts `fld st(5); fmul pPath[ArrayMarker + 1]`, where the original has `fld
// pPath[ArrayMarker + 1]; fmul st(6)`. Twelve bytes in all. Reordering the terms changes nothing, as cl reassociates them;
// a copy of TimerFraction, more locals and other declaration orders didn't help
void FindSplinePathPositionFloat(float *pResult, float *pPath, float Timer, UInt32 &ArrayMarker)
{
    float TimerFraction;
    float PsuedoTime;
    UInt32 PointsInPath = pPath[0];
    CVector VectorDiff;

    float TimeBetClosestPoints = (pPath[ArrayMarker] - pPath[ArrayMarker - 4]) * 1000.0f;
    float TotalFinishTime = pPath[PointsInPath * 4 - 3] * 1000.0f;

    if (Timer < TotalFinishTime)
    {
        bool NotAtEnd = true;
        if ((ArrayMarker - 1) / 4 > PointsInPath)
        {
            NotAtEnd = false;
            ArrayMarker = PointsInPath * 4 - 3;
        }

        if (TimeBetClosestPoints <= MAX_CUTJUMP_TIME && NotAtEnd == true)
        {
            ArrayMarker += 4;
            if ((ArrayMarker - 1) / 4 > PointsInPath)
                ArrayMarker = PointsInPath * 4 - 3;
        }
    }

    TimeBetClosestPoints = (pPath[ArrayMarker] - pPath[ArrayMarker - 4]) * 1000.0f;
    PsuedoTime = pPath[ArrayMarker - 4] * 1000.0f;
    TimerFraction = (Timer - PsuedoTime) / TimeBetClosestPoints;
    if (TimerFraction > 1.0f)
        TimerFraction = 1.0f;
    else if (TimerFraction < 0.0f)
        TimerFraction = 0.0f;

    if (Timer > TotalFinishTime)
        TimerFraction = 1.0f;

    float OneMinusT = 1.0f - TimerFraction;
    float OneMinusTSquared = OneMinusT * OneMinusT;
    float OneMinusTCubed = OneMinusT * OneMinusTSquared;
    float SingleP2 = pPath[ArrayMarker - 1];
    float SingleP3 = pPath[ArrayMarker + 2];

    bool UseConstantVelocity = false;
    if (SingleP2 == pPath[ArrayMarker - 3])
        UseConstantVelocity = true;

    if (UseConstantVelocity == false)
    {
        *pResult = OneMinusTCubed * pPath[ArrayMarker - 3] + 3.0f * TimerFraction * OneMinusTSquared * SingleP2 +
                   3.0f * TimerFraction * TimerFraction * SingleP3 * OneMinusT +
                   TimerFraction * TimerFraction * TimerFraction * pPath[ArrayMarker + 1];
    }
    else
    {
        *pResult = pPath[ArrayMarker - 3] + TimerFraction * (pPath[ArrayMarker + 1] - pPath[ArrayMarker - 3]);
    }
}

#endif

void CCamera::DeleteCutSceneCamDataMemory()
{
    int SplineType;
    for (SplineType = 0; SplineType < 4; SplineType++)
    {
        if (m_arrPathArray[SplineType].m_arr_PathData)
        {
            delete[] m_arrPathArray[SplineType].m_arr_PathData;
            m_arrPathArray[SplineType].m_arr_PathData = NULL;
        }
    }
}

// The floats per point of a spline: a vector path's point is its time, its position and the Bezier control points
// before and after it; a float path's point is its time, its value and the control values before and after it. Each
// path starts with its number of points.
const int NO_OF_ELEMENTS_IN_VECTOR_PATH = 10;
const int NO_OF_ELEMENTS_IN_FLOAT_PATH = 4;

// m_arrPathArray's splines: the field of view, the roll (up), the camera's position and the point it looks at
enum
{
    SPLINE_FOV,
    SPLINE_UP,
    SPLINE_SOURCE,
    SPLINE_FRONT,
};

#ifdef NONMATCHING
// Only two stack slots differ (6 bytes): the original keeps the Front - Source temporary in TempRight's slot ([esp+1c]
// at the tail, with the CVector(0, 0, 1) temporary), and the two CrossProduct results in the slot above it. Here the
// subtraction's temporary goes in the CrossProduct results' slot. Declaring TempRight in each branch, just before its
// use or at the branch's start, puts the subtraction right but swaps TempRight with the CrossProduct results; the
// declaration order, TempUp, a TempUp between the second CrossProduct and Up, one tail after an else (which changes
// the registers) and an inverted condition didn't help either.
void CCam::Process_FlyBy(const CVector &ThisCamsTarget, float TargetOrientation, float SpeedVar, float SpeedVarDesired)
{
    CVector TempRight, TempUp;
    float RollValue = 0.0f;
    float Timer;
    int NoOfPoints;
    static UInt32 ArrayMarkerSource = 0;
    static UInt32 ArrayMarkerFront = 0;
    static UInt32 ArrayMarkerUp = 0;
    static UInt32 ArrayMarkerFOV = 0;
    static float PsuedoFOV;
    static float FirstFOVValue;

    if (!TheCamera.m_bcutsceneFinished)
    {
        Up = CVector(0.0f, 0.0f, 1.0f);

        if (!TheCamera.m_bStartingSpline)
        {
            m_fTimeElapsedFloat = 0.0f;
            NoOfPoints = TheCamera.m_arrPathArray[SPLINE_SOURCE].m_arr_PathData[0];
            m_uiFinishTime =
                TheCamera.m_arrPathArray[SPLINE_SOURCE].m_arr_PathData[NoOfPoints * NO_OF_ELEMENTS_IN_VECTOR_PATH - 9] *
                1000.0f;
            TheCamera.m_bStartingSpline = true;
            // each marker starts at the second point's time: the segment from the first point to the second
            ArrayMarkerSource = 11;
            ArrayMarkerFront = 11;
            ArrayMarkerUp = 5;
            ArrayMarkerFOV = 5;
            FirstFOVValue = TheCamera.m_arrPathArray[SPLINE_FOV].m_arr_PathData[2];
            PsuedoFOV = FirstFOVValue;
        }
        else
        {
            // Android's GetTimeStepInSecondsNonClipped() * 1000.0f, and 1000.0f * it, fold the 1000.0f and the inline's
            // / 50.0f into one fmul 20.0f, where the original multiplies by each (as in #578). Through a local, or
            // written out as 1000.0f * (ms_fTimeStepNonClipped / 50.0f), it doesn't fold.
            float Step = CTimer::GetTimeStepInSecondsNonClipped();
            m_fTimeElapsedFloat += Step * 1000.0f;
        }
        Timer = (UInt32)m_fTimeElapsedFloat;

        if (Timer < m_uiFinishTime)
        {
            TheCamera.m_fPositionAlongSpline = Timer / m_uiFinishTime;

            while ((TheCamera.m_arrPathArray[SPLINE_SOURCE].m_arr_PathData[ArrayMarkerSource] -
                    TheCamera.m_arrPathArray[SPLINE_SOURCE].m_arr_PathData[1]) *
                       1000.0f <=
                   Timer)
            {
                ArrayMarkerSource += NO_OF_ELEMENTS_IN_VECTOR_PATH;
            }
            FindSplinePathPositionVector(&Source, TheCamera.m_arrPathArray[SPLINE_SOURCE].m_arr_PathData, Timer,
                                         ArrayMarkerSource);

            while ((TheCamera.m_arrPathArray[SPLINE_FRONT].m_arr_PathData[ArrayMarkerFront] -
                    TheCamera.m_arrPathArray[SPLINE_FRONT].m_arr_PathData[1]) *
                       1000.0f <=
                   Timer)
            {
                ArrayMarkerFront += NO_OF_ELEMENTS_IN_VECTOR_PATH;
            }
            FindSplinePathPositionVector(&Front, TheCamera.m_arrPathArray[SPLINE_FRONT].m_arr_PathData, Timer,
                                         ArrayMarkerFront);

            while ((TheCamera.m_arrPathArray[SPLINE_UP].m_arr_PathData[ArrayMarkerUp] -
                    TheCamera.m_arrPathArray[SPLINE_UP].m_arr_PathData[1]) *
                       1000.0f <=
                   Timer)
            {
                ArrayMarkerUp += NO_OF_ELEMENTS_IN_FLOAT_PATH;
            }
            FindSplinePathPositionFloat(&RollValue, TheCamera.m_arrPathArray[SPLINE_UP].m_arr_PathData, Timer,
                                        ArrayMarkerUp);
            // Android stores the angle back in RollValue (RollValue = RollValue * PI / 180.0f, then + HALFPI), which
            // has to go through memory here, as its address is taken: the original keeps it on the FPU stack
            Up.x = CMaths::Cos(RollValue * PI / 180.0f + HALFPI);
            Up.z = CMaths::Sin(RollValue * PI / 180.0f + HALFPI);

            while ((TheCamera.m_arrPathArray[SPLINE_FOV].m_arr_PathData[ArrayMarkerFOV] -
                    TheCamera.m_arrPathArray[SPLINE_FOV].m_arr_PathData[1]) *
                       1000.0f <=
                   Timer)
            {
                ArrayMarkerFOV += NO_OF_ELEMENTS_IN_FLOAT_PATH;
            }
            FindSplinePathPositionFloat(&PsuedoFOV, TheCamera.m_arrPathArray[SPLINE_FOV].m_arr_PathData, Timer,
                                        ArrayMarkerFOV);

            m_cvecTargetCoorsForFudgeInter = Front;
            Front = Front - Source;
            Front.Normalise();
            TempRight = CrossProduct(Up, Front);
            Up = CrossProduct(Front, TempRight);
            Up.Normalise();
        }
        // cl drops this test, as the else of the one above (a plain else doesn't merge the two tails)
        else if (Timer >= m_uiFinishTime)
        {
            // the last point's time. The vector paths' markers are (n - 1) * 10 + 1 here (dec, then lea ... + 1),
            // where Android has n * 10 - 9, which cl folds into one lea ... - 9
            ArrayMarkerSource =
                ((int)TheCamera.m_arrPathArray[SPLINE_SOURCE].m_arr_PathData[0] - 1) * NO_OF_ELEMENTS_IN_VECTOR_PATH + 1;
            ArrayMarkerFront =
                ((int)TheCamera.m_arrPathArray[SPLINE_FRONT].m_arr_PathData[0] - 1) * NO_OF_ELEMENTS_IN_VECTOR_PATH + 1;
            ArrayMarkerUp =
                (int)TheCamera.m_arrPathArray[SPLINE_UP].m_arr_PathData[0] * NO_OF_ELEMENTS_IN_FLOAT_PATH - 3;
            ArrayMarkerFOV =
                (int)TheCamera.m_arrPathArray[SPLINE_FOV].m_arr_PathData[0] * NO_OF_ELEMENTS_IN_FLOAT_PATH - 3;

            FindSplinePathPositionVector(&Source, TheCamera.m_arrPathArray[SPLINE_SOURCE].m_arr_PathData, Timer,
                                         ArrayMarkerSource);
            FindSplinePathPositionVector(&Front, TheCamera.m_arrPathArray[SPLINE_FRONT].m_arr_PathData, Timer,
                                         ArrayMarkerFront);
            FindSplinePathPositionFloat(&RollValue, TheCamera.m_arrPathArray[SPLINE_UP].m_arr_PathData, Timer,
                                        ArrayMarkerUp);
            Up.x = CMaths::Cos(RollValue * PI / 180.0f + HALFPI);
            Up.z = CMaths::Sin(RollValue * PI / 180.0f + HALFPI);
            FindSplinePathPositionFloat(&PsuedoFOV, TheCamera.m_arrPathArray[SPLINE_FOV].m_arr_PathData, Timer,
                                        ArrayMarkerFOV);

            TheCamera.m_fPositionAlongSpline = 1.0f;
            ArrayMarkerSource = 0;
            ArrayMarkerFront = 0;
            ArrayMarkerUp = 0;
            ArrayMarkerFOV = 0;

            m_cvecTargetCoorsForFudgeInter = Front;
            Front = Front - Source;
            Front.Normalise();
            TempRight = CrossProduct(Up, Front);
            Up = CrossProduct(Front, TempRight);
            Up.Normalise();
        }

        FOV = PsuedoFOV;
    }
}
#endif

// sub_5B2AA0 (a getter of bit 0x20 of the byte at +0x12) and sub_5B2AB0 (a constructor that only constructs a
// CBoundingBox at the object's start) have no callers and nothing in Android's cutscenecamera.cpp: they're left in asm,
// as the used inlines of the next file, ColAccel.cpp, would be.
