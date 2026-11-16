// CReplay, from this binary alone: Android's replay.cpp compiles to nothing. Its functions are filed under
// Game/Core/player.cpp in config/functions.csv, but they sit between remote.cpp and restart.cpp, as replay.cpp would.
#include <new>
#include <string.h>
#include "replay.h"
#include "../Animation/AnimManager.h"
#include "../Animation/AnimBlendAssocGroup.h"
#include "../Animation/RpAnimBlend.h"
#include "../Animation/CutsceneMgr.h"
#include "../Audio/AERadioTrackManager.h"
#include "../Audio/AEVehicleAudioEntity.h"
#include "../Audio/AudioEngine.h"
#include "../Clothes/clothes.h"
#include "../Collision/Collision.h"
#include "../Control/entryexits.h"
#include "../Core/Camera.h"
#include "../Core/Clock.h"
#include "../Core/Debug.h"
#include "../Core/FileMgr.h"
#include "../Core/Fire.h"
#include "../Core/Game.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/controllerconfig.h"
#include "../Core/zones.h"
#include "../FrontEnd/Frontend.h"
#include "../Objects/Object.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Peds/CivilianPed.h"
#include "../Peds/copped.h"
#include "../Peds/Ped.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/population.h"
#include "../Renderer/Draw.h"
#include "../Renderer/color.h"
#include "../Renderer/fluff.h"
#include "../Renderer/skidmarks.h"
#include "../Renderer/specialfx.h"
#include "../Renderer/font.h"
#include "../Renderer/RealTimeShadow.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/weather.h"
#include "../Text/text.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Planes.h"
#include "../Vehicles/train.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/WeaponEffects.h"
#include "../Weapons/explosion.h"
#include "../RwStuff/setup.h"
#include "../skeleton/skeleton.h"

// FindSizeOfPacket's cases are grouped by size, in the order of the original's blocks, as nothing names the packet
// types to give their order.

// What these globals are isn't known, so they keep their labels
extern uint8 unk_97fb7c[8];  // each buffer's state: 0 unused, 1 full, 2 being recorded
extern uint32 unk_a43240;  // CReplay::Display's frame counter
extern CAddressInReplayBuffer unk_97fb64;  // where playback reads, as CReplay::Record is where recording writes
extern uint32 unk_97fb00, unk_97fb04, unk_97fb08, unk_97fb0c, unk_97faf4, unk_97fad0;
extern bool unk_97facc;  // TriggerPlayback asks FinishPlayback to load the scene at the three floats below
// what StoreStuffInMem keeps, and RestoreStuffFromMem puts back
extern uint32 unk_97fb60, unk_97fb5c, unk_97fb58, unk_97fb54, unk_97fb50, unk_97fb4c, unk_97fb48, unk_97fb44;
extern float unk_97fb3c, unk_97fb38, unk_97fb34;
extern uint8 unk_97faef, unk_97faee;
extern Int16 unk_97faec, unk_97fae8;
extern float unk_97fae4;
extern Int32 unk_97fab4, unk_97fab0, unk_97faac, unk_97faa8, unk_97fa7c, unk_97fa80[10];
extern Int32 unk_97fa78, unk_97fa74, unk_97fa70, unk_97fa6c, unk_97fa68;
extern uint8 unk_97fab8;  // CGame::currArea, kept by TriggerPlayback
extern Int32 unk_97fabc;  // the radio station, kept by TriggerPlayback
extern float unk_97fac8, unk_97fac4, unk_97fac0;  // where FinishPlayback loads the scene, kept by TriggerPlayback
extern uint8 unk_97fb30;  // TriggerPlayback's first four arguments
extern float unk_97fb2c, unk_97fb28, unk_97fb24;
extern uint32 unk_97fb40;  // when Update last recorded a frame
// ProcessLookAroundCam's: the camera's distance, pitch and heading from the point at unk_97f678, and something that
// turns the look-around camera off
extern float unk_97fad4, unk_97fad8, unk_97fadc;
extern bool8 unk_97f66d;
extern bool8 unk_c3efab;
extern bool8 unk_b6ec20;
extern float unk_97f670, unk_97f674, unk_97f678;  // what the replay camera looks at, z first

void sub_721d30();
void ApplyPanelDamageToCar(uint32, CAutomobile *, bool);
// defined in RpAnimBlendClump.cpp, declared only as friends of CAnimBlendClumpData
CAnimBlendAssociation *RpAnimBlendClumpGetMainAssociation(RpClump *pClump, CAnimBlendAssociation **pp2ndAnim,
                                                          float *pBlendVal2nd);
CAnimBlendAssociation *RpAnimBlendClumpGetMainPartialAssociation(RpClump *pClump);

uint8 CReplay::Mode;
bool CReplay::bReplayEnabled = true;
bool CReplay::bAllowLookAroundCam;
bool CReplay::bPlayingBackFromFile;
uint8 *CReplay::pStoredCam;
CAddressInReplayBuffer CReplay::Record;
uint8 CReplay::Buffers[8][100000];
// Copying it here is what emits CPlayerInfo's and CPlayerPedData's implicit operator=s (45def0 and 45c4b0), both
// moved in the cracked exe. CPlayerInfo's is equivalent: it differs only in base and index swapped in m_skinName's copy
// loop (45e1b6). CPlayerPedData's is dual: its bit field copies at 0x34 read an esi that's never set and skip bits
// 0 to 8 in the compact exe, as the crack nopped the SecuROM check that stood for them (10 nops at 1561d4c in the
// cracked exe) and our base's maker dropped the nops (config/crack-nops.csv). The rest is cl's, and (steam2) the
// source compiles with VC10 to Steam's 460b10 (certain) byte for byte, which vouches for the bit copies too (tl1).
// try-func.py --dual leaves out cl's code the nops stood for, and compares the rest as an equivalent function's.
// (tri2, 2026-11-13) Triage: CPlayerPedData's first copied bit is bit 0 here (`and edx, 1`) and bit 9 in the original
// (`and edx, 200h`), with esi read before it's set: crack bytes, not a back-end stage [48/550]
CPlayerInfo CReplay::PlayerInfo;
int32 CReplay::m_PedPoolConversion[140];
int32 CReplay::m_VehiclePoolConversion[110];

void PrintElementsInPtrList()
{
}

bool HasAnimGroupLoaded(AssocGroupId groupId)
{
    CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(groupId)->GetAnimBlock();
    if (pAnimBlock == NULL)
        return false;
    return pAnimBlock->m_loaded;
}

// FAKEMATCH (#1062): the ped's animations as the ped update packet keeps them, 0x12 bytes at its 0x4, reached by offset
// as the packet has no class: for the main, second and partial animations, the id, the current time, the speed and the
// group, and the blend amount of the second and partial ones
void sub_45b170(CPed *pPed, uint8 *pState)
{
    CAnimBlendAssociation *p2ndAnim;
    float BlendVal2nd;
    CAnimBlendAssociation *pAnim =
        RpAnimBlendClumpGetMainAssociation((RpClump *)pPed->m_pRwObject, &p2ndAnim, &BlendVal2nd);
    if (pAnim)
    {
        *(uint16 *)&pState[0] = pAnim->GetAnimId();
        pState[2] = MAX(0.0f, MIN(4.0f, pAnim->GetCurrentTime())) * 63.75f;
        pState[3] = MAX(0.0f, MIN(3.0f, pAnim->GetSpeed())) * 85.0f;
        pState[4] = pAnim->GetAnimGrp();
    }
    else
    {
        *(uint16 *)&pState[0] = 3;
        pState[2] = 0;
        pState[3] = 85;
        pState[4] = 0;
    }
    if (p2ndAnim)
    {
        *(uint16 *)&pState[6] = p2ndAnim->GetAnimId();
        pState[8] = MAX(0.0f, MIN(4.0f, p2ndAnim->GetCurrentTime())) * 63.75f;
        pState[9] = MAX(0.0f, MIN(3.0f, p2ndAnim->GetSpeed())) * 85.0f;
        pState[10] = MAX(0.0f, MIN(2.0f, BlendVal2nd)) * 127.5f;
        pState[11] = p2ndAnim->GetAnimGrp();
    }
    else
    {
        *(uint16 *)&pState[6] = 0;
        pState[8] = 0;
        pState[9] = 0;
        pState[10] = 0;
        pState[11] = 0;
    }
    CAnimBlendAssociation *pPartialAnim = RpAnimBlendClumpGetMainPartialAssociation((RpClump *)pPed->m_pRwObject);
    if (pPartialAnim && pPartialAnim->GetAnimId() >= 0)
    {
        *(uint16 *)&pState[12] = pPartialAnim->GetAnimId();
        pState[14] = MAX(0.0f, MIN(4.0f, pPartialAnim->GetCurrentTime())) * 63.75f;
        pState[15] = MAX(0.0f, MIN(3.0f, pPartialAnim->GetSpeed())) * 85.0f;
        pState[16] = MAX(0.0f, MIN(2.0f, pPartialAnim->GetBlendAmount())) * 127.5f;
        pState[17] = pPartialAnim->GetAnimGrp();
    }
    else
    {
        *(uint16 *)&pState[12] = 0;
        pState[14] = 0;
        pState[15] = 0;
        pState[16] = 0;
        pState[17] = 0;
    }
}

// FAKEMATCH (#1062): puts back what sub_45b170 kept, from the same offsets
void sub_45b4d0(CPed *pPed, uint8 *pState)
{
    CAnimBlendAssociation *pAnim;
    if (*(uint16 *)&pState[0] <= 3)
        pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup,
                                             (AnimationId) * (uint16 *)&pState[0], 100.0f);
    else if (HasAnimGroupLoaded((AssocGroupId)pState[4]))
        pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)pState[4],
                                             (AnimationId) * (uint16 *)&pState[0], 100.0f);
    else
        pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)0, (AnimationId)0, 100.0f);
    pAnim->SetCurrentTime(pState[2] * 0.015686275f);
    pAnim->SetSpeed(pState[3] * 0.011764706f);
    pAnim->SetBlend(1.0f, 1.0f);
    pAnim->ClearCallback();

    if (pState[10] && *(uint16 *)&pState[6])
    {
        float CurrentTime = pState[8] * 0.015686275f;
        float Speed = pState[9] * 0.011764706f;
        float Blend = pState[10] * 0.007843138f;
        if (*(uint16 *)&pState[6] <= 3)
            pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup,
                                                 (AnimationId) * (uint16 *)&pState[6], 100.0f);
        else if (CAnimManager::GetAnimBlendAssoc((AssocGroupId)pState[11])->GetNumAnimations() > 0)
            pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)pState[11],
                                                 (AnimationId) * (uint16 *)&pState[6], 100.0f);
        else
            goto partial;
        if (pAnim)
        {
            pAnim->SetCurrentTime(CurrentTime);
            pAnim->SetSpeed(Speed);
            pAnim->SetBlend(Blend, 1.0f);
            pAnim->ClearCallback();
        }
    }
partial:
    RpAnimBlendClumpRemoveAssociations((RpClump *)pPed->m_pRwObject, ABA_FLAG_ISPARTIAL);
    if (*(uint16 *)&pState[12])
    {
        float CurrentTime = pState[14] * 0.015686275f;
        float Speed = pState[15] * 0.011764706f;
        float Blend = pState[16] * 0.007843138f;
        if (Blend > 0.0f && *(uint16 *)&pState[12] != 3 && HasAnimGroupLoaded((AssocGroupId)pState[17]))
        {
            pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, (AssocGroupId)pState[17],
                                                 (AnimationId) * (uint16 *)&pState[12], 1000.0f);
            pAnim->SetCurrentTime(CurrentTime);
            pAnim->SetSpeed(Speed);
            pAnim->SetBlendAmount(Blend);
            pAnim->SetBlendDelta(0.0f);
        }
    }
}

// FAKEMATCH (#1062): the ped update packet (type 4, 0x34 bytes) has no class, so it's written by offset: the ped's index
// at 1, its heading at 2, its vehicle's index plus one at 3, its animations at 4 (sub_45b170), its matrix at 0x18, its
// weapon model at 0x2c, its motion anim group at 0x2e, its lighting at 0x30 and three flags as bits of 0x31
void sub_45c940(CPed *pPed, uint8 Index)
{
    uint8 *pPacket = &CReplay::Record.field_4[CReplay::Record.field_0];
    pPacket[1] = Index;
    pPacket[0] = 4;
    pPacket[2] = pPed->m_fCurrentHeading * 40.764328f;
    ((CCompressedMatrixNotAligned *)&pPacket[0x18])->CompressFromFullMatrix(*pPed->m_pMat);
    *(Int16 *)&pPacket[0x2e] = pPed->m_motionAnimGroup;
    pPacket[0x30] = pPed->m_lightingFromCollision * 100.0f;
    pPacket[0x31] = (pPacket[0x31] & ~1) | (pPed->m_nFlags.bIsVisible & 1);
    pPacket[0x31] = (pPacket[0x31] & ~2) | ((pPed->m_nFlags.bTunnel << 1) & 2);
    pPacket[0x31] = (pPacket[0x31] & ~4) | ((pPed->m_nFlags.bTunnelTransition << 2) & 4);
    if (pPed == FindPlayerPed(-1) && unk_b6ec20)
        pPacket[0x31] &= ~1;
    if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
        pPacket[3] = (CPools::GetVehiclePool().GetIndex(pPed->m_pMyVehicle) >> 8) + 1;
    else
        pPacket[3] = 0;
    *(Int16 *)&pPacket[0x2c] = pPed->WeaponModelInHand;
    sub_45b170(pPed, &pPacket[4]);
    CReplay::Record.field_0 += 0x34;
}

void CPacketVehicleUpdate::sub_45b730(CVehicle *pVehicle, uint8 Index)
{
    field_1 = Index;
    field_4.CompressFromFullMatrix(*pVehicle->m_pMat);
    field_2 = CMaths::Min(1000.0f, pVehicle->m_nHealth) * 0.25f;
    field_3 = pVehicle->m_fGasPedal * 100.0f;
    if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
        field_1c = ((CAutomobile *)pVehicle)->Damage.m_Panels;
    else
        field_1c = 0;
    field_20[0] = MAX(-4.0f, MIN(4.0f, pVehicle->m_vecMoveSpeed.x)) * 8000.0f;
    field_20[1] = MAX(-4.0f, MIN(4.0f, pVehicle->m_vecMoveSpeed.y)) * 8000.0f;
    field_20[2] = MAX(-4.0f, MIN(4.0f, pVehicle->m_vecMoveSpeed.z)) * 8000.0f;
    field_1a = pVehicle->m_nModelIndex;
    field_2d = pVehicle->m_colour1;
    field_2e = pVehicle->m_colour2;
    field_2f_1 = pVehicle->m_nFlags.bIsVisible;
    field_2f_2 = pVehicle->m_nFlags.bTunnel;
    field_2f_3 = pVehicle->m_nFlags.bTunnelTransition;
    if (pVehicle == FindPlayerVehicle(-1, false) && unk_b6ec20)
        field_2f_1 = false;
    if (pVehicle->m_nModelIndex == 432)
        field_23 = ((CAutomobile *)pVehicle)->GunOrientation * 40.764328f;
    else
        field_23 = pVehicle->m_fSteerAngle * 50.0f;
    if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
    {
        CAutomobile *pCar = (CAutomobile *)pVehicle;
        for (int32 i = 0; i < 4; i++)
        {
            field_24[i] = pCar->m_aWheelRatios[i] * 50.0f;
            field_28[i] = pCar->m_aWheelPitchAngles[i] * 40.764328f;
        }
        field_18[0] = pCar->Door[FRONT_LEFT_DOOR].m_fAngle * 20.222929f;
        field_18[1] = pCar->Door[FRONT_RIGHT_DOOR].m_fAngle * 20.222929f;
        field_2c = 0;
        if (pCar->Damage.m_Door[BONNET] == DT_DOOR_MISSING)
            field_2c = 1;
        if (pCar->Damage.m_Door[BOOT] == DT_DOOR_MISSING)
            field_2c |= 2;
        if (pCar->Damage.m_Door[FRONT_LEFT_DOOR] == DT_DOOR_MISSING)
            field_2c |= 4;
        if (pCar->Damage.m_Door[FRONT_RIGHT_DOOR] == DT_DOOR_MISSING)
            field_2c |= 8;
        if (pCar->Damage.m_Door[REAR_LEFT_DOOR] == DT_DOOR_MISSING)
            field_2c |= 0x10;
        if (pCar->Damage.m_Door[REAR_RIGHT_DOOR] == DT_DOOR_MISSING)
            field_2c |= 0x20;
    }
    field_2f_0 = pVehicle->m_nPhysicalFlags.bRenderScorched;
    field_30 = pVehicle->m_vehicleType;
}

