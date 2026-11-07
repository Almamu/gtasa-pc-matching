#include "pickups.h"
#include "gamelogic.h"
#include "../Core/localisation.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/ModelIndices.h"
#include "../Collision/ColLine.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/Object.h"
#include "../Peds/PlayerPed.h"
#include "../Text/text.h"
#include "../Weapons/Weapon.h"
#include "../Weapons/WeaponInfo.h"
#include <string.h>

CPickup CPickups::aPickUps[NUMPICKUPS];
CPickupMessage CPickups::aMessages[NUMPICKUPMESSAGES];
UInt16 CPickups::NumMessages;
Int32 CPickups::aPickUpsCollected[NUMCOLLECTEDPICKUPS];
UInt16 CPickups::CollectedPickUpIndex;
bool CPickups::bPickUpcamActivated;
CEntity *CPickups::pPlayerVehicle;
CVector CPickups::StaticCamCoors;
UInt32 CPickups::StaticCamStartTime;
Int32 CPickups::PlayerOnWeaponPickup;
uint8 CPickups::DisplayHelpMessage = 10;

void CPickups::Init()
{
    NumMessages = 0;
    for (Int32 C = 0; C < NUMPICKUPS; C++)
    {
        aPickUps[C].Type = PICKUP_NONE;
        aPickUps[C].ReferenceIndex = 1;
        aPickUps[C].pObject = NULL;
    }

    for (Int32 C = 0; C < NUMCOLLECTEDPICKUPS; C++)
    {
        aPickUpsCollected[C] = 0;
    }
    CollectedPickUpIndex = 0;

    DisplayHelpMessage = 10;
}

Int32 CPickups::ModelForWeapon(eWeaponType WeaponType)
{
    return CWeaponInfo::GetWeaponInfo(WeaponType, 1)->GetModelId();
}

Int32 CPickups::GenerateNewOne_WeaponType(CVector Coors, eWeaponType WeaponType, UInt8 Type, UInt32 Value,
                                          bool bPingOutOfPlayer, char *pString)
{
    return GenerateNewOne(Coors, ModelForWeapon(WeaponType), Type, Value, 0, bPingOutOfPlayer, pString);
}

bool CPickups::IsPickUpPickedUp(Int32 PickUpNum)
{
    for (UInt32 loop = 0; loop < NUMCOLLECTEDPICKUPS; loop++)
    {
        if (aPickUpsCollected[loop] == PickUpNum)
        {
            aPickUpsCollected[loop] = 0;
            return true;
        }
    }
    return false;
}

void CPickups::RemovePickUp(Int32 PickUpNum)
{
    Int32 ActualIndex = GetActualPickupIndex(PickUpNum);
    if (ActualIndex == -1)
        return;
    aPickUps[ActualIndex].Remove();
}

void CPickups::UpdateMoneyPerDay(Int32 PickUpNum, UInt16 NewVal)
{
    Int32 ActualIndex = GetActualPickupIndex(PickUpNum);
    if (ActualIndex == -1)
        return;
    aPickUps[ActualIndex].MoneyPerDay = NewVal;
}

void CPickups::DetonateMinesHitByGunShot(CVector *pStart, CVector *pEnd)
{
    for (Int32 Index = 0; Index < NUMPICKUPS; Index++)
    {
        if (aPickUps[Index].Type == PICKUP_NAUTICAL_MINE_ARMED)
            aPickUps[Index].ProcessGunShot(pStart, pEnd);
    }
}

void CPickup::GetRidOfObjects()
{
    if (pObject)
    {
        CWorld::Remove(pObject);
        delete pObject;
        pObject = NULL;
    }
}

#ifdef NONMATCHING
// The same instructions, but for the padding ahead of the loop: lea esp, [esp] is three bytes here, 8d 24 24, and four in ours, so
// everything after it is a byte off. cl doesn't choose that form itself, so the original looks rewritten after compiling
CPickup *CPickups::FindPickUpForThisObject(CObject *pObj)
{
    for (Int32 C = 0; C < NUMPICKUPS; C++)
    {
        if (aPickUps[C].Type != PICKUP_NONE && aPickUps[C].pObject == pObj)
            return &aPickUps[C];
    }
    return aPickUps;
}
#endif

