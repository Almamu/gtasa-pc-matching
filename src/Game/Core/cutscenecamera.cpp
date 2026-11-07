#include "Camera.h"
#include "Timer.h"
#include "../Maths/Maths.h"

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

// Still in asm (sub_5b2090 and sub_5b2330, filed under Game/Objects/CutsceneObject.cpp): Process_FlyBy is the only
// caller of each, with Android's arguments
void FindSplinePathPositionVector(CVector *pResult, float *pPath, float Timer, UInt32 &ArrayMarker);
void FindSplinePathPositionFloat(float *pResult, float *pPath, float Timer, UInt32 &ArrayMarker);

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
