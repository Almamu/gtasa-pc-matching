#include "Camera.h"
#include "FileLoader.h"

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