void CPacketVehicleUpdate::Extract(CVehicle *pVehicle, float Interpolation)
{
    if (pVehicle == NULL)
        return;

    CMatrix NewMatrix;
    field_4.DecompressIntoFullMatrix(NewMatrix);
    CMatrix OldMatrix(pVehicle->GetMatrix());
    OldMatrix.ScaleAll(1.0f - Interpolation);
    NewMatrix.ScaleAll(Interpolation);
    OldMatrix += NewMatrix;
    *pVehicle->m_pMat = OldMatrix;
    pVehicle->SetTurnSpeed(0.0f, 0.0f, 0.0f);
    pVehicle->m_nHealth = field_2 * 4;
    pVehicle->m_fGasPedal = field_3 * 0.01f;
    if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
        ApplyPanelDamageToCar(field_1c, (CAutomobile *)pVehicle, true);
    pVehicle->m_vecMoveSpeed = CVector(field_20[0] * 0.000125f, field_20[1] * 0.000125f, field_20[2] * 0.000125f);
    pVehicle->m_nFlags.bIsVisible = field_2f_1;
    pVehicle->m_nFlags.bTunnel = field_2f_2;
    pVehicle->m_nFlags.bTunnelTransition = field_2f_3;
    if (pVehicle->m_nModelIndex == 432)
    {
        ((CAutomobile *)pVehicle)->GunOrientation = field_23 * 0.02453125f;
        pVehicle->m_fSteerAngle = 0.0f;
    }
    else
        pVehicle->m_fSteerAngle = field_23 * 0.02f;
    if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
    {
        CAutomobile *pCar = (CAutomobile *)pVehicle;
        for (int32 i = 0; i < 4; i++)
        {
            pCar->m_aWheelRatios[i] = field_24[i] * 0.02f;
            pCar->m_aWheelPitchAngles[i] = field_28[i] * 0.02453125f;
        }
        pCar->Door[FRONT_LEFT_DOOR].m_fAngle = field_18[0] * 0.04944882f;
        pCar->Door[FRONT_RIGHT_DOOR].m_fAngle = field_18[1] * 0.04944882f;
        pCar->Door[FRONT_LEFT_DOOR].m_fPrevAngle = pCar->Door[FRONT_LEFT_DOOR].m_fAngle;
        pCar->Door[FRONT_RIGHT_DOOR].m_fPrevAngle = pCar->Door[FRONT_RIGHT_DOOR].m_fAngle;
        if (field_18[0])
            pCar->Damage.m_Door[FRONT_LEFT_DOOR] = DT_DOOR_SWINGING_FREE;
        if (field_18[1])
            pCar->Damage.m_Door[FRONT_RIGHT_DOOR] = DT_DOOR_SWINGING_FREE;
        if ((field_2c & 1) && pCar->Damage.GetDoorStatus(BONNET) != DT_DOOR_MISSING)
        {
            pCar->Damage.SetDoorStatus(BONNET, DT_DOOR_MISSING);
            pCar->SetDoorDamage(BONNET, true);
        }
        if ((field_2c & 2) && pCar->Damage.GetDoorStatus(BOOT) != DT_DOOR_MISSING)
        {
            pCar->Damage.SetDoorStatus(BOOT, DT_DOOR_MISSING);
            pCar->SetDoorDamage(BOOT, true);
        }
        if ((field_2c & 4) && pCar->Damage.GetDoorStatus(FRONT_LEFT_DOOR) != DT_DOOR_MISSING)
        {
            pCar->Damage.SetDoorStatus(FRONT_LEFT_DOOR, DT_DOOR_MISSING);
            pCar->SetDoorDamage(FRONT_LEFT_DOOR, true);
        }
        if ((field_2c & 8) && pCar->Damage.GetDoorStatus(FRONT_RIGHT_DOOR) != DT_DOOR_MISSING)
        {
            pCar->Damage.SetDoorStatus(FRONT_RIGHT_DOOR, DT_DOOR_MISSING);
            pCar->SetDoorDamage(FRONT_RIGHT_DOOR, true);
        }
        if ((field_2c & 0x10) && pCar->Damage.GetDoorStatus(REAR_LEFT_DOOR) != DT_DOOR_MISSING)
        {
            pCar->Damage.SetDoorStatus(REAR_LEFT_DOOR, DT_DOOR_MISSING);
            pCar->SetDoorDamage(REAR_LEFT_DOOR, true);
        }
        if ((field_2c & 0x20) && pCar->Damage.GetDoorStatus(REAR_RIGHT_DOOR) != DT_DOOR_MISSING)
        {
            pCar->Damage.SetDoorStatus(REAR_RIGHT_DOOR, DT_DOOR_MISSING);
            pCar->SetDoorDamage(REAR_RIGHT_DOOR, true);
        }
    }
    if (!pVehicle->m_nVehicleFlags.bEngineBroken)
        pVehicle->m_nVehicleFlags.bEngineOn = true;
    else
        pVehicle->m_nVehicleFlags.bEngineOn = false;
    if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
        ((CAutomobile *)pVehicle)->m_nDriveWheelsOnGround = 4;
    pVehicle->SetAreaCode(CGame::currArea);
    CWorld::Remove(pVehicle);
    CWorld::Add(pVehicle);
    pVehicle->m_nPhysicalFlags.bRenderScorched = field_2f_0;
}

// FAKEMATCH (#1062): this and the next eleven reach the derived packets' members by offset, as their classes have no
// names (type 1 is this class; 2 bikes, 15 BMXs, 16 helis, 17 planes and 18 trains have more members after it)
void CPacketVehicleUpdate::sub_45BF70(CVehicle *pVehicle, uint8 Index)
{
    field_0 = 1;
    sub_45b730(pVehicle, Index);
}

void CPacketVehicleUpdate::sub_45BF80(CVehicle *pVehicle, float Interpolation)
{
    Extract(pVehicle, Interpolation);
}

void CPacketVehicleUpdate::sub_45bf90(CVehicle *pVehicle, uint8 Index)
{
    field_0 = 15;
    sub_45b730(pVehicle, Index);
    ((int8 *)this)[0x34] = pVehicle->GetRideAnimData()->m_fLeanAngle * 50.0f;
    ((int8 *)this)[0x35] = pVehicle->GetRideAnimData()->m_fBarSteerAngle * 50.0f;
}

void CPacketVehicleUpdate::sub_45bff0(CVehicle *pVehicle, float Interpolation)
{
    Extract(pVehicle, Interpolation);
    pVehicle->GetRideAnimData()->m_fBarSteerAngle = ((int8 *)this)[0x35] * 0.02f;
    pVehicle->GetRideAnimData()->m_fLeanAngle = ((int8 *)this)[0x34] * 0.02f;
    ((CBike *)pVehicle)->m_bLeanMatrix = false;
    ((CBike *)pVehicle)->CalculateLeanMatrix();
}

void CPacketVehicleUpdate::sub_45c070(CVehicle *pVehicle, uint8 Index)
{
    field_0 = 2;
    sub_45b730(pVehicle, Index);
    ((int8 *)this)[0x34] = pVehicle->GetRideAnimData()->m_fLeanAngle * 50.0f;
    ((int8 *)this)[0x35] = pVehicle->GetRideAnimData()->m_fBarSteerAngle * 50.0f;
}

void CPacketVehicleUpdate::sub_45c0d0(CVehicle *pVehicle, float Interpolation)
{
    Extract(pVehicle, Interpolation);
    pVehicle->GetRideAnimData()->m_fBarSteerAngle = ((int8 *)this)[0x35] * 0.02f;
    pVehicle->GetRideAnimData()->m_fLeanAngle = ((int8 *)this)[0x34] * 0.02f;
    ((CBike *)pVehicle)->m_bLeanMatrix = false;
    ((CBike *)pVehicle)->CalculateLeanMatrix();
}

void CPacketVehicleUpdate::sub_45C150(CVehicle *pVehicle, uint8 Index)
{
    field_0 = 17;
    sub_45b730(pVehicle, Index);
    ((float *)this)[0xe] = ((CPlane *)pVehicle)->m_fPropellerAngle;
    ((float *)this)[0xd] = ((CPlane *)pVehicle)->m_fEngineSpeed;
}

void CPacketVehicleUpdate::sub_45C180(CVehicle *pVehicle, float Interpolation)
{
    Extract(pVehicle, Interpolation);
    ((CPlane *)pVehicle)->m_fPropellerAngle = ((float *)this)[0xe];
    ((CPlane *)pVehicle)->m_fEngineSpeed = ((float *)this)[0xd];
}

void CPacketVehicleUpdate::sub_45C1B0(CVehicle *pVehicle, uint8 Index)
{
    field_0 = 16;
    sub_45b730(pVehicle, Index);
    ((float *)this)[0xd] = ((CHeli *)pVehicle)->m_aWheelAngularVelocity[1];
}

void CPacketVehicleUpdate::sub_45C1E0(CVehicle *pVehicle, float Interpolation)
{
    Extract(pVehicle, Interpolation);
    ((CHeli *)pVehicle)->m_aWheelAngularVelocity[1] = ((float *)this)[0xd];
}

// Equivalent: the only difference is base and index swapped in the first index's lea ([edx + eax + 1] where the
// original has [eax + edx + 1], 45cd7b), in a function that's moved in the cracked exe: rewritten bytes. It also has
// to be compiled for cl to emit the vehicle pool's GetJustIndex (45c900).
void CPacketVehicleUpdate::sub_45cd10(CVehicle *pVehicle, uint8 Index)
{
    field_0 = 18;
    sub_45b730(pVehicle, Index);
    CTrain *pTrain = (CTrain *)pVehicle;
    ((float *)this)[0xd] = pTrain->LinearSpeed;
    ((float *)this)[0xe] = pTrain->PositionOnTrack;
    ((float *)this)[0xf] = pTrain->OffsetFromLeader;
    ((uint8 *)this)[0x48] = pTrain->TrainType;
    ((uint32 *)this)[0x10] = 0;
    ((uint32 *)this)[0x11] = 0;
    if (pTrain->pLinkedToForward)
        ((uint32 *)this)[0x10] = CPools::GetVehiclePool().GetJustIndex(pTrain->pLinkedToForward) + 1;
    if (pTrain->pLinkedToBackward)
        ((uint32 *)this)[0x11] = CPools::GetVehiclePool().GetJustIndex(pTrain->pLinkedToBackward) + 1;
}

void CPacketVehicleUpdate::sub_45cdb0(CVehicle *pVehicle, float Interpolation)
{
    Extract(pVehicle, Interpolation);
    CTrain *pTrain = (CTrain *)pVehicle;
    pTrain->LinearSpeed = ((float *)this)[0xd];
    pTrain->PositionOnTrack = ((float *)this)[0xe];
    pTrain->OffsetFromLeader = ((float *)this)[0xf];
    pTrain->TrainType = ((uint8 *)this)[0x48];
    if (((uint32 *)this)[0x10])
    {
        if (pTrain->pLinkedToForward)
            pTrain->pLinkedToForward->CleanUpOldReference((CEntity **)&pTrain->pLinkedToForward);
        pTrain->pLinkedToForward =
            (CTrain *)CPools::GetVehiclePool().GetSlot(CReplay::m_VehiclePoolConversion[((uint32 *)this)[0x10] - 1]);
        if (pTrain->pLinkedToForward)
            pTrain->pLinkedToForward->RegisterReference((CEntity **)&pTrain->pLinkedToForward);
    }
    if (((uint32 *)this)[0x11])
    {
        if (pTrain->pLinkedToBackward)
            pTrain->pLinkedToBackward->CleanUpOldReference((CEntity **)&pTrain->pLinkedToBackward);
        pTrain->pLinkedToBackward =
            (CTrain *)CPools::GetVehiclePool().GetSlot(CReplay::m_VehiclePoolConversion[((uint32 *)this)[0x11] - 1]);
        if (pTrain->pLinkedToBackward)
            pTrain->pLinkedToBackward->RegisterReference((CEntity **)&pTrain->pLinkedToBackward);
    }
}

void CReplay::DisableReplays()
{
    bReplayEnabled = false;
}

void CReplay::EnableReplays()
{
    bReplayEnabled = true;
}

void CReplay::Display()
{
    if (Mode == 0)
        return;

    unk_a43240 = (unk_a43240 + 1) & 0xffff;
    if (unk_a43240 & 0x20)
    {
        CFont::SetScale(1.5f * (RsGlobal.screenWidth * (1.0f / 640.0f)), 1.5f * (RsGlobal.screenHeight * (1.0f / 448.0f)));
        CFont::SetOrientation(FO_LEFT);
        CFont::SetBackground(false, false);
        CFont::SetCentreSize(RsGlobal.screenWidth - 20);
        CFont::SetProportional(true);
        CFont::SetColor(CRGBA(255, 255, 200, 200));
        CFont::SetFontStyle(FO_FONT_STYLE_STANDARD);
        if (Mode == 1)
            CFont::PrintString(RsGlobal.screenWidth / 10, RsGlobal.screenHeight / 15, TheText.Get("REPLAY"));
    }
}

void CReplay::SaveReplayToHD()
{
    CFileMgr::SetDirMyDocuments();
    int32 fid = CFileMgr::OpenFileForWriting("replay.rep");
    if (fid >= 0)
    {
        CFileMgr::Write(fid, "GtaSA29", 8);

        int32 i;
        for (i = 0; i < 8; i++)
        {
            if (unk_97fb7c[i] == 2)
                break;
        }
        int32 Current = (i + 1) % 8;
        while (unk_97fb7c[Current] != 2 && unk_97fb7c[Current] != 1)
            Current = (Current + 1) % 8;

        CFileMgr::Write(fid, (char *)Buffers[Current], 100000);
        while (unk_97fb7c[Current] != 2)
        {
            Current = (Current + 1) % 8;
            CFileMgr::Write(fid, (char *)Buffers[Current], 100000);
        }
        CFileMgr::CloseFile(fid);
    }
    CFileMgr::SetDir("");
}

bool8 replayNotInProgress()
{
    return CReplay::Mode != 1;
}

int32 sub_45C450(int32 Index)
{
    return CReplay::m_PedPoolConversion[Index];
}

int32 sub_45C460(int32 Index)
{
    return CReplay::m_VehiclePoolConversion[Index];
}

bool sub_45C470(int32 Index)
{
    return CReplay::m_PedPoolConversion[Index] >= 0;
}

bool sub_45C490(int32 Index)
{
    return CReplay::m_VehiclePoolConversion[Index] >= 0;
}

void sub_45c750(CPedClothesDesc *pClothes, CPacketPlayerClothes *pPacket)
{
    pPacket->field_0 = 19;
    int32 i;
    for (i = 0; i < 10; i++)
        pPacket->field_4[i] = pClothes->GetModel(i);
    for (i = 0; i < 18; i++)
        pPacket->field_2c[i] = pClothes->GetTexture(i);
    pPacket->field_74 = pClothes->GetFatStat();
    pPacket->field_76 = pClothes->GetStrengthStat();
}

void sub_45c7d0(CPedClothesDesc *pClothes, CPacketPlayerClothes *pPacket)
{
    int32 i;
    for (i = 0; i < 10; i++)
        pClothes->GetModelKeyArray()[i] = pPacket->field_4[i];
    for (i = 0; i < 18; i++)
        pClothes->GetTextureKeyArray()[i] = pPacket->field_2c[i];
    pClothes->SetFatStat(pPacket->field_74);
    pClothes->SetStrengthStat(pPacket->field_76);
}

