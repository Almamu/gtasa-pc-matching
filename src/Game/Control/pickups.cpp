#include "pickups.h"
#include "gamelogic.h"
#include "replay.h"
#include "darkel.h"
#include "script.h"
#include "../Animation/CutsceneMgr.h"
#include "../Audio/PC/GameAudioEvents.h"
#include "../Audio/AudioEngine.h"
#include "../FrontEnd/Radar.h"
#include "../Core/Stats.h"
#include "garages.h"
#include "../Weapons/explosion.h"
#include "../Core/General.h"
#include "../Collision/Collision.h"
#include "../Core/localisation.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/Camera.h"
#include "../Core/Pad.h"
#include "../Peds/PedIntelligence.h"
#include "../Task/TaskTypes.h"
#include "../Task/TaskJumpFall.h"
#include "../Event/Events.h"
#include "../Core/World.h"
#include "../Core/ModelIndices.h"
#include "../Collision/ColLine.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/WeaponModelInfo.h"
#include "../Objects/Object.h"
#include "../Peds/PlayerPed.h"
#include "../Text/text.h"
#include "../Renderer/Shadows.h"
#include "../Renderer/Coronas.h"
#include "../Renderer/Sprite.h"
#include "../Renderer/PostEffects.h"
#include "../Core/Clock.h"
#include "../Text/messages.h"
#include "../Renderer/font.h"
#include "../skeleton/skeleton.h"
#include "../Core/Debug.h"
#include "../Weapons/Weapon.h"
#include "../Weapons/WeaponInfo.h"
#include "../Renderer/Streaming.h"
#include "../FrontEnd/hud.h"
#include "../Vehicles/WaterLevel.h"
#include "../Vehicles/Heli.h"
#include "../Audio/PC/GlobalSpeechContexts.h"
#include <stdio.h>
#include <string.h>

#define strcasecmp _stricmp

typedef struct
{
    uint8 r;
    uint8 g;
    uint8 b;
    float scale;
} WeaponPickupDisplay;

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
Int32 CollectPickupBuffer;

static WeaponPickupDisplay aWeaponDisplay[54] = {
    {128, 128, 128, 1.0f}, {128, 128, 128, 1.0f}, {97, 194, 247, 1.0f},  {97, 194, 247, 1.0f},  {97, 194, 247, 1.0f},
    {97, 194, 247, 1.0f},  {97, 194, 247, 1.0f},  {97, 194, 247, 1.0f},  {97, 194, 247, 1.0f},  {97, 194, 247, 1.0f},
    {97, 97, 97, 1.0f},    {97, 97, 97, 1.0f},    {97, 97, 97, 1.0f},    {97, 97, 97, 1.0f},    {97, 97, 97, 1.0f},
    {97, 97, 97, 1.0f},    {27, 89, 130, 1.0f},   {27, 89, 130, 1.0f},   {27, 89, 130, 1.0f},   {27, 89, 130, 1.0f},
    {27, 89, 130, 1.0f},   {27, 89, 130, 1.0f},   {149, 194, 24, 1.0f},  {149, 194, 24, 1.0f},  {149, 194, 24, 1.0f},
    {45, 155, 90, 1.0f},   {45, 155, 90, 1.0f},   {45, 155, 90, 1.0f},   {255, 227, 79, 1.0f},  {255, 227, 79, 1.0f},
    {254, 137, 0, 1.0f},   {254, 137, 0, 1.0f},   {255, 227, 79, 1.0f},  {249, 131, 215, 1.0f}, {249, 131, 215, 1.0f},
    {164, 40, 178, 1.0f},  {164, 40, 178, 1.0f},  {164, 40, 178, 1.0f},  {164, 40, 178, 1.0f},  {164, 40, 178, 1.0f},
    {164, 40, 178, 1.0f},  {97, 194, 247, 1.0f},  {69, 69, 69, 1.0f},    {69, 69, 69, 1.0f},    {69, 69, 69, 1.0f},
    {69, 69, 69, 1.0f},    {69, 69, 69, 1.0f},    {255, 100, 100, 1.0f}, {128, 255, 128, 1.0f}, {100, 100, 255, 1.0f},
    {255, 255, 100, 1.0f}, {255, 100, 100, 1.0f}, {54, 104, 44, 1.0f},   {54, 104, 44, 1.0f}};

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

// The crack moved this function and reassembled it: its padding ahead of the loop is lea esp, [esp] in three bytes, 8d 24 24,
// where cl's is four, so it's recorded as equivalent
CPickup *CPickups::FindPickUpForThisObject(CObject *pObj)
{
    for (Int32 C = 0; C < NUMPICKUPS; C++)
    {
        if (aPickUps[C].Type != PICKUP_NONE && aPickUps[C].pObject == pObj)
            return &aPickUps[C];
    }
    return aPickUps;
}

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

// The crack moved this function and reassembled it: cmp ax, 0x14 is 66 83 f8 14 there, where cl's is 66 3d 14 00, so it's
// recorded as equivalent
void CPickups::AddToCollectedPickupsArray(int32 ArrayIndex)
{
    int32 UniqueIndex = GetUniquePickupIndex(ArrayIndex);
    aPickUpsCollected[CollectedPickUpIndex] = UniqueIndex;
    CollectedPickUpIndex++;
    if (CollectedPickUpIndex >= NUMCOLLECTEDPICKUPS)
        CollectedPickUpIndex = 0;
}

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

Int32 CPickups::GenerateNewOne(CVector Coors, UInt32 ModelIndex, UInt8 Type, UInt32 ArgMonetaryValue,
                               UInt32 ArgMoneyPerDay, bool bPingOutOfPlayer, char *pString)
{
    Int32 FreeSlot;
    bool bFoundFreeSlot = false;

    if (!(Type != PICKUP_FLOATINGPACKAGE && Type != PICKUP_NAUTICAL_MINE_INACTIVE && bPingOutOfPlayer == false))
    {
        FreeSlot = NUMPICKUPS - 1;
        while (FreeSlot >= 0 && aPickUps[FreeSlot].Type != PICKUP_NONE)
            FreeSlot--;
        if (FreeSlot >= 0)
            bFoundFreeSlot = true;
    }

    if (!bFoundFreeSlot)
    {
        FreeSlot = 0;
        while (FreeSlot < NUMPICKUPS && aPickUps[FreeSlot].Type != PICKUP_NONE)
            FreeSlot++;
        if (FreeSlot < NUMPICKUPS)
            bFoundFreeSlot = true;
    }

    if (!bFoundFreeSlot)
    {
        FreeSlot = 0;
        while (FreeSlot < NUMPICKUPS && aPickUps[FreeSlot].Type != PICKUP_MONEY)
            FreeSlot++;

        if (FreeSlot >= NUMPICKUPS)
        {
            FreeSlot = 0;
            while (FreeSlot < NUMPICKUPS && aPickUps[FreeSlot].Type != PICKUP_ONCE_TIMEOUT &&
                   aPickUps[FreeSlot].Type != PICKUP_ONCE_TIMEOUT_SLOW)
                FreeSlot++;
        }

        // returning here, where Android tests FreeSlot < NUMPICKUPS, makes the call below rare enough that cl calls
        // FindTextIndexForString as the original does, where it inlines it otherwise: the code is the same
        if (FreeSlot >= NUMPICKUPS)
            return -1;
        aPickUps[FreeSlot].GetRidOfObjects();
    }

    if (FreeSlot >= NUMPICKUPS)
        return -1;

    aPickUps[FreeSlot].Type = Type;
    aPickUps[FreeSlot].State = PICKUP_STATE_ON;
    aPickUps[FreeSlot].MonetaryValue = ArgMonetaryValue;
    aPickUps[FreeSlot].MoneyPerDay = ArgMoneyPerDay;
    aPickUps[FreeSlot].CurrentValue = 0.0f;
    aPickUps[FreeSlot].RegenerationTime = CTimer::GetTimeInMilliseconds();
    aPickUps[FreeSlot].bHelpMessageDisplayed = false;
    aPickUps[FreeSlot].bNoAmmo = bPingOutOfPlayer;

    if (Type == PICKUP_ONCE_TIMEOUT)
    {
        aPickUps[FreeSlot].RegenerationTime = CTimer::GetTimeInMilliseconds() + 20000;
    }
    if (Type == PICKUP_ONCE_TIMEOUT_SLOW)
    {
        aPickUps[FreeSlot].RegenerationTime = CTimer::GetTimeInMilliseconds() + 120000;
    }
    if (Type == PICKUP_MONEY)
    {
        aPickUps[FreeSlot].RegenerationTime = CTimer::GetTimeInMilliseconds() + 30000;
    }
    if (Type == PICKUP_MINE_INACTIVE || Type == PICKUP_MINE_ARMED)
    {
        aPickUps[FreeSlot].Type = PICKUP_MINE_INACTIVE;
        aPickUps[FreeSlot].RegenerationTime = CTimer::GetTimeInMilliseconds() + 1500;
    }

    if (Type == PICKUP_NAUTICAL_MINE_INACTIVE || Type == PICKUP_NAUTICAL_MINE_ARMED)
    {
        aPickUps[FreeSlot].Type = PICKUP_NAUTICAL_MINE_INACTIVE;
        aPickUps[FreeSlot].RegenerationTime = CTimer::GetTimeInMilliseconds() + 1500;
    }

    aPickUps[FreeSlot].MI = ModelIndex;

    aPickUps[FreeSlot].TextIndex = CPickup::FindTextIndexForString(pString);

    aPickUps[FreeSlot].SetCoors(Coors);

    aPickUps[FreeSlot].bIsPickupNearby = aPickUps[FreeSlot].IsPickUpCloseEnoughForObjects();
    aPickUps[FreeSlot].pObject = NULL;

    if (aPickUps[FreeSlot].bIsPickupNearby)
    {
        aPickUps[FreeSlot].GiveUsAPickUpObject(&aPickUps[FreeSlot].pObject, -1);
        if (aPickUps[FreeSlot].pObject)
            CWorld::Add(aPickUps[FreeSlot].pObject);
    }

    return GetNewUniquePickupIndex(FreeSlot);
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

extern UInt16 AmmoForWeapon_OnStreet[47];

eWeaponType CPickups::WeaponForModel(Int32 MI)
{
    if (MI == MI_PICKUP_BODYARMOUR)
        return WEAPONTYPE_ARMOUR;
    if (MI == MI_PICKUP_HEALTH)
        return WEAPONTYPE_LAST_WEAPONTYPE;
    if (MI == MI_PICKUP_ADRENALINE)
        return WEAPONTYPE_ARMOUR;
    // the jetpack's model, tested before -1 here, where Android tests it inside
    if (MI == 370)
        return WEAPONTYPE_LAST_WEAPONTYPE;
    if (MI != -1)
    {
        CBaseModelInfo *pModelInfo = CModelInfo::GetModelInfo(MI);
        if (pModelInfo->GetModelType() == MI_TYPE_WEAPON)
            return (eWeaponType)((CWeaponModelInfo *)pModelInfo)->GetWeaponInfo();
    }
    return WEAPONTYPE_UNARMED;
}

void CPickup::ExtractAmmoFromPickup(CPlayerPed *pPlayerPed)
{
    eWeaponType weaponType = CPickups::WeaponForModel(pObject->GetModelIndex());
    int32 slot = CWeaponInfo::GetWeaponInfo(weaponType, WEAPONSKILL_STD)->m_nWeaponSlot;

    if (Type != PICKUP_IN_SHOP && CWeapon::WeaponGroupSharesAmmo(slot))
    {
        if (MonetaryValue)
        {
            pPlayerPed->GrantAmmo(weaponType, MonetaryValue);
            AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_WEAPON, 0.0f, 1.0f);
        }
        else if (!bNoAmmo)
        {
            pPlayerPed->GrantAmmo(weaponType, AmmoForWeapon_OnStreet[weaponType]);
            AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_WEAPON, 0.0f, 1.0f);
        }
        MonetaryValue = 0;
        bNoAmmo = true;
    }
}

void CPickups::PickedUpOyster()
{
    // stats 243 OYSTERS_COLLECTED and 244 TOTAL_OYSTERS
    AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_COLLECTABLE1, 0.0f, 1.0f);

    CStats::IncrementStat(243, 1.0f);

    CWorld::Players[0].Score += 100;

    if (CStats::GetStatValue(243) == CStats::GetStatValue(244))
    {
        CGarages::TriggerMessage("OY_ALL", -1, 5000, -1);
        CWorld::Players[0].Score += 100000;
    }
    else
    {
        CGarages::TriggerMessage("OY_ONE", CStats::GetStatValue(243), 5000,
                                 CStats::GetStatValue(244));
    }
}

