#include "copped.h"
#include "PedType.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/player.h"
#include "../Vehicles/Vehicle.h"

CCopPed::~CCopPed()
{
    if (FindPlayerPed(-1))
        FindPlayerWanted(-1)->RemovePursuitCop(this);
    if (m_pPartner)
        m_pPartner->CleanUpOldReference((CEntity **)&m_pPartner);
    ClearCriminalsToKill();
}

void CCopPed::SetPartner(CCopPed *pPed)
{
    if (m_pPartner)
        m_pPartner->CleanUpOldReference((CEntity **)&m_pPartner);
    m_pPartner = pPed;
    if (m_pPartner)
        m_pPartner->RegisterReference((CEntity **)&m_pPartner);
}

int32 CCopPed::AddCriminalToKill(CPed *pCriminal)
{
    int32 index = -1;
    int32 i;
    // FAKEMATCH (#492): Android returns early from each of these tests, but then the last return gets an epilogue of its own,
    // where the original has one exit
    if (pCriminal && !pCriminal->IsPlayer() && pCriminal->GetPedType() != PEDTYPE_COP &&
        pCriminal->GetPedType() != PEDTYPE_MEDIC && pCriminal->GetPedType() != PEDTYPE_FIRE &&
        pCriminal->GetPedType() < PEDTYPE_MISSION1 && pCriminal->GetCharCreatedBy() != MISSION_CHAR)
    {
        for (i = 0; i < 5; i++)
        {
            if (m_aCriminalsImAfter[i] && m_aCriminalsImAfter[i]->m_nHealth <= 0.0f)
            {
                m_aCriminalsImAfter[i]->CleanUpOldReference((CEntity **)&m_aCriminalsImAfter[i]);
                m_aCriminalsImAfter[i] = NULL;
            }
        }
        // FAKEMATCH (#492): the jnp only comes from <=
        if (!(pCriminal->m_nHealth <= 0.0f))
        {
            for (i = 0; i < 5; i++)
            {
                if (!m_aCriminalsImAfter[i] && index == -1)
                    index = i;
                else if (m_aCriminalsImAfter[i] == pCriminal)
                    return i;
            }
            if (index != -1)
            {
                m_aCriminalsImAfter[index] = pCriminal;
                pCriminal->RegisterReference((CEntity **)&m_aCriminalsImAfter[index]);
                pCriminal->m_nPedFlags.bWantedByPolice = true;
                pCriminal->DontUseSmallerRemovalRange = CTimer::m_snTimeInMilliseconds + 300000;
                pCriminal->m_nPedFlags.bCullExtraFarAway = true;
                pCriminal->fRemoveRangeMultiplier = 0.3f;
                if (pCriminal->m_pMyVehicle)
                {
                    pCriminal->m_pMyVehicle->ExtendedRemovalRange = 255;
                    pCriminal->m_pMyVehicle->m_nVehicleFlags.bNeverUseSmallerRemovalRange = true;
                }
                if (m_pPartner)
                    m_pPartner->AddCriminalToKill(pCriminal);
            }
            return index;
        }
    }
    return -1;
}

void CCopPed::RemoveCriminalToKill(CPed *pCriminal, int32 i)
{
    if (m_aCriminalsImAfter[i])
    {
        m_aCriminalsImAfter[i]->CleanUpOldReference((CEntity **)&m_aCriminalsImAfter[i]);
        m_aCriminalsImAfter[i] = NULL;
    }
}

void CCopPed::ClearCriminalsToKill()
{
    for (int i = 0; i < 5; i++)
    {
        if (m_aCriminalsImAfter[i])
        {
            m_aCriminalsImAfter[i]->DontUseSmallerRemovalRange = CTimer::m_snTimeInMilliseconds;
            m_aCriminalsImAfter[i]->m_nPedFlags.bCullExtraFarAway = false;
            m_aCriminalsImAfter[i]->fRemoveRangeMultiplier = 1.0f;
            if (m_aCriminalsImAfter[i])
                m_aCriminalsImAfter[i]->CleanUpOldReference((CEntity **)&m_aCriminalsImAfter[i]);
            m_aCriminalsImAfter[i] = NULL;
        }
    }
}