// FAKEMATCH (#1062): reads the ped update packet that sub_45c940 writes, from the same offsets
void CReplay::ProcessPedUpdate(CPed *pPed, float Interpolation, CAddressInReplayBuffer *pAddress)
{
    uint8 *pPacket = &pAddress->field_4[pAddress->field_0];
    if (pPed)
    {
        pPed->m_fCurrentHeading = (int8)pPacket[2] * 0.02453125f;
        pPed->m_fDesiredHeading = (int8)pPacket[2] * 0.02453125f;
        CMatrix NewMatrix;
        ((CCompressedMatrixNotAligned *)&pPacket[0x18])->DecompressIntoFullMatrix(NewMatrix);
        CMatrix OldMatrix(pPed->GetMatrix());
        OldMatrix.ScaleAll(1.0f - Interpolation);
        NewMatrix.ScaleAll(Interpolation);
        OldMatrix += NewMatrix;
        *pPed->m_pMat = OldMatrix;
        if (pPacket[3])
        {
            if (pPed->m_pMyVehicle)
                pPed->m_pMyVehicle->CleanUpOldReference((CEntity **)&pPed->m_pMyVehicle);
            pPed->m_pMyVehicle = CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pPacket[3] - 1]);
            if (pPed->m_pMyVehicle)
            {
                pPed->m_pMyVehicle->RegisterReference((CEntity **)&pPed->m_pMyVehicle);
                if (pPacket[3])
                    pPed->m_nPedFlags.bInVehicle = true;
                else
                    pPed->m_nPedFlags.bInVehicle = false;
            }
        }
        else
        {
            pPed->m_nPedFlags.bInVehicle = false;
            if (pPed->m_pMyVehicle)
                pPed->m_pMyVehicle->CleanUpOldReference((CEntity **)&pPed->m_pMyVehicle);
            pPed->m_pMyVehicle = NULL;
        }
        if (*(Int16 *)&pPacket[0x2e] != pPed->m_motionAnimGroup)
        {
            pPed->m_motionAnimGroup = (AssocGroupId) * (Int16 *)&pPacket[0x2e];
            if (pPed == FindPlayerPed(-1))
                ((CPlayerPed *)pPed)->ReApplyMoveAnims();
        }
        pPed->m_nFlags.bIsVisible = pPacket[0x31];
        pPed->m_nFlags.bTunnel = pPacket[0x31] >> 1;
        pPed->m_nFlags.bTunnelTransition = pPacket[0x31] >> 2;
        pPed->m_lightingFromCollision = pPacket[0x30] * 0.01f;
        sub_45b4d0(pPed, &pPacket[4]);
        pPed->RemoveWeaponModel(-1);
        Int16 WeaponModel = *(Int16 *)&pPacket[0x2c];
        if (WeaponModel != -1)
        {
            if (CStreaming::HasModelLoaded(WeaponModel))
                pPed->AddWeaponModel(WeaponModel);
            else
                CStreaming::RequestModel(WeaponModel, 0);
        }
        pPed->SetAreaCode(CGame::currArea);
        CWorld::Remove(pPed);
        CWorld::Add(pPed);
    }
    pAddress->field_0 += 0x34;
}

// Equivalent: moved in the cracked exe, and differs only in rewritten bytes (base and index swapped in GetSlot's flag
// read at 45ced0, a 5-byte push 0 at 45cefd, a near jmp at 45cf8f). With the flag set after SetStatus, the ped flags'
// or takes ecx as the original's does. Kept above CreatePlayerPed, which only matches with this compiled above it.
// Not dual (solo32, 2026-11-14): Steam's 461500 tests the pool index's sign (`test eax, eax; js`) before GetSlot's
// flag read, a test 1.0 has nowhere, so Steam's pool getter isn't 1.0's (docs/symptoms/2026-11-14-0645).
CPed *CReplay::DealWithNewPedPacket(CPacketNewPed *pPacket, bool bPlayer, CPacketPlayerClothes *pClothes)
{
    CPed *pPed = CPools::GetPedPool().GetSlot(m_PedPoolConversion[pPacket->field_1]);
    if (pPed == NULL)
    {
        if (pPacket->field_4 == 0 && bPlayer)
        {
            CStreaming::RequestModel(pPacket->field_2, 0);
            CStreaming::LoadAllRequestedModels(false);
        }
        if (CStreaming::ms_aInfoForModel[pPacket->field_2].GetStatus() == STREAMING_LOADED)
        {
            if (pPacket->field_4 == 0)
            {
                int32 PedIndex = m_PedPoolConversion[pPacket->field_1];
                pPed = new (PedIndex << 8) CPlayerPed(0, true);
                sub_45c7d0(pPed->GetPlayerData()->m_pClothes, pClothes);
                CClothes::RebuildPlayer((CPlayerPed *)pPed, true);
            }
            else
            {
                if (bPlayer)
                    return NULL;
                int32 PedRef = m_PedPoolConversion[pPacket->field_1] << 8;
                pPed = new (PedRef) CCivilianPed((ePedType)pPacket->field_4, pPacket->field_2);
            }
            pPed->SetStatus(STATUS_PLAYER_PLAYBACKFROMBUFFER);
            pPed->m_nPedFlags.bUnknown117 = true;
            pPed->m_pMat->SetUnity();
            pPed->SetCharCreatedBy(3);
            CWorld::Remove(pPed);
            CWorld::Add(pPed);
            return pPed;
        }
        CStreaming::RequestModel(pPacket->field_2, 0);
    }
    return NULL;
}

uint32 CReplay::FindSizeOfPacket(uint8 Type)
{
    switch (Type)
    {
    case 0:
        return 0x4;
    case 6:
        return 0x4;
    case 8:
        return 0x4;
    case 13:
        return 0x4;
    case 14:
        return 0x4;
    case 2:
        return 0x38;
    case 15:
        return 0x38;
    case 16:
        return 0x38;
    case 17:
        return 0x3c;
    case 18:
        return 0x4c;
    case 1:
        return 0x34;
    case 4:
        return 0x34;
    case 5:
        return 0x58;
    case 3:
        return 0x8;
    case 7:
        return 0x8;
    case 9:
        return 0x8;
    case 10:
        return 0x1c;
    case 12:
        return 0x10;
    case 11:
        return 0x14;
    case 19:
        return 0x78;
    }
    return 0;
}

// (lines, 2026-11-14) No line table to read: Android's replay.cpp has no code in libGTASA.so (DWARF only).
// Sets the camera for TriggerPlayback's camera modes: 1 looks down on the point at unk_97f678, 2 looks at it from
// TriggerPlayback's coordinates. Draft (5 bytes): in mode 2 the original loads Right.z before m_cameraMatrix.tx for the
// copy into the RwMatrix (45d1d8), cl the other way round. Not moved in the cracked exe, so it's the source; the
// matrix set by component, and the RwMatrix copied as CVectors, didn't change it; nor did the three CMatrix copies in
// other orders, Right copied by component in each order, 1-7 extra valued locals, the position copied as a CVector or
// through GetTranslate(), or a parentheses greedy over every statement. Left outside NONMATCHING for
// PlayBackThisFrameInterpolation.
// Also tried (2026-11-12): brackets round every call of each inline in turn and a parentheses search with product terms
// (nr2/pg3.py): no change.
// Also tried (na9, 2026-11-12): Forward, Up and Right declared together in either order, Forward's copy into the matrix
// straight after it's normalised (152 bytes), Up initialised at its declaration (373), and 1 to 3 dead CVector
// temporaries ahead of the case: no change.
// (rgn, 2026-11-13) It's a scheduler region (symptom 2026-11-13-0353): mode 2's block is capped, its first region ends
// at Right.y's load, and Right.z's load (the next real node after a store) comes before the m_cameraMatrix load only if
// it's in that first region, i.e. with two fewer nodes ahead of it. The two are the dropped copies of Forward's
// CVector(...) Y and Z arguments (symptom 2026-11-13-0442); writing Forward by component or initialising it drops the
// temporary as well (410 bytes), and one more bracket (Y's difference) gives 13.
// (rgn2, 2026-11-13) The two nodes can go naturally, but that isn't enough. Forward's value written into a temporary
// that isn't a returned CVector (`RwV3d v = {...}; Forward = v;`, or a CVector filled member by member) keeps the
// original's temporary and its copy and drops both #615s (symptom 2026-11-13-0612): 21 bytes, since Right.z's load
// then issues before Right.x's store and Z's subtraction moves too. The original's order (Right.x store, Right.z load,
// tx load, Right.y store) needs Right.y's store in the second region and Right.z's load ahead of tx's there, but tx's
// load ranks higher at every break (priority 83968 against 73728, from its 13 successors, the RwMatrix stores), so the
// region count alone can't give it. One #615 (Y bracketed in that aggregate) gives 8 bytes, 13 with the three CMatrix
// copies in another order; the translation through SetTranslateOnly() or GetTranslate() = CVector(...) gives 445-447.
// (ch26, 2026-11-13) The first region's edge is where the original's is (the issue order allows no other: Right.y's
// load is its last node). What differs is the second region's length. Right.z's load is (height 38 + 2 successors)
// against tx's (37 + 13: every later store through pMatrix may alias the global it reads), and the two tie, Right.z
// first as the earlier node, only if tx has at most 3 successors: the block has to END between tx's load and the
// at.x load, i.e. inside or right after the pos copy. Measured: `if (pFrame) { the at/up/right copy }` gives region 2
// as 11 nodes, both loads at 46080 and the original's order (with a `test edi, edi; je` left behind, 217 bytes); that
// copy under a `case 77:` of its own, reached by a goto, does too. Nothing found that ends the block and leaves no
// instruction: a known or constant
// test (a bool local, a mode local tested again, pMatrix), a dead body (an empty inline, a dead store), `do {} while
// (0)`, a one-turn loop, an unused label, a goto to a label after the case, an inline for either part, and the same
// arms under `if (pFrame) ... else ...` (round the at/up/right copy or the pos copy: `merge hoisted` joins them and
// the test goes) are all straightened before the scheduler runs (the log has `merge`, `pull` and `copy` ahead of
// `sched`; only `order final` after it), and a frame local's load never depends on stores through pMatrix, so Right
// can't gain successors (its address stored in a static pointer changes nothing).
// (asm13, 2026-11-16) A label after the pos copy kept by a late-folded `if (bDebug) goto CopyRest;` (after Up's
// Normalise, before the pos copy or before pos.z): 5 bytes, and the block log's `order regs` has no label there, so the
// blocks are joined again once the flag folds, before register allocation.
// (asm9, 2026-11-16) An empty `__asm { }` after the pos copy or after tx's copy changes nothing (5 bytes), and `__asm nop` there rewrites the function (197 bytes).
// (asm2, 2026-11-15) `__assume(pFrame != 0);` after the pos copy, to end the block with no instruction, rewrites the
// whole case (it differs from +44 on).
void sub_45d060()
{
    RwFrame *pFrame = RwCameraGetFrame(TheCamera.m_pRwCamera);
    RwMatrix *pMatrix = RwFrameGetMatrix(pFrame);
    switch (unk_97fb30)
    {
    case 1:
        TheCamera.m_cameraMatrix.tx = unk_97f678;
        TheCamera.m_cameraMatrix.ty = unk_97f674;
        TheCamera.m_cameraMatrix.tz = unk_97f670 + 15.0f;
        TheCamera.m_cameraMatrix.xy = 0.0f;
        TheCamera.m_cameraMatrix.yy = 0.0f;
        TheCamera.m_cameraMatrix.zy = -1.0f;
        TheCamera.m_cameraMatrix.xz = 0.0f;
        TheCamera.m_cameraMatrix.yz = 1.0f;
        TheCamera.m_cameraMatrix.zz = 0.0f;
        TheCamera.m_cameraMatrix.xx = 1.0f;
        TheCamera.m_cameraMatrix.yx = 0.0f;
        TheCamera.m_cameraMatrix.zx = 0.0f;
        pMatrix->pos.x = TheCamera.m_cameraMatrix.tx;
        pMatrix->pos.y = TheCamera.m_cameraMatrix.ty;
        pMatrix->pos.z = TheCamera.m_cameraMatrix.tz;
        pMatrix->at.x = TheCamera.m_cameraMatrix.xy;
        pMatrix->at.y = TheCamera.m_cameraMatrix.yy;
        pMatrix->at.z = TheCamera.m_cameraMatrix.zy;
        pMatrix->up.x = TheCamera.m_cameraMatrix.xz;
        pMatrix->up.y = TheCamera.m_cameraMatrix.yz;
        pMatrix->up.z = TheCamera.m_cameraMatrix.zz;
        pMatrix->right.x = TheCamera.m_cameraMatrix.xx;
        pMatrix->right.y = TheCamera.m_cameraMatrix.yx;
        pMatrix->right.z = TheCamera.m_cameraMatrix.zx;
        break;
    case 2:
    {
        TheCamera.m_cameraMatrix.tx = unk_97fb2c;
        TheCamera.m_cameraMatrix.ty = unk_97fb28;
        TheCamera.m_cameraMatrix.tz = unk_97fb24;
        CVector Forward;
        Forward = CVector(unk_97f678 - unk_97fb2c, unk_97f674 - unk_97fb28, unk_97f670 - unk_97fb24);
        Forward.Normalise();
        CVector Up;
        Up = CVector(0.0f, 0.0f, 1.0f);
        CVector Right;
        Right = CrossProduct(Up, Forward);
        Right.Normalise();
        Up = CrossProduct(Forward, Right);
        Up.Normalise();
        TheCamera.m_cameraMatrix.GetForward() = Forward;
        TheCamera.m_cameraMatrix.GetUp() = Up;
        TheCamera.m_cameraMatrix.GetRight() = Right;
        pMatrix->pos.x = TheCamera.m_cameraMatrix.tx;
        pMatrix->pos.y = TheCamera.m_cameraMatrix.ty;
        pMatrix->pos.z = TheCamera.m_cameraMatrix.tz;
        pMatrix->at.x = TheCamera.m_cameraMatrix.xy;
        pMatrix->at.y = TheCamera.m_cameraMatrix.yy;
        pMatrix->at.z = TheCamera.m_cameraMatrix.zy;
        pMatrix->up.x = TheCamera.m_cameraMatrix.xz;
        pMatrix->up.y = TheCamera.m_cameraMatrix.yz;
        pMatrix->up.z = TheCamera.m_cameraMatrix.zz;
        pMatrix->right.x = TheCamera.m_cameraMatrix.xx;
        pMatrix->right.y = TheCamera.m_cameraMatrix.yx;
        pMatrix->right.z = TheCamera.m_cameraMatrix.zx;
        break;
    }
    }
    TheCamera.m_vecGameCamPos = TheCamera.GetPosition();
    TheCamera.CalculateDerivedValues(false, true);
    RwMatrixUpdate(pMatrix);
    RwFrameUpdateObjects(pFrame);
    RwFrameOrthoNormalize(pFrame);
}

void CReplay::EmptyPedsAndVehiclePools_NoDestructors()
{
    CPedPool &PedPool = CPools::GetPedPool();
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();

    int32 i = VehiclePool.GetSize();
    while (i--)
    {
        CVehicle *pVehicle = VehiclePool.GetSlot(i);
        if (pVehicle)
            CWorld::Remove(pVehicle);
    }

    i = PedPool.GetSize();
    while (i--)
    {
        CPed *pPed = PedPool.GetSlot(i);
        if (pPed)
        {
            CWorld::Remove(pPed);
            if (pPed->m_pRealTimeShadow)
                g_realTimeShadowMan.ReturnRealTimeShadow(pPed->m_pRealTimeShadow);
        }
    }
}

void CReplay::MarkEverythingAsNew()
{
    CPedPool &PedPool = CPools::GetPedPool();
    int32 i = PedPool.GetSize();
    while (i--)
    {
        CPed *pPed = PedPool.GetSlot(i);
        if (pPed)
            pPed->m_nPedFlags.bHasAlreadyBeenRecorded = false;
    }

    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    i = VehiclePool.GetSize();
    while (i--)
    {
        CVehicle *pVehicle = VehiclePool.GetSlot(i);
        if (pVehicle)
            pVehicle->m_nVehicleFlags.bHasAlreadyBeenRecorded = false;
    }
}