void CPickups::PickedUpHorseShoe()
{
    // stats 241 HORSESHOES_COLLECTED, 242 TOTAL_HORSESHOES and 233 LUCK
    AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_COLLECTABLE1, 0.0f, 1.0f);

    CStats::IncrementStat(241, 1.0f);
    CStats::IncrementStat(233, 1000.0f / CStats::GetStatValue(242));

    CWorld::Players[0].Score += 100;

    if (CStats::GetStatValue(241) == CStats::GetStatValue(242))
    {
        CGarages::TriggerMessage("HO_ALL", -1, 5000, -1);
        CWorld::Players[0].Score += 100000;
    }
    else
    {
        CGarages::TriggerMessage("HO_ONE", CStats::GetStatValue(241), 5000,
                                 CStats::GetStatValue(242));
    }
}

void CPickup::Remove()
{
    Int32 UniqueIndex, ActualIndex;

    ActualIndex = this - CPickups::aPickUps;
    UniqueIndex = CPickups::GetUniquePickupIndex(ActualIndex);

    CRadar::ClearBlipForEntity(BLIPTYPE_PICKUP, UniqueIndex);
    GetRidOfObjects();
    Type = PICKUP_NONE;
    State = PICKUP_STATE_OFF;
}

void CPickups::RemoveMissionPickUps()
{
    for (Int32 C = 0; C < NUMPICKUPS; C++)
    {
        if (aPickUps[C].Type == PICKUP_ONCE_FOR_MISSION)
            aPickUps[C].Remove();
    }
}

void CPickups::ReInit()
{
    Int32 C;

    NumMessages = 0;
    for (C = 0; C < NUMPICKUPS; C++)
    {
        if (aPickUps[C].Type != PICKUP_NONE)
            aPickUps[C].Remove();
    }

    Init();
}

void CPickup::ProcessGunShot(CVector *pStart, CVector *pEnd)
{
    CColLine TempLine(*pStart, *pEnd);
    CColSphere TempSphere;

    if (pObject)
    {
        TempSphere.m_vecCentre = pObject->GetPosition();
        TempSphere.m_fRadius = 4.0f;

        if (CCollision::TestLineSphere(TempLine, TempSphere))  // no == true here
        {
            CExplosion::AddExplosion(NULL, NULL, EXP_TYPE_MINE, pObject->GetPosition(), 0, true, -1.0f, false);
            Remove();
        }
    }
}

void CPickups::CreateSomeMoney(CVector PickUpCoors, Int32 Amount)
{
    Int32 Number, i;
    bool bOnGround;

    Number = Amount / 20 + 1;
    Number = MIN(Number, 7);
    Amount /= Number;  // each pickup's share

    for (i = 0; i < Number; i++)
    {
        PickUpCoors.x += CMaths::Sin((CGeneral::GetRandomNumber() & 255) * (TWOPI / 256.0f)) * 1.5f;
        PickUpCoors.y += CMaths::Cos((CGeneral::GetRandomNumber() & 255) * (TWOPI / 256.0f)) * 1.5f;
        PickUpCoors.z =
            CWorld::FindGroundZFor3DCoord(PickUpCoors.x, PickUpCoors.y, PickUpCoors.z, &bOnGround, NULL) + 0.5f;

        if (bOnGround)
        {
            GenerateNewOne(PickUpCoors, MI_MONEY, PICKUP_MONEY, Amount + (CGeneral::GetRandomNumber() & 3), 0,
                           false, NULL);
        }
    }
}

void CPickups::PictureTaken()
{
    Int32 PickUpToBeRemoved = -1;
    float ToBeRemovedDist = 999999.9f, Dist;

    for (Int32 Pickup = 0; Pickup < NUMPICKUPS; Pickup++)
    {
        if (aPickUps[Pickup].Type == PICKUP_SNAPSHOT)
        {
            Dist = (aPickUps[Pickup].GetCoors() - TheCamera.GetPosition()).Magnitude();
            if (Dist < 90.0f / TheCamera.FindCamFOV() * 20.0f)
            {
                if (TheCamera.IsSphereVisible(aPickUps[Pickup].GetCoors(), 0.2f))
                    if (Dist < ToBeRemovedDist)
                    {
                        PickUpToBeRemoved = Pickup;
                        ToBeRemovedDist = Dist;
                    }
            }
        }
    }

    if (PickUpToBeRemoved >= 0)
    {
        aPickUps[PickUpToBeRemoved].Remove();

        CWorld::Players[0].Score += 100;

        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_COLLECTABLE1, 0.0f, 1.0f);

        // stats 231 SNAPSHOTS_TAKEN and 232 TOTAL_SNAPSHOTS
        CStats::IncrementStat(231, 1.0f);

        if (CStats::GetStatValue(231) == CStats::GetStatValue(232))
        {
            CGarages::TriggerMessage("SN_ALL", -1, 5000, -1);
            CWorld::Players[CWorld::PlayerInFocus].Score += 100000;
        }
        else
        {
            CGarages::TriggerMessage("SN_ONE", CStats::GetStatValue(231), 5000, CStats::GetStatValue(232));
        }
    }
}

void CPickups::Update()
{
    Int32 Batch, Index;

    if (CReplay::Mode == 1)
        return;

    Batch = CTimer::m_FrameCounter % 32;
    for (Index = Batch * NUMPICKUPS / 32; Index < (Batch + 1) * NUMPICKUPS / 32; Index++)
    {
        if (aPickUps[Index].Type != PICKUP_NONE)
        {
            if (aPickUps[Index].IsPickUpCloseEnoughForObjects())
            {
                aPickUps[Index].bIsPickupNearby = true;
                if (aPickUps[Index].State == PICKUP_STATE_ON && !aPickUps[Index].pObject)
                {
                    aPickUps[Index].GiveUsAPickUpObject(&aPickUps[Index].pObject, -1);
                    if (aPickUps[Index].pObject)
                        CWorld::Add(aPickUps[Index].pObject);
                }
            }
            else
            {
                aPickUps[Index].bIsPickupNearby = false;
                if (aPickUps[Index].pObject)
                    aPickUps[Index].GetRidOfObjects();
            }
        }
    }

    if (CPad::GetPad(0)->CollectPickupJustDown())
        CollectPickupBuffer = 6;
    else
        CollectPickupBuffer = MAX(0, CollectPickupBuffer - 1);

    if (PlayerOnWeaponPickup)
        PlayerOnWeaponPickup = MAX(0, PlayerOnWeaponPickup - 1);

    if (CPad::GetPad(0)->GetTarget())
        CollectPickupBuffer = 0;

    bool bPlayer1CanPickUp = false, bPlayer0CanPickUp;
    bPlayer0CanPickUp = CWorld::Players[0].pPed->PedCanPickUpPickUp();
    if (CWorld::Players[1].pPed)
        bPlayer1CanPickUp = CWorld::Players[1].pPed->PedCanPickUpPickUp();

    Batch = CTimer::m_FrameCounter % 6;
    for (Index = Batch * NUMPICKUPS / 6; Index < (Batch + 1) * NUMPICKUPS / 6; Index++)
    {
        if (aPickUps[Index].Type != PICKUP_NONE && aPickUps[Index].bIsPickupNearby)
        {
            if (bPlayer0CanPickUp &&
                aPickUps[Index].Update(FindPlayerPed(-1), FindPlayerVehicle(-1, false), CWorld::PlayerInFocus))
            {
                AddToCollectedPickupsArray(Index);
            }
            else if (bPlayer1CanPickUp && aPickUps[Index].Type != PICKUP_NONE && aPickUps[Index].bIsPickupNearby)
            {
                if (aPickUps[Index].Update(FindPlayerPed(1), FindPlayerVehicle(1, false), 1))
                    AddToCollectedPickupsArray(Index);
            }
        }
    }
}

void CPed::CreateDeadPedMoney()
{
    CVector PickUpCoors;

    if (!CLocalisation::StealFromDeadPed())
        return;

    if (GetPedType() == PEDTYPE_COP || GetPedType() == PEDTYPE_MEDIC || GetPedType() == PEDTYPE_FIRE)
        return;

    if (CharCreatedBy == MISSION_CHAR && !m_nPedFlags.bMoneyHasBeenGivenByScript)
        return;

    if (m_nPedFlags.bInVehicle)
        return;

    if (m_MoneyCarried >= 10)
    {
        PickUpCoors = GetPosition();
        CPickups::CreateSomeMoney(PickUpCoors, m_MoneyCarried);
        m_MoneyCarried = 0;
    }
}

bool CPickup::PickUpShouldBeInvisible()
{
    if (CCutsceneMgr::IsCutsceneRunning())
        return true;

    if (MI == MI_PICKUP_KILLFRENZY)
    {
        if (CTheScripts::IsPlayerOnAMission() || CDarkel::FrenzyOnGoing() || !CLocalisation::KillFrenzy())
            return true;
    }

    if (Type == PICKUP_2P && FindPlayerPed(1))
        return true;

    if (MI == MI_PICKUP_2P_KILLFRENZY && CLocalisation::GermanGame())
    {
        if ((GetCoors() - CVector(1479.0f, -1658.0f, 0.0f)).Magnitude2D() < 10.0f)
            return true;
        if ((GetCoors() - CVector(2511.0f, 1208.0f, 0.0f)).Magnitude2D() < 10.0f)
            return true;
    }

    if (TheCamera.m_WideScreenOn && Type != PICKUP_ASSET_REVENUE && MI != 366)
        return true;

    if (CGameLogic::IsCoopGameGoingOn())
    {
        eWeaponType weaponType = CPickups::WeaponForModel(MI);
        if (!CWeapon::CanBeUsedFor2Player(weaponType))
            return true;
    }

    return false;
}

