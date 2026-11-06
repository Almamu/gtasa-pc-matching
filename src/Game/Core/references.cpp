#include "references.h"
#include "Entity.h"
#include "player.h"
#include "Pools.h"
#include "../Objects/CutsceneObject.h"
#include "../Peds/copped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Heli.h"

CReference *CReferences::pEmptyList;
CReference CReferences::aRefs[3000];

void CReferences::Init()
{
    Int16 C;

    pEmptyList = &aRefs[0];

    for (C = 0; C < 3000; C++)
    {
        aRefs[C].pNext = &aRefs[C] + 1;
        aRefs[C].ppReferenceAddress = NULL;
    }

    aRefs[3000 - 1].pNext = NULL;
}

Int32 CReferences::ListSize(CReference *pListHead)
{
    CReference *pRef = pListHead;
    Int32 Size = 0;

    while (pRef)
    {
        pRef = pRef->pNext;
        Size++;
    }

    return Size;
}

void CEntity::ResolveReferences()
{
    CReference *pRef;

    for (pRef = pReferences; pRef; pRef = pRef->pNext)
    {
        if (*pRef->ppReferenceAddress == this)
            *pRef->ppReferenceAddress = NULL;
    }

    pRef = pReferences;
    if (pRef)
    {
        pRef->ppReferenceAddress = NULL;
        while (pRef->pNext)
        {
            pRef = pRef->pNext;
            pRef->ppReferenceAddress = NULL;
        }
        pRef->pNext = CReferences::pEmptyList;
        CReferences::pEmptyList = pReferences;
        pReferences = NULL;
    }
}

void CEntity::PruneReferences()
{
    int32 count = 0;
    CReference *pRef, **ppRef, *pNextRef;

    pRef = pReferences;
    ppRef = &pReferences;
    while (pRef)
    {
        if (*pRef->ppReferenceAddress != this)
        {
            pNextRef = pRef->pNext;
            *ppRef = pNextRef;
            pRef->pNext = CReferences::pEmptyList;
            CReferences::pEmptyList = pRef;
            pRef->ppReferenceAddress = NULL;
            pRef = pNextRef;
            count++;
        }
        else
        {
            ppRef = &pRef->pNext;
            pRef = pRef->pNext;
        }
    }
}

void CReferences::RemoveReferencesToPlayer()
{
    if (FindPlayerVehicle(-1, false))
        FindPlayerVehicle(-1, false)->ResolveReferences();

    if (FindPlayerPed(-1))
    {
        FindPlayerPed(-1)->ResolveReferences();
        CPedGroups::ms_groups[FindPlayerPed(-1)->GetPlayerData()->m_PlayerGroup].GetGroupMembership()->SetLeader(
            FindPlayerPed(-1));
        CPedGroups::ms_groups[FindPlayerPed(-1)->GetPlayerData()->m_PlayerGroup].Process();
    }
}

void CReferences::PruneAllReferencesInWorld()
{
    CPedPool &PedPool = CPools::GetPedPool();
    CPed *pPed;
    int32 i = PedPool.GetSize();
    while (i--)
    {
        pPed = PedPool.GetSlot(i);
        if (pPed)
            pPed->PruneReferences();
    }

    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    CVehicle *pVeh;
    i = VehiclePool.GetSize();
    while (i--)
    {
        pVeh = VehiclePool.GetSlot(i);
        if (pVeh)
            pVeh->PruneReferences();
    }

    CObjectPool &ObjectPool = CPools::GetObjectPool();
    CObject *pObj;
    i = ObjectPool.GetSize();
    while (i--)
    {
        pObj = ObjectPool.GetSlot(i);
        if (pObj)
            pObj->PruneReferences();
    }
}
