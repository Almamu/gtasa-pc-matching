#include "Timer.h"
#include <windows.h>
#include "../Renderer/specialfx.h"
#include "../Maths/Maths.h"
#include "../skeleton/skeleton.h"

uint32 CTimer::m_snTimeInMilliseconds;
uint32 CTimer::m_snTimeInMillisecondsNonClipped;
uint32 CTimer::m_snTimeInMillisecondsPauseMode;
uint32 CTimer::m_snPreviousTimeInMilliseconds;
uint32 CTimer::m_snPPreviousTimeInMilliseconds;
uint32 CTimer::m_snPPPreviousTimeInMilliseconds;
uint32 CTimer::m_snPPPPreviousTimeInMilliseconds;
uint32 CTimer::m_snPreviousTimeInMillisecondsNonClipped;
float CTimer::ms_fTimeScale;
float CTimer::ms_fSlowMotionScale;
float CTimer::ms_fTimeStep;
float CTimer::ms_fTimeStepNonClipped;
float CTimer::ms_fOldTimeStep;
float CTimer::game_FPS;
UInt32 CTimer::m_FrameCounter;
bool CTimer::m_UserPause;
bool CTimer::m_CodePause;
bool8 CTimer::bSlowMotionActive;
bool8 CTimer::bSkipProcessThisFrame;

struct TimerDefinition
{
    uint64 (*GetTime)();
    uint32 millisecondRatio;
};

TimerDefinition timerDef;
static uint32 gSuspendDepth;
static bool gTimerRunning;
static uint64 oldTimerValue;
static uint64 suspendTimerValue;

uint64 GetPerformanceTime()
{
    LARGE_INTEGER counter;

    QueryPerformanceCounter(&counter);
    return counter.QuadPart;
}

uint64 GetMillisecondTime()
{
    return RsTimer();
}

void SetupPerformanceCounters()
{
}

void CTimer::Initialise()
{
    LARGE_INTEGER frequency;
    uint64 (*GetTime)();

    m_UserPause = false;
    m_CodePause = false;
    bSlowMotionActive = false;
    bSkipProcessThisFrame = false;
    m_snTimeInMillisecondsNonClipped = 1;
    m_snTimeInMillisecondsPauseMode = 1;
    m_snPreviousTimeInMilliseconds = m_snPPreviousTimeInMilliseconds = m_snPPPreviousTimeInMilliseconds =
        m_snPPPPreviousTimeInMilliseconds = 0;
    m_snPreviousTimeInMillisecondsNonClipped = 0;
    ms_fTimeStep = ms_fTimeScale = 1.0f;
    ms_fOldTimeStep = 1.0f;
    ms_fSlowMotionScale = -1.0f;
    m_snTimeInMilliseconds = 0;
    m_FrameCounter = 0;
    gSuspendDepth = 0;
    gTimerRunning = false;
    game_FPS = 0.0f;

    if (QueryPerformanceFrequency(&frequency))
    {
        GetTime = GetPerformanceTime;
        timerDef.millisecondRatio = frequency.LowPart / 1000;
    }
    else
    {
        GetTime = GetMillisecondTime;
        timerDef.millisecondRatio = 1;
    }

    timerDef.GetTime = GetTime;
    oldTimerValue = GetTime();
}

void CTimer::Shutdown()
{
    gTimerRunning = false;
}

void CTimer::Update()
{
    if (!timerDef.GetTime)
        return;

    gTimerRunning = true;
    game_FPS = 1000.0f / (m_snTimeInMillisecondsNonClipped - m_snPreviousTimeInMillisecondsNonClipped);

    m_snPPPPreviousTimeInMilliseconds = m_snPPPreviousTimeInMilliseconds;
    m_snPPPreviousTimeInMilliseconds = m_snPPreviousTimeInMilliseconds;
    m_snPPreviousTimeInMilliseconds = m_snPreviousTimeInMilliseconds;
    m_snPreviousTimeInMilliseconds = m_snTimeInMilliseconds;
    m_snPreviousTimeInMillisecondsNonClipped = m_snTimeInMillisecondsNonClipped;

    uint64 newTimerValue = timerDef.GetTime();
    float timeElapsed = newTimerValue - oldTimerValue;

    if (!m_UserPause && !m_CodePause)
        timeElapsed *= ms_fTimeScale;

    oldTimerValue = newTimerValue;
    m_snTimeInMillisecondsPauseMode += (timeElapsed / timerDef.millisecondRatio);

    if (m_UserPause || m_CodePause)
        timeElapsed = 0.0f;

    UpdateVariables(timeElapsed);

    m_FrameCounter++;
}