// Equivalent: the only difference is the padding before the loop, three nops where cl has lea ecx, [ecx] (45d4bd). The
// function is moved in the cracked exe, so those are rewritten bytes (docs/decompiling.md, moved functions).
// Not dual (solo32, 2026-11-14): in Steam's 461a70 the inlined FindSizeOfPacket has 0x5c where 1.0 has 0x58, and its
// blocks in another order, so Steam's FindSizeOfPacket isn't 1.0's (docs/symptoms/2026-11-14-0645).
void CReplay::StreamAllNecessaryCarsAndPeds()
{
    for (int32 i = 0; i < 8; i++)
    {
        if (unk_97fb7c[i])
        {
            uint8 *pBuffer = Buffers[i];
            uint32 Offset = 0;
            while (pBuffer[Offset] != 0)
            {
                switch (pBuffer[Offset])
                {
                case 1:
                    CStreaming::RequestModel(((CPacketVehicleUpdate *)&pBuffer[Offset])->field_1a, 0);
                    break;
                case 2:
                    CStreaming::RequestModel(((CPacketVehicleUpdate *)&pBuffer[Offset])->field_1a, 0);
                    break;
                case 3:
                    CStreaming::RequestModel(((CPacketNewPed *)&pBuffer[Offset])->field_2, 0);
                    break;
                }
                Offset += FindSizeOfPacket(pBuffer[Offset]);
            }
        }
    }
    CStreaming::LoadAllRequestedModels(false);
}

// The packet reads come out with base and index the other way round unless Offset is declared first, and the two
// stores of Address are scheduled after the second GetSlot unless DealWithNewPedPacket is compiled above.
CPed *CReplay::CreatePlayerPed()
{
    CPed *pPlayerPed = NULL;
    for (int32 i = 0; i < 8; i++)
    {
        int32 Slot = (unk_97fb64.field_8 + i) % 8;
        if (unk_97fb7c[Slot])
        {
            uint32 Offset = 0;
            uint8 *pBuffer = Buffers[Slot];
            while (pBuffer[Offset] != 0)
            {
                switch (pBuffer[Offset])
                {
                case 3:
                    if (pPlayerPed == NULL)
                        pPlayerPed = DealWithNewPedPacket((CPacketNewPed *)&pBuffer[Offset], true,
                                                          (CPacketPlayerClothes *)&pBuffer[Offset + 8]);
                    break;
                case 4:
                    // the ped update packet's class isn't known: its byte at 1 is the ped's index in the recording
                    if (pPlayerPed)
                    {
                        int32 PedIndex = m_PedPoolConversion[pBuffer[Offset + 1]];
                        if (CPools::GetPedPool().GetSlot(PedIndex) == pPlayerPed)
                        {
                            CAddressInReplayBuffer Address;
                            Address.field_4 = pBuffer;
                            Address.field_0 = Offset;
                            ProcessPedUpdate(CPools::GetPedPool().GetSlot(PedIndex), 1.0f, &Address);
                            return pPlayerPed;
                        }
                    }
                    break;
                }
                Offset += FindSizeOfPacket(pBuffer[Offset]);
            }
        }
    }
    return NULL;
}

int32 CReplay::NumberFramesAvailableToPlay()
{
    int32 NumFrames = 0;
    for (int32 i = 0; i < 8; i++)
    {
        if (unk_97fb7c[i])
        {
            uint32 Offset = 0;
            while (Buffers[i][Offset] != 0)
            {
                if (Buffers[i][Offset] == 8)
                    NumFrames++;
                Offset += FindSizeOfPacket(Buffers[i][Offset]);
            }
        }
    }
    return NumFrames;
}

// Equivalent: copied component by component, the vector is read at [edx + ecx + 4c] for each word as in the
// original (a CVector copy takes its address with a lea first). What's left is base and index swapped in the type
// read and 2-byte padding, rewritten bytes in a function that's moved in the cracked exe.
// Not dual (solo32, 2026-11-14): Steam's 461eb0 inlines a FindSizeOfPacket that isn't 1.0's, as at
// StreamAllNecessaryCarsAndPeds.
void CReplay::FindFirstFocusCoordinate(CVector *pCoors)
{
    *pCoors = CVector(0.0f, 0.0f, 0.0f);
    for (int32 i = 0; i < 8; i++)
    {
        if (unk_97fb7c[i])
        {
            uint8 *pBuffer = Buffers[i];
            uint32 Offset = 0;
            while (pBuffer[Offset] != 0)
            {
                if (pBuffer[Offset] == 5)
                {
                    pCoors->x = *(float *)&pBuffer[Offset + 0x4c];
                    pCoors->y = *(float *)&pBuffer[Offset + 0x50];
                    pCoors->z = *(float *)&pBuffer[Offset + 0x54];
                    return;
                }
                Offset += FindSizeOfPacket(pBuffer[Offset]);
            }
        }
    }
}

// Matched (asm13, 2026-11-16) with asm11's second reading, `Dir *= 0.25f; CamPos += Dir;`, and Forward, Up and Right
// declared at the top of the block (FAKEMATCH #2748, with asm8's dead CamPos read). Dir's 9 references put its slot
// ahead of Forward's and Right's, and the first block's FindPlayerCoors temporary ($T88036 in that log) then fell into
// Right's slot, the newest it could share; Forward and Right are address-taken, so declared at the top they're live
// from the start of that block, turn the temporary down, and it joins Offset's and Dir's slot as in the original.
// (asm11, 2026-11-16) The last slot, worked through with frame-model.py: the frame is sorted (132 bytes), and the
// original's -104 slot (Offset, Dir, $T88055 and the product's z) has 17 references in the listing, so its key stays
// under MouseY's (6/4) only if the product has at most 2 in the log: it can't move ahead of Dir's `- CamPos`
// temporary ($T88059, 6) in the list, so in the original the busiest slot ($T88059's, made after Offset's) must have
// turned the product down, i.e. something there was live across it. Every member of that slot is a front-end
// temporary dead at that point in ours. The other reading, z stored into Dir itself (`Dir *= 0.25f; CamPos += Dir;`,
// Dir 9 references), gives the original's frame only with Forward 1 and Right 2 references more (a search of
// whatif over Up, Forward, Right and Offset: no other change does), which nothing in their statements gives.
// (asm8, 2026-11-16) 8 masked instructions to 2, 2 bytes: a dead flag block after `CVector CamPos = Offset;` that reads
// CamPos.y and then CamPos.z (z then y gives the same) numbers those two members ahead of the target's `$T` members, so
// `CamPos += CVector(...)`'s y and z sums load the target first as the original does (y or z alone: 5). It's a probe
// (no evidence backs it), kept so the next try starts from 2. Left: `Dir * 0.25f`'s z, stored to and read back from
// [esp+10h] ($T88060, the product's temporary, packed with Dir's `CVector(...) - CamPos` temporary $T88059 in the
// frame's busiest slot) where the original uses Dir's own z ([esp+2Ch]). frame-model.py `original` puts every other
// local in the original's slot. `Dir *= 0.25f; CamPos += Dir;` stores z into Dir but swaps Forward and Right (18
// masked; whatif: Dir 2 references fewer would give the original's frame); `Dir = Dir * 0.25f`, `0.25f * Dir`, a
// `CVector Step` local: 2; `CamPos = CamPos + ...`: 9; Dir built by `-=` (52), its constructor or an initialiser
// (115) or member by member (116).
// (pull, 2026-11-15) The 15.0 arm's place SOLVED: the clamp is two statements, `unk_97fad4 = CMaths::Min(unk_97fad4,
// 15.0f); unk_97fad4 = CMaths::Max(unk_97fad4, 3.0f);`, and the stretch from the Magnitude store to the GetPosition()
// ternary's arms is now the original's byte for byte (219 -> 209 differing lines, the rest being the CamPos/Dir items
// below). Why: Max's test reads the global, which Min's 15.0 path has just stored, so the optimiser threads that path
// past the test (`retarget known`) and Min's 15.0 store is dead under Max's. The 15.0 arm then ends in its own `jmp`
// to the join, with Max's test between it and the join, so the late layout pass (10761e35) pulls the test and the
// join up behind Min's other arm's `jmp`, and the 15.0 arm goes down behind the ternary's `jmp`
// (docs/symptoms/2026-11-15-0711-the-late-layout-pass-pulls-*). Every one-if form keeps the 15.0 arm right before
// the join. The notes below are from before this change; the clamp forms they list are superseded.
// (shape, 2026-11-15) The 15.0 arm in block terms (dump.py's `regs` dump with the logging compiler): ours is
// [the `< 15.0` test jp L85749][the `> 3.0` test je L85751][`fstp st(0); fld 3.0` jmp L85751][L85749: `fld 15.0`]
// [L85751: the join, `unk_97fad4 = f` with the next statement's GetPosition() ternary], which is reverse postorder
// (#2564: the jcc's target arm is walked first, so it lands right before the join and falls into it). The layout
// pass then pulls only the ternary's own block. The original's order is what `pull L85751 after` the 3.0 arm's jmp
// gives (the join up to the ternary's `jmp` moves up, the 15.0 arm goes down behind that jmp and jumps back), and
// the pass pulls a block only when nothing falls into it, so in the original the 15.0 arm didn't fall into the
// join at that point (457410's ammo arm is the same pull, blocked there by a register edge block). No missing loop,
// helper or inline: the function is PC-only, so no rows, columns or DWARF. Not it (592 bytes as now unless said):
// a static helper with returns or with a local (not inlined: 942), `float f = unk_97fad4` then the tests on f
// (929), `f = 15.0f` by an `if` ahead of `if (!(f > 3.0f))` (958), a ternary-like if/else then a second if on the
// global (606) or on f (928), a `bFar` flag tested in a second if (threaded back to this draft's code exactly).
// Next: what keeps a target arm from falling into its join at `order regs` (succ.py found 6 of 4463 jccs with the
// fall-through first), or the pull/move conditions in 10761e35.
// (solo63, 2026-11-14) PC-only (no definition in libGTASA), so line-diff and the DWARF have nothing on it. The 15.0
// arm: the block log (`order il` against `final`) shows ours keeps it between the then arm's `jmp` and the join, where
// the original's layout pulled the join up after the then arm and left the 15.0 arm after the next statement's
// GetPosition() `jmp`, which needs the join not fallen into at that point. Not it (count against 10): the clamp as
// `CMaths::Max(CMaths::Min(x, 15.0f), 3.0f)` into the global (16, immediates stored), MAX(MIN(...)) into the global
// or into f (both store immediates or keep the arm in line), two ifs `f = x < 15 ? x : 15; if (!(f > 3)) f = 3;`
// (13: the 15 path is threaded past the second test, but the global's store and reloads go), the arms the other way
// round (`if (!(x < 15.0f)) f = 15.0f; else {...}`), f starting at 15.0f with no else (12). The CamPos sum: the commute
// log ranks CamPos+4 $559 over $T+4 $555 (z $561/$557), which puts CamPos's member in the register; `CVector CamPos =
// Offset + CVector(...)` (93) and a named target CVector used for all four `CVector(unk_97f678, ...)` (130, the frame
// back to 0x90) are far worse.
// (t34, 2026-11-13) 592 bytes off now, and 17 instructions of a sequence diff where there were 193 (6 of the 17 are
// only unlinked relocations). CamPos starts as a copy of Offset and the target is added after (`CVector CamPos =
// Offset; CamPos += CVector(...)`): the original copies Offset's three stores into CamPos's slot and adds the
// target's x straight from the global, and that gives its 0x84 frame and every slot but one. The sine is multiplied
// by CosPitch before the distance: `(CMaths::Sin(h) * CosPitch) * dist`. Left: (1) the 15.0 arm's place (ch12's
// note below); (2) in `CamPos += target` the y and z sums take CamPos's member as the fld operand where the original
// takes the target's: a symbol-number tie in the commute log (CamPos+4 $559 against $T+4 $555, z $561/$557, while x's
// $486/$484 already go the original's way); CamPos(Offset), CamPos declared at the top or assigned, and pEntity's
// NULL moved changed nothing; (3) `Dir * 0.25f`'s z: the original stores it into Dir.z ([esp+2c]) and reads it back,
// where ours uses the temporaries' slot. `Dir *= 0.25f; CamPos += Dir;` stores it there, but Dir's two more
// references then pack Dir's slot before Right's, so the first block's FindPlayerCoors temporary moves to Right's slot
// and Forward and Right swap (33 instructions). `frame-model.py whatif` gives the original's whole frame with Dir at
// 2 references fewer (or 1 fewer and Right 1 more); Offset reused for the direction, `Dir = Dir * 0.25f`,
// `0.25f * Dir` and `CamPos = CamPos + Dir * 0.25f` don't. The function has no arguments, so T3's dead argument slots
// don't come into it.
// Draft, 759 bytes off: the frame is 12 bytes bigger than the original's (0x90 against 0x84) and its slots are laid
// out differently (the original has the two mouse amounts at 0x28 and 0x18, the CColPoint at the top, three vectors
// under it and a temporary at the bottom), and the camera offset's three products go through temporaries in another
// order (the original multiplies the sine by CosPitch, then by the distance, and builds the line's start point between
// them). Declaring the locals up front in either order didn't get there. Not moved in the cracked exe. Left outside
// NONMATCHING so that cl emits CPad's three mouse inlines (45af70 to 45af90), which match.
// (u45, 2026-11-13) The fourth pass's U2 (two loads swapped at a region start) isn't what's left: besides ch12's 15.0
// arm (also as `!(x < 15.0f)` first, nested if/else, an else-if chain or a ternary into f: no better), `CamPos +=
// CVector(...)` adds y and z as `fxch; fadd [CamPos.y]` (the globals loaded first) where cl loads CamPos.y and adds
// st(2), then pops twice. 1 to 7 `int zzN = 0;` ahead of it and the components added one at a time don't move it.
// (ch12, 2026-11-13) The first clamp is a select kept on the x87 stack and stored once (`fld x`, then `fld x; fcomp
// 3.0`, `fstp st(0); fld 3.0`, and `fld 15.0` for the other arm): a float local set in each arm and assigned after
// gives those instructions, where every ternary on the global (and CMaths::Max, Min and Clamp) stores immediates in
// each arm. Its 15.0 arm is still laid out in line here and after the next block's jump in the original; the arms the
// other way round, an else-if chain and a ternary into the local didn't move it. The second clamp's lower test is
// `!(x > 3.0f)` (the original's `je`), not `x <= 3.0f`. Offset assigned from a CVector or member by member, and Cos
// written out at each use, changed nothing that's left.
// (asm2, 2026-11-15) `CVector CamPos = CVector(unk_97f678, unk_97f674, unk_97f670) + Offset;` (the target first) is
// 91 masked instructions against 8.
void CReplay::ProcessLookAroundCam()
{
    if (bAllowLookAroundCam)
    {
        // FAKEMATCH (#2748): declared here for the frame, as address-taken locals are live from their block's start
        CVector Forward;
        CVector Up;
        CVector Right;
        float MouseX = CPad::GetPad(0)->GetAmountMouseMoved().x * 0.005f;
        float MouseY = CPad::GetPad(0)->GetAmountMouseMoved().y * 0.005f;
        if (ABS(MouseX) > 0.01f || ABS(MouseY) > 0.01f)
        {
            if (unk_97fad0 == 0)
            {
                unk_97fad4 = (FindPlayerCoors(-1) - TheCamera.GetPosition()).Magnitude();
                unk_97fad4 = CMaths::Min(unk_97fad4, 15.0f);
                unk_97fad4 = CMaths::Max(unk_97fad4, 3.0f);
                unk_97fadc = CMaths::ATan2(TheCamera.GetPosition().x - FindPlayerCoors(-1).x,
                                           TheCamera.GetPosition().y - FindPlayerCoors(-1).y);
            }
            unk_97fad0 = 60;
        }
        if (unk_97f66d)
            unk_97fad0 = 0;
        else if (unk_97fad0)
        {
            unk_97fadc += MouseX;
            unk_97fad0--;
            if (CPad::GetPad(0)->GetLeftMouseButtonOn() && CPad::GetPad(0)->GetRightMouseButtonOn())
            {
                unk_97fad4 += MouseY * 2.0f;
                if (!(unk_97fad4 < 15.0f))
                    unk_97fad4 = 15.0f;
                else if (!(unk_97fad4 > 3.0f))
                    unk_97fad4 = 3.0f;
            }
            else
            {
                unk_97fad8 += MouseY;
                if (0.1f > unk_97fad8)
                    unk_97fad8 = 0.1f;
                else if (1.5f < unk_97fad8)
                    unk_97fad8 = 1.5f;
            }

            float CosPitch = CMaths::Cos(unk_97fad8);
            RwFrame *pFrame = RwCameraGetFrame(TheCamera.m_pRwCamera);
            RwMatrix *pMatrix = RwFrameGetMatrix(pFrame);
            CEntity *pEntity = NULL;
            CVector Offset((CMaths::Sin(unk_97fadc) * CosPitch) * unk_97fad4, (CMaths::Cos(unk_97fadc) * CosPitch) * unk_97fad4,
                           CMaths::Sin(unk_97fad8) * unk_97fad4);
            CVector CamPos = Offset;
            // FAKEMATCH (#2748): asm8's dead read, which orders the target's sums below; not backed
            bool bDebug = false;
            if (bDebug)
            {
                MouseX = CamPos.y;
                MouseX = CamPos.z;
            }
            CamPos += CVector(unk_97f678, unk_97f674, unk_97f670);
            CColPoint ColPoint;
            if (CWorld::ProcessLineOfSight(CVector(unk_97f678, unk_97f674, unk_97f670), CamPos, ColPoint, pEntity, true,
                                           false, false, false, false, true, true, false))
            {
                CamPos = ColPoint.GetPosition();
                CVector Dir;
                Dir = CVector(unk_97f678, unk_97f674, unk_97f670) - CamPos;
                Dir.Normalise();
                Dir *= 0.25f; // FAKEMATCH (#2748): the product's z in Dir.z, with the declarations above
                CamPos += Dir;
            }
            Forward = CVector(unk_97f678, unk_97f674, unk_97f670) - CamPos;
            Forward.Normalise();
            Up = CVector(0.0f, 0.0f, 1.0f);
            Right = CrossProduct(Up, Forward);
            Right.Normalise();
            Up = CrossProduct(Forward, Right);
            Up.Normalise();
            TheCamera.m_cameraMatrix.GetForward() = Forward;
            TheCamera.m_cameraMatrix.GetUp() = Up;
            TheCamera.m_cameraMatrix.GetRight() = Right;
            TheCamera.m_cameraMatrix.GetTranslate() = CamPos;
            pMatrix->pos.x = TheCamera.m_cameraMatrix.tx;
            pMatrix->pos.y = TheCamera.m_cameraMatrix.ty;
            pMatrix->pos.z = TheCamera.m_cameraMatrix.tz;
            pMatrix->at.x = TheCamera.m_cameraMatrix.xy;
            pMatrix->at.y = TheCamera.m_cameraMatrix.yy;
            pMatrix->at.z = TheCamera.m_cameraMatrix.zy;
            pMatrix->up.x = TheCamera.m_cameraMatrix.xz;
            pMatrix->up.y = TheCamera.m_cameraMatrix.yz;
            pMatrix->up.z = TheCamera.m_cameraMatrix.zz;
            pMatrix->right.x = TheCamera.m_cameraMatrix.xx;
            pMatrix->right.y = TheCamera.m_cameraMatrix.yx;
            pMatrix->right.z = TheCamera.m_cameraMatrix.zx;
            TheCamera.CalculateDerivedValues(false, true);
            RwMatrixUpdate(pMatrix);
            RwFrameUpdateObjects(pFrame);
            RwFrameOrthoNormalize(pFrame);
        }
    }
    RwCameraSetNearClipPlane(Scene.camera, 0.5f);
    if (unk_97fad0)
    {
        if (FindPlayerPed(-1))
            FindPlayerPed(-1)->m_nFlags.bIsVisible = true;
        if (FindPlayerVehicle(-1, false))
            FindPlayerVehicle(-1, false)->m_nFlags.bIsVisible = true;
    }
}