// Android's bDoLightEffect (unused, though the DWARF has it as the constant true) is left out: with it as well as
// bShine, cl swaps the operands of Distance's x term.
void CPickups::DoPickUpEffects(CEntity *pEntity)
{
    CVector Coors;
    Int16 Index;  // into aWeaponDisplay: a weapon type, or one of the slots past the weapons for the other pickups
    float a, ca, sa;
    float Distance;
    bool bShine = false;

    CPickup *pPickUp = FindPickUpForThisObject((CObject *)pEntity);

    if (pEntity->GetModelIndex() == MI_PICKUP_CAMERA)
    {
        if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_CAMERA)
        {
            ((CObject *)pEntity)->m_nObjectFlags.bDoPreRenderButDontRender = false;
            bShine = true;
        }
        else
        {
            ((CObject *)pEntity)->m_nObjectFlags.bDoPreRenderButDontRender = true;

            if (CClock::GetGameClockHours() < 5 || CPostEffects::IsVisionFXActive())
            {
                Int32 Colour = CGeneral::GetRandomNumberInRange(100, 150);
                float Size = (CMaths::Sin((CTimer::GetTimeInMilliseconds() & 8191) * (6.28f / 8192.0f)) + 1.7f) * 3.7f;
                // original bug: the corona's ID is the address of the local pPickUp, not of the pickup
                CCoronas::RegisterCorona((UInt32)&pPickUp + 29, NULL, Colour, Colour * 0.7f, Colour * 0.7f, 255,
                                         pEntity->GetPosition(), Size, 100.0f, CCoronas::CORONATYPE_HEADLIGHT,
                                         CCoronas::FLARETYPE_NONE, CCoronas::CORREFL_NONE, CCoronas::LOSCHECK_OFF, 0,
                                         0.0f, false, 1.5f, false, 15.0f, false, false);
            }
        }
    }
    else
    {
        ((CObject *)pEntity)->m_nObjectFlags.bDoPreRenderButDontRender = pPickUp->PickUpShouldBeInvisible();
    }

    if (((CObject *)pEntity)->m_nObjectFlags.bDoPreRenderButDontRender)
        return;

    // PC leaves Index unset for the bribe, info, kill frenzy, property and save game pickups, where Android sets it to 0
    if (pEntity->GetModelIndex() == MI_PICKUP_ADRENALINE)
    {
        Index = WEAPONTYPE_LAST_WEAPONTYPE;  // the first slot past the weapons
    }
    else if (pEntity->GetModelIndex() == MI_PICKUP_BODYARMOUR)
    {
        Index = WEAPONTYPE_ARMOUR;
    }
    else if (pEntity->GetModelIndex() == MI_PICKUP_BRIBE)
    {
    }
    else if (pEntity->GetModelIndex() == MI_PICKUP_INFO || pEntity->GetModelIndex() == MI_PICKUP_KILLFRENZY)
    {
    }
    else if (pEntity->GetModelIndex() == MI_PICKUP_HEALTH || pEntity->GetModelIndex() == MI_PICKUP_BONUS)
    {
        Index = WEAPONTYPE_LAST_WEAPONTYPE;  // the first slot past the weapons
    }
    else if (pEntity->GetModelIndex() == MI_PICKUP_PROPERTY)
    {
    }
    else if (pEntity->GetModelIndex() == MI_PICKUP_PROPERTY_FORSALE)
    {
        Index = WEAPONTYPE_LAST_WEAPONTYPE;  // the first slot past the weapons
    }
    else if (pEntity->GetModelIndex() == MI_PICKUP_REVENUE)
    {
        Index = 53;  // aWeaponDisplay's last slot
    }
    else if (pEntity->GetModelIndex() == MI_PICKUP_SAVEGAME)
    {
    }
    else if (pEntity->GetModelIndex() == MI_PICKUP_CLOTHES)
    {
        Index = WEAPONTYPE_LAST_WEAPONTYPE;  // the first slot past the weapons
    }
    else
    {
        Index = WeaponForModel(pEntity->GetModelIndex());
    }

    if (((CObject *)pEntity)->m_nObjectFlags.bPickUpCostsMoney ||
        ((CObject *)pEntity)->m_nObjectFlags.bPickUpOutOfStock || ((CObject *)pEntity)->ObjectMessage ||
        ((CObject *)pEntity)->ObjectMessageAmount)
    {
        Distance = CMaths::Sqrt((TheCamera.GetPosition().x - pEntity->GetPosition().x) *
                                    (TheCamera.GetPosition().x - pEntity->GetPosition().x) +
                                (TheCamera.GetPosition().y - pEntity->GetPosition().y) *
                                    (TheCamera.GetPosition().y - pEntity->GetPosition().y));
        if (Distance < 14.0f)
        {
            if (NumMessages < NUMPICKUPMESSAGES)
            {
                RwV3d ScreenCoors, In;
                float ScaleX, ScaleY;

                In.x = pEntity->GetPosition().x;
                In.y = pEntity->GetPosition().y;
                In.z = pEntity->GetPosition().z + 0.7f;

                if (CSprite::CalcScreenCoors(In, &ScreenCoors, &ScaleX, &ScaleY, true, true))
                {
                    aMessages[NumMessages].ScreenX = ScreenCoors.x;
                    aMessages[NumMessages].ScreenY = ScreenCoors.y;
                    aMessages[NumMessages].ScaleX = ScaleX;
                    aMessages[NumMessages].ScaleY = ScaleY;
                    aMessages[NumMessages].WeaponType = WeaponForModel(pEntity->GetModelIndex());
                    aMessages[NumMessages].R = aWeaponDisplay[Index].r;
                    aMessages[NumMessages].G = aWeaponDisplay[Index].g;
                    aMessages[NumMessages].B = aWeaponDisplay[Index].b;
                    aMessages[NumMessages].A = (1.0f - Distance / 14.0f) * 255.0f;
                    if (((CObject *)pEntity)->m_nObjectFlags.bPickUpOutOfStock)
                    {
                        aMessages[NumMessages].bOutOfStock = true;
                    }
                    else
                    {
                        aMessages[NumMessages].bOutOfStock = false;
                    }

                    aMessages[NumMessages].MessageNumber = ((CObject *)pEntity)->ObjectMessage;
                    aMessages[NumMessages].Amount = ((CObject *)pEntity)->ObjectMessageAmount * 5;

                    if (pEntity->GetModelIndex() == MI_PICKUP_PROPERTY)
                    {
                        aMessages[NumMessages].pGxtString = TheText.Get(
                            CPickup::FindStringForTextIndex(FindPickUpForThisObject((CObject *)pEntity)->TextIndex));
                        aMessages[NumMessages].bInsertAmountInString = false;
                    }
                    else if (pEntity->GetModelIndex() == MI_PICKUP_PROPERTY_FORSALE)
                    {
                        aMessages[NumMessages].pGxtString = TheText.Get(
                            CPickup::FindStringForTextIndex(FindPickUpForThisObject((CObject *)pEntity)->TextIndex));
                        aMessages[NumMessages].bInsertAmountInString = true;
                    }
                    else
                    {
                        aMessages[NumMessages].pGxtString = NULL;
                        aMessages[NumMessages].bInsertAmountInString = false;
                    }

                    NumMessages++;
                }
            }
        }
    }

    float SizeX = CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMax.x -
                  CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMin.x;
    float SizeY = CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMax.y -
                  CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMin.y;
    float SizeZ = CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMax.z -
                  CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBox().m_vecMin.z;
    float Size = MAX(SizeX, MAX(SizeY, SizeZ));

    float Scale = (MAX(1.0f, 1.2f / Size) - 1.0f) * 0.6f + 1.0f;

    if (pEntity->GetModelIndex() == 362)
        Scale = 1.2f;

    a = (CTimer::GetTimeInMilliseconds() & 2047) * (6.26f / 2048.0f);
    ca = CMaths::Cos(a) * Scale;
    sa = CMaths::Sin(a) * Scale;

    pEntity->GetMatrix().GetRight().x = ca;
    pEntity->GetMatrix().GetRight().y = sa;
    pEntity->GetMatrix().GetRight().z = 0.0f;
    pEntity->GetMatrix().GetForward().x = -sa;
    pEntity->GetMatrix().GetForward().y = ca;
    pEntity->GetMatrix().GetForward().z = 0.0f;
    pEntity->GetMatrix().GetUp().x = 0.0f;
    pEntity->GetMatrix().GetUp().y = 0.0f;
    pEntity->GetMatrix().GetUp().z = Scale;
}

void CPickups::DoCollectableEffects(CEntity *pEntity)
{
    CVector Coors;
    float Brightness, ColourMult, a, ca, sa;
    float DistToPlayer;

    Coors = pEntity->GetPosition();

    DistToPlayer = (TheCamera.GetPosition() - Coors).Magnitude();

    if (DistToPlayer < 14.0f)
    {
        Brightness = 0.5f + 0.5f * CMaths::Sin(((CTimer::GetTimeInMilliseconds() + (UInt32)pEntity) & 2047) * (6.28f / 2048.0f));
        ColourMult = (14.0f - DistToPlayer) * Brightness / 14.0f;
        CShadows::StoreStaticShadow((UInt32)pEntity, SHAD_TYPE_ADDITIVE, gpShadowExplosionTex, &Coors, 2.0f, 0.0f, 0.0f,
                                    -2.0f, 0, (UInt8)(ColourMult * 255.0f), (UInt8)(ColourMult * 255.0f),
                                    (UInt8)(ColourMult * 255.0f), 4.0f, 1.0f, 40.0f, false, 0.0f);
        CCoronas::RegisterCorona((UInt32)pEntity, NULL, (UInt8)(ColourMult * 255.0f), (UInt8)(ColourMult * 255.0f),
                                 (UInt8)(ColourMult * 255.0f), 255, Coors, 0.6f, 40.0f, CCoronas::CORONATYPE_TORUS,
                                 CCoronas::FLARETYPE_NONE, CCoronas::CORREFL_NONE, CCoronas::LOSCHECK_OFF, 0, 0.0f,
                                 false, 1.5f, false, 15.0f, false, false);
    }

    a = (CTimer::GetTimeInMilliseconds() & 4095) * (6.26f / 4096.0f);
    ca = CMaths::Cos(a);
    sa = CMaths::Sin(a);

    pEntity->GetMatrix().GetRight().x = ca;
    pEntity->GetMatrix().GetRight().y = sa;
    pEntity->GetMatrix().GetRight().z = 0.0f;
    pEntity->GetMatrix().GetForward().x = -sa;
    pEntity->GetMatrix().GetForward().y = ca;
    pEntity->GetMatrix().GetForward().z = 0.0f;
    pEntity->GetMatrix().GetUp().x = 0.0f;
    pEntity->GetMatrix().GetUp().y = 0.0f;
    pEntity->GetMatrix().GetUp().z = 1.0f;
}

bool CPickups::GivePlayerGoodiesWithPickUpMI(UInt16 MI, Int32 Player)
{
    CPlayerPed *pPlayerPed;

    if (Player > 0)
        pPlayerPed = CWorld::Players[Player].pPed;
    else
        pPlayerPed = CWorld::Players[CWorld::PlayerInFocus].pPed;

    if (MI == MI_PICKUP_ADRENALINE)
    {
        pPlayerPed->GetPlayerData()->m_bAdrenaline = true;
        pPlayerPed->GetPlayerData()->m_AdrenalineEndTime = CTimer::GetTimeInMilliseconds() + 20000;
        pPlayerPed->ResetSprintEnergy();
        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_ADRENALINE, 0.0f, 1.0f);
        return true;
    }
    else if (MI == MI_PICKUP_BODYARMOUR)
    {
        pPlayerPed->m_nArmour = CWorld::Players[Player].MaxArmour;
        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_BODY_ARMOUR, 0.0f, 1.0f);
        return true;
    }
    else if (MI == MI_PICKUP_INFO)
    {
        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_INFO, 0.0f, 1.0f);
        return true;
    }
    else if (MI == MI_PICKUP_HEALTH)
    {
        CStats::UpdateStatsAddToHealth(CWorld::Players[Player].MaxHealth - pPlayerPed->m_nHealth);
        pPlayerPed->m_nHealth = CWorld::Players[Player].MaxHealth;
        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_HEALTH, 0.0f, 1.0f);
        return true;
    }
    else if (MI == MI_PICKUP_BONUS)
    {
        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_INFO, 0.0f, 1.0f);
        return true;
    }
    else if (MI == MI_PICKUP_BRIBE)
    {
        FindPlayerPed(0)->SetWantedLevel(MAX(0, FindPlayerPed(-1)->GetWantedLevel() - 1));
        CStats::IncrementStat(POLICE_BRIBES, 1.0f);
        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_INFO, 0.0f, 1.0f);
        return true;
    }
    else if (MI == MI_PICKUP_KILLFRENZY)
    {
        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_INFO, 0.0f, 1.0f);
        return true;
    }
    else if (MI == 370)
    {
        CTask *pTask = new CTaskSimpleJetPack(NULL, 10.0f, 0, NULL);
        CEventScriptCommand cEvent(TASK_PRIMARY_PRIMARY, pTask, false);
        pPlayerPed->GetPedIntelligence()->AddEvent(cEvent, false);
        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_INFO, 0.0f, 1.0f);
        return true;
    }
    else if (MI == MI_OYSTER)
    {
        PickedUpOyster();
        return true;
    }
    else if (MI == MI_HORSESHOE)
    {
        PickedUpHorseShoe();
        return true;
    }

    return false;
}