#ifdef NONMATCHING
// (minmax, 2026-11-14) MATCHES as written once CMaths::Min is the original's if and two returns (FAKEMATCH #2426): the
// if form leaves Min's result as one merged value, so cl no longer threads the 3.0f arm past SetTimeStep's test. It
// stays a draft while Maths.h has the ternary, which other matched functions need for now.
// (solo11, 2026-11-14) Written as the original's DWARF and line table have it: one local, millisecondsElapsed (370),
// no clipped local (the clamp is part of 377's `+=`, its conversion at the right-hand side's first column), and
// `SetTimeStep(CMaths::Min(...))` on 394 (Min and SetTimeStep are its two inlined calls). The clamp as MIN(300, x) gives
// the original's `jbe` (MIN(x, 300) gives `jb`), so no local is needed for it. Still the same 34 bytes in the tail.
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: optimiser jump threading: `order regs` gains
// L61856@155 and the return block is copied twice: cl knows MIN's 3.0f arm can't be under 0.00001f and sends it
// straight to the store.
// (gp3a, 2026-11-12) Also tried: statement-level batch variants (adjacent swaps, sinks/hoists, tail-merge shapes,
// if/else arm swaps, call brackets per callee, accessor subsets, 1-7 valued-local probes): none closer.
// The original keeps MIN's result as a merged value, stored to the argument's slot with an fst, and compares that. This
// compiler sees the 3.0f can't be under 0.00001f and takes that side straight to the store, splitting the tail in two.
// A parameter, a local, a reference and a ternary all do that. The (float) divides first, as the brackets do in
// Update (#481). Android's `ms_fTimeStep = MAX(MIN(ms_fTimeStepNonClipped, 3.0f), 0.00001f);` (with or without
// Android's ternary SetTimeStep in Timer.h), CMaths::Min/Max, MAX's arms swapped and brackets round MIN all split the
// tail too (27 to 41 bytes).
// (ch21, 2026-11-13) The original's tail reads: MIN's two arms join on the x87 stack, `fst` copies the result to the
// argument's slot, one `fcomp` with 0.00001f, then `mov [ms_fTimeStep], imm` or an integer copy from the slot. The
// integer copy is Android's MAX (or an if and else that each store), not SetTimeStep's single store; what's missing is
// only that cl mustn't thread the 3.0f arm past the second test (`retarget known` in the block log). Measured: a local
// set by MIN and an if/else storing ms_fTimeStep in each arm is 26 bytes (30 with the test as `>`); the same with the
// parameter, CMaths::Min, an if for MIN, a (float) cast or brackets round MIN: 26; MAX of a local 30; MAX of
// MIN(3.0f, x) 27; templates taking const references (returning a reference 43-67, a value 32); and with a double
// `3.0` in MIN the threading stops (25 bytes, 22 with a double inline Min: one join and one compare, as the original
// has) but the constant is then read as a qword and the result stays on the x87 stack. So a conversion between the
// join and the test stops the threading, and no float-only form found has one.
// (ch26, 2026-11-13) Still threaded (`retarget known`): MIN's limit as the integer 3 (34 bytes through SetTimeStep, 41
// in Android's MAX, 26 with a local or the parameter and an if/else), the test and both stores on MIN written out
// twice with no local (39: cl works MIN out twice), `ms_fTimeStep = MIN(...)` with an if after it that reads the
// global back (28), and a file-local inline taking the step as `const float &`, `const float` or `float`, with a
// ternary (32) or an if/else (28): the reference changes nothing. A `(double)` cast on the local in the test only
// (`if ((double)t <= 0.00001f)`, either way round, as a ternary or in MAX) does stop it and leaves MIN's 3.0f a
// dword, 22-23 bytes: one join and one test, but the test reads 0.00001f as a qword (`fcom qword`) and the value
// stays on the x87 stack (`fstp` to the global) where the original has `fst` to the slot and an integer copy.
void CTimer::UpdateVariables(float timeElapsed)
{
    float millisecondsElapsed = (float)(timeElapsed / timerDef.millisecondRatio);

    m_snTimeInMillisecondsNonClipped += millisecondsElapsed;
    ms_fTimeStepNonClipped = millisecondsElapsed / 20.0f;

    m_snTimeInMilliseconds += MIN(300, (uint32)millisecondsElapsed);

    if (ms_fTimeStepNonClipped < 0.01f && !m_UserPause && !m_CodePause && !CSpecialFX::bSnapShotActive)
        ms_fTimeStepNonClipped = 0.01f;

    ms_fOldTimeStep = ms_fTimeStep;
    SetTimeStep(CMaths::Min(ms_fTimeStepNonClipped, 3.0f));
}
#endif

void CTimer::Suspend()
{
    if (gTimerRunning)
    {
        if (++gSuspendDepth <= 1)
            suspendTimerValue = timerDef.GetTime();
    }
}

void CTimer::Resume()
{
    if (gTimerRunning)
    {
        if (--gSuspendDepth == 0)
            oldTimerValue = timerDef.GetTime() - suspendTimerValue + oldTimerValue;
    }
}

uint32 CTimer::GetCyclesPerMillisecond()
{
    return timerDef.millisecondRatio;
}

uint32 CTimer::GetCyclesPerFrame()
{
    return timerDef.millisecondRatio * 20.0f;
}

uint32 CTimer::GetCurrentTimeInCycles()
{
    return GetPerformanceTime() - oldTimerValue;
}

void CTimer::Stop()
{
    m_snPPPPreviousTimeInMilliseconds = m_snTimeInMilliseconds;
    m_snPPPreviousTimeInMilliseconds = m_snTimeInMilliseconds;
    m_snPPreviousTimeInMilliseconds = m_snTimeInMilliseconds;
    m_snPreviousTimeInMilliseconds = m_snTimeInMilliseconds;
    gTimerRunning = false;
    m_snPreviousTimeInMillisecondsNonClipped = m_snTimeInMillisecondsNonClipped;
}

bool CTimer::GetIsSlowMotionActive()
{
    if (ms_fTimeScale < 1.0f)
        return true;
    return false;
}

void CTimer::StartUserPause()
{
    m_UserPause = true;
}

void CTimer::EndUserPause()
{
    m_UserPause = false;
}