// Equivalent: the only difference is base and index swapped in the index read ([ecx + edx + 1], 45de08), in a function
// that's moved in the cracked exe, so rewritten bytes.
// Not dual (solo32, 2026-11-14): Steam's 462670 inlines a FindSizeOfPacket that isn't 1.0's, as at
// StreamAllNecessaryCarsAndPeds.
bool CReplay::IsThisPedUsedInRecording(int32 Index)
{
    for (int32 i = 0; i < 8; i++)
    {
        if (unk_97fb7c[i])
        {
            uint8 *pBuffer = Buffers[i];
            uint32 Offset = 0;
            while (pBuffer[Offset] != 0)
            {
                if (pBuffer[Offset] == 3 && ((CPacketNewPed *)&pBuffer[Offset])->field_1 == Index)
                    return true;
                Offset += FindSizeOfPacket(pBuffer[Offset]);
            }
        }
    }
    return false;
}

// Matched (ch20, 2026-11-13) from a 29-byte draft that had the same code with the registers permuted (the allocator's
// log: pPacket 100, ahead of the buffer's 86 and Offset's 72, where the original has the buffer in ecx, Offset in edx
// and pPacket in esi, and Index ahead of the switch's value). Each vehicle packet type has its own case with its own
// test, as FindSizeOfPacket has a return for each type: registers are allocated before cross-jumping, so the six
// copies count six times for the buffer, Offset and Index and not at all for pPacket, and cross-jumping then leaves
// the one copy the listing shows (docs/symptoms/2026-11-13-1204-a-register-priority-*). The bytes decide the count:
// one body under six labels leaves the registers permuted (29 bytes), as do 1+5 and 2+4 (23), and three, four or
// five bodies, grouped any way tried, are 155 bytes off. The cases' order changes nothing. Case 4 reads through pPacket;
// through pBuffer[Offset] it's 90 bytes off.
bool CReplay::IsThisVehicleUsedInRecording(int32 Index)
{
    for (int32 i = 0; i < 8; i++)
    {
        if (unk_97fb7c[i])
        {
            uint8 *pBuffer = Buffers[i];
            uint32 Offset = 0;
            while (pBuffer[Offset] != 0)
            {
                uint8 *pPacket = &pBuffer[Offset];
                switch (pBuffer[Offset])
                {
                case 1:
                    if (((CPacketVehicleUpdate *)&pBuffer[Offset])->field_1 == Index)
                        return true;
                    break;
                case 2:
                    if (((CPacketVehicleUpdate *)&pBuffer[Offset])->field_1 == Index)
                        return true;
                    break;
                case 15:
                    if (((CPacketVehicleUpdate *)&pBuffer[Offset])->field_1 == Index)
                        return true;
                    break;
                case 16:
                    if (((CPacketVehicleUpdate *)&pBuffer[Offset])->field_1 == Index)
                        return true;
                    break;
                case 17:
                    if (((CPacketVehicleUpdate *)&pBuffer[Offset])->field_1 == Index)
                        return true;
                    break;
                case 18:
                    if (((CPacketVehicleUpdate *)&pBuffer[Offset])->field_1 == Index)
                        return true;
                    break;
                case 4:
                    if (pPacket[3] && pPacket[3] - 1 == Index)
                        return true;
                    break;
                }
                Offset += FindSizeOfPacket(pBuffer[Offset]);
            }
        }
    }
    return false;
}

void CReplay::RestorePlayerInfoVariables()
{
    CWorld::Players[0] = PlayerInfo;
    PlayerInfo.PlayerPedData.m_pWanted = NULL;
    PlayerInfo.PlayerPedData.m_pClothes = NULL;
    PlayerInfo.PlayerPedData.m_ArrestingOfficer = NULL;
    PlayerInfo.m_pSkinTexture = NULL;
}

void CReplay::Init()
{
    Record.field_0 = 0;
    unk_97fb64.field_0 = 0;
    unk_97fb64.field_4 = NULL;
    unk_97fb64.field_8 = 0;
    Mode = 0;
    unk_97fb0c = 0;
    unk_97fb08 = 0;
    unk_97fb04 = 0;
    unk_97fb00 = 0;
    pStoredCam = NULL;
    unk_97faf4 = 0;
    for (int32 i = 0; i < 8; i++)
        unk_97fb7c[i] = 0;
    Record.field_8 = 0;
    Record.field_4 = Buffers[0];
    unk_97fb7c[0] = 2;
    Buffers[0][0] = 0;
    bPlayingBackFromFile = false;
    unk_97facc = false;
    unk_97fad0 = 0;
    bReplayEnabled = true;
    MarkEverythingAsNew();
}

void CReplay::GoToNextBlock()
{
    Record.field_4[Record.field_0] = 0;
    unk_97fb7c[Record.field_8] = 1;
    Record.field_8 = (Record.field_8 + 1) % 8;
    unk_97fb7c[Record.field_8] = 2;
    Record.field_4 = Buffers[Record.field_8];
    Record.field_0 = 0;
    Record.field_4[0] = 0;
    MarkEverythingAsNew();
}

// The first switch only matches with each case written out, in this order. The original calls sub_45bf90 and sub_45c070
// (the BMX and bike packets) in the second vehicle loop (45e5fe, 45e620), and inlines the other packets.
// FAKEMATCH (#1062): the packets that have no class are written by offset: 5 (0x58 bytes) the camera's matrix at 4 and
// the player's position at 0x4c, 6 (4) the clock, 7 (8) the weather, 9 (8) the time, 10 (0x1c) a bullet trace, 12
// (0x10) the camera shake, the video and lift cameras and the area, and 8 (4) the end of the frame
void CReplay::RecordThisFrame()
{
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    CPedPool &PedPool = CPools::GetPedPool();
    uint32 MemoryNeeded = 0x74;
    int32 i;
    // FAKEMATCH (#1803): not in Android's source; any two of the three size loops as whiles (a for is the natural form)
    // keep sub_45bf90 and sub_45c070 out of line in the second vehicle loop, as the original has them (weighted 93 against
    // inlT 74; 52 with fors)
    i = 0;
    while (i < VehiclePool.GetSize())
    {
        CVehicle *pVehicle = VehiclePool.GetSlot(i);
        if (pVehicle && pVehicle->m_pRwObject)
        {
            switch (pVehicle->m_vehicleType)
            {
            case VEHICLE_TYPE_CAR:
                MemoryNeeded += 0x34;
                break;
            case VEHICLE_TYPE_MONSTERTRUCK:
                MemoryNeeded += 0x34;
                break;
            case VEHICLE_TYPE_QUADBIKE:
                MemoryNeeded += 0x34;
                break;
            case VEHICLE_TYPE_BOAT:
                MemoryNeeded += 0x34;
                break;
            case VEHICLE_TYPE_TRAILER:
                MemoryNeeded += 0x34;
                break;
            case VEHICLE_TYPE_PLANE:
                MemoryNeeded += 0x3c;
                break;
            case VEHICLE_TYPE_HELI:
                MemoryNeeded += 0x38;
                break;
            case VEHICLE_TYPE_BIKE:
                MemoryNeeded += 0x38;
                break;
            case VEHICLE_TYPE_BMX:
                MemoryNeeded += 0x38;
                break;
            case VEHICLE_TYPE_TRAIN:
                MemoryNeeded += 0x4c;
                break;
            }
        }
        i++;
    }
    i = 0;
    while (i < PedPool.GetSize())
    {
        CPed *pPed = PedPool.GetSlot(i);
        if (pPed && pPed->m_pRwObject)
        {
            if (!pPed->m_nPedFlags.bHasAlreadyBeenRecorded)
            {
                MemoryNeeded += 8;
                if (pPed->IsPlayer())
                    MemoryNeeded += 0x78;
            }
            MemoryNeeded += 0x34;
        }
        i++;
    }
    for (i = 0; i < 16; i++)
    {
        if (CBulletTraces::aTraces[i].bIsUsed)
            MemoryNeeded += 0x1c;
    }
    if (Record.field_0 + MemoryNeeded + 0x14 > 100000 - 16)
        GoToNextBlock();

    uint8 *pPacket = &Record.field_4[Record.field_0];
    pPacket[0] = 5;
    ((CMatrix *)&pPacket[4])->CopyOnlyMatrix(TheCamera.m_cameraMatrix);
    *(float *)&pPacket[0x4c] = FindPlayerCoors(-1).x;
    *(float *)&pPacket[0x50] = FindPlayerCoors(-1).y;
    *(float *)&pPacket[0x54] = FindPlayerCoors(-1).z;
    pPacket[1] = CWorld::Players[CWorld::PlayerInFocus].pRemoteVehicle != NULL;
    Record.field_0 += 0x58;

    pPacket = &Record.field_4[Record.field_0];
    pPacket[0] = 6;
    pPacket[1] = CClock::ms_nGameClockHours;
    pPacket[2] = CClock::ms_nGameClockMinutes;
    Record.field_0 += 4;

    pPacket = &Record.field_4[Record.field_0];
    pPacket[0] = 7;
    pPacket[1] = CWeather::OldWeatherType;
    pPacket[2] = CWeather::NewWeatherType;
    *(float *)&pPacket[4] = CWeather::InterpolationValue;
    Record.field_0 += 8;

    pPacket = &Record.field_4[Record.field_0];
    pPacket[0] = 9;
    *(uint32 *)&pPacket[4] = CTimer::m_snTimeInMilliseconds;
    Record.field_0 += 8;

    for (i = 0; i < VehiclePool.GetSize(); i++)
    {
        CVehicle *pVehicle = VehiclePool.GetSlot(i);
        if (pVehicle && pVehicle->m_pRwObject)
        {
            switch (pVehicle->m_vehicleType)
            {
            case VEHICLE_TYPE_CAR:
            case VEHICLE_TYPE_MONSTERTRUCK:
            case VEHICLE_TYPE_QUADBIKE:
            case VEHICLE_TYPE_BOAT:
            case VEHICLE_TYPE_TRAILER:
                ((CPacketVehicleUpdate *)&Record.field_4[Record.field_0])->sub_45BF70(pVehicle, i);
                Record.field_0 += 0x34;
                break;
            case VEHICLE_TYPE_BMX:
                ((CPacketVehicleUpdate *)&Record.field_4[Record.field_0])->sub_45bf90(pVehicle, i);
                Record.field_0 += 0x38;
                break;
            case VEHICLE_TYPE_BIKE:
                ((CPacketVehicleUpdate *)&Record.field_4[Record.field_0])->sub_45c070(pVehicle, i);
                Record.field_0 += 0x38;
                break;
            case VEHICLE_TYPE_PLANE:
                ((CPacketVehicleUpdate *)&Record.field_4[Record.field_0])->sub_45C150(pVehicle, i);
                Record.field_0 += 0x3c;
                break;
            case VEHICLE_TYPE_HELI:
                ((CPacketVehicleUpdate *)&Record.field_4[Record.field_0])->sub_45C1B0(pVehicle, i);
                Record.field_0 += 0x38;
                break;
            case VEHICLE_TYPE_TRAIN:
                ((CPacketVehicleUpdate *)&Record.field_4[Record.field_0])->sub_45cd10(pVehicle, i);
                Record.field_0 += 0x4c;
                break;
            }
        }
    }
    for (i = 0; i < PedPool.GetSize(); i++)
    {
        CPed *pPed = PedPool.GetSlot(i);
        if (pPed && pPed->m_pRwObject)
        {
            if (!pPed->m_nPedFlags.bHasAlreadyBeenRecorded)
            {
                CPacketNewPed *pNewPed = (CPacketNewPed *)&Record.field_4[Record.field_0];
                pNewPed->field_0 = 3;
                pNewPed->field_1 = i;
                pNewPed->field_2 = pPed->m_nModelIndex;
                if (pNewPed->field_2 >= 290 && pNewPed->field_2 <= 300)
                    pNewPed->field_2 = 7;
                pNewPed->field_4 = pPed->m_nPedType;
                Record.field_0 += 8;
                if (pPed->IsPlayer())
                {
                    sub_45c750(pPed->GetPlayerData()->m_pClothes,
                               (CPacketPlayerClothes *)&Record.field_4[Record.field_0]);
                    Record.field_0 += 0x78;
                }
                pPed->m_nPedFlags.bHasAlreadyBeenRecorded = true;
            }
            sub_45c940(pPed, i);
        }
    }
    for (i = 0; i < 16; i++)
    {
        if (CBulletTraces::aTraces[i].bIsUsed)
        {
            pPacket = &Record.field_4[Record.field_0];
            pPacket[0] = 10;
            pPacket[3] = i;
            *(float *)&pPacket[4] = CBulletTraces::aTraces[i].Start.x;
            *(float *)&pPacket[8] = CBulletTraces::aTraces[i].Start.y;
            *(float *)&pPacket[0xc] = CBulletTraces::aTraces[i].Start.z;
            *(float *)&pPacket[0x10] = CBulletTraces::aTraces[i].End.x;
            *(float *)&pPacket[0x14] = CBulletTraces::aTraces[i].End.y;
            *(float *)&pPacket[0x18] = CBulletTraces::aTraces[i].End.z;
            Record.field_0 += 0x1c;
        }
    }

    pPacket = &Record.field_4[Record.field_0];
    pPacket[0] = 12;
    *(uint32 *)&pPacket[4] = TheCamera.m_uiCamShakeStart;
    *(float *)&pPacket[8] = TheCamera.m_fCamShakeForce;
    pPacket[0xd] = (pPacket[0xd] & ~1) | (CSpecialFX::bVideoCam & 1);
    pPacket[0xd] = (pPacket[0xd] & ~2) | ((CSpecialFX::bLiftCam << 1) & 2);
    pPacket[0xc] = CGame::currArea;
    Record.field_0 += 0x10;

    Record.field_4[Record.field_0] = 8;
    Record.field_0 += 4;
    Record.field_4[Record.field_0] = 0;
}

