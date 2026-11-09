#include "handlingMgr.h"
#include "../Maths/Maths.h"

#include <string.h>

// handlingMgr.h's constants, which Android has as literals. Here the first two are the file's own copies, worked out at
// startup by its static initializers (sub_854350 and sub_854390, in Game/Static initializers) as 1.0f / (50.0f * 50.0f)
// and 0.277778f / 50.0f, from a read-only 50.0f of the file's own (unk_872344)
// FAKEMATCH (#608): they're defined with no initializer and not const, as build.py can't place the .text$yc and .CRT$XCU
// sections that initializing them compiles to. Declaring them extern instead gets plain divisions in ConvertDataToWorldUnits
static float GAME_ACCELERATION_CONST;
static float GAME_VELOCITY_CONST;
static const float GAME_AIR_RESISTANCE_MASS = 1000.0f;

#ifdef NONMATCHING
// Only nWidth's register differs: the original loads it into ecx before szArray += nWidth, where this gets edx (2 bytes).
// Android's code (the two last tests the other way round) is 0x15 bytes longer, as it keeps bFound in a stack slot. A
// do-while returning from the loop, for (;;), a local copy of szArray, ++nCount in the test, size_t for nLength and 0 to 7
// dead locals all came out the same or further off
int cHandlingDataMgr::FindExactWord(char *szLine, char *szArray, int nWidth, int nMaxCount)
{
    char Temp[20];
    bool bFound = false;
    int nCount = 0;

    while (true)
    {
        int nLength = strlen(szArray);
        strncpy(Temp, szArray, nLength);

        if (!strncmp(szLine, Temp, nLength))
            bFound = true;
        else
            nCount++;

        if (!bFound)
            szArray += nWidth;
        if (bFound)
            break;
        if (nCount >= nMaxCount)
            break;
    }

    if (bFound)
        return nCount;

    return nMaxCount;
}
#endif

int32 cHandlingDataMgr::GetHandlingId(const char *pName)
{
    int32 i;

    for (i = 0; i < VT_MAX; i++)
    {
        if (!strncmp(pName, VehicleNames[i], MAX_KEYWORD_LENGTH))
            break;
    }

    return i;
}

void cHandlingDataMgr::ConvertDataToWorldUnits(tHandlingData *pHand)
{
    pHand->Transmission.m_fEngineAcceleration /= GAME_ACCELERATION_CONST;
    pHand->Transmission.m_fMaxVelocity /= GAME_VELOCITY_CONST;
    pHand->fBrakeDeceleration /= GAME_ACCELERATION_CONST;

    // the other way round from Android's test, as the original jumps to the four-wheel drive arm, here and below
    if (pHand->Transmission.m_nDriveType != '4')
        pHand->Transmission.m_fEngineAcceleration /= 0.5f;
    else
        pHand->Transmission.m_fEngineAcceleration /= 0.25f;

    pHand->fCollisionDamageMultiplier = pHand->fCollisionDamageMultiplier * pHand->fMass / 2000.0f;
}

