#include "AEPedWeaponAudioEntity.h"
#include "PC/GameAudioEvents.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Weapons/Weapon.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84c9d0-84ca70, #383)
#include "../Vehicles/handlingMgr.h"

void CAEPedWeaponAudioEntity::AddAudioEvent(tAudioEvent AudioEvent)
{
    if (!m_bInitialised)
    {
        return;
    }

    if (m_pParentPed)
    {
        CWeapon *pWeapon = m_pParentPed->GetWeapon();

        // the original tests the weapon, which Android's doesn't
        if (pWeapon)
        {
            switch (AudioEvent)
            {
            case AUDIO_EVENT_WEAPON_FIRE:
            case AUDIO_EVENT_WEAPON_FIRE_MINIGUN_AMMO:
            case AUDIO_EVENT_WEAPON_FIRE_MINIGUN_NO_AMMO:
                WeaponFire(pWeapon->m_eWeaponType, m_pParentPed, AudioEvent);
                break;
            case AUDIO_EVENT_WEAPON_STEALTH_KILL:
                ReportStealthKill(pWeapon->m_eWeaponType, m_pParentPed, AudioEvent);
                break;
            case AUDIO_EVENT_WEAPON_RELOAD_A:
            case AUDIO_EVENT_WEAPON_RELOAD_B:
                WeaponReload(pWeapon->m_eWeaponType, m_pParentPed, AudioEvent);
                break;
            case AUDIO_EVENT_WEAPON_CHAINSAW_IDLE:
            case AUDIO_EVENT_WEAPON_CHAINSAW_ACTIVE:
            case AUDIO_EVENT_WEAPON_CHAINSAW_CUTTING:
                ReportChainsawEvent(m_pParentPed, AudioEvent);
                break;
            }
        }
    }
}

void CAEPedWeaponAudioEntity::Initialise(CEntity *pPed)
{
    m_pParentPed = (CPed *)pPed;
    CAEWeaponAudioEntity::Initialise();
    m_bInitialised = true;
}

void CAEPedWeaponAudioEntity::Terminate()
{
    m_bInitialised = false;
    m_pParentPed = NULL;
    CAEWeaponAudioEntity::Terminate();
}

void CAEPedWeaponAudioEntity::Service()
{
    Bool8 bFlameThrowerActive = false;

    if (m_pParentPed)
    {
        if (!m_pParentPed->m_nPedFlags.bInVehicle && !m_pParentPed->GetPedIntelligence()->GetTaskSwim())
        {
            CWeapon *pWeapon = m_pParentPed->GetWeapon();

            // the original tests the weapon here too
            if (pWeapon && pWeapon->m_eWeaponType == WEAPONTYPE_FLAMETHROWER)
            {
                bFlameThrowerActive = true;
            }
        }
    }

    if (bFlameThrowerActive)
    {
        PlayFlameThrowerIdleGasLoop(m_pParentPed);
    }
    else
    {
        StopFlameThrowerIdleGasLoop();
    }
}