// Equivalent: the only difference is base and index swapped in the two packet addresses (45ebd9, 45ebe3), which the
// cracked exe has elsewhere: rewritten bytes.
void CReplay::RecordVehicleDeleted(CVehicle *pVehicle)
{
    if (Mode == 0)
    {
        if (Record.field_0 + 4 > 100000 - 16)
            GoToNextBlock();
        // the packet's class isn't known: type 13 is 4 bytes, with the vehicle's index in the pool at 2
        uint8 *pPacket = &Record.field_4[Record.field_0];
        pPacket[0] = 13;
        *(Int16 *)&pPacket[2] = CPools::GetVehiclePool().GetJustIndex(pVehicle);
        Record.field_0 += 4;
        Record.field_4[Record.field_0] = 0;
    }
}

// Equivalent: as RecordVehicleDeleted, base and index swapped at 45ec49 and 45ec53, rewritten bytes. Compiled so that cl emits the ped pool's GetJustIndex (45c920), which nothing else here uses.
void CReplay::RecordPedDeleted(CPed *pPed)
{
    if (Mode == 0)
    {
        if (Record.field_0 + 4 > 100000 - 16)
            GoToNextBlock();
        // the packet's class isn't known: type 14 is 4 bytes, with the ped's index in the pool at 2
        uint8 *pPacket = &Record.field_4[Record.field_0];
        pPacket[0] = 14;
        *(Int16 *)&pPacket[2] = CPools::GetPedPool().GetJustIndex(pPed);
        Record.field_0 += 4;
        Record.field_4[Record.field_0] = 0;
    }
}

void CReplay::EmptyReplayBuffer()
{
    if (Mode != 1)
    {
        Record.field_0 = 0;
        for (int32 i = 0; i < 8; i++)
            unk_97fb7c[i] = 0;
        Record.field_8 = 0;
        Record.field_4 = Buffers[0];
        unk_97fb7c[0] = 2;
        Buffers[0][0] = 0;
        MarkEverythingAsNew();
    }
}

void CReplay::RestoreStuffFromMem()
{
    int32 i;
    for (i = 0; i < CPools::GetPedPool().GetSize(); i++)
    {
        CPed *pPed = CPools::GetPedPool().GetSlot(i);
        if (pPed)
        {
            if (pPed->m_nPedFlags.bUnknown117)
            {
                if (pPed->GetPlayerData())
                    pPed->GetPlayerData()->DeAllocateData();
                CWorld::Remove(pPed);
                delete pPed;
            }
            else
                CWorld::Add(pPed);
        }
    }
    for (i = 0; i < CPools::GetVehiclePool().GetSize(); i++)
    {
        CVehicle *pVehicle = CPools::GetVehiclePool().GetSlot(i);
        if (pVehicle)
        {
            if (pVehicle->m_nVehicleFlags.bUnknown59)
            {
                CWorld::Remove(pVehicle);
                delete pVehicle;
            }
            else
                CWorld::Add(pVehicle);
        }
    }

    memcpy(&TheCamera, pStoredCam, sizeof(CCamera));
    delete pStoredCam;
    pStoredCam = NULL;
    RestorePlayerInfoVariables();

    CTimer::m_snTimeInMilliseconds = unk_97fb60;
    CTimer::m_snTimeInMillisecondsNonClipped = unk_97fb5c;
    CTimer::m_snPreviousTimeInMilliseconds = unk_97fb58;
    CTimer::m_snPPreviousTimeInMilliseconds = unk_97fb54;
    CTimer::m_snPPPreviousTimeInMilliseconds = unk_97fb50;
    CTimer::m_snPPPPreviousTimeInMilliseconds = unk_97fb4c;
    CTimer::m_snTimeInMillisecondsPauseMode = unk_97fb48;
    CTimer::m_FrameCounter = unk_97fb44;
    CTimer::ms_fTimeScale = unk_97fb3c;
    CTimer::ms_fTimeStep = unk_97fb38;
    CTimer::ms_fTimeStepNonClipped = unk_97fb34;
    CClock::SetGameClock(unk_97faef, ++unk_97faee, 0);
    CWeather::OldWeatherType = unk_97faec;
    CWeather::NewWeatherType = unk_97fae8;
    CWeather::InterpolationValue = unk_97fae4;
    CGame::currArea = unk_97fab8;
    CPopulation::ms_nNumCivMale = unk_97fab4;
    CPopulation::ms_nNumCivFemale = unk_97fab0;
    CPopulation::ms_nNumCop = unk_97faac;
    CPopulation::ms_nNumEmergency = unk_97faa8;
    CPopulation::ms_nTotalCarPassengerPeds = unk_97fa78;
    CPopulation::ms_nTotalCivPeds = unk_97fa74;
    CPopulation::ms_nTotalGangPeds = unk_97fa70;
    CPopulation::ms_nTotalPeds = unk_97fa6c;
    CPopulation::ms_nTotalMissionPeds = unk_97fa68;
}

// Equivalent: the only difference is base and index swapped in the flag read (45ef43), rewritten bytes in a function
// that's moved in the cracked exe.
void CReplay::InitialisePedPoolConversionTable()
{
    int32 i;
    for (i = 0; i < 140; i++)
        m_PedPoolConversion[i] = -1;

    CPedPool &PedPool = CPools::GetPedPool();
    int32 Recorded = 0;
    for (i = 0; i < 140; i++)
    {
        CPed *pPed = PedPool.GetSlot(i);
        if (pPed == NULL)
        {
            while (!IsThisPedUsedInRecording(Recorded))
            {
                if (++Recorded >= 140)
                    return;
            }
            m_PedPoolConversion[Recorded++] = i;
            if (Recorded >= 140)
                return;
        }
    }
}

void CReplay::InitialiseVehiclePoolConversionTable()
{
    int32 i;
    for (i = 0; i < 110; i++)
        m_VehiclePoolConversion[i] = -1;

    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    int32 Recorded = 0;
    for (i = 0; i < 110; i++)
    {
        CVehicle *pVehicle = VehiclePool.GetSlot(i);
        if (pVehicle == NULL)
        {
            while (!IsThisVehicleUsedInRecording(Recorded))
            {
                if (++Recorded == 110)
                    return;
            }
            m_VehiclePoolConversion[Recorded++] = i;
        }
    }
}

void CReplay::StorePlayerInfoVariables()
{
    PlayerInfo = CWorld::Players[0];
    CWorld::Players[0].PlayerPedData.m_pWanted = NULL;
    CWorld::Players[0].PlayerPedData.m_pClothes = NULL;
    CWorld::Players[0].PlayerPedData.m_ArrestingOfficer = NULL;
    CWorld::Players[0].m_pSkinTexture = NULL;
    CWorld::Players[0].PlayerPedData.m_MeleeWeaponAnimReferenced = ANIM_STD_PED;
    CWorld::Players[0].PlayerPedData.m_MeleeWeaponAnimReferencedExtra = ANIM_STD_PED;
}

void CReplay::StoreStuffInMem()
{
    pStoredCam = new uint8[sizeof(CCamera)];
    memcpy(pStoredCam, &TheCamera, sizeof(CCamera));
    StorePlayerInfoVariables();

    unk_97fb60 = CTimer::m_snTimeInMilliseconds;
    unk_97fb5c = CTimer::m_snTimeInMillisecondsNonClipped;
    unk_97fb58 = CTimer::m_snPreviousTimeInMilliseconds;
    unk_97fb54 = CTimer::m_snPPreviousTimeInMilliseconds;
    unk_97fb50 = CTimer::m_snPPPreviousTimeInMilliseconds;
    unk_97fb4c = CTimer::m_snPPPPreviousTimeInMilliseconds;
    unk_97fb48 = CTimer::m_snTimeInMillisecondsPauseMode;
    unk_97fb44 = CTimer::m_FrameCounter;
    unk_97fb3c = CTimer::ms_fTimeScale;
    unk_97fb38 = CTimer::ms_fTimeStep;
    unk_97fb34 = CTimer::ms_fTimeStepNonClipped;
    unk_97faef = CClock::ms_nGameClockHours;
    unk_97faee = CClock::ms_nGameClockMinutes;
    unk_97faec = CWeather::OldWeatherType;
    unk_97fae8 = CWeather::NewWeatherType;
    unk_97fae4 = CWeather::InterpolationValue;
    unk_97fab4 = CPopulation::ms_nNumCivMale;
    unk_97fab0 = CPopulation::ms_nNumCivFemale;
    unk_97faac = CPopulation::ms_nNumCop;
    unk_97faa8 = CPopulation::ms_nNumEmergency;
    unk_97fa7c = CPopulation::ms_nNumDealers;
    for (int32 i = 0; i < 10; i++)
        unk_97fa80[i] = CPopulation::ms_nNumGang[i];
    unk_97fa78 = CPopulation::ms_nTotalCarPassengerPeds;
    unk_97fa74 = CPopulation::ms_nTotalCivPeds;
    unk_97fa70 = CPopulation::ms_nTotalGangPeds;
    unk_97fa6c = CPopulation::ms_nTotalPeds;
    unk_97fa68 = CPopulation::ms_nTotalMissionPeds;
}

void CReplay::InitialisePoolConversionTables()
{
    InitialisePedPoolConversionTable();
    InitialiseVehiclePoolConversionTable();
}

void CReplay::FinishPlayback()
{
    if (Mode == 1)
    {
        RestoreStuffFromMem();
        Mode = 0;
        if (unk_97facc)
        {
            CVector Coors(unk_97fac8, unk_97fac4, unk_97fac0);
            CGame::currLevel = CTheZones::GetLevelFromPosition(&Coors);
            CCollision::SortOutCollisionAfterLoad();
            CStreaming::LoadScene(Coors);
        }
        unk_97facc = false;
        if (bPlayingBackFromFile)
        {
            Init();
            MarkEverythingAsNew();
        }
        TheCamera.SetFadeColour(0, 0, 0);
        TheCamera.Fade(0.0f, 0);
        TheCamera.ProcessFade();
        TheCamera.Fade(1.0f, 1);
        gFireManager.sub_539d50();
        AudioEngine.SetEffectsMasterVolume(FrontEndMenuManager.m_PrefsSfxVolume);
        AudioEngine.SetMusicMasterVolume(FrontEndMenuManager.m_PrefsMusicVolume);
        if (FindPlayerVehicle(-1, false))
        {
            FindPlayerVehicle(-1, false)->m_VehicleAudioEntity.TurnOnRadioForVehicle();
            AudioEngine.RetuneRadio(unk_97fabc);
        }
    }
}

bool CReplay::FastForwardToTime(uint32 Time)
{
    uint32 TimeAdvanced = 0;
    while (TimeAdvanced < Time)
    {
        if (PlayBackThisFrameInterpolation(&unk_97fb64, 1.0f, &TimeAdvanced))
            return false;
    }
    return true;
}

void CReplay::PlayBackThisFrame()
{
    if (PlayBackThisFrameInterpolation(&unk_97fb64, 1.0f, NULL))
    {
        AudioEngine.SetEffectsMasterVolume(FrontEndMenuManager.m_PrefsSfxVolume);
        AudioEngine.SetMusicMasterVolume(FrontEndMenuManager.m_PrefsMusicVolume);
    }
    else
    {
        ProcessLookAroundCam();
        AudioEngine.SetEffectsMasterVolume(0);
        AudioEngine.SetMusicMasterVolume(0);
    }
}

// Equivalent: the only differences are three compares encoded with opcode 38 (cmp al, bl at 4600fb, cmp cl, dl at 4601b1
// and 4601cd) where cl uses 3a, and a 6-byte jne at 460259 where cl's short one fits. The function is moved in the
// cracked exe, so these are rewritten bytes.
// Not dual (solo32, 2026-11-14): Steam's 464970 calls 75a5f0 straight after sub_721d30's counterpart (74e180), a call
// 1.0 doesn't have; the rest is VC10's instruction for instruction (docs/symptoms/2026-11-12-1223).
void CReplay::TriggerPlayback(uint8 CamMode, float CamX, float CamY, float CamZ, bool bDontLoadScene)
{
    if (Mode != 0)
        return;

    sub_721d30();
    unk_97fb30 = CamMode;
    Mode = 1;
    unk_97fb2c = CamX;
    unk_97fb28 = CamY;
    unk_97fb24 = CamZ;
    bPlayingBackFromFile = false;
    bAllowLookAroundCam = true;
    unk_97fad0 = 0;
    if (FindPlayerVehicle(-1, false))
    {
        unk_97fabc = AERadioTrackManager.GetCurrentRadioStationID();
        AudioEngine.StopRadio(NULL, false);
    }
    else
        unk_97fabc = 0;
    unk_97fab8 = CGame::currArea;

    int32 i;
    for (i = 0; i < 8; i++)
    {
        if (unk_97fb7c[i] == 2)
            break;
    }
    int32 Current = (i + 1) % 8;
    while (unk_97fb7c[Current] != 2 && unk_97fb7c[Current] != 1)
        Current = (Current + 1) % 8;
    unk_97fb64.field_8 = Current;
    unk_97fb64.field_4 = Buffers[unk_97fb64.field_8];
    unk_97fb64.field_0 = 0;

    CObject::DeleteAllTempObjectsInArea(CVector(0.0f, 0.0f, 0.0f), 999999.9f);
    StoreStuffInMem();
    InitialisePedPoolConversionTable();
    InitialiseVehiclePoolConversionTable();
    EmptyPedsAndVehiclePools_NoDestructors();
    CSkidmarks::Clear();
    StreamAllNecessaryCarsAndPeds();
    CWorld::Players[0].pPed = (CPlayerPed *)CreatePlayerPed();

    if (!bDontLoadScene)
    {
        unk_97facc = true;
        unk_97fac8 = TheCamera.GetPosition().x;
        unk_97fac4 = TheCamera.GetPosition().y;
        unk_97fac0 = TheCamera.GetPosition().z;
        CVector Coors;
        FindFirstFocusCoordinate(&Coors);
        CGame::currLevel = CTheZones::GetLevelFromPosition(&Coors);
        CCollision::SortOutCollisionAfterLoad();
        CStreaming::LoadScene(Coors);
    }
    else
        unk_97facc = false;

    CWeaponEffects::ClearCrossHairs();
    CExplosion::ClearAllExplosions();
    CPlaneBanners::Init();
    gFireManager.DestroyAllFxSystems();
    TheCamera.Restore();
    CDraw::SetFOV(70.0f);
    TheCamera.SetFadeColour(0, 0, 0);
    TheCamera.Fade(0.0f, 0);
    TheCamera.ProcessFade();
    TheCamera.Fade(1.5f, 1);
}