void CPickup::GiveUsAPickUpObject(CObject **ppObject, Int32 ForcedObjectIndex)
{
    *ppObject = NULL;

    int16 MI2 = -1;

    if (CCutsceneMgr::IsCutsceneLoaded())
        return;

    if (CModelInfo::GetModelInfo(MI)->GetModelType() == MI_TYPE_WEAPON)
    {
        CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(
            (eWeaponType)((CWeaponModelInfo *)CModelInfo::GetModelInfo(MI))->GetWeaponInfo(), WEAPONSKILL_STD);
    }

    if (ForcedObjectIndex >= 0)
    {
        CPools::MakeSureSlotInObjectPoolIsEmpty(ForcedObjectIndex);
        if (*ppObject == NULL)
            *ppObject = new (ForcedObjectIndex << 8) CObject(MI, false);
    }
    else
    {
        *ppObject = CObject::Create(MI, false);
    }

    if (*ppObject)
    {
        (*ppObject)->ObjectCreatedBy = GAME_OBJECT;
        (*ppObject)->SetPosition(GetCoors());
        if ((*ppObject)->GetModelIndex() == MI_OYSTER)
            (*ppObject)->m_nFlags.bUnderwater = true;
        (*ppObject)->SetOrientation(0.0f, 0.0f, -HALFPI);
        (*ppObject)->UpdateRwMatrix();
        (*ppObject)->UpdateRwFrame();
        (*ppObject)->m_nPhysicalFlags.bDoGravity = false;
        (*ppObject)->SetIgnoresExplosions(true);
        (*ppObject)->m_nFlags.bUsesCollision = false;
        (*ppObject)->m_nObjectFlags.bIsPickUp = true;
        (*ppObject)->m_nObjectFlags.bNoPickUpEffects = bNoAmmo;
        (*ppObject)->m_nFlags.bHasPreRenderEffects = true;
        (*ppObject)->m_nObjectFlags.bDoPreRenderButDontRender = PickUpShouldBeInvisible();
        (*ppObject)->m_nFlags.bTunnelTransition = true;

        (*ppObject)->RegisterReference((CEntity **)ppObject);

        if (MI == MI_PICKUP_BONUS)
            (*ppObject)->ObjectMessage = MonetaryValue;
        else if (MI == MI_PICKUP_CLOTHES)
            (*ppObject)->ObjectMessage = MonetaryValue;
        else
            (*ppObject)->ObjectMessage = 0;

        switch (Type)
        {
        case PICKUP_IN_SHOP_OUT_OF_STOCK:
            (*ppObject)->m_nObjectFlags.bPickUpOutOfStock = true;
            (*ppObject)->m_nPhysicalFlags.bRenderScorched = true;
            break;
        case PICKUP_PROPERTY_FORSALE:
            (*ppObject)->m_nObjectFlags.bPickUpCostsMoney = true;
            (*ppObject)->ObjectMessageAmount = MonetaryValue / 5;
            break;
        }
    }
}

void CPickups::DoMineEffects(CEntity *pEntity)
{
    CVector Coors;
    float Brightness, ColourMult, a, ca, sa;
    float DistToPlayer;

    Coors = pEntity->GetPosition();

    DistToPlayer = (TheCamera.GetPosition() - Coors).Magnitude();

    if (DistToPlayer < 20.0f)
    {
        Brightness = 0.5f + 0.5f * CMaths::Sin(((CTimer::GetTimeInMilliseconds() + (UInt32)pEntity) & 511) * (6.28f / 512.0f));
        ColourMult = (20.0f - DistToPlayer) * Brightness / 20.0f;
        CShadows::StoreStaticShadow((UInt32)pEntity, SHAD_TYPE_ADDITIVE, gpShadowExplosionTex, &Coors, 2.0f, 0.0f, 0.0f,
                                    -2.0f, 0, (UInt8)(ColourMult * 64.0f), 0, 0, 4.0f, 1.0f, 40.0f, false, 0.0f);
        CCoronas::RegisterCorona((UInt32)pEntity, NULL, (UInt8)(ColourMult * 64.0f), 0, 0, 255, Coors, 0.6f, 60.0f,
                                 CCoronas::CORONATYPE_TORUS, CCoronas::FLARETYPE_NONE, CCoronas::CORREFL_NONE,
                                 CCoronas::LOSCHECK_OFF, 0, 0.0f, false, 1.5f, false, 15.0f, false, false);
    }

    a = (CTimer::GetTimeInMilliseconds() & 1023) * (6.26f / 1024.0f);
    ca = CMaths::Cos(a);
    sa = CMaths::Sin(a);

    pEntity->GetMatrix().GetRight().x = ca;
    pEntity->GetMatrix().GetRight().y = sa;
    pEntity->GetMatrix().GetRight().z = 0.0f;
    pEntity->GetMatrix().GetForward().x = -sa;
    pEntity->GetMatrix().GetForward().y = ca;
    pEntity->GetMatrix().GetForward().z = 0.0f;
    pEntity->GetMatrix().GetUp().x = 0.0f;
    pEntity->GetMatrix().GetUp().y = 0.0f;
    pEntity->GetMatrix().GetUp().z = 1.0f;
}

void CPickups::DoMoneyEffects(CEntity *pEntity)
{
    CVector Coors;
    float a, ca, sa;

    a = (CTimer::GetTimeInMilliseconds() & 2047) * (6.26f / 2048.0f);
    ca = CMaths::Cos(a);
    sa = CMaths::Sin(a);

    pEntity->GetMatrix().GetRight().x = ca;
    pEntity->GetMatrix().GetRight().y = sa;
    pEntity->GetMatrix().GetRight().z = 0.0f;
    pEntity->GetMatrix().GetForward().x = -sa;
    pEntity->GetMatrix().GetForward().y = ca;
    pEntity->GetMatrix().GetForward().z = 0.0f;
    pEntity->GetMatrix().GetUp().x = 0.0f;
    pEntity->GetMatrix().GetUp().y = 0.0f;
    pEntity->GetMatrix().GetUp().z = 1.0f;
}

// FAKEMATCH (#2610): `volatile` keeps the original's dead WeaponType store (in the scale conversion's slot, the kind a
// late-folded reader leaves: docs/symptoms/2026-11-15-0143-*), and Android's `else continue;` is a NULL test on
// StringToPrint. Jump threading turns that test into the original's branches, which puts the store arm between the
// insert arm and the Amount arm at order regs, so the late layout pass pulls the shared gGxtString copy and the font
// calls up behind the Amount arm as the original has them (docs/symptoms/2026-11-15-0711-*). With the store dropped the
// arm is a bare `continue` and nothing is pulled. The increments are swapped for the latch's `add esi, 24h` order.
// (deadst, 2026-11-15) Not an escape: `&WeaponType` in `if (0)` or under a false flag keeps the store but gives the
// local a slot of its own (`sub esp, 14h`, 4 bytes off). A late-folded reader whose LIVE code uses the value twice
// matches with no volatile: `bool bDebug = false;` and, after the load, `if (WeaponType) s = aMessages[WeaponType].Amount;
// else s = NumMessages; if (bDebug) printf("%d", s);` (docs/symptoms/2026-11-15-1112-*). A reader that uses it once
// (`if (bDebug) printf("%d", WeaponType)`, before or after the loop, or a `?:` in the dead block) leaves nothing.
// libGTASA has no rows for pickups.cpp 2560-2770, the else arm, so the original had ~210 lines there that clang
// compiled to nothing; their text isn't known, and no extra local is in the DWARF, so volatile stays.
void CPickups::RenderPickUpText()
{
    Int16 Index;
    char *StringToPrint;
    CPickupMessage *pPickUpMsg;
    volatile eWeaponType WeaponType;

    if (NumMessages >= 1)
    {
        pPickUpMsg = aMessages;
        for (Index = 0; Index < NumMessages; pPickUpMsg++, Index++)
        {
            StringToPrint = NULL;
            if (pPickUpMsg->Amount)
            {
                sprintf(gString, "$%d", pPickUpMsg->Amount);
                AsciiToGxtChar(gString, gGxtString);
                StringToPrint = gGxtString;
            }
            else if (pPickUpMsg->pGxtString)
            {
                StringToPrint = pPickUpMsg->pGxtString;
                if (pPickUpMsg->bInsertAmountInString)
                {
                    CMessages::InsertNumberInString(StringToPrint, pPickUpMsg->Amount, 0, 0, 0, 0, 0, gGxtString);
                    StringToPrint = gGxtString;
                }
            }
            if (!StringToPrint)
            {
                if (!pPickUpMsg->MessageNumber)
                    WeaponType = aMessages[Index].WeaponType;
                continue;
            }

            CFont::SetProportional(true);
            CFont::SetBackground(false, false);
            CFont::SetScale(MIN((float)(RsGlobal.screenWidth / 640), pPickUpMsg->ScaleX / 30.0f),
                            MIN((float)(RsGlobal.screenWidth / 640), pPickUpMsg->ScaleY / 30.0f));
            CFont::SetOrientation(FO_CENTRE);
            CFont::SetCentreSize(RsGlobal.screenWidth);
            CFont::SetColor(CRGBA(pPickUpMsg->R, pPickUpMsg->G, pPickUpMsg->B, pPickUpMsg->A));
            CFont::SetFontStyle(FO_FONT_STYLE_HEADING);
            CFont::PrintString(pPickUpMsg->ScreenX, pPickUpMsg->ScreenY, StringToPrint);
        }

        NumMessages = 0;
    }
}

void ModifyStringLabelForControlSetting(char *pTextLabel)
{
    Int32 Length = strlen(pTextLabel);

    if (Length > 2 && pTextLabel[Length - 2] == '_')
    {
        switch (CPad::GetPad(0)->Mode)
        {
        case 0:
        case 1:
            pTextLabel[Length - 1] = 'L';
            break;
        case 2:
            pTextLabel[Length - 1] = 'T';
            break;
        case 3:
            pTextLabel[Length - 1] = 'C';
            break;
        }
    }
}

