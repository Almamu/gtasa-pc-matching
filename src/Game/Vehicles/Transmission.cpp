#include "Transmission.h"
#include "handlingMgr.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"

#include <stdio.h>
#include <string.h>

float TRANSMISSION_FREE_ACCELERATION = 0.1f;
float TRANSMISSION_SMOOTHER_FRAC = 0.85f;
float TRANSMISSION_AI_CHEAT_MULT = 1.2f;
float TRANSMISSION_NITROS_MULT = 2.0f;
float TRANSMISSION_AI_CHEAT_INERTIA_MULT = 0.75f;
float TRANSMISSION_NITROS_INERTIA_MULT = 0.5f;
float FIRST_GEAR_EXTRA_VEL = 0.5f;
float MAX_SPEED_LIMIT_RANGE = 0.05f;

// In the file's read-only data, so they aren't folded into the expressions that use them
extern "C" const float unk_871d4c;
extern "C" const float unk_871d50;

cTransmission::cTransmission()
{
}

void cTransmission::InitGearRatios()
{
    static tGearRatio *pGearRatio1 = NULL;
    static tGearRatio *pGearRatio0 = NULL;

    memset(m_GearRatio, 0, sizeof(m_GearRatio));

    float fGearFraction = 1.0f / m_nNumberOfGears;

    float fVelocityLostToFirstGear = FIRST_GEAR_EXTRA_VEL * m_fMaxVelocity * fGearFraction;
    float fMaxVelocityForGears = m_fMaxVelocity - fVelocityLostToFirstGear;

    for (uint8 i = 1; i <= m_nNumberOfGears; i++)
    {
        pGearRatio1 = &m_GearRatio[i];
        pGearRatio0 = &m_GearRatio[i - 1];

        pGearRatio1->fMaxVelocity = i * fMaxVelocityForGears * fGearFraction + fVelocityLostToFirstGear;

        float fIntermediate = pGearRatio1->fMaxVelocity - pGearRatio0->fMaxVelocity;

        if (i < m_nNumberOfGears)
        {
            m_GearRatio[i + 1].fChangeDownVelocity = pGearRatio0->fMaxVelocity + fIntermediate * unk_871d4c;
            pGearRatio1->fChangeUpVelocity = pGearRatio0->fMaxVelocity + fIntermediate * unk_871d50;
        }
        else
        {
            pGearRatio1->fChangeUpVelocity = m_fMaxVelocity;
        }
    }

    m_GearRatio[0].fMaxVelocity = m_fMaxReverseVelocity;
    m_GearRatio[0].fChangeUpVelocity = -0.01f;
    m_GearRatio[0].fChangeDownVelocity = m_fMaxReverseVelocity;

    m_GearRatio[1].fChangeDownVelocity = -0.01f;
}

void cTransmission::CalculateGearForSimpleCar(float CurrentVel, uint8 &nCurrentGear)
{
    m_fVelocity = CurrentVel;

    if (CurrentVel > m_GearRatio[nCurrentGear].fChangeUpVelocity)
        nCurrentGear = MIN(m_nNumberOfGears, nCurrentGear + 1);
    else if (CurrentVel < m_GearRatio[nCurrentGear].fChangeDownVelocity)
        nCurrentGear = MAX(0, nCurrentGear - 1);
}

void cTransmission::DisplayGearRatios()
{
    for (int i = 0; i < 6; i++)
    {
        float fScale = 1.0f / GAME_VELOCITY_CONST;
        printf("%d, max v = %3.2f, up at = %3.2f, down at = %3.2f\n", i, fScale * m_GearRatio[i].fMaxVelocity,
               fScale * m_GearRatio[i].fChangeUpVelocity, fScale * m_GearRatio[i].fChangeDownVelocity);
    }
}