void CPickups::RemoveUnnecessaryPickups(const CVector &Centre, float Radius)
{
    for (Int32 Pickup = 0; Pickup < NUMPICKUPS; Pickup++)
    {
        if (aPickUps[Pickup].Type == PICKUP_ONCE_TIMEOUT || aPickUps[Pickup].Type == PICKUP_MONEY)
        {
            if ((aPickUps[Pickup].GetCoors() - Centre).Magnitude() < Radius)
                aPickUps[Pickup].Remove();
        }
    }
}

bool CPickups::TestForPickupsInBubble(CVector TestCoors, float Radius)
{
    for (Int32 Pickup = 0; Pickup < NUMPICKUPS; Pickup++)
    {
        if ((aPickUps[Pickup].GetCoors() - TestCoors).Magnitude() < Radius)
            return true;
    }
    return false;
}

void CPickups::PassTime(UInt32 MilliSeconds)
{
    for (Int32 PickUp = 0; PickUp < NUMPICKUPS; PickUp++)
    {
        if (aPickUps[PickUp].Type != PICKUP_NONE && aPickUps[PickUp].Type != PICKUP_ASSET_REVENUE)
        {
            if (aPickUps[PickUp].RegenerationTime > MilliSeconds)
                aPickUps[PickUp].RegenerationTime -= MilliSeconds;
            else
                aPickUps[PickUp].RegenerationTime = 0;
        }
    }
}

#ifdef NONMATCHING
// One instruction: the original has cmp ax, 0x14 as 66 83 f8 14, and ours is cl's 66 3d 14 00
void CPickups::AddToCollectedPickupsArray(int32 ArrayIndex)
{
    int32 UniqueIndex = GetUniquePickupIndex(ArrayIndex);
    aPickUpsCollected[CollectedPickUpIndex] = UniqueIndex;
    CollectedPickUpIndex++;
    if (CollectedPickUpIndex >= NUMCOLLECTEDPICKUPS)
        CollectedPickUpIndex = 0;
}
#endif

int32 CPickups::GetNewUniquePickupIndex(int32 ArrayIndex)
{
    if (aPickUps[ArrayIndex].ReferenceIndex < 0xfffe)
        aPickUps[ArrayIndex].ReferenceIndex++;
    else
        aPickUps[ArrayIndex].ReferenceIndex = 1;

    return GetUniquePickupIndex(ArrayIndex);
}

int32 CPickups::GetUniquePickupIndex(int32 ArrayIndex)
{
    int32 UniqueId = ArrayIndex | (aPickUps[ArrayIndex].ReferenceIndex << 16);
    return UniqueId;
}

int32 CPickups::GetActualPickupIndex(int32 Index)
{
    if (Index == -1)
        return -1;

    int32 ArrayIndex = Index & 0xffff;
    UInt16 ReferenceIndexOfThisPickup = (UInt32)Index >> 16;

    if (ReferenceIndexOfThisPickup != aPickUps[ArrayIndex].ReferenceIndex)
        return -1;

    return ArrayIndex;
}

void CPickups::RemovePickupObjects()
{
    for (Int32 C = 0; C < NUMPICKUPS; C++)
    {
        if (aPickUps[C].Type != PICKUP_NONE)
        {
            if (aPickUps[C].pObject)
            {
                aPickUps[C].GetRidOfObjects();
                aPickUps[C].bIsPickupNearby = false;
            }
        }
    }
}

void CPickups::RemovePickUpsInArea(float MinX, float MaxX, float MinY, float MaxY, float MinZ, float MaxZ)
{
    for (Int32 C = 0; C < NUMPICKUPS; C++)
    {
        if (aPickUps[C].Type != PICKUP_NONE)
        {
            if (aPickUps[C].GetCoorsX() >= MinX && aPickUps[C].GetCoorsX() <= MaxX && aPickUps[C].GetCoorsY() >= MinY &&
                aPickUps[C].GetCoorsY() <= MaxY && aPickUps[C].GetCoorsZ() >= MinZ && aPickUps[C].GetCoorsZ() <= MaxZ)
            {
                aPickUps[C].Remove();
            }
        }
    }
}

char *CPickup::FindStringForTextIndex(Int32 TextIndex)
{
    switch (TextIndex)
    {
    case 1:
        return "PROP_3";
    case 2:
        return "PROP_4";
    }
    return "FESZ_CA";
}