void cHandlingDataMgr::ConvertDataToGameUnits(tHandlingData *pHand)
{
    pHand->Transmission.m_fEngineAcceleration *= GAME_ACCELERATION_CONST;
    pHand->Transmission.m_fMaxVelocity *= GAME_VELOCITY_CONST;
    pHand->fBrakeDeceleration *= GAME_ACCELERATION_CONST;

    pHand->fOneOverMass = 1.0f / pHand->fMass;

    pHand->fBuoyancyConstant = pHand->fMass * 0.008f * 100.0f / pHand->nPercentSubmerged;

    pHand->fCollisionDamageMultiplier = pHand->fCollisionDamageMultiplier * 2000.0f / pHand->fMass;

    // The original tests the speed on the way in and the thrust against the drag at the bottom, and works fThrust out on
    // every pass. Android's while (fSpeed > 0.0f && fDrag > fThrust), with fThrust 0 and fDrag 100 to begin with, tests
    // both on the way in, and a while with the second test at its bottom moves fThrust out of the loop
    float fSpeed = pHand->Transmission.m_fMaxVelocity;
    float fThrust;
    float fDrag;
    do
    {
        if (!(fSpeed > 0.0f))
            break;
        fSpeed -= 0.01;
        fThrust = pHand->Transmission.m_fEngineAcceleration * (1.0 - 5.0 / 6.0);

        if (pHand->fDragCoeff < 0.01f)
            fDrag = -fSpeed * (1.0f / (pHand->fDragCoeff * (fSpeed * fSpeed) + 1.0f) - 1.0f);
        else
            fDrag = fSpeed * fSpeed * (0.5f * pHand->fDragCoeff / GAME_AIR_RESISTANCE_MASS);
    } while (fThrust < fDrag);

    if (pHand->nVehicleID == VT_RCBANDIT)
    {
        pHand->Transmission.m_fMaxFlatVelocity = pHand->Transmission.m_fMaxVelocity;
        pHand->Transmission.m_fMaxReverseVelocity = -pHand->Transmission.m_fMaxVelocity;
    }
    else if (pHand->hFlags & HF_USE_TOPSPEED_LIMIT)
    {
        pHand->Transmission.m_fMaxFlatVelocity = pHand->Transmission.m_fMaxVelocity / 1.2f;
        pHand->Transmission.m_fMaxReverseVelocity = MIN(-0.2f, pHand->Transmission.m_fMaxFlatVelocity * -0.25f);
    }
    // the original tests for a bike before setting the velocities, and against VT_FREEWAY where Android has VT_PREDATOR
    else if (pHand->nVehicleID >= VT_BIKE && pHand->nVehicleID <= VT_FREEWAY)
    {
        pHand->Transmission.m_fMaxFlatVelocity = fSpeed;
        pHand->Transmission.m_fMaxVelocity = fSpeed * 1.2f;
        pHand->Transmission.m_fMaxReverseVelocity = -0.05f;
    }
    else
    {
        pHand->Transmission.m_fMaxFlatVelocity = fSpeed;
        pHand->Transmission.m_fMaxVelocity = fSpeed * 1.2f;
        pHand->Transmission.m_fMaxReverseVelocity = MIN(-0.2f, pHand->Transmission.m_fMaxFlatVelocity * -0.3f);
    }

    if (pHand->Transmission.m_nDriveType != '4')
        pHand->Transmission.m_fEngineAcceleration *= 0.5f;
    else
        pHand->Transmission.m_fEngineAcceleration *= 0.25f;

    pHand->Transmission.InitGearRatios();
}

void cHandlingDataMgr::ConvertBikeDataToWorldUnits(tBikeHandlingData *pBikeHand)
{
    pBikeHand->fMaxBankAngle = CMaths::ASin(pBikeHand->fMaxBankAngle) * (180.0f / PI);
    pBikeHand->fFullAnimAngle = pBikeHand->fFullAnimAngle * (180.0f / PI);
    pBikeHand->fWheelieBalancePoint = CMaths::ASin(pBikeHand->fWheelieBalancePoint) * (180.0f / PI);
    pBikeHand->fStoppieBalancePoint = CMaths::ASin(pBikeHand->fStoppieBalancePoint) * (180.0f / PI);
}

void cHandlingDataMgr::ConvertBikeDataToGameUnits(tBikeHandlingData *pBikeHand)
{
    pBikeHand->fMaxBankAngle = CMaths::Sin(pBikeHand->fMaxBankAngle * (PI / 180.0f));
    pBikeHand->fFullAnimAngle = pBikeHand->fFullAnimAngle * (PI / 180.0f);
    pBikeHand->fWheelieBalancePoint = CMaths::Sin(pBikeHand->fWheelieBalancePoint * (PI / 180.0f));
    pBikeHand->fStoppieBalancePoint = CMaths::Sin(pBikeHand->fStoppieBalancePoint * (PI / 180.0f));
}

#ifdef NONMATCHING
// Only the lea's registers are the other way round: the original has [ecx + eax + 7b24h], with this as the base, where
// this has [eax + ecx + 7b24h], as GetBoatPointer has in the original (1 byte). Indexing, pointer arithmetic in either
// order, casts, a local index, a ternary and 1 to 7 dead locals all give the same lea
tFlyingHandlingData *cHandlingDataMgr::GetFlyingPointer(uint8 plane)
{
    if (plane >= VT_SEAPLANE && plane <= VT_RCRAIDER)
        return &m_aFlyingHandlingData[plane - VT_SEAPLANE];

    return &m_aFlyingHandlingData[0];
}
#endif

tBoatHandlingData *cHandlingDataMgr::GetBoatPointer(uint8 boat)
{
    if (boat >= VT_PREDATOR && boat <= VT_SEAPLANE)
        return &m_aBoatHandlingData[boat - VT_PREDATOR];

    return &m_aBoatHandlingData[0];
}

cHandlingDataMgr::cHandlingDataMgr()
{
    memset(this, 0, sizeof(cHandlingDataMgr));
}

cHandlingDataMgr mod_HandlingManager;