#ifdef NONMATCHING
// (hd8, 2026-11-17) 2/0 (from 208/136): the only difference left is which of the two inlined GetCoorsX() temporaries
// of the regeneration branch's DistanceSqr is stored first (45876f: `fst [esp+2ch]; fstp [esp+74h]` in the original,
// the other way round here), with every register, every other stack slot and every instruction the same. Four changes
// got it there:
// - The refusal chain is `if (!(... || ...)) { shake test; WeaponForModel; switch }` inside `if (bPickedUp)`, not
//   `bPickedUp = false;` followed by a third `if (bPickedUp)`. libGTASA backs this: its rows run 1437-1443 (one
//   condition a line), 1437:11, then the shake test at 1445 and StartShake at 1446. Line 1444 has no row, so it holds
//   the `{`, not a store of false, and there's no room for the `}`, the blank line and the `if (bPickedUp)` that
//   Android's text has. Why it matters (a hook that prints each colour node's blocks, journal 2026-11-17-hd8): with the
//   store, the threaded `bPickedUp = false` edges reach the State test's join through an edge block whose first
//   predecessor is the refusal chain's last test (group 5 in the first group path), so the State test and the end join
//   group 5, and `this`'s first-part piece and the weapon part's pieces come out as hd6 describes. Without it, that
//   edge block's first predecessor is in group 1.
// - The floating package's arm is `Remove(); ReturnValue = true; Report...()`: the original stores ReturnValue among
//   the call's pushes (4586ec), which lets the revenue case's ReportFrontendAudioEvent share its call (4580cc).
// - The 2P arm sets ReturnValue before Remove() (45823a, between the `this` load and the call).
// - The once-only case tests `MonetaryValue != 0` first, which leaves the `mov ecx, ebp` after the merged pushes
//   (457fde). Android has `== 0` first; either gives the same calls, and only this order gives the original's place.
// The plain arm's distance test is still the unbacked nested form from hd4: with Android's one `&&` it's 281/155.
// Tried for the last two instructions, with no effect: DistanceSqr declared at its use, after TempZ or on its own line,
// `this->GetCoorsX()`, the falling pickup's `GetTimeStep() * 0.01f`, and libGTASA's `ModelIndex` declared without a
// use. The y term first (10/1), GetCoors().x (175/62), and the x term as its own statement (85/23) are worse; the
// DWARF's `ModelIndex` used for the model tests is 19/10. The commute log shows the two x factors sorted by C2's
// symbol-number hashes (tv1412 and tv1419 against $T53100 and $T53104), so the order may follow a temporary's number
// rather than the text.
// (hd6, 2026-11-17) Still 208/136. What pass 2 needs (journal 2026-11-17-hd6). After the first drop the colourer runs
// on down one list, and it doesn't start again. `this`'s first-part piece (168) takes ebx. Its piece over group 5 (117,
// free ebx ebp) takes ebp: that piece runs from the x87 blocks through the join, the 370 test, the Type chain, the
// refusal chain and the switch. pPlayerPed's group-5 piece (105, only ebx left) then takes ebx. That pick hands
// back, and the constant 370 is dropped. 370 is range 13 (constant bucket 50, prio -113), not range 21, which is the
// constant 4. Pass 1 ends at $T52891's ebx pick (prio -2), before it reaches 370. The constant 6 (range 14, -182) is
// dropped at the same time, and a piece of it then takes ebx in the Type chain (`mov ebx, 6`), where the original has
// immediates. 370 has the lowest priority, so it gets ebx only if no piece that overlaps its range (the 370 test to the
// jetpack test) holds ebx when its turn comes. In the original nothing else does: `this` is in memory at the 370 test
// (tv2048 rebuilt in edi), in esi over the Type chain and Frenzy arm, reloaded into scratch registers in the refusal
// chain, and in ebx only from the shake test on (457d75). pPlayerPed is reloaded in the weapon block and the refusal
// chain, and is in ebp from 457e23. So the original cuts `this` and pPlayerPed where the refusal chain ends (the
// shake test's `if (bPickedUp)`, B216), and `this` again where the Type chain starts (B149). Our group 5 runs through
// both places. In the group path, B216 leaves its predecessors' group only if that group's union covers all of its free
// candidates (ecx edx ebx ebp esi). Group 5 leaves out only ebp, and in pass 1 ebp is held only by the mine loops'
// ranges and by tv2437 (&m_WeaponSlots[Slot], group 6). The refusal head (B196) always takes its first predecessor's
// group, which is the edge block of the Type-chain failures (group 5), never the weapon block's end (B192, group 6).
// None of these moved pass 2 (the same three picks): the jetpack call `!= NULL`, the refusal chain as else-ifs, under
// `if (!bPickedUp) ; else` or with a pPlayerPed copy (224), the shake test the same way, the 370 test nested two ways or
// braced, the bDoPreRender and 370 tests merged with `||` or as else-if (210), the Type chain as nested ifs or with its
// last test split off, the weaponType range test nested, PlayersWeaponInSlot read directly (224), the second
// WeaponForModel at the top of its block (208/141), `CollectPickupBuffer == 0 ||` folded into the 1500 test or that
// test as an else-if (210), and the revenue test as `!(>= 10.0f)` (210). `bPickedUp = bPickedUp && !bDoPreRender...`
// (257) and `if (bPickedUp && pObject->m_nObjectFlags...)` (265) change pass 1 instead. Android's save-game form
// (`(== || == ||) && (!Can || pPlayerVehicle)`, then the plain arm in an else, with or without `== true`) gives 328/207
// with one `&&` and 269/194 nested. libGTASA's rows, checked again: 1282 has :10, :28 and :43, then 1284:11 three
// times, and then a branch into the bribe arm's shared code (31dbb2). So nothing there backs the nested test.
// (hd4, 2026-11-17) 208/136 (from 281/147), byte for byte the same up to the bDoPreRender test (457969), with the plain
// arm's distance test as two nested ifs. That form is not backed: libGTASA merged this test's code with the bribe arm's
// (only 1284:11 has rows; the rest are line 1252's), so its rows can't say which form PC had, and Android writes one `&&`.
// Why it helps (a group-path hook on the first colour pass, journal 2026-11-17-hd4): in pass 1, ebx is busy only in the
// plain arm's x87 blocks, where $T52890 takes it (prio -2) and 19 ranges drop. In phase 1, a block joins the group of its
// FIRST predecessor (in the edge list's order) whose union still leaves one of its free registers. The bDoPreRender
// join's predecessor list starts with the z test's failure edge (group 1, the group with everything but ebx), so the
// join and the whole weapon part join group 1, and no kill cuts tv2048, `this` or pPlayerPed there. With the nested
// form, the list starts with the xy test's failure edge (group 5, the x87 group, which leaves ebp free), so the join
// and everything after it go to group 5. The group-1 predecessors get kills at their ends, and `this` takes ebx in the
// first part as in the original. What remains is pass 2: `this`'s piece from the join on (prio 117, free ebx ebp)
// takes ebp, and pPlayerPed's weapon-part piece (105, free: ebx only) takes ebx. The original has tv2048 rebuilt in
// edi at the join (`add edi, 4`), 370 in ebx and pPlayerPed reloaded from its home. Searched with no further gain
// (1,700 variants): the 370 test nested, model first, as an else-if or under `bPickedUp &&`; the Type chain merged into
// `bPickedUp &&`, negated, as a switch or an empty-then if/else, in any order; locals for pObject and pPlayerPed in the
// weapon part or the whole else-arm; extra scopes; bPickedUp at function scope; the bribe arm's test nested or its arms
// swapped; the camera arm empty. `if (bPickedUp && pObject->m_nObjectFlags...)` (the 1298:9 row starts at pObject, so
// libGTASA rules it out) with the 370 test model first gives 215/134 another way: an edge block into the 370 test
// whose first predecessor is in group 5.
// (hd1, 2026-11-17) Still 281/147. The DWARF has nothing more to give the weapon block: libGTASA's only locals our text
// lacks are `ModelIndex` (dB's, above) and the mobile `vecOut`, and its inlines from the 370 test (1304) to the
// weapon part's end are IsDisabled, WeaponForModel (with GetModelInfo/GetWeaponInfo), HasModelLoaded/GetStatus,
// WeaponGroupSharesAmmo, PlayerCanPickUpThisWeaponTypeAtThisMoment (with GetPedIntelligence), GetPlayerData,
// GetTimeInMilliseconds and CVector2D's ctor, all of which our text has already (inline or as PC's out-of-line
// copies). No unknown inline marks where a range ends. Lines 1285-1297 and 1307-1323 have no rows, so they hold
// comments or code compiled out. The ARM location lists come from another allocator, so they say nothing about where cl's ranges end.
// The colour log, read pass by pass: dec14's "103 against 127" compares two passes. tv2048's piece (103, free: ebx) is
// pass 2's first node, and `this`'s pass-2 piece (91, weight 162) is dropped right after it, also with only ebx left;
// 127 is a pass-3 piece. 370 (constant id 13) isn't reached in pass 1 (the pass restarts at prio -2), is dropped in
// pass 2 (weight 1), and in pass 3 its piece has weight -1 with free esi edi ebp (no ebx), so it goes to memory.
// All identical, 281/147: getter against direct reads (WeaponForModel's and HasModelLoaded's
// argument as m_nModelIndex, the 370 read, IsDisabled as DisablePlayerControls, GetPedIntelligence as the member), and
// the two arms after the slot test swapped to Android's order and condition (`== UNARMED || (ammo == 0 &&
// !WeaponGroupSharesAmmo)`), so cl has the same IL there whichever way it's written. Wrong-program probes: pPlayerPed
// taken out of the weapon part (FindPlayerPed for the slot read or for both GetPlayerData reads) drops the [esp+1ch]
// spill of tv2048, but `this` stays in edi and 370 stays an immediate; without the 370 test, or its second
// GetPadFromPlayer, also no change there.
// (dec14, 2026-11-17) Still 281/147. The logging cl shows the same race as pk's: tv2048's first piece (prio 103, free:
// ebx only) is coloured before `this` (127, free: edi ebp, prefer ebx). In the weapon part the original has pPlayerPed
// in no register (`mov eax, [esp+6ch]`, 457a69 and 457afb) and `this` in esi (4579c2), and rebuilds tv2048 from this's
// slot (457a8c); ours has pPlayerPed in ebx from 457981 and tv2048 spilled to [esp+1ch]. Tried without effect or
// worse: the 370 test as an `else if` of the bDoPreRender test (283/149) or joined to it with `||` (283/149), nested
// under `if (GetPadFromPlayer())` (281), the weapon block's `if (bPickedUp)` as an `else if` after the 370 test (281;
// with both chained 283), `bPickedUp == true` there (318/179), the Type chain as `!(== || ...)` (281) or with
// `bPickedUp &&` in front (281), `== true` on the bribe arm's IsSphereTouchingVehicle (283), and `!= NULL` on
// GetTaskJetPack and GetPadFromPlayer, `== true` on IsDisabled and bDoPreRender (281).
// (sp3-47, 2026-11-17) Still 281/147. pPlayerPed's cuts aren't only at Can/IsAlive: the original also reloads it inside
// both distance tests, the bribe arm's at its `&&` (457717, `mov ecx, [esp+64h]` for the first stored select) and the
// plain arm's for its [esp+20h]/[esp+24h] selects (4578b2, 4578dd), where ours uses esi. Same IR, so 281/147 exactly:
// Android's `(== || == ||) && (!Can || pPlayerVehicle)` with an empty arm, and `&& pPlayerVehicle == NULL` moved into
// the else-if; bPickedUp as Bool8 also 281. Worse: ReturnValue as Bool8 (283), `i`/pVeh scoped per mine loop
// (288), a const copy of pPlayerPed for Can/IsAlive (283), the distance test as an inline helper (606).
// (sp2-47, 2026-11-17) Still 281/147. Where the original's light-path region ends: it reloads pPlayerVehicle on the
// CanPlayerStartMission edge only (`mov edi, [esp+68h]`, 4577f3, before the `test edi, edi` at 4577f7 that the
// non-save-game path reaches with edi still loaded), and pPlayerPed both for IsAlive (`mov ecx, [esp+64h]`, 4577ff)
// and after it (`mov esi, [esp+64h]`, 457810). Ours keeps esi/edi from 457613 through both calls. So the original has
// kills on both parameters at the Can and IsAlive blocks, which the group path gives only at a group's edge or in a
// block with no candidate register free: the original's group 1 ends there, before the plain arm's distance test.
// Tried without effect or worse: Android's `ModelIndex` local used in the bribe..save-game chain (283; to the 370 test
// 343, everywhere 380), the plain test as `if (!pPlayerVehicle) { if (IsAlive() && ...` (281) or one `&&` (281),
// `IsAlive() == true` (283), the bribe arm's else as `else if` (281), its vehicle test as an assignment (283), both 370
// tests as `370 == ...` (281), the final State test as one `&&` (281), the save-game test as `!((== || == ||) && !Can)`
// (281), one pool reference for both mine loops (384), and the mine/pickup arms swapped under a negated test (290).
// (pk, 2026-11-17) Still 281 (156 registers masked, 147 registers and stack masked). The masked read finds no statement
// difference: the GetPosition selects stored per arm (`je; lea; mov [esp+1ch]; jmp`) where the original selects in a
// register and stores once, `cmp byte [flags+i], 0` / `test byte [flags+i], 80h` in the mine loops, the memory `add` for
// Players[0].Score and the unmerged GiveDelayedWeapon arms all follow from which values have registers. The cause of
// the first difference (`this` in edi and &pObject's temporary, tv2048, in ebx in ours; ebx and ebp in the original) is
// tv2048's first split piece: the split log (helpers/s1d/splithook.py) has it over the first part's blocks AND the
// non-bribe pickup tests (camera, save-game, CanPlayerStartMission/IsAlive) up to the plain arm's distance test, where
// the original rebuilds `this + 4` (`mov eax, [esp+14h]; mov ecx, [eax+4]; add eax, 4`). There it overlaps
// pPlayerPed's m_pMat (ebp, defined first in that block), and the light path's ranges hold esi and edi, so it finds only
// ebx free and is picked ahead of `this` (prio 103 against 127); `this` (prefer ebx) then gets edi. Wrong-program probes locate it: without the
// bDoPreRenderButDontRender test (227; registers and stack masked 106), or with the 370 test moved ahead of it (223/107),
// `this` takes ebx in the first part as in the original (the first part's differences go 31 -> 10, tv2048 still edi
// rather than ebp). Both are the wrong program: the original tests bDoPreRenderButDontRender first (457969), with
// identical bytes there. So the requirement is that the use of tv2048 rebuilt at that test and carried into the 370 test
// (`add edi, 4` ... `mov edx, [edi]`) doesn't join the first part's piece. In the original 370 then holds ebx from
// 457992 to the jetpack test at 457d27 with nothing else in ebx, and pPlayerPed is mostly reloaded from its home in the
// pickup part. No change kept: the State test written in both arms (#3004's lever) gives 269/142 but two tails where the
// original has one (4586fd); the camera arm left empty 280/150; Android's `|=` loop forms, `bMineExplodes =`, the
// PlayerCanPickUp assignment, `State` before CWorld::Add, the save-game arm as Android's `&&` (319), the test duplicated
// or given an identical else, a ternary, and a goto into the MINE_ARMED case are all equal or worse.
// (p47, 2026-11-17) Still 281 (147 with registers and stack masked). The logging cl's frame lines give &pObject's
// temporary (tv2048, defined at the prologue's lea) a stack slot of its own in ours, stored at 457976 (`mov [esp+1ch],
// esi`) and reloaded later; the original never stores it, and rebuilds `this + 4` from `this`'s slot where it needs it
// (457969: `mov edi, [esp+14h]` ... `add edi, 4`), so the pickup part's split of that temporary differs too. Tried
// without effect or worse: Android's `bMineExplodes = time > RegenerationTime` (282), Android's frenzy/weapon-range
// test as one `&&` and an `else if (weaponType > UNARMED && < LAST)` (320), bPickedUp declared at function scope (281),
// one function-scope weaponType for both WeaponForModel calls (283), and the regeneration switch as Android's if/else
// if (292).
// (pk2, 2026-11-17) Still 281/156/147. The first colour pass drops 19 ranges at once (`this`, tv2048, pPlayerPed,
// pPlayerVehicle, bPickedUp, ReturnValue and constants), so their kills come from the GROUP path of
// colour_insert_region_kills (symptom 2026-11-17-1249; helpers/pk2/grphook.py). Its regions are runs of blocks where
// some register stays unused, and in that pass nothing takes ebx before the plain arm's x87 distance blocks, so one
// region covers the first part, the bribe arm and the light path. No kill falls between the bribe test and the plain
// arm's read of tv2048, and the first piece runs down the light path. The pass-2 priorities (per-block hook, contrib.py)
// make the race tv2048's piece 103 against `this` 91. Cutting the light path off that piece would RAISE it to 110, but
// with ebp free it would no longer have to take ebx. The no-bDoPreRender probe works the other way: `this` goes to 124,
// because three later reads of pObject become reloads from `this` (+11 each) once tv2048's second piece (bDoPreRender
// test onwards) is gone. That matches the original, which reads pObject in the weapon part as `[this + 4]` (`mov esi,
// [esp+14h]` ... `mov eax, [esi+4]`, 4579bc), so its second piece ends at the 370 test. Ours keeps it in esi through
// WeaponForModel and spills it to [esp+1ch]. A second REQUIREMENT, equivalent in effect: end that piece between the
// 370 test and WeaponForModel. With the group path that needs a block in the `if (bPickedUp)`/Type chain where ebx is
// busy in pass 1 (370 in ebx, as in the original's final code, would do it). Probes without effect: a copy of `this`
// for the plain arm's reads (283), a dead `Escape(&pObject)` at the plain arm or the else-block (281/154), `(*&pObject)`
// and `this->pObject`, a `CObject *&` alias (283), the camera arm leaving through a goto, the plain test nested
// (`if (pPlayerVehicle) ; else if (IsAlive())`), and extra 370 tests (wrong program: 278-305, the pass-2 race unchanged).
// (asm27, 2026-11-16) With registers and esp slots masked: 269 lines, and no statement difference was found in them. Every
// constant, mask, call and argument agrees except 370, which is an immediate here and ebx in the original (tri3's
// lead). The rest is where `this` and &pObject live: the original reloads `this` (`mov eax, [esp + n]; mov eax, [eax
// + 4]`) where this keeps &pObject (`add eax, 4; mov eax, [eax]`), the mine loops enter through a `jmp` with their
// pool values held, and the merged money/GiveDelayedWeapon tails follow from those.
// (shape, 2026-11-15) The backward `jne 0x457bde` (457cbd) #2583's sweep counted as a loop isn't one, and no helper
// or inline is missing: 457bde is the `if (bPickedUp)` test after the weapon block (J), and the jump comes from the
// empty-slot arm (T: the 1500 ms test and PlayerCanPickUpThisWeaponTypeAtThisMoment, Android's then-arm
// `PlayersWeaponInSlot == WEAPONTYPE_UNARMED || ...`), which the original lays out after J's code up to the bribe
// test's `jmp 0x457cd4`. At `order regs` ours has the arms where RPO puts them (the ammo arm, T, J, the same with
// Android's arm order and `||` condition: 3823 bytes against 3805), and so would the original. What moves T is the
// layout pass's `pull`: the ammo arm ends in `jmp J`, and when J isn't fallen into, the pass deletes that jmp and
// pulls J's code up behind it, so T goes down after the next unconditional jmp, as in the original. Ours can't pull:
// T's jump to J goes through a register edge block (`mov ebx, [esp+14h]`, L52911@1575 in the log) that falls into
// J, because `this` is in another register on the two sides. The original's T jumps straight to J. So this gap is
// the allocation gap below (`this` in ebx from the prologue), not a structure difference: get the registers and
// the layout should follow.
// (solo41, 2026-11-14) VC10 against Steam's 45baa0 (certain), 357 masked instructions off: its first difference is
// the revenue pickup's `ObjectMessageAmount = CurrentValue * 0.2f`, which Steam divides by a double (`fdiv qword`)
// where 1.0 multiplies by the float 0.2f (`fmul dword ptr [858cc4]`) and VC10 by a double: Steam's source changed
// there, so this can't be dual. After it, VC10 has `this` and pObject's pointers in other registers, as cl 13 does.
// (m1s1, 2026-11-13) S1 pass: all 64 splits of the seven-test `bPickedUp = false` chain (the 370 jetpack test is one
// of them) into `else if` arms: 58 give this draft's bytes, 6 grow it to 0x1448 (still 3802 bytes off), none moves
// `this`. Its range is split here (_this$ ids 10/15/31/21..1), so the allocator recolours after spilling, and one
// probe at a time over ~250 ranges wasn't tried in the time box
// Triage (tri3, 2026-11-13): colour, M. The first difference is `this` in edi (ours) against ebx from the prologue.
// The constants log has 370 as one temporary (bucket 50, refs=2) that gets no register in ours, where the original
// holds it in ebx for the two jetpack tests; the merged GiveDelayedWeapon and money-event tails (0x70 bytes short) follow
// from the registers. Lead: more references to the 370 temporary's range, or `this` used later.
// Draft. The statements, branches and block layout follow the original (PC's help message is a switch on the pad's
// Mode over PU_CF1/CF3/CF4, the property's needs CollectPickupBuffer, the 2P one reads CPad::GetPad(1)'s last touch),
// but cl allocates the registers differently, and about 430 of its 1570 instructions differ from that alone: the
// original keeps `this` in ebx and &pObject in ebp through the first part, the mine switch and the regeneration branch,
// reloads `this` from the stack in the pickup part and keeps 370 there in ebx for its two jetpack tests (cmp word ptr
// [..+22h], bx); ours keeps `this` in edi then ebx, compares with the immediate, and so also merges the two
// GiveDelayedWeapon calls of PICKUP_ON_STREET and the money audio events that the original keeps apart. Tried without
// effect: other local declaration orders, the jetpack tests as m_nModelIndex, (Int16)/(UInt16)/370U, and pObject through
// a reference
// (dB, 2026-11-16) libGTASA's DWARF has a function-level `uint32 ModelIndex` (1100, in `if (pObject)`, with a location;
// Android's text reads it at every model test), which this lacks. It isn't PC's form where it's read: the original
// loads m_nModelIndex again at each test (`movsx eax, word ptr [edx+22h]`, `cmp word ptr [edx+22h], bx` for 370), which
// a local wouldn't give. Declared and not used it leaves the count (523 sequence-diff instructions against 521, 214
// against 212 with registers masked), so it isn't applied.
// (asm23, 2026-11-16) libGTASA's rows: ObjectMessageAmount is `CurrentValue / 5.0f` (1075's vdiv; Android's text) where
// this has `* 0.2f`, and the falling pickup's line is `-= CTimer::GetTimeStep() * 0.01f` (1195: `-=` at 33, the
// multiply at 58). Either or both leave the count at 281, so neither is applied.
bool CPickup::Update(CPlayerPed *pPlayerPed, CVehicle *pPlayerVehicle, Int32 PlayerNum)
{
    float DistanceSqr, TempZ;
    bool bMineExplodes;
    CVehicle *pVeh;
    Int32 i;
    bool ReturnValue = false;

    if (pObject)
        pObject->SetPosition(GetCoors());

    if (Type == PICKUP_ASSET_REVENUE)
    {
        UInt32 TimeExpired = CTimer::GetTimeInMilliseconds() - RegenerationTime;
        RegenerationTime = CTimer::GetTimeInMilliseconds();

        if ((FindPlayerCoors(-1) - GetCoors()).Magnitude() > 10.0f)
            CurrentValue += (MoneyPerDay * TimeExpired) / 1440000.0f;

        CurrentValue = CMaths::Min(CurrentValue, MonetaryValue);
        if (pObject)
        {
            if (CurrentValue < 10.0f)
                pObject->ObjectMessageAmount = 0;
            else
                pObject->ObjectMessageAmount = CurrentValue * 0.2f;
        }
    }

    if (State == PICKUP_STATE_ON)
    {
        if (pObject == NULL)
        {
            GiveUsAPickUpObject(&pObject, -1);
            if (pObject)
                CWorld::Add(pObject);
        }

        if (pObject)
        {
            if (Type == PICKUP_MINE_INACTIVE || Type == PICKUP_MINE_ARMED || Type == PICKUP_NAUTICAL_MINE_INACTIVE ||
                Type == PICKUP_NAUTICAL_MINE_ARMED || Type == PICKUP_FLOATINGPACKAGE ||
                Type == PICKUP_FLOATINGPACKAGE_FLOATING)
            {
                switch (Type)
                {
                case PICKUP_MINE_INACTIVE:
                    if (pPlayerVehicle &&
                        !pPlayerVehicle->IsSphereTouchingVehicle(pObject->GetPosition().x, pObject->GetPosition().y,
                                                                 pObject->GetPosition().z, 2.0f))
                    {
                        Type = PICKUP_MINE_ARMED;
                        RegenerationTime = CTimer::GetTimeInMilliseconds() + 10000;
                    }
                    break;
                case PICKUP_NAUTICAL_MINE_ARMED:
                    if (CWaterLevel::GetWaterLevel(pObject->m_pMat->GetTranslate().x,
                                                   pObject->m_pMat->GetTranslate().y,
                                                   pObject->m_pMat->GetTranslate().z + 5.0f, &TempZ, true, NULL))
                        pObject->m_pMat->GetTranslate().z = TempZ + 0.6f;

                    pObject->UpdateRwMatrix();
                    pObject->UpdateRwFrame();
                case PICKUP_MINE_ARMED:
                {
                    bMineExplodes = false;
                    if (CTimer::GetTimeInMilliseconds() > RegenerationTime)
                        bMineExplodes = true;

                    CVehiclePool &VehiclePool = CPools::GetVehiclePool();

                    i = VehiclePool.GetSize();
                    while (i--)
                    {
                        pVeh = VehiclePool.GetSlot(i);
                        if (pVeh && pVeh->IsSphereTouchingVehicle(pObject->GetPosition().x, pObject->GetPosition().y,
                                                                  pObject->GetPosition().z, 1.5f))
                            bMineExplodes = true;
                    }

                    if (bMineExplodes)
                    {
                        CExplosion::AddExplosion(NULL, NULL, EXP_TYPE_MINE, pObject->GetPosition(), 0, true, -1.0f,
                                                 false);
                        Remove();
                    }
                    break;
                }
                case PICKUP_NAUTICAL_MINE_INACTIVE:
                {
                    if (CWaterLevel::GetWaterLevel(pObject->m_pMat->GetTranslate().x,
                                                   pObject->m_pMat->GetTranslate().y,
                                                   pObject->m_pMat->GetTranslate().z + 5.0f, &TempZ, true, NULL))
                        pObject->m_pMat->GetTranslate().z = TempZ + 0.6f;

                    pObject->UpdateRwMatrix();
                    pObject->UpdateRwFrame();

                    CVehiclePool &VehiclePool2 = CPools::GetVehiclePool();
                    bool bTouchingSomeOne = false;
                    i = VehiclePool2.GetSize();
                    while (i--)
                    {
                        pVeh = VehiclePool2.GetSlot(i);
                        if (pVeh && pVeh->IsSphereTouchingVehicle(pObject->GetPosition().x, pObject->GetPosition().y,
                                                                  pObject->GetPosition().z, 2.0f))
                            bTouchingSomeOne = true;
                    }

                    if (!bTouchingSomeOne)
                    {
                        Type = PICKUP_NAUTICAL_MINE_ARMED;
                        RegenerationTime = CTimer::GetTimeInMilliseconds() + 10000;
                    }
                    break;
                }
                case PICKUP_FLOATINGPACKAGE:
                    pObject->m_vecMoveSpeed.z -= 0.01f * CTimer::GetTimeStep();
                    pObject->SetPosition(pObject->GetPosition() + pObject->m_vecMoveSpeed * CTimer::GetTimeStep());
                    pObject->UpdateRwMatrix();
                    pObject->UpdateRwFrame();

                    if (CWaterLevel::GetWaterLevel(
                            pObject->m_pMat->GetTranslate().x, pObject->m_pMat->GetTranslate().y,
                            pObject->m_pMat->GetTranslate().z + 5.0f, &TempZ, true, NULL))
                    {
                        if (TempZ >= pObject->m_pMat->GetTranslate().z)
                            Type = PICKUP_FLOATINGPACKAGE_FLOATING;
                    }
                    break;
                case PICKUP_FLOATINGPACKAGE_FLOATING:
                    if (CWaterLevel::GetWaterLevel(
                            pObject->m_pMat->GetTranslate().x, pObject->m_pMat->GetTranslate().y,
                            pObject->m_pMat->GetTranslate().z + 5.0f, &TempZ, true, NULL))
                        pObject->m_pMat->GetTranslate().z = TempZ;

                    pObject->UpdateRwMatrix();
                    pObject->UpdateRwFrame();

                    if (pPlayerVehicle &&
                        pPlayerVehicle->IsSphereTouchingVehicle(pObject->GetPosition().x, pObject->GetPosition().y,
                                                                pObject->GetPosition().z, 2.0f))
                    {
                        Remove();
                        ReturnValue = true;
                        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_DRUGS, 0.0f, 1.0f);
                    }
                    break;
                }
            }
            else
            {
                bool bPickedUp = false;

                if (pObject->GetModelIndex() == MI_PICKUP_BRIBE)
                {
                    if (pPlayerVehicle)
                    {
                        if (pPlayerVehicle->IsSphereTouchingVehicle(pObject->GetPosition().x, pObject->GetPosition().y,
                                                                    pObject->GetPosition().z, 2.0f))
                            bPickedUp = true;
                    }
                    else
                    {
                        if (ABS(pPlayerPed->GetPosition().z - pObject->GetPosition().z) < 2.0f &&
                            (pPlayerPed->GetPosition().x - pObject->GetPosition().x) *
                                        (pPlayerPed->GetPosition().x - pObject->GetPosition().x) +
                                    (pPlayerPed->GetPosition().y - pObject->GetPosition().y) *
                                        (pPlayerPed->GetPosition().y - pObject->GetPosition().y) <
                                1.8f)
                            bPickedUp = true;
                    }
                }
                else if (pObject->GetModelIndex() == MI_PICKUP_CAMERA)
                {
                    bPickedUp = false;
                }
                else if ((pObject->GetModelIndex() != MI_PICKUP_SAVEGAME &&
                          pObject->GetModelIndex() != MI_PICKUP_2P_KILLFRENZY &&
                          pObject->GetModelIndex() != mi2player) ||
                         pPlayerPed->CanPlayerStartMission())
                {
                    if (pPlayerVehicle == NULL && pPlayerPed->IsAlive())
                    {
                        // (hd4) Android has one `&&` here; the nested form is unbacked (see the note above)
                        if (ABS(pPlayerPed->GetPosition().z - pObject->GetPosition().z) < 2.0f)
                            if ((pPlayerPed->GetPosition().x - pObject->GetPosition().x) *
                                        (pPlayerPed->GetPosition().x - pObject->GetPosition().x) +
                                    (pPlayerPed->GetPosition().y - pObject->GetPosition().y) *
                                        (pPlayerPed->GetPosition().y - pObject->GetPosition().y) <
                                1.8f)
                                bPickedUp = true;
                    }
                }

                if (pObject->m_nObjectFlags.bDoPreRenderButDontRender)
                    bPickedUp = false;

                if (pPlayerPed->GetPadFromPlayer() && pPlayerPed->GetPadFromPlayer()->IsDisabled() &&
                    pObject->GetModelIndex() == 370)
                    bPickedUp = false;

                if (bPickedUp)
                {
                    if (Type != PICKUP_COLLECTABLE1 && Type != PICKUP_MONEY && Type != PICKUP_MINE_INACTIVE &&
                        Type != PICKUP_MINE_ARMED && Type != PICKUP_NAUTICAL_MINE_INACTIVE &&
                        Type != PICKUP_FLOATINGPACKAGE && Type != PICKUP_FLOATINGPACKAGE_FLOATING &&
                        Type != PICKUP_ASSET_REVENUE && Type != PICKUP_PROPERTY_LOCKED &&
                        Type != PICKUP_PROPERTY_FORSALE && Type != PICKUP_MONEY_DOESNTDISAPPEAR)
                    {
                        eWeaponType weaponType = CPickups::WeaponForModel(pObject->GetModelIndex());

                        if (weaponType >= 0 && weaponType < WEAPONTYPE_LAST_WEAPONTYPE)
                        {
                        if (CDarkel::FrenzyOnGoing())
                        {
                            bHelpMessageDisplayed = false;
                            bPickedUp = false;
                        }
                        else if (weaponType != WEAPONTYPE_UNARMED)
                        {
                            Int32 Slot = CWeaponInfo::GetWeaponInfo(weaponType, WEAPONSKILL_STD)->m_nWeaponSlot;
                            Int32 PlayersWeaponInSlot = pPlayerPed->m_WeaponSlots[Slot].m_eWeaponType;

                            if (PlayersWeaponInSlot != weaponType)
                            {
                                if (CStreaming::HasModelLoaded(pObject->GetModelIndex()) != true)
                                {
                                    bPickedUp = false;
                                }
                                else if (PlayersWeaponInSlot != WEAPONTYPE_UNARMED &&
                                         (pPlayerPed->m_WeaponSlots[Slot].m_nAmmoTotal != 0 ||
                                          CWeapon::WeaponGroupSharesAmmo(Slot)))
                                {
                                    CPickups::PlayerOnWeaponPickup = 6;

                                    if (CWeapon::WeaponGroupSharesAmmo(Slot) &&
                                        (Type == PICKUP_ONCE_TIMEOUT || Type == PICKUP_ONCE ||
                                         Type == PICKUP_ON_STREET || Type == PICKUP_ONCE_FOR_MISSION))
                                    {
                                        ExtractAmmoFromPickup(pPlayerPed);
                                        pPlayerPed->m_WeaponSlots[Slot].Reload(NULL);
                                    }

                                    if (!CPickups::PlayerCanPickUpThisWeaponTypeAtThisMoment(weaponType))
                                        bPickedUp = false;
                                    else
                                    {
                                        if (!CPad::GetPad(0)->GetTarget() && CPickups::DisplayHelpMessage &&
                                            !bHelpMessageDisplayed)
                                        {
                                            switch (CPad::GetPad(0)->Mode)
                                            {
                                            case 0:
                                            case 1:
                                                CHud::SetHelpMessage(TheText.Get("PU_CF1"), false, false, false);
                                                break;
                                            case 2:
                                                CHud::SetHelpMessage(TheText.Get("PU_CF3"), false, false, false);
                                                break;
                                            case 3:
                                                CHud::SetHelpMessage(TheText.Get("PU_CF4"), false, false, false);
                                                break;
                                            }

                                            if (CPickups::DisplayHelpMessage > 0)
                                                CPickups::DisplayHelpMessage--;
                                            bHelpMessageDisplayed = true;
                                        }
                                    }

                                    if (CollectPickupBuffer == 0)
                                        bPickedUp = false;

                                    if (CTimer::GetTimeInMilliseconds() -
                                            pPlayerPed->GetPlayerData()->m_LastTimeFiring <
                                        1500)
                                        bPickedUp = false;
                                }
                                else
                                {
                                    if (CTimer::GetTimeInMilliseconds() -
                                                pPlayerPed->GetPlayerData()->m_LastTimeFiring <
                                            1500 ||
                                        !CPickups::PlayerCanPickUpThisWeaponTypeAtThisMoment(weaponType))
                                    {
                                        CPickups::PlayerOnWeaponPickup = 6;
                                        bPickedUp = false;
                                    }
                                }
                            }
                        }
                        }
                    }
                }

                if (bPickedUp)
                {
                    if (!((pObject->GetModelIndex() == MI_PICKUP_BODYARMOUR &&
                         pPlayerPed->m_nArmour > CWorld::Players[PlayerNum].MaxArmour - 0.2f) ||
                        (pObject->GetModelIndex() == MI_PICKUP_HEALTH &&
                         pPlayerPed->m_nHealth > CWorld::Players[PlayerNum].MaxHealth - 0.2f) ||
                        (pObject->GetModelIndex() == MI_PICKUP_BRIBE &&
                         FindPlayerPed(0)->GetPlayerWanted()->m_WantedLevel == WANTED_CLEAN) ||
                        (pObject->GetModelIndex() == MI_PICKUP_KILLFRENZY &&
                         (CTheScripts::IsPlayerOnAMission() || CDarkel::FrenzyOnGoing() ||
                          !CLocalisation::KillFrenzy())) ||
                        (pObject->GetModelIndex() == 370 && pPlayerPed->GetPedIntelligence()->GetTaskJetPack()) ||
                        (Type == PICKUP_ASSET_REVENUE && CurrentValue < 10.0f) ||
                        (Type == PICKUP_2P && CTheScripts::IsPlayerOnAMission())))
                    {
                        if (pObject->GetModelIndex() != MI_PICKUP_PROPERTY &&
                            pObject->GetModelIndex() != MI_PICKUP_PROPERTY_FORSALE && Type != PICKUP_2P)
                            CPad::GetPad(0)->StartShake(120, 100, 0);

                        eWeaponType weaponType = CPickups::WeaponForModel(pObject->GetModelIndex());

                        switch (Type)
                        {
                        case PICKUP_ON_STREET:
                        case PICKUP_ON_STREET_SLOW:
                            if (!CPickups::GivePlayerGoodiesWithPickUpMI(pObject->GetModelIndex(), PlayerNum))
                            {
                                if (!pPlayerPed->DoesPlayerWantNewWeapon(weaponType, false))
                                    break;

                                if (weaponType != WEAPONTYPE_UNARMED)
                                {
                                    if (MonetaryValue != 0)
                                    {
                                        pPlayerPed->GiveDelayedWeapon(weaponType, MonetaryValue);

                                        if (pPlayerPed->GetPlayerData()->m_nChosenWeapon ==
                                            pPlayerPed->GetWeaponSlot(WEAPONTYPE_UNARMED))
                                            pPlayerPed->GetPlayerData()->m_nChosenWeapon =
                                                pPlayerPed->GetWeaponSlot(weaponType);
                                    }
                                    else
                                    {
                                        if (!bNoAmmo)
                                            pPlayerPed->GiveDelayedWeapon(weaponType,
                                                                          AmmoForWeapon_OnStreet[weaponType]);
                                        else
                                            pPlayerPed->GiveDelayedWeapon(weaponType, 0);

                                        if (pPlayerPed->GetPlayerData()->m_nChosenWeapon ==
                                            pPlayerPed->GetWeaponSlot(WEAPONTYPE_UNARMED))
                                            pPlayerPed->GetPlayerData()->m_nChosenWeapon =
                                                pPlayerPed->GetWeaponSlot(weaponType);
                                    }
                                    AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_WEAPON,
                                                                         0.0f, 1.0f);
                                }
                                else if (pObject->GetModelIndex() == MI_PICKUP_CAMERA && pPlayerVehicle)
                                {
                                    AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_INFO, 0.0f, 1.0f);

                                    CPickups::bPickUpcamActivated = true;
                                    CPickups::pPlayerVehicle = FindPlayerVehicle(-1, false);
                                    CPickups::StaticCamCoors = pObject->GetPosition();
                                    CPickups::StaticCamStartTime = CTimer::GetTimeInMilliseconds();
                                }
                            }

                            switch (Type)
                            {
                            case PICKUP_ON_STREET:
                                RegenerationTime = CTimer::GetTimeInMilliseconds() + 30000;
                                break;
                            case PICKUP_ON_STREET_SLOW:
                                if (pObject->GetModelIndex() == MI_PICKUP_BRIBE)
                                    RegenerationTime = CTimer::GetTimeInMilliseconds() + 300000;
                                else
                                    RegenerationTime = CTimer::GetTimeInMilliseconds() + 360000;
                                break;
                            }

                            ReturnValue = true;
                            GetRidOfObjects();
                            State = PICKUP_STATE_OFF;
                            break;
                        case PICKUP_ONCE:
                        case PICKUP_ONCE_TIMEOUT:
                        case PICKUP_ONCE_TIMEOUT_SLOW:
                        case PICKUP_ONCE_FOR_MISSION:
                            if (!CPickups::GivePlayerGoodiesWithPickUpMI(pObject->GetModelIndex(), PlayerNum))
                            {
                                if (!pPlayerPed->DoesPlayerWantNewWeapon(weaponType, false))
                                {
                                    ExtractAmmoFromPickup(pPlayerPed);
                                    break;
                                }

                                if (weaponType != WEAPONTYPE_UNARMED)
                                {
                                    if (MonetaryValue != 0)
                                        pPlayerPed->GiveDelayedWeapon(weaponType, MonetaryValue);
                                    else
                                    {
                                        if (bNoAmmo)
                                            pPlayerPed->GiveDelayedWeapon(weaponType, 0);
                                        else
                                            pPlayerPed->GiveDelayedWeapon(weaponType,
                                                                          AmmoForWeapon_OnStreet[weaponType]);
                                    }

                                    if (pPlayerPed->GetPlayerData()->m_nChosenWeapon ==
                                        pPlayerPed->GetWeaponSlot(WEAPONTYPE_UNARMED))
                                        pPlayerPed->GetPlayerData()->m_nChosenWeapon =
                                            pPlayerPed->GetWeaponSlot(weaponType);
                                }

                                if (pObject->GetModelIndex() != MI_PICKUP_SAVEGAME)
                                {
                                    CHud::SetHelpMessage(NULL, true, false, false);
                                    AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_WEAPON,
                                                                         0.0f, 1.0f);
                                }
                            }
                            ReturnValue = true;
                            Remove();
                            break;
                        case PICKUP_MONEY:
                        case PICKUP_MONEY_DOESNTDISAPPEAR:
                            CWorld::Players[0].Score += MonetaryValue;
                            ReturnValue = true;
                            Remove();
                            AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_MONEY, 0.0f, 1.0f);
                            pPlayerPed->Say(CONTEXT_GLOBAL_PICKUP_CASH, 0, 1.0f, false, false, false);
                            break;
                        case PICKUP_ASSET_REVENUE:
                            CWorld::Players[PlayerNum].Score += CurrentValue;
                            CurrentValue = 0.0f;
                            AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_MONEY, 0.0f, 1.0f);
                            break;
                        case PICKUP_PROPERTY_LOCKED:
                            if (!bHelpMessageDisplayed)
                            {
                                bHelpMessageDisplayed = true;
                                CHud::SetHelpMessage(TheText.Get(FindStringForTextIndex(TextIndex)),
                                                     false, false, false);
                            }
                            break;
                        case PICKUP_PROPERTY_FORSALE:
                        {
                            char txtLabel[8];
                            strcpy(txtLabel, FindStringForTextIndex(TextIndex));
                            ModifyStringLabelForControlSetting(txtLabel);
                            CMessages::InsertNumberInString(TheText.Get(txtLabel), MonetaryValue, 0, 0, 0, 0, 0,
                                                            gGxtString);
                            if (!CHud::HelpMessageShown())
                                CHud::SetHelpMessage(gGxtString, false, false, false);

                            if (CollectPickupBuffer)
                            {
                                if (CTheScripts::IsPlayerOnAMission())
                                {
                                    CHud::SetHelpMessage(TheText.Get("PROP_2"), true, false, false);
                                }
                                else if (CWorld::Players[CWorld::PlayerInFocus].Score >= MonetaryValue)
                                {
                                    CWorld::Players[CWorld::PlayerInFocus].Score -= MonetaryValue;
                                    CHud::SetHelpMessage(NULL, true, false, false);
                                    ReturnValue = true;
                                    Remove();
                                }
                                else
                                {
                                    CHud::SetHelpMessage(TheText.Get("PROP_1"), true, false, false);
                                }
                            }
                            break;
                        }
                        case PICKUP_2P:
                            if (CPad::GetPad(1)->InputHowLongAgo() < 500)
                            {
                                CHud::m_Wants_To_Draw_Hud = true;
                                AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_PICKUP_MONEY, 0.0f, 1.0f);
                                ReturnValue = true;
                                Remove();
                                CHud::SetHelpMessage(NULL, true, false, false);
                                CGameLogic::vec2PlayerStartLocation = FindPlayerCoors(-1);
                                CGameLogic::f2PlayerStartHeading = FindPlayerPed(-1)->GetHeading();
                            }
                            else if (!bHelpMessageDisplayed)
                            {
                                bHelpMessageDisplayed = true;
                                CHud::SetHelpMessage(TheText.Get("PU_2PLN"), true, false, true);
                            }
                            break;
                        }
                    }
                }
            }

            if (State == PICKUP_STATE_ON)
            {
                if ((Type == PICKUP_ONCE_TIMEOUT || Type == PICKUP_ONCE_TIMEOUT_SLOW || Type == PICKUP_MONEY) &&
                    CTimer::GetTimeInMilliseconds() > RegenerationTime)
                    Remove();
            }
        }
    }
    else if (CTimer::GetTimeInMilliseconds() > RegenerationTime)
    {
        DistanceSqr = (FindPlayerCoors(-1).x - GetCoorsX()) * (FindPlayerCoors(-1).x - GetCoorsX()) +
                      (FindPlayerCoors(-1).y - GetCoorsY()) * (FindPlayerCoors(-1).y - GetCoorsY());

        if (DistanceSqr > 100.0f || (Type == PICKUP_IN_SHOP && DistanceSqr > 2.4f))
        {
            GiveUsAPickUpObject(&pObject, -1);
            if (pObject)
            {
                CWorld::Add(pObject);
                State = PICKUP_STATE_ON;
            }
        }
    }

    return ReturnValue;
}
#endif