#ifdef NONMATCHING
// (sweep10, 2026-11-15) x87 model (#2481) on the log: fMult (one range, defs at the declaration, in the third branch
// and for the nitros) has weight 4, below fScale's 6, so fScale is kept and fMult refused and split: the
// declaration's def is stored where it is, ahead of the gear test, and reloaded at the first two branches' ends.
// Written first in each of the first two branches (with or without Android's gear fraction in fMult, DWARF #2521,
// and its `fMult = 1.0f;` after the chain) fMult's weight rises to 7 and fScale is the one spilled (its 1.0f/4.5f
// stored with mov imm: 495-506 bytes); all three branches ending in `fMult = 1.0f;` sink into one `fld` at the join.
// The original's per-branch `mov [esp+30h], imm; fld [esp+30h]` is the stored def and edge reload of a refused fMult
// whose def sits in a block only the first two branches reach (a small block the post-allocation copy duplicates
// into both), with its weight still under fScale's; `if (gears == 1 || gear < 1) {...; fMult = 1.0f;} else {...}`
// builds that block but lays the third branch out first (506), so the original's text is still unknown.
// (mrank, 2026-11-13) Register-masked sequence diff (helpers/mrank): 7 instructions, all fMult's 1.0f loads. No better:
// Android's arm order (`else if (nCurrentGear)` with 4.5f last, 13), `fMult = 1.0f;` at the end of each gear arm with
// none after the chain (7), or ahead of fCheat's (7).
// (s24, 2026-11-13) A sequence diff puts the whole gap in fMult's three 1.0f loads (5 instructions; the rest of the
// stream is the original's). The x87 log has `x87 node id=15 _fMult$ prio=3 weight=3 -> stack`; in the original its
// home in the one-gear and reverse branches is nFasterCheat's argument slot ([esp + 30h], bl holds nFasterCheat), and
// the third branch loads the constant after the fScale arithmetic. No MIN/MAX form reaches fMult (it has one use in
// Android too), so S4's second-use lever has nothing to act on here; not changed.
// (mtx, 2026-11-13) Here the three branches' `fld 1.0f` for fMult are cross-jumped into one at the join, where the
// original keeps one per branch (two through [esp + 30h], one from the constant), so they can't have been one
// statement after the chain. Still 490 to 505 bytes: fMult set in the first two branches (before or after fScale, with
// or without the third), `fMult = 1.0f;` just ahead of the gear test (before or after fCheat's), and `float fMult =
// 1.0f;` at the top of the function (701).
// (na5, 2026-11-12) A memory home for fMult is what gives `mov [esp + 30h], 3f800000h`: initialising it in its
// declaration (`float fMult = 1.0f, fScale;`, without the later assignment) stores 1.0f there, but once, ahead of the
// gear test, and loads it after the join (490 bytes, same as the other declaration orders). Also no change: double
// literals for it or fCheat, assigned in each branch with float or double literals, before fCheat, two ifs on
// nFasterCheat, the 1.0f set in an else arm; a switch is 483.
// The structure is right, and the original's tail recursion comes out as a loop. What differs is only how fMult's 1.0f is
// loaded: the original duplicates the load into each branch of the gear test, and in the one-gear and reverse branches
// stores 1.0f into nFasterCheat's dead slot and loads it from there (mov [esp + 30h], imm / fld), where cl 13 loads the
// constant once after the branches join. fMult set in each branch (in either order with fScale), set ahead of the test,
// initialised in its declaration, chained with fCheat's, or set from an int literal: all the same or further off.
// The product keeps the original's order of factors only as one statement per factor (or fully parenthesised): cl
// reorders a plain chain. Android's CLAMP, with the comparisons written constant first, gives the original's clamp.
#define CLAMP(x, lo, hi) ((lo) > ((hi) < (x) ? (hi) : (x)) ? (lo) : ((hi) < (x) ? (hi) : (x)))
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: x87 allocator: `x87 node id=15 _fMult$
// prio=3 -> stack`. The original spills fMult (1.0f stored with mov imm to its slot and fld'd in each branch), so fMult
// was spilled or had no positive weight there.
// Also tried (2026-11-12): brackets round every call of each inline in turn and a parentheses search with product terms
// (nr2/pg3.py): no change.
// (solo29, 2026-11-14) 12 differing instructions of the masked sequence diff to 7 (495 to 490 bytes): fMult
// initialised in its declaration AND set again at the end of the third branch. The third branch's own 1.0f is then a
// constant load at its end, and the first two load the declaration's value from its home, [esp + 30h], at theirs, which
// is the original's loads in every branch. All that's left is the home's store: cl puts the one `mov [esp + 30h],
// 3f800000h` ahead of the gear test (scheduled between `cmp dl, 1` and `jne`), the original has one in each of the first
// two branches after fScale's load. A `fMult = 1.0f` written in a branch is always folded to `fld 1.0f` there, with or
// without the initialiser, first or last in the branch (16 combinations), so the original's two stores are a def that
// isn't folded, copied into the branches. The second assignment isn't believed to be the original's text (it only
// shows where the loads come from); nothing in Android's DWARF (fMult and fScale both declared at line 230, no fBoost)
// says more.
// (solo46, 2026-11-14) The DWARF puts fMult, fScale and fVal in a lexical block that starts at the gear test (line
// 230) and closes before the speed limit (MAX_SPEED_LIMIT_RANGE at 322 is at function level), and has no pGear, fLimit
// or fBoost: the limit is Android's two written-out arms, each `fAcceleration *= 1.0f - MIN(1.0f, ...)` (no
// CMaths::Min is inlined), which compiles to the same code as the old pGear/fLimit form, so it's that now. The block
// round the rest, fMult's literal as 1.0, 1, (float)1.0 or 1.0f, set first or last in the first two arms with or
// without the declaration's value or the third arm's, and Android's `fCheat = 1.0f; fMult = 1.0f;` (or either chained)
// inside the block or not (120 variants): none moves the home's store into the first two arms, 2 at best.
float cTransmission::CalculateDriveAcceleration(const float &fThrottleSetting, uint8 &nCurrentGear,
                                                float &fGearChangeCount, const float &v, float *pEngineRevs,
                                                float *pEngineForce, uint8 nDriveWheelsOnGround, uint8 nFasterCheat)
{
    static float fAcceleration = 0.0f;
    static float fCheat = 0.0f;
    static float fVelocity = 0.0f;

    fVelocity = v;

    if (fVelocity < m_fMaxReverseVelocity)
        return 0.0f;

    if (fVelocity > m_fMaxVelocity)
        return 0.0f;

    m_fVelocity = fVelocity;

    if (fVelocity > m_GearRatio[nCurrentGear].fChangeUpVelocity)
    {
        if (nCurrentGear != 0 || fThrottleSetting > 0.0f)
        {
            nCurrentGear++;
            return CalculateDriveAcceleration(fThrottleSetting, nCurrentGear, fGearChangeCount, fVelocity, NULL, NULL,
                                              0, 0);
        }
    }
    else if (fVelocity < m_GearRatio[nCurrentGear].fChangeDownVelocity && nCurrentGear > 0)
    {
        if (nCurrentGear != 1 || fThrottleSetting < 0.0f)
        {
            nCurrentGear--;
            return CalculateDriveAcceleration(fThrottleSetting, nCurrentGear, fGearChangeCount, fVelocity, NULL, NULL,
                                              0, 0);
        }
    }

    float fMult = 1.0f, fScale;
    if (m_nNumberOfGears == 1)
    {
        fScale = 1.0f;
    }
    else if (nCurrentGear < 1)
    {
        fScale = 4.5f;
    }
    else
    {
        fScale = 1.0 - (nCurrentGear - 1.0f) / (m_nNumberOfGears - 1.0f);
        fScale *= fScale;
        if (m_nFlags & 1)
            fScale *= 5.0f;
        else if (m_nFlags & 2)
            fScale *= 4.0f;
        else
            fScale *= 3.0f;
        fScale += 1.0f;
        fMult = 1.0f;
    }

    fCheat = 1.0f;
    if (nFasterCheat == 1)
        fCheat = TRANSMISSION_AI_CHEAT_MULT;
    else if (nFasterCheat == 2)
        fMult = TRANSMISSION_NITROS_MULT;

    float fVal;
    fAcceleration = fCheat * m_fEngineAcceleration;
    fAcceleration *= fScale;
    fAcceleration *= fMult;
    fAcceleration *= 0.4f;
    fAcceleration *= fThrottleSetting;
    fAcceleration *= CTimer::GetTimeStep();

    if (pEngineRevs && pEngineForce)
    {
        float fNewRevs;

        if (!nDriveWheelsOnGround)
        {
            fVal = CMaths::Abs(fThrottleSetting) / m_fEngineInertia * CTimer::GetTimeStep() * TRANSMISSION_FREE_ACCELERATION +
                   *pEngineRevs;
            *pEngineRevs = MIN(1.0f, fVal);
            *pEngineForce = 0.1f;
        }
        else
        {
            float fTempCalc;

            if (nCurrentGear == 0)
            {
                fTempCalc = (1.0f - unk_871d50) * (m_fMaxVelocity / m_nNumberOfGears);
                fNewRevs = (fTempCalc - fVelocity) / (fTempCalc - m_GearRatio[0].fChangeDownVelocity);
            }
            else if (nCurrentGear == 1)
            {
                fTempCalc = (1.0f - unk_871d50) * (m_fMaxVelocity / m_nNumberOfGears);
                fNewRevs = (fVelocity + fTempCalc) / (fTempCalc + m_GearRatio[1].fChangeUpVelocity);
            }
            else
            {
                fNewRevs =
                    (fVelocity - m_GearRatio[nCurrentGear].fChangeDownVelocity) /
                    (m_GearRatio[nCurrentGear].fChangeUpVelocity - m_GearRatio[nCurrentGear].fChangeDownVelocity);
            }

            fVal = fNewRevs - *pEngineRevs;

            if (nFasterCheat == 1)
                fVal *= TRANSMISSION_AI_CHEAT_INERTIA_MULT;
            else if (nFasterCheat == 2)
                fVal *= TRANSMISSION_NITROS_INERTIA_MULT;

            fVal = CLAMP(1.0f - fVal * m_fEngineInertia, 0.1f, 1.0f);

            fVal = (1.0f - TRANSMISSION_SMOOTHER_FRAC) * fVal + TRANSMISSION_SMOOTHER_FRAC * *pEngineForce;

            fAcceleration *= fVal;

            *pEngineForce = fVal;
            *pEngineRevs = fNewRevs;
        }
    }

    if (m_GearRatio[nCurrentGear].fMaxVelocity < 0.0f && fVelocity < fCheat * m_GearRatio[nCurrentGear].fMaxVelocity)
        fAcceleration *=
            1.0f - MIN(1.0f, (fCheat * m_GearRatio[nCurrentGear].fMaxVelocity - fVelocity) / MAX_SPEED_LIMIT_RANGE);
    else if (m_GearRatio[nCurrentGear].fMaxVelocity > 0.0f &&
             fVelocity > fCheat * m_GearRatio[nCurrentGear].fMaxVelocity)
        fAcceleration *=
            1.0f - MIN(1.0f, (fVelocity - fCheat * m_GearRatio[nCurrentGear].fMaxVelocity) / MAX_SPEED_LIMIT_RANGE);

    return fAcceleration;
}
#endif