void PlayReplayFromHD()
{
    CFileMgr::SetDirMyDocuments();
    int32 fid = CFileMgr::OpenFile("replay.rep", "rb");
    if (fid)
    {
        CFileMgr::Read(fid, gString, 8);
        if (strncmp(gString, "GtaSA29", 8))
        {
            CFileMgr::CloseFile(fid);
            CFileMgr::SetDir("");
            return;
        }

        int32 i = 0;
        while (CFileMgr::Read(fid, (char *)CReplay::Buffers[i], 100000))
            unk_97fb7c[i++] = 1;
        unk_97fb7c[i - 1] = 2;
        for (; i < 8; i++)
            unk_97fb7c[i] = 0;
        CFileMgr::CloseFile(fid);
        CFileMgr::SetDir("");
        CReplay::TriggerPlayback(0, 0.0f, 0.0f, 0.0f, false);
        CReplay::bPlayingBackFromFile = true;
        CReplay::bAllowLookAroundCam = true;
        CReplay::StreamAllNecessaryCarsAndPeds();
    }
    CFileMgr::SetDir("");
}

void CReplay::Update()
{
    if (CCutsceneMgr::IsCutsceneProcessing() || CPad::GetPad(0)->DisablePlayerControls ||
        FrontEndMenuManager.m_field5c || CEntryExitManager::GetEnterState())
    {
        Init();
        return;
    }

    if (CTimer::m_CodePause || CTimer::m_UserPause)
        return;

    switch (Mode)
    {
    case 0:
        if (CTimer::m_snTimeInMilliseconds - unk_97fb40 > 26)
        {
            unk_97fb40 = CTimer::m_snTimeInMilliseconds;
            RecordThisFrame();
        }
        break;
    case 1:
        PlayBackThisFrame();
        break;
    }

    if (unk_c3efab || !bReplayEnabled)
        return;

    if (Mode == 0)
    {
        if (ControlsManager.GetIsKeyboardKeyJustDown(rsF1))
            TriggerPlayback(0, 0.0f, 0.0f, 0.0f, false);
        else if (ControlsManager.GetIsKeyboardKeyJustDown(rsF2))
            SaveReplayToHD();
        else if (ControlsManager.GetIsKeyboardKeyJustDown(rsF3))
            PlayReplayFromHD();
    }
    else if (Mode == 1)
    {
        if (ControlsManager.GetIsKeyboardKeyJustDown(rsF1) || ControlsManager.GetIsKeyboardKeyJustDown(rsF3))
            FinishPlayback();
    }
}

#ifdef NONMATCHING
#include "../Vehicles/Boat.h"
#include "../Vehicles/Bmx.h"
#include "../Vehicles/MonsterTruck.h"
#include "../Vehicles/QuadBike.h"
#include "../Vehicles/Trailer.h"

// Draft only: CMatrix::ScaleAll's loop forced inline, for the camera packet (5) of PlayBackThisFrameInterpolation, where
// the original has both copies inlined and cl 13 can't inline ScaleAll by its own scores (see the comment there). Its
// rows run to 12 inclusive: the original's copies end each row with `cmp eax, 0Ch; jle` (Steam's VC10 copies too), which
// `i < 16` doesn't give (`cmp eax, 10h; jl`). Written in Matrix.h's ScaleAll, the same form leaves 45af40 as it is but
// flips PedGroup.cpp's pad-tuned sub_5f7800 (9 bytes), so it stays here until a match needs it
static __forceinline void ScaleAllForced(CMatrix &Matrix, float s)
{
    for (int32 i = 0; i <= 12; i += 4)
    {
        (&Matrix.xx)[i + 0] *= s;
        (&Matrix.xx)[i + 1] *= s;
        (&Matrix.xx)[i + 2] *= s;
    }
}