bool CPickup::IsPickUpCloseEnoughForObjects()
{
    return (TheCamera.GetPosition() - GetCoors()).Magnitude2D() < 100.0f;
}

bool CPickups::PlayerCanPickUpThisWeaponTypeAtThisMoment(eWeaponType WeaponType)
{
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(WeaponType, WEAPONSKILL_STD);

    if (!pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM))
    {
        if (FindPlayerPed(-1)->GetPedIntelligence()->GetTaskJetPack())
            return false;
    }
    return true;
}

Int32 CPickup::FindTextIndexForString(char *pString)
{
    if (pString == NULL)
        return 0;

    if (!strcasecmp("PROP_3", pString))
        return 1;
    if (!strcasecmp("PROP_4", pString))
        return 2;

    return 0;
}

bool CPed::PedCanPickUpPickUp()
{
    return !CWorld::Players[0].pPed->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER) &&
           !CWorld::Players[0].pPed->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_USE_MOBILE_PHONE);
}

bool CPickups::TryToMerge_WeaponType(CVector Coors, eWeaponType WeaponType, UInt8 Type, UInt32 Value,
                                     bool bPingOutOfPlayer)
{
    Int32 MI = ModelForWeapon(WeaponType);

    for (Int32 C = 0; C < NUMPICKUPS; C++)
    {
        if (aPickUps[C].Type == Type && aPickUps[C].MI == MI)
        {
            if ((aPickUps[C].GetCoors() - Coors).Magnitude() < 5.5f)
            {
                aPickUps[C].MonetaryValue += Value;
                return true;
            }
        }
    }
    return false;
}

