#include "Crime.h"
#include "localisation.h"
#include "player.h"
#include "Wanted.h"
#include "World.h"
#include "../Peds/PedType.h"
#include "../Peds/PlayerPed.h"
#include "../Text/text.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84d930-84d9d0, #383)
#include "../Vehicles/handlingMgr.h"

class CMessages
{
public:
    static void AddBigMessage(char *pText, UInt32 Duration, UInt16 Row);
};

bool IsPedPointerValid(CPed *pPed);

float CCrime::FindImmediateDetectionRange(eCrimeType CrimeType)
{
    switch (CrimeType)
    {
    case CRIME_DESTROY_HELI:
    case CRIME_DESTROY_PLANE:
    case CRIME_CAUSE_EXPLOSION:
        return 60.0f;
    case CRIME_DESTROY_VEHICLE:
        return 30.0f;
    default:
        return 14.0f;
    }
}

void CCrime::ReportCrime(eCrimeType CrimeType, CEntity *pVictim, CPed *pCommitedby)
{
    bool bPoliceDontCare = false;
    CPlayerPed *pPlayerPed;
    if (!pCommitedby)
        return;
    if (pCommitedby->GetPedType() != PEDTYPE_PLAYER1 && pCommitedby->GetPedType() != PEDTYPE_PLAYER2)
        return;
    if (pVictim && pVictim->GetIsTypePed())
    {
        int32 PedType = ((CPed *)pVictim)->GetPedType();
        bPoliceDontCare = CPedType::PoliceDontCareAboutCrimesAgainstPedType(PedType);
    }
    if (CrimeType == CRIME_HIT_PED && pVictim->GetIsTypePed() && IsPedPointerValid((CPed *)pVictim) &&
        pCommitedby->GetWantedLevel() == 0 && ((CPed *)pVictim)->m_nPedFlags.bBeingChasedByPolice)
    {
        CPed *pVictimPed = (CPed *)pVictim;
        if (pVictimPed->GetPedState() != PED_DIE && pVictimPed->GetPedState() != PED_DEAD)
        {
            CMessages::AddBigMessage(TheText.Get("GOODBOY"), 5000, 0);
            CWorld::Players[CWorld::PlayerInFocus].Score += 50;
        }
        return;
    }
    if (CrimeType == CRIME_NONE)
        return;
    pPlayerPed = (CPlayerPed *)pCommitedby;
    {
        CVector Temp = pPlayerPed->GetPosition();
        if (FindPlayerPed(-1)->GetPlayerData()->m_pWanted->m_fMultiplier >= 0.0f)
        {
            if (CWanted::WorkOutPolicePresence(pPlayerPed->GetPosition(), FindImmediateDetectionRange(CrimeType)) ||
                ((CrimeType == CRIME_SHOOT_PED || CrimeType == CRIME_SHOOT_COP || CrimeType == CRIME_PED_SET_ON_FIRE ||
                  CrimeType == CRIME_COP_SET_ON_FIRE) &&
                 CLocalisation::GermanGame()))
            {
                FindPlayerPed(-1)->GetPlayerData()->m_pWanted->RegisterCrime_Immediately(CrimeType, Temp, (Int32)pVictim,
                                                                                         bPoliceDontCare);
                FindPlayerPed(-1)->GetPlayerData()->m_pWanted->SetWantedLevelNoDrop(1);
            }
            else
                FindPlayerPed(-1)->GetPlayerData()->m_pWanted->RegisterCrime(CrimeType, Temp, (Int32)pVictim,
                                                                             bPoliceDontCare);
        }
    }
    if (CrimeType == CRIME_HIT_COP)
        FindPlayerPed(-1)->SetWantedLevelNoDrop(1);
    else if (CrimeType == CRIME_SHOOT_COP || CrimeType == CRIME_STAB_COP)
        FindPlayerPed(-1)->SetWantedLevelNoDrop(2);
}