// (f45, 2026-11-16) 21 -> 8 masked (46 -> 20 bytes) with the PROBE in case 5: the GetSlot flag tests and the three
// products are the original's. The EXACT REQUIREMENT, measured with tvhook and the commute lines: every late
// temporary 160 higher (5 pools of early temporaries; 4 or 6 pools break the products), AND case 18's two $Ts placed so
// that rank($T at the `if`) <= rank(tv) < rank($T at the argument), every earlier $T below. The brief's "tv1461 =
// 1565 (mod 1024)" assumed consecutive $Ts; those two can sit in different pools, so a range is enough. Late temps
// only move by whole pools here: the dead block's nodes are early temporaries, brackets round the case 1-4 calls add
// no walk temporaries, and no float arithmetic sits before 1 - Interpolation; named locals move only the $Ts (pass 1
// numbering). So the two equations need 5 pools plus 3 locals: 10 dead statements of 4 terms, or 3 of 11 (33 terms),
// both in one block; 1 x 32-36 terms works with 3 locals at the top. Still left (8): ScaleAll's walking pointer (the
// IV pairing at C2 10742b27, ivhook: three candidates tie on 3/3 uses, and `do`/`while`, a start at i = 1 or 2 and a
// float pointer loop don't move it) and the head and case-1 registers (unchanged by the shift). A match would tag the
// probe; a natural source of 160 early temporaries (the original's own locals or inlines) would replace it.
// (t45f, 2026-11-16) 65 -> 21 masked (rank-drafts; 2669 -> 46 bytes, same size in instructions). THE LOOP HEAD IS
// THE ORIGINAL'S: `while (pAddress == pAddress && (pPacket = ...)[0] != 8)`. Rotation copies only the header block
// (#2583), here the self-comparison, and global optimisation then removes both copies of it, leaving the 8 test as the
// one test at the top with every case jumping back to it (`ja` to the head too), pTimeAdvanced read in case 9 and the
// epilogue in the original's order. Invented: no row backs it (replay.cpp is PC-only), so a match would tag it. A dead
// `bool bDone = false;` as the first test (any type or place, or in a `for`) gives the same head but 113 masked: it
// makes pAddress's home slot live through the whole function (frame-var log `_pAddress$ live: 0..29`, against `0 3`),
// so pVehicle and VehicleRef lose that slot and the frame grows by 4. `while (pPacket = ..., pAddress == pAddress &&
// pPacket[0] != 8)` isn't rotated at all (rot.py `7`, header_exits) and gives the same code. The camera's RwMatrix
// stores through `RwFrameGetMatrix(pFrame)` each time fold every offset into [frame + k] as the original does, where a
// `RwMatrix *` local is worked out with `add eax, 10h` after the pos stores (10 masked lines).
// WHAT'S LEFT (21), all numbering or colouring:
// - the GetSlot flag tests of the Extract-style second sites in cases 2, 15, 17 and 18 (7 lines): `add $T tv1461` there,
//   `add tv1461 $T` in cases 1 and 16. The original's orders (tv first up to case 18's `if`, $T first at its argument)
//   need rank(tv) = rank($T at case 18's `if`) exactly (a tie keeps GetSlot's source order): tv1461 at 1565 (mod 1024),
//   or those $Ts 208 lower;
// - the three `unk * (1 - Interpolation)` products load unk first in the original: tv1866's rank (0xd280) has to drop
//   under unk_97f678's (symbol 62, 0x07c0), i.e. tv1866 at 2048..2078; a named local for 1 - Interpolation keeps the
//   order and breaks the x87 code (26), operand swaps and brackets change nothing;
// - the first ScaleAll copy walks &xx[i + 1] where the original walks &xx[i + 2] (same code, displacements 4 apart);
//   `[i]`, `(&xx + i)[k]` and a row pointer don't move it, the matrix.h nested-loop body is 58;
// - the head's field_4 temp is coalesced with pPacket (`mov al, [esi + ecx]; add esi, ecx`, where the original has
//   `lea esi, [ecx + eax]; mov al, [esi]`) and case 1's first movzx takes eax for ecx; `*(...)`, `field_0 +
//   field_4`, two statements or pPacket declared in the loop don't change them.
// (steamdr, 2026-11-15) VC10 against Steam's 463c50 from this text: 2205 bytes (251 masked instructions), same frame;
// Steam's replay code differs (steam2). No form tested.
// (misc3, 2026-11-15) Why ours is rotated, read in C2 (loop_rotate_latch_ok 1078478d, loop_rotate_header_exits
// 10784680; docs/symptoms/2026-11-15-0323-*): a `while` whose body ends in a switch gets an EMPTY latch (a label and a
// jmp, logged by helpers/rotate/rot.py), and an empty latch stops rotation only when it is the header's next block,
// when every block between the header and it ends in a plain jmp, or when the block just before it ends in a
// conditional jump whose other successor leaves the loop. The jump table's block and case 0's tail rule out all three,
// and header_exits needs only the header's taken edge to leave the loop, which any `if` with an exit arm gives. Also
// rotated: `while ((pPacket = ...)[0] != 8)`, the exit tail inside the loop (`if (pPacket[0] == 8) { ...; return
// false; }`), case 0 first, case 0 turned round (`if (... != 2) { ...; break; }` or `continue;`, then FinishPlayback),
// and every case `continue` with or without `default: continue;`. With loop_rotate switched off in a logging C2 (`xor
// eax, eax; ret 8` at 10784177) this text gives the original's loop head (one top test, every case back to it), but
// the function only goes from 309 to 304 normalised instructions off: rotation is a small part of the 2550 bytes, and
// ScaleAll's inlining, edi's -1 and the pool handle's save (below) are the rest.
// (pullsweep, 2026-11-15) The original's packet loop isn't rotated: every case jumps back to the top test (27
// backward jumps), and ours is (helpers/rotate/rot.py logs `S`). Every case's `break` as `continue` changes nothing.
// (solo41, 2026-11-14) VC10 against Steam's 463c50 (certain): 260 instructions off with stack offsets masked. Steam
// saves each placement new's argument after the shift (`shl eax, 8; push eax; push size; mov [ebp - 10h], eax`), as 1.0
// does ([esp + 74h]), where VC10 saves pPacket and works the handle out again, so the original's argument wasn't an
// expression the compiler could evaluate again. A `int32 VehicleIndex` local for m_VehiclePoolConversion[...] (used by
// GetSlot and the new, or by the new only) makes VC10 save the unshifted index instead (357 and 1094 off). Steam and
// 1.0 also load pAddress into two registers at the top (edi/ebx, ebx/ebp), where this loads it once.
// (solo51, 2026-11-14) Read with C2's estimator (docs/symptoms/2026-11-14-1115-*, 1116): case 1's GetSlot calls at
// weighted 38 (early 26) are at 0.24 of the top, the start of a case of the 20-target table (the `while` body's 9.5,
// halved by the range test, a twentieth each), and case 5's ScaleAll is there too: it scores 111 at the start of case
// 3 or case 6 as well. The difference is ScaleAll's loops: a callee with a loop is weighed from about twice its early
// (ScaleAll alone at a function's top scores early 39, weighted 76; docs/symptoms/2026-11-14-1201-a-callee-with-*),
// so here (6 * 76 + 76 / f) / 7 < 74 needs f over 1.2, hotter than the function's top, which no case of this switch
// is (`for (;;)`, a do-while and the 8 test in the `while`'s condition give 110). So cl 13 can't have scored ScaleAll
// at this site: the original's two inlined copies were __forceinline or written out there, or ScaleAll's body was
// another, cheaper one that still compiles to 45af40 (the `i += 4` loop scores the same 76, each row's three
// products written out in the loop 121).
// Triage (tri3, 2026-11-13): inline, M. ScaleAll: go=0 early=39 weighted=111 (inlT 74). weighted = (early * 1e8 / freq
// + 2 * early) / 3 puts the camera case's frequency near 1.5e7, against 4.2e7 at case 1's GetSlot sites (weighted 38),
// and inlining needs it 1.8 times hotter. Moving case 5 to the top of the switch leaves it at 111, so it isn't the case
// order; the original may not call ScaleAll there at all (its other callers call it out of line).
// (ddiff, 2026-11-13) 22 unused locals take it from 546 to 192 normalised instructions without changing ScaleAll's
// inlining (the logging compiler scores it weighted=111 against inlT=74 either way): the gain is register choice, not
// the inlining.
// (s45, 2026-11-15) WHY cl 13 CAN'T INLINE ScaleAll HERE (read in C2, inl_score_site 10771671): `weighted` isn't worked
// out from `early` but from early + cost78 * b / 254, where b is the callee record's byte +4Ah, set by inl_build_record
// (1072edf0) to 254 * (tuples of the callee's largest top-level loop, from 1071b5d4) / (callee tuples) + 1: the
// "loop term" behind docs/symptoms/2026-11-14-1201-*. ScaleAll: early 39 + loop term 37 = 76, at `site freq=0.2333`
// (the `while` body's 9.33 over the 20-entry table's 40), so (6 * 76 + 76 / 0.2333) / 7 = 111 against inlT 74.
// Inlining needs that 76 at or under 50 at this frequency, or the site at or over 1.09 (4.7 times hotter) at 76, and
// only a second loop round the switch gives more than 0.25 to a case, where the original has one loop head. Its other
// callers, Extract (weighted 86) and ProcessPedUpdate, call 45af40 in the original from blocks HOTTER than this case,
// so no body of ScaleAll and no natural shape of this site inlines here and not there: the original's two copies were
// forced (or ScaleAll's loop written out; written out in the case with the stock compiler it's 504 masked off, so that
// spelling isn't it either). This draft uses ScaleAllForced above: 132 -> 65 masked (rank-drafts) and the camera
// packet's loops are then the original's, both rotated, the first walking a pointer to its end and keeping its scale
// in st(0), the second counting 0, 4, 8, 12 into [esp + eax*4]. A match would need it tagged FAKEMATCH.
// EDI'S -1 FOLLOWS: with ScaleAll's two calls, Interpolation is pushed twice more and its range takes edi (`mov edi,
// Interpolation` at the top); with the loops inlined Interpolation is only read by the x87 and the -1 takes edi, set
// at the top and again after each case that uses edi, as the original does. THE POOL HANDLE'S SAVE is the original's
// since VehicleRef (#2683): no hunk left in the vehicle news. WHAT'S LEFT (65): with loop_rotate switched off in a
// logging C2 (`xor eax, eax; ret 8` at 10784177) and the forced copies, 66 masked lines (a difflib count of the object)
// against 83 rotated: rotation is now the largest part. The original's outer loop isn't rotated (one test at the top;
// the cases that used edi jump to its `or edi, -1` just ahead of the head, the rest to the head, and cases 8 and 19
// reuse field_0 from the head's ecx), while ScaleAll's own loops are, so only something that stops the OUTER loop
// rotating fits: a `for` with an increment (`for (pPacket = ...; pPacket[0] != 8; pPacket = ...)`) is flagged
// irreducible and isn't rotated, but the flag halves the body's frequency (5 for 9.33) and the GetSlot calls in the
// Extract arguments (weighted 54 now) then stay calls (313 masked), so it isn't that either. Also left with rotation
// off: the head computes the packet address before reading it (`mov eax, [ebx + 4]; mov ecx, [ebx]; lea esi, [ecx +
// eax]; mov al, [esi]`; `pAddress->field_4 + pAddress->field_0` gives ours too), case 1's movzx register, the GetSlot
// test's operand order (`[edx + eax]`) at the argument sites, the RwMatrix pointer's `add eax, 10h` the original folds
// into the stores, the three products' load order (unk first), pTimeAdvanced loaded at the top, and the epilogue order.
// Draft, reversed from the asm (Android's replay.cpp is empty), with every case in the original's order and the same
// calls. What differs: see (s45) above; the placement news take the pool handle from a variable, as
// DealWithNewPedPacket's PedRef does: the front end saves a placement argument for the unwind funclet only when it's a
// variable or has a call in it, and works a plain expression out again inside the funclet
// (docs/symptoms/2026-11-15-2035-eh-state-numbers-stores-and-funclet-order.md). With it the funclets are the original's.
// FAKEMATCH (#1062): the packets that have no class are read by offset, as RecordThisFrame writes them
bool CReplay::PlayBackThisFrameInterpolation(CAddressInReplayBuffer *pAddress, float Interpolation,
                                             uint32 *pTimeAdvanced)
{
    CVehicle *pVehicle;
    int32 VehicleRef;
    CBulletTraces::Init();
    uint8 *pPacket;
    while (pAddress == pAddress && (pPacket = &pAddress->field_4[pAddress->field_0])[0] != 8)
    {
        switch (pPacket[0])
        {
        case 1:
        {
            CPacketVehicleUpdate *pUpdate = (CPacketVehicleUpdate *)pPacket;
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]) == NULL)
            {
                if (CStreaming::HasModelLoaded(pUpdate->field_1a))
                {
                    switch (pUpdate->field_30)
                    {
                    case VEHICLE_TYPE_TRAIN:
                        VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                        pVehicle = new (VehicleRef)
                            CTrain(pUpdate->field_1a, MISSION_VEHICLE);
                        break;
                    case VEHICLE_TYPE_BOAT:
                        VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                        pVehicle = new (VehicleRef)
                            CBoat(pUpdate->field_1a, MISSION_VEHICLE);
                        break;
                    case VEHICLE_TYPE_CAR:
                        VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                        pVehicle = new (VehicleRef)
                            CAutomobile(pUpdate->field_1a, MISSION_VEHICLE, true);
                        break;
                    case VEHICLE_TYPE_TRAILER:
                        VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                        pVehicle = new (VehicleRef)
                            CTrailer(pUpdate->field_1a, MISSION_VEHICLE);
                        break;
                    case VEHICLE_TYPE_QUADBIKE:
                        VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                        pVehicle = new (VehicleRef)
                            CQuadBike(pUpdate->field_1a, MISSION_VEHICLE);
                        break;
                    case VEHICLE_TYPE_MONSTERTRUCK:
                        VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                        pVehicle = new (VehicleRef)
                            CMonsterTruck(pUpdate->field_1a, MISSION_VEHICLE);
                        break;
                    }
                    pVehicle->SetStatus(STATUS_PLAYER_PLAYBACKFROMBUFFER);
                    pVehicle->m_nVehicleFlags.bUnknown59 = true;
                    pVehicle->m_nFlags.bUsesCollision = false;
                    pUpdate->field_4.DecompressIntoFullMatrix(*pVehicle->m_pMat);
                    pVehicle->m_colour1 = pUpdate->field_2d;
                    pVehicle->m_colour2 = pUpdate->field_2e;
                    if (pVehicle->m_vehicleType == VEHICLE_TYPE_BOAT)
                        ((CBoat *)pVehicle)->m_nBoatFlags.bLockedToXY = false;
                    CWorld::Add(pVehicle);
                }
                else
                    CStreaming::RequestModel(pUpdate->field_1a, 0);
            }
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]))
                pUpdate->Extract(CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]),
                                 Interpolation);
            pAddress->field_0 += 0x34;
            break;
        }
        case 16:
        {
            CPacketVehicleUpdate *pUpdate = (CPacketVehicleUpdate *)pPacket;
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]) == NULL)
            {
                if (CStreaming::HasModelLoaded(pUpdate->field_1a))
                {
                    VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                    pVehicle = new (VehicleRef)
                        CHeli(pUpdate->field_1a, MISSION_VEHICLE);
                    pVehicle->SetStatus(STATUS_PLAYER_PLAYBACKFROMBUFFER);
                    pVehicle->m_nVehicleFlags.bUnknown59 = true;
                    pVehicle->m_nFlags.bUsesCollision = false;
                    pUpdate->field_4.DecompressIntoFullMatrix(*pVehicle->m_pMat);
                    pVehicle->m_colour1 = pUpdate->field_2d;
                    pVehicle->m_colour2 = pUpdate->field_2e;
                    CWorld::Add(pVehicle);
                }
                else
                    CStreaming::RequestModel(pUpdate->field_1a, 0);
            }
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]))
                pUpdate->sub_45C1E0(CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]),
                                    Interpolation);
            pAddress->field_0 += 0x38;
            break;
        }
        case 2:
        {
            CPacketVehicleUpdate *pUpdate = (CPacketVehicleUpdate *)pPacket;
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]) == NULL)
            {
                if (CStreaming::HasModelLoaded(pUpdate->field_1a))
                {
                    VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                    pVehicle = new (VehicleRef)
                        CBike(pUpdate->field_1a, MISSION_VEHICLE);
                    pVehicle->SetStatus(STATUS_PLAYER_PLAYBACKFROMBUFFER);
                    pVehicle->m_nVehicleFlags.bUnknown59 = true;
                    pVehicle->m_nFlags.bUsesCollision = false;
                    pUpdate->field_4.DecompressIntoFullMatrix(*pVehicle->m_pMat);
                    pVehicle->m_colour1 = pUpdate->field_2d;
                    pVehicle->m_colour2 = pUpdate->field_2e;
                    CWorld::Add(pVehicle);
                }
                else
                    CStreaming::RequestModel(pUpdate->field_1a, 0);
            }
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]))
                pUpdate->sub_45c0d0(CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]),
                                    Interpolation);
            pAddress->field_0 += 0x38;
            break;
        }
        case 15:
        {
            CPacketVehicleUpdate *pUpdate = (CPacketVehicleUpdate *)pPacket;
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]) == NULL)
            {
                if (CStreaming::HasModelLoaded(pUpdate->field_1a))
                {
                    VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                    pVehicle = new (VehicleRef)
                        CBmx(pUpdate->field_1a, MISSION_VEHICLE);
                    pVehicle->SetStatus(STATUS_PLAYER_PLAYBACKFROMBUFFER);
                    pVehicle->m_nVehicleFlags.bUnknown59 = true;
                    pVehicle->m_nFlags.bUsesCollision = false;
                    pUpdate->field_4.DecompressIntoFullMatrix(*pVehicle->m_pMat);
                    pVehicle->m_colour1 = pUpdate->field_2d;
                    pVehicle->m_colour2 = pUpdate->field_2e;
                    CWorld::Add(pVehicle);
                }
                else
                    CStreaming::RequestModel(pUpdate->field_1a, 0);
            }
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]))
                pUpdate->sub_45bff0(CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]),
                                    Interpolation);
            pAddress->field_0 += 0x38;
            break;
        }
        case 17:
        {
            CPacketVehicleUpdate *pUpdate = (CPacketVehicleUpdate *)pPacket;
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]) == NULL)
            {
                if (CStreaming::HasModelLoaded(pUpdate->field_1a))
                {
                    VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                    pVehicle = new (VehicleRef)
                        CPlane(pUpdate->field_1a, MISSION_VEHICLE);
                    pVehicle->SetStatus(STATUS_PLAYER_PLAYBACKFROMBUFFER);
                    pVehicle->m_nVehicleFlags.bUnknown59 = true;
                    pVehicle->m_nFlags.bUsesCollision = false;
                    pUpdate->field_4.DecompressIntoFullMatrix(*pVehicle->m_pMat);
                    pVehicle->m_colour1 = pUpdate->field_2d;
                    pVehicle->m_colour2 = pUpdate->field_2e;
                    CWorld::Add(pVehicle);
                }
                else
                    CStreaming::RequestModel(pUpdate->field_1a, 0);
            }
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]))
                pUpdate->sub_45C180(CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]),
                                    Interpolation);
            pAddress->field_0 += 0x3c;
            break;
        }
        case 18:
        {
            CPacketVehicleUpdate *pUpdate = (CPacketVehicleUpdate *)pPacket;
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]) == NULL)
            {
                if (CStreaming::HasModelLoaded(pUpdate->field_1a))
                {
                    VehicleRef = m_VehiclePoolConversion[pUpdate->field_1] << 8;
                    pVehicle = new (VehicleRef)
                        CTrain(pUpdate->field_1a, MISSION_VEHICLE);
                    pVehicle->SetStatus(STATUS_PLAYER_PLAYBACKFROMBUFFER);
                    pVehicle->m_nVehicleFlags.bUnknown59 = true;
                    pVehicle->m_nFlags.bUsesCollision = false;
                    pUpdate->field_4.DecompressIntoFullMatrix(*pVehicle->m_pMat);
                    pVehicle->m_colour1 = pUpdate->field_2d;
                    pVehicle->m_colour2 = pUpdate->field_2e;
                    CWorld::Add(pVehicle);
                }
                else
                    CStreaming::RequestModel(pUpdate->field_1a, 0);
            }
            if (CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]))
                pUpdate->sub_45cdb0(CPools::GetVehiclePool().GetSlot(m_VehiclePoolConversion[pUpdate->field_1]),
                                    Interpolation);
            pAddress->field_0 += 0x4c;
            break;
        }
        case 3:
            DealWithNewPedPacket((CPacketNewPed *)pPacket, false, NULL);
            pAddress->field_0 += 8;
            break;
        case 4:
            ProcessPedUpdate(CPools::GetPedPool().GetSlot(m_PedPoolConversion[pPacket[1]]), Interpolation, pAddress);
            break;
        case 5:
        {
            // PROBE (draft only, f45): a dead block, folded away with no code. Its 33 terms open five more pools of
            // early temporaries, so every late temporary is 160 higher (the GetSlot flag pointer tv1461 -> 1621 and
            // 1 - Interpolation's tv1898 -> 2058), and its three locals put case 18's argument $T in a later pool
            // (1084 -> 1280). See (f45) in the comment above the function
            bool bDebug = false;
            if (bDebug)
            {
                int32 Pad0 = pPacket[1] + pPacket[2] + pPacket[3] + pPacket[4] + pPacket[5] + pPacket[6] + pPacket[7] +
                             pPacket[8] + pPacket[9] + pPacket[10] + pPacket[11];
                int32 Pad1 = pPacket[12] + pPacket[13] + pPacket[14] + pPacket[15] + pPacket[16] + pPacket[17] +
                             pPacket[18] + pPacket[19] + pPacket[20] + pPacket[21] + pPacket[22];
                int32 Pad2 = pPacket[23] + pPacket[24] + pPacket[25] + pPacket[26] + pPacket[27] + pPacket[28] +
                             pPacket[29] + pPacket[30] + pPacket[31] + pPacket[32] + pPacket[33];
            }
            ScaleAllForced(TheCamera.m_cameraMatrix, 1.0f - Interpolation);
            CMatrix NewMatrix(*(CMatrix *)&pPacket[4]);
            ScaleAllForced(NewMatrix, Interpolation);
            TheCamera.m_cameraMatrix += NewMatrix;
            RwFrame *pFrame = RwCameraGetFrame(TheCamera.m_pRwCamera);
            RwFrameGetMatrix(pFrame)->pos.x = TheCamera.m_cameraMatrix.tx;
            RwFrameGetMatrix(pFrame)->pos.y = TheCamera.m_cameraMatrix.ty;
            RwFrameGetMatrix(pFrame)->pos.z = TheCamera.m_cameraMatrix.tz;
            RwFrameGetMatrix(pFrame)->at.x = TheCamera.m_cameraMatrix.xy;
            RwFrameGetMatrix(pFrame)->at.y = TheCamera.m_cameraMatrix.yy;
            RwFrameGetMatrix(pFrame)->at.z = TheCamera.m_cameraMatrix.zy;
            RwFrameGetMatrix(pFrame)->up.x = TheCamera.m_cameraMatrix.xz;
            RwFrameGetMatrix(pFrame)->up.y = TheCamera.m_cameraMatrix.yz;
            RwFrameGetMatrix(pFrame)->up.z = TheCamera.m_cameraMatrix.zz;
            RwFrameGetMatrix(pFrame)->right.x = TheCamera.m_cameraMatrix.xx;
            RwFrameGetMatrix(pFrame)->right.y = TheCamera.m_cameraMatrix.yx;
            RwFrameGetMatrix(pFrame)->right.z = TheCamera.m_cameraMatrix.zx;
            unk_97f678 = Interpolation * *(float *)&pPacket[0x4c] + unk_97f678 * (1.0f - Interpolation);
            unk_97f674 = Interpolation * *(float *)&pPacket[0x50] + unk_97f674 * (1.0f - Interpolation);
            unk_97f670 = Interpolation * *(float *)&pPacket[0x54] + unk_97f670 * (1.0f - Interpolation);
            unk_97f66d = pPacket[1] != 0;
            pAddress->field_0 += 0x58;
            break;
        }
        case 6:
            CClock::SetGameClock(pPacket[1], pPacket[2], 0);
            pAddress->field_0 += 4;
            break;
        case 7:
            CWeather::OldWeatherType = pPacket[1];
            CWeather::NewWeatherType = pPacket[2];
            CWeather::InterpolationValue = *(float *)&pPacket[4];
            pAddress->field_0 += 8;
            break;
        case 9:
            if (pTimeAdvanced)
                *pTimeAdvanced = *(uint32 *)&pPacket[4];
            CTimer::m_snTimeInMilliseconds = *(uint32 *)&pPacket[4];
            pAddress->field_0 += 8;
            break;
        case 10:
            CBulletTraces::aTraces[pPacket[3]].bIsUsed = true;
            CBulletTraces::aTraces[pPacket[3]].Start.x = *(float *)&pPacket[4];
            CBulletTraces::aTraces[pPacket[3]].Start.y = *(float *)&pPacket[8];
            CBulletTraces::aTraces[pPacket[3]].Start.z = *(float *)&pPacket[0xc];
            CBulletTraces::aTraces[pPacket[3]].End.x = *(float *)&pPacket[0x10];
            CBulletTraces::aTraces[pPacket[3]].End.y = *(float *)&pPacket[0x14];
            CBulletTraces::aTraces[pPacket[3]].End.z = *(float *)&pPacket[0x18];
            pAddress->field_0 += 0x1c;
            break;
        case 12:
            TheCamera.m_uiCamShakeStart = *(uint32 *)&pPacket[4];
            TheCamera.m_fCamShakeForce = *(float *)&pPacket[8];
            CSpecialFX::bVideoCam = pPacket[0xd] & 1;
            CSpecialFX::bLiftCam = (pPacket[0xd] >> 1) & 1;
            CGame::currArea = pPacket[0xc];
            pAddress->field_0 += 0x10;
            break;
        case 14:
        {
            int32 Index = m_PedPoolConversion[*(Int16 *)&pPacket[2]];
            if (Index >= 0)
            {
                CPed *pPed = CPools::GetPedPool().GetSlot(Index);
                if (pPed)
                {
                    CWorld::Remove(pPed);
                    delete pPed;
                }
            }
            pAddress->field_0 += 4;
            break;
        }
        case 13:
        {
            int32 Index = m_VehiclePoolConversion[*(Int16 *)&pPacket[2]];
            if (Index >= 0)
            {
                pVehicle = CPools::GetVehiclePool().GetSlot(Index);
                if (pVehicle)
                {
                    CWorld::Remove(pVehicle);
                    delete pVehicle;
                }
            }
            pAddress->field_0 += 4;
            break;
        }
        case 19:
            pAddress->field_0 += 0x78;
            break;
        case 8:
            pAddress->field_0 += 4;
            break;
        case 0:
            if (unk_97fb7c[pAddress->field_8] == 2)
            {
                FinishPlayback();
                return true;
            }
            pAddress->field_8 = (pAddress->field_8 + 1) % 8;
            pAddress->field_0 = 0;
            pAddress->field_4 = Buffers[pAddress->field_8];
            break;
        }
    }
    pAddress->field_0 += 4;
    sub_45d060();
    return false;
}
#endif