// Defined above CreateDeadPedWeaponPickups: with it there, cl knows the coordinates' addresses that function hands to
// CreateDeadPedPickupCoors don't escape, keeps them in registers across its calls and matches.
void CPickups::CreatePickupCoorsCloseToCoors(float InX, float InY, float InZ, float *pResultX, float *pResultY,
                                             float *pResultZ)
{
    const CVector StartCoors(InX, InY, InZ);
    CVector Temp, Temp2, PickUpCoors;
    Int32 i = 0;
    float RandomAngle, Dist;
    bool bOnGround;

    for (i = 0; i < 32; i++)
    {
        PickUpCoors = StartCoors;
        RandomAngle = (CGeneral::GetRandomNumber() & 255) * (TWOPI / 256.0f);
        PickUpCoors.x += 1.5f * CMaths::Sin(RandomAngle);
        PickUpCoors.y += 1.5f * CMaths::Cos(RandomAngle);

        PickUpCoors.z = 0.5f + CWorld::FindGroundZFor3DCoord(PickUpCoors.x, PickUpCoors.y, PickUpCoors.z, &bOnGround, NULL);

        if (bOnGround)
        {
            Temp = StartCoors;
            Temp.z += 0.3f;

            Temp2 = PickUpCoors;
            Temp2 = Temp + (PickUpCoors - Temp) *
                               (((PickUpCoors - Temp).Magnitude() + 0.4f) / (PickUpCoors - Temp).Magnitude());

            Dist = CMaths::Sqrt((PickUpCoors.x - FindPlayerCoors(-1).x) * (PickUpCoors.x - FindPlayerCoors(-1).x) +
                                (PickUpCoors.y - FindPlayerCoors(-1).y) * (PickUpCoors.y - FindPlayerCoors(-1).y));

            if (Dist > 2.0f || i > 16)
            {
                if (i > 16 || !TestForPickupsInBubble(PickUpCoors, 1.3f))
                {
                    if (CWorld::GetIsLineOfSightClear(Temp2, Temp, true, i < 16, false, i < 16, false, false, false))
                    {
                        if (i > 16 || !CWorld::TestSphereAgainstWorld(PickUpCoors, 1.2f, NULL, false, true, false,
                                                                      false, false, false))
                        {
                            *pResultX = PickUpCoors.x;
                            *pResultY = PickUpCoors.y;
                            *pResultZ = PickUpCoors.z;
                            return;
                        }
                    }
                }
            }
        }
    }

    *pResultX = InX;
    *pResultY = InY;
    *pResultZ = InZ + 0.4f;
}

