// CReplay, from this binary alone: Android's replay.cpp compiles to nothing. Its functions are filed under
// Game/Core/player.cpp in config/functions.csv, but they sit between remote.cpp and restart.cpp, as replay.cpp would.
#include <new>
#include <string.h>
#include "replay.h"
#include "../Animation/AnimManager.h"
#include "../Animation/AnimBlendAssocGroup.h"
#include "../Animation/CutsceneMgr.h"
#include "../Audio/AERadioTrackManager.h"
#include "../Audio/AEVehicleAudioEntity.h"
#include "../Audio/AudioEngine.h"
#include "../Collision/Collision.h"
#include "../Control/entryexits.h"
#include "../Core/Camera.h"
#include "../Core/Clock.h"
#include "../Core/Debug.h"
#include "../Core/FileMgr.h"
#include "../Core/Fire.h"
#include "../Core/Game.h"
#include "../Core/Timer.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/controllerconfig.h"
#include "../Core/zones.h"
#include "../FrontEnd/Frontend.h"
#include "../Objects/Object.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Peds/copped.h"
#include "../Peds/Ped.h"
#include "../Peds/population.h"
#include "../Renderer/Draw.h"
#include "../Renderer/color.h"
#include "../Renderer/fluff.h"
#include "../Renderer/skidmarks.h"
#include "../Renderer/font.h"
#include "../Renderer/RealTimeShadow.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/weather.h"
#include "../Text/text.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/WeaponEffects.h"
#include "../Weapons/explosion.h"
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
extern bool8 unk_c3efab;

void sub_721d30();

uint8 CReplay::Mode;
bool CReplay::bReplayEnabled = true;
bool CReplay::bAllowLookAroundCam;
bool CReplay::bPlayingBackFromFile;
uint8 *CReplay::pStoredCam;
CAddressInReplayBuffer CReplay::Record;
uint8 CReplay::Buffers[8][100000];
// Copying it here is what emits CPlayerInfo's and CPlayerPedData's implicit operator=s (45def0 and 45c4b0), both
// drafts: CPlayerInfo's differs only in base and index swapped in m_skinName's copy loop (45e1b6), and
// CPlayerPedData's bit field copies at 0x34 read an esi that's never set and skip bits 0 to 8, then end in stray bytes.
// Both are moved in the cracked exe, so these are rewritten bytes.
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

// Draft: the only difference is the padding before the loop, three nops where cl has lea ecx, [ecx] (45d4bd). The
// function is moved in the cracked exe, so those are rewritten bytes (docs/decompiling.md, moved functions).
#ifdef NONMATCHING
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
#endif

// Draft (19 bytes): the packet reads have base and index the other way round ([edi + esi] where cl gives
// [esi + edi]), and the two stores of Address come after the second GetSlot's flag test where cl puts them before
// it. The function isn't moved, so it's the source; a pointer to the packet, Address as the loop's state, and reading
// through Buffers[Slot] didn't change it.
#ifdef NONMATCHING
CPed *CReplay::CreatePlayerPed()
{
    CPed *pPlayerPed = NULL;
    for (int32 i = 0; i < 8; i++)
    {
        int32 Slot = (unk_97fb64.field_8 + i) % 8;
        if (unk_97fb7c[Slot])
        {
            uint8 *pBuffer = Buffers[Slot];
            uint32 Offset = 0;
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
#endif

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

// Draft (18 bytes): the original copies the vector with [edx + ecx + 4c] for each word where cl takes its address
// with a lea first, and the type read has base and index swapped. The function is moved in the cracked exe, so the
// swap at least is rewritten bytes.
#ifdef NONMATCHING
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
                    *pCoors = *(CVector *)&pBuffer[Offset + 0x4c];
                    return;
                }
                Offset += FindSizeOfPacket(pBuffer[Offset]);
            }
        }
    }
}
#endif

// Draft: the only difference is base and index swapped in the index read ([ecx + edx + 1], 45de08), in a function
// that's moved in the cracked exe, so rewritten bytes.
#ifdef NONMATCHING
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
#endif

// Draft (29 bytes): the same code with the registers permuted (the buffer in ecx, the offset in edx, the packet
// pointer in esi and Index in edi in the original). Not moved, so it's the source; the comparisons turned round, an
// int offset, the declarations' order and nested ifs didn't change it.
#ifdef NONMATCHING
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
                case 2:
                case 15:
                case 16:
                case 17:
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
#endif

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

// Draft: the only difference is base and index swapped in the two packet addresses (45ebd9, 45ebe3), which the
// cracked exe has elsewhere: rewritten bytes.
#ifdef NONMATCHING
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
#endif

// Draft: as RecordVehicleDeleted, base and index swapped at 45ec49 and 45ec53, rewritten bytes.
#ifdef NONMATCHING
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
#endif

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

    // FAKEMATCH (#1050): 0xd78 is sizeof(CCamera), which Camera.h doesn't declare that far yet
    memcpy(&TheCamera, pStoredCam, 0xd78);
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

// Draft: the only difference is base and index swapped in the flag read (45ef43), rewritten bytes in a function
// that's moved in the cracked exe.
#ifdef NONMATCHING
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
#endif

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
    // FAKEMATCH (#1050): 0xd78 is sizeof(CCamera), which Camera.h doesn't declare that far yet
    pStoredCam = new uint8[0xd78];
    memcpy(pStoredCam, &TheCamera, 0xd78);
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

// Draft: the only differences are three compares encoded with opcode 38 (cmp al, bl at 4600fb, cmp cl, dl at 4601b1
// and 4601cd) where cl uses 3a, and a 6-byte jne at 460259 where cl's short one fits. The function is moved in the
// cracked exe, so these are rewritten bytes.
#ifdef NONMATCHING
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
#endif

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
        FrontEndMenuManager.m_field5c || CEntryExitManager::ms_exitEnterState)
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
