#include "Transmission.h"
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

// Set by a static initializer to 0.277778f / 50.0f
extern "C" float unk_c1cb54;

cTransmission::cTransmission()
{
}

#ifdef NONMATCHING
// Android's fIntermediate local gives the right code but for popping it in the else arm, where the original pops it after
// the if: it's what written out twice gets, as a common subexpression. This form then only differs in edi and esi being
// swapped for pGearRatio1 and pGearRatio0 (32 bytes)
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


        if (i < m_nNumberOfGears)
        {
            m_GearRatio[i + 1].fChangeDownVelocity = pGearRatio0->fMaxVelocity + (pGearRatio1->fMaxVelocity - pGearRatio0->fMaxVelocity) * unk_871d4c;
            pGearRatio1->fChangeUpVelocity = pGearRatio0->fMaxVelocity + (pGearRatio1->fMaxVelocity - pGearRatio0->fMaxVelocity) * unk_871d50;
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
#endif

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
        float fScale = 1.0f / unk_c1cb54;
        printf("%d, max v = %3.2f, up at = %3.2f, down at = %3.2f\n", i, fScale * m_GearRatio[i].fMaxVelocity,
               fScale * m_GearRatio[i].fChangeUpVelocity, fScale * m_GearRatio[i].fChangeDownVelocity);
    }
}

#ifdef NONMATCHING
// The structure is right, and the original's tail recursion comes out as a loop. What differs: fScale isn't set where the
// original does, which sets it to 1.0f through the slot of nFasterCheat (mov [esp + 30h], imm / fld) when fMult is 1.0f or
// 4.5f, and with fld otherwise; the product's factors, as cl reorders them and the original has
// fCheat, m_fEngineAcceleration, fMult, fScale, 0.4f, fThrottleSetting and the time step, in that order; and the 0.1f to
// 1.0f clamp, as the original tests 1.0f < fVal again after the test against 0.1f, on a copy (fld st(0))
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

    float fMult, fScale;
    if (m_nNumberOfGears == 1)
    {
        fMult = 1.0f;
        fScale = 1.0f;
    }
    else if (nCurrentGear < 1)
    {
        fMult = 4.5f;
        fScale = 1.0f;
    }
    else
    {
        fMult = 1.0 - (nCurrentGear - 1.0f) / (m_nNumberOfGears - 1.0f);
        fMult *= fMult;
        if (m_nFlags & 1)
            fMult *= 5.0f;
        else if (m_nFlags & 2)
            fMult *= 4.0f;
        else
            fMult *= 3.0f;
        fMult += 1.0f;
        fScale = 1.0f;
    }

    fCheat = 1.0f;
    if (nFasterCheat == 1)
        fCheat = TRANSMISSION_AI_CHEAT_MULT;
    else if (nFasterCheat == 2)
        fScale = TRANSMISSION_NITROS_MULT;

    float fVal;
    fAcceleration = fCheat * m_fEngineAcceleration * fMult * fScale * 0.4f * fThrottleSetting * CTimer::GetTimeStep();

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

            fVal = 1.0f - fVal * m_fEngineInertia;
            fVal = MAX(0.1f, MIN(1.0f, fVal));

            fVal = (1.0f - TRANSMISSION_SMOOTHER_FRAC) * fVal + TRANSMISSION_SMOOTHER_FRAC * *pEngineForce;

            fAcceleration *= fVal;

            *pEngineForce = fVal;
            *pEngineRevs = fNewRevs;
        }
    }

    tGearRatio *pGear = &m_GearRatio[nCurrentGear];
    float fLimit;

    if (pGear->fMaxVelocity < 0.0f && fVelocity < (fLimit = fCheat * pGear->fMaxVelocity))
        fVal = fLimit - fVelocity;
    else if (pGear->fMaxVelocity > 0.0f && fVelocity > (fLimit = fCheat * pGear->fMaxVelocity))
        fVal = fVelocity - fLimit;
    else
        return fAcceleration;

    fVal /= MAX_SPEED_LIMIT_RANGE;
    fVal = MIN(1.0f, fVal);
    fAcceleration *= 1.0f - fVal;

    return fAcceleration;
}
#endif