void CPed::CreateDeadPedPickupCoors(float *pResultX, float *pResultY, float *pResultZ)
{
    CPickups::CreatePickupCoorsCloseToCoors(GetPosition().x, GetPosition().y, GetPosition().z, pResultX, pResultY,
                                            pResultZ);
}

void CPed::CreateDeadPedWeaponPickups()
{
    Int16 WeaponIndex;
    CVector PickUpCoors, Temp, Temp2;

    if (m_nPedFlags.bInVehicle || m_nPedFlags.bDoesntDropWeaponsWhenDead)
        return;

    for (WeaponIndex = 0; WeaponIndex < 13; WeaponIndex++)
    {
        if (m_WeaponSlots[WeaponIndex].m_eWeaponType != WEAPONTYPE_UNARMED &&
            m_WeaponSlots[WeaponIndex].m_eWeaponType != WEAPONTYPE_DETONATOR &&
            (m_WeaponSlots[WeaponIndex].m_nAmmoTotal != 0 || m_WeaponSlots[WeaponIndex].IsTypeMelee()))
        {
            CreateDeadPedPickupCoors(&PickUpCoors.x, &PickUpCoors.y, &PickUpCoors.z);
            PickUpCoors.z += 0.3f;

            if (!CPickups::TryToMerge_WeaponType(
                    PickUpCoors, m_WeaponSlots[WeaponIndex].m_eWeaponType, PICKUP_ONCE_TIMEOUT,
                    MIN(m_WeaponSlots[WeaponIndex].m_nAmmoTotal,
                        AmmoForWeapon_OnStreet[m_WeaponSlots[WeaponIndex].m_eWeaponType] / 2),
                    false))
            {
                if (!m_nPedFlags.bDeathPickupsPersist)
                {
                    CPickups::GenerateNewOne_WeaponType(
                        PickUpCoors, m_WeaponSlots[WeaponIndex].m_eWeaponType, PICKUP_ONCE_TIMEOUT,
                        MIN(m_WeaponSlots[WeaponIndex].m_nAmmoTotal,
                            AmmoForWeapon_OnStreet[m_WeaponSlots[WeaponIndex].m_eWeaponType] / 2),
                        false, NULL);
                }
                else
                {
                    CPickups::GenerateNewOne_WeaponType(
                        PickUpCoors, m_WeaponSlots[WeaponIndex].m_eWeaponType, PICKUP_ONCE_FOR_MISSION,
                        MIN(m_WeaponSlots[WeaponIndex].m_nAmmoTotal,
                            AmmoForWeapon_OnStreet[m_WeaponSlots[WeaponIndex].m_eWeaponType] / 2),
                        false, NULL);
                }
            }
        }
    }

    ClearWeapons();
}
