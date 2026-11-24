#include <string.h>
#include "conversations.h"
// ahead of what brings in handlingMgr.h, as the original's .bss has Camera.h's MIN_HORIZONTAL_ACCEL first (969a24)
#include "../Core/Camera.h"
#include "../Text/text.h"
#include "../Text/messages.h"
#include "../Core/Pad.h"
#include "../Core/Debug.h"
#include "../Audio/AudioEngine.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/PedType.h"
#include "../Vehicles/Vehicle.h"
#include "../Audio/AEPedSpeechAudioEntity.h"
#include "../Audio/PC/GlobalSpeechContexts.h"
#include "../Clothes/clothes.h"
#include "../Core/Clock.h"
#include "../Core/General.h"
#include "../Core/Pools.h"
#include "../Peds/copped.h"
#include "../Core/Stats.h"
#include "../Event/Events.h"
#include "../Ragdoll/IKChain.h"
#include "../Maths/Vector.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Renderer/weather.h"
#include "../Task/TaskAttack.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskManager.h"
#include "curves.h"
#include "../Collision/Collision.h"
#include "../Maths/Maths.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (8499e0-849a80, #383)
#include "../Vehicles/handlingMgr.h"
// The DirectX 9.0b SDK's dsound.h (#3339's way to deps; the Platform SDK's prerelease one has another
// IID_IDirectSoundCaptureFXAec): its 52 GUIDs, as <initguid.h> makes them (selectany), are the original's, ahead of its
// MAX_HORIZ_MOUSE_ACCEL (859160-8594a0), GUID_DSCFX_SYSTEM_NS first and CLSID_DirectSound last, cl's reverse
// definition order. After the game's headers, as the precompiled header writes the file's data last defined first
// (gamelogic.cpp's d3d9.h and ddraw.h, #3688). <windows.h> comes in ahead of <initguid.h>, or its own headers' GUIDs,
// which the exe doesn't have, would be made too. Nothing here reads them; the audio files do
#include <windows.h>
#include <initguid.h>
#include "../../../deps/dx90bsdk/sdk/Include/dsound.h"

void MakeUpperCase(char *pString);

// Android's definitions, with m_State first: the precompiled header lays out the last defined first, and the
// original has it after the arrays (969a20)
UInt32 CPedToPlayerConversations::m_State;
CConversationNode CConversations::m_aNodes[50];
CTempConversationNode CConversations::m_aTempNodes[12];
CConversationForPed CConversations::m_aConversations[14];
bool CConversations::m_bSettingUpConversation;
CPed *CConversations::m_pSettingUpConversationPed;
Int32 CConversations::m_SettingUpConversationNumNodes;
Int32 CConversations::m_AwkwardSayStatus;
CPed *CPedToPlayerConversations::m_pPed;
UInt32 CPedToPlayerConversations::m_Topic;
UInt32 CPedToPlayerConversations::m_StartTime;
UInt32 CPedToPlayerConversations::m_TimeOfLastPlayerConversation;
bool CPedToPlayerConversations::m_bPositiveOpening;
bool CPedToPlayerConversations::m_bPositiveReply;

void CConversationNode::Clear()
{
    m_Name[0] = '\0';
    m_NodeYes = m_NodeNo = -1;
    m_Speech = m_SpeechN = m_SpeechY = 0;
}

void CConversationNode::ClearRecursively()
{
    if (m_NodeYes >= 0)
    {
        CConversations::m_aNodes[m_NodeYes].ClearRecursively();
    }
    if (m_NodeNo >= 0)
    {
        CConversations::m_aNodes[m_NodeNo].ClearRecursively();
    }
    Clear();
}

void CConversationForPed::Clear(bool bDontClearNodes)
{
    if (!bDontClearNodes)
        CConversations::m_aNodes[m_FirstNode].ClearRecursively();

    m_FirstNode = -1;
    m_CurrentNode = -1;
    m_pPed = NULL;
    m_LastChange = m_LastTimeWeWereCloseEnough = 0;
}

// the bytes are right but for the padding before the two loops. The original has junk after its ret, so it looks
// rewritten after compiling
void CConversations::Clear()
{
    Int32 C;

    for (C = 0; C < 14; C++)
    {
        m_aConversations[C].Clear(true);
    }

    for (C = 0; C < 50; C++)
    {
        m_aNodes[C].Clear();
    }

    m_bSettingUpConversation = false;
    m_AwkwardSayStatus = AWKWARDSAY_INACTIVE;
}

void CConversations::AwkwardSay(Int32 WhatToSay, CPed *pSpeakingPed)
{
    AudioEngine.PreloadMissionAudio(0, (tAudioEvent)WhatToSay);

    AudioEngine.AttachMissionAudioToPed(0, pSpeakingPed);

    m_AwkwardSayStatus = AWKWARDSAY_LOADING;
}

void CConversations::StartSettingUpConversation(CPed *pPed)
{
    m_pSettingUpConversationPed = pPed;
    REGISTER_REFERENCE(m_pSettingUpConversationPed, (CEntity **)&m_pSettingUpConversationPed);
    m_SettingUpConversationNumNodes = 0;
    m_bSettingUpConversation = true;
}

void CConversations::SetUpConversationNode(char *pName, char *pLinkYes, char *pLinkNo, Int32 Speech, Int32 SpeechY,
                                           Int32 SpeechN)
{
    strncpy(m_aTempNodes[m_SettingUpConversationNumNodes].m_Name, pName, 6);
    MakeUpperCase(m_aTempNodes[m_SettingUpConversationNumNodes].m_Name);
    m_aTempNodes[m_SettingUpConversationNumNodes].m_Speech = Speech;
    m_aTempNodes[m_SettingUpConversationNumNodes].m_SpeechY = SpeechY;
    m_aTempNodes[m_SettingUpConversationNumNodes].m_SpeechN = SpeechN;

    if (pLinkYes)
    {
        strncpy(m_aTempNodes[m_SettingUpConversationNumNodes].m_NameNodeYes, pLinkYes, 6);
    }
    else
    {
        m_aTempNodes[m_SettingUpConversationNumNodes].m_NameNodeYes[0] = '\0';
        // the original upper-cases the empty name and not the one it copied
        MakeUpperCase(m_aTempNodes[m_SettingUpConversationNumNodes].m_NameNodeYes);
    }

    if (pLinkNo)
    {
        strncpy(m_aTempNodes[m_SettingUpConversationNumNodes].m_NameNodeNo, pLinkNo, 6);
        MakeUpperCase(m_aTempNodes[m_SettingUpConversationNumNodes].m_NameNodeNo);
    }
    else
    {
        m_aTempNodes[m_SettingUpConversationNumNodes].m_NameNodeNo[0] = '\0';
    }

    m_SettingUpConversationNumNodes++;
}

void CConversations::RemoveConversationForPed(CPed *pPed)
{
    for (Int32 C = 0; C < 14; C++)
    {
        if (m_aConversations[C].m_pPed == pPed)
        {
            m_aConversations[C].Clear(false);
        }
    }
}

CConversationForPed *CConversations::FindFreeConversationSlot()
{
    for (Int32 C = 0; C < 14; C++)
    {
        if (m_aConversations[C].m_pPed == NULL)
            return &m_aConversations[C];
    }
    return NULL;
}

CConversationForPed *CConversations::FindConversationForPed(CPed *pPed)
{
    for (Int32 C = 0; C < 14; C++)
    {
        if (m_aConversations[C].m_pPed == pPed)
            return &m_aConversations[C];
    }
    return NULL;
}

Int32 CConversations::FindFreeNodeSlot()
{
    for (Int32 C = 0; C < 50; C++)
    {
        if (m_aNodes[C].m_Name[0] == '\0')
        {
            m_aNodes[C].m_Name[0] = 'X';
            m_aNodes[C].m_Name[1] = '\0';
            return C;
        }
    }
    return 0;
}

void CConversations::EnableConversation(CPed *pPed, bool bEnable)
{
    CConversationForPed *pConv = FindConversationForPed(pPed);
    pConv->m_bEnabled = bEnable;
}

Int32 CConversations::GetConversationStatus(CPed *pPed)
{
    CConversationForPed *pConv = FindConversationForPed(pPed);
    return pConv->m_Status;
}

bool CConversations::IsConversationGoingOn()
{
    for (Int32 C = 0; C < 14; C++)
    {
        if (m_aConversations[C].m_Status != CConversationForPed::STATUS_INACTIVE)
            return true;
    }
    return false;
}

void CPedToPlayerConversations::Clear()
{
    if (m_State != P2PSTATE_INACTIVE)
    {
        CAEPedSpeechAudioEntity::ReleasePlayerConversation();
        m_State = P2PSTATE_INACTIVE;
    }
    m_pPed = NULL;
    m_TimeOfLastPlayerConversation = 0;
}

void CPedToPlayerConversations::Update()
{
    CPed *pPlayerPed = FindPlayerPed();
    static CVehicle *pLastVehicle;
    static Int32 RandomPed;

    if (FindPlayerVehicle())
    {
        pLastVehicle = FindPlayerVehicle();
        REGISTER_REFERENCE(pLastVehicle, (CEntity **)&pLastVehicle);
    }

    // a random ped opens on a topic (m_Topic: 0 car, 1 clothes, 2 hair, 3 physique, 4 shoes, 5 smell, 6 tattoo,
    // 7 weather, 8 where you're from, 9 gang bang, the order of the CONV_LIKE/CONV_DISL contexts), the player answers
    // yes or no, and the ped has the last word
    switch (m_State)
    {
    case P2PSTATE_INACTIVE:
        if (CTimer::GetTimeInMilliseconds() > m_TimeOfLastPlayerConversation + 30000 && !FindPlayerVehicle() &&
            FindPlayerPed()->GetWantedLevel() == 0 && !CConversations::IsConversationGoingOn() &&
            pPlayerPed->PedIsReadyForConversation(true))
        {
            CPedPool &pool = CPools::GetPedPool();
            for (Int32 Tries = 0; Tries < 8; Tries++)
            {
                RandomPed++;
                if (RandomPed >= pool.GetSize())
                    RandomPed = 0;

                CPed *pPed = pool.GetSlot(RandomPed);
                if (pPed && pPed->GetCharCreatedBy() == RANDOM_CHAR && pPed->PedIsReadyForConversation(true) &&
                    !pPed->m_nPedFlags.bHasAScriptBrain && pPed->GetIsOnScreen() &&
                    DotProduct(pPed->GetForward(), pPlayerPed->GetPosition() - pPed->GetPosition()) > 0.0f &&
                    DotProduct(pPlayerPed->GetForward(), pPed->GetPosition() - pPlayerPed->GetPosition()) > 0.0f)
                {
                    if ((pPed->GetPosition() - FindPlayerCoors()).Magnitude() < 7.0f)
                    {
                        bool bConversationStarted = false;

                        if (pPed->GetPedType() == PEDTYPE_GANG1 ||
                            (pPed->GetPedType() >= PEDTYPE_GANG3 && pPed->GetPedType() <= PEDTYPE_GANG10))
                            m_Topic = CGeneral::GetRandomNumberInRange(8, 10);
                        else
                            m_Topic = CGeneral::GetRandomNumberInRange(0, 7);

                        if (pPed->m_PedSpeechAudioEntity.WillPedChatAboutTopic(m_Topic))
                        {
                            switch (m_Topic)
                            {
                            case 0:
                                if (pLastVehicle &&
                                    (pLastVehicle->GetPosition() - pPed->GetPosition()).Magnitude2D() < 20.0f)
                                {
                                    switch (
                                        ((CVehicleModelInfo *)CModelInfo::GetModelInfo(pLastVehicle->GetModelIndex()))
                                            ->GetVehicleList())
                                    {
                                    case 2:
                                    case 3:
                                    case 9:
                                        if (pLastVehicle->m_nHealth > 800.0f)
                                        {
                                            if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                            {
                                                m_bPositiveOpening = true;
                                                pPed->Say(CONTEXT_GLOBAL_CONV_LIKE_CAR, 0, 1.0f, true, false, false);
                                                bConversationStarted = true;
                                            }
                                        }
                                        break;
                                    case 1:
                                    case 4:
                                    case 5:
                                    case 6:
                                        if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                        {
                                            m_bPositiveOpening = false;
                                            pPed->Say(CONTEXT_GLOBAL_CONV_DISL_CAR, 0, 1.0f, true, false, false);
                                            bConversationStarted = true;
                                        }
                                        break;
                                    }
                                }
                                break;
                            case 1:
                            {
                                Int32 RespectForClothes = CStats::GetStatValue(RESPECT_CLOTHES) + (pPed->RandomSeed & 511) + -256.0f;
                                if (RespectForClothes > 500)
                                {
                                    if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                    {
                                        m_bPositiveOpening = true;
                                        pPed->Say(CONTEXT_GLOBAL_CONV_LIKE_CLOTHES, 0, 1.0f, true, false, false);
                                        bConversationStarted = true;
                                    }
                                }
                                else if (RespectForClothes < 150)
                                {
                                    if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                    {
                                        m_bPositiveOpening = false;
                                        pPed->Say(CONTEXT_GLOBAL_CONV_DISL_CLOTHES, 0, 1.0f, true, false, false);
                                        bConversationStarted = true;
                                    }
                                }
                                break;
                            }
                            case 2:
                            {
                                Int32 RespectForHair = CStats::GetStatValue(RESPECT_CLOTHES) + (pPed->RandomSeed & 511) + -256.0f;
                                if (FindPlayerPed()->GetPlayerData()->m_pClothes->HasVisibleNewHairCut(0))
                                {
                                    if (RespectForHair > 500)
                                    {
                                        if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                        {
                                            m_bPositiveOpening = true;
                                            pPed->Say(CONTEXT_GLOBAL_CONV_LIKE_HAIR, 0, 1.0f, true, false, false);
                                            bConversationStarted = true;
                                        }
                                    }
                                    else if (RespectForHair < 150 || CStats::GetStatValue(HAIRDRESSING_BUDGET) < 5.0f)
                                    {
                                        if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                        {
                                            m_bPositiveOpening = false;
                                            pPed->Say(CONTEXT_GLOBAL_CONV_DISL_HAIR, 0, 1.0f, true, false, false);
                                            bConversationStarted = true;
                                        }
                                    }
                                }
                                break;
                            }
                            case 3:
                            {
                                Int32 Muscle = CStats::GetStatValue(BODY_MUSCLE) + (pPed->RandomSeed & 255) + -128.0f;
                                Int32 Weight = CStats::GetStatValue(FAT) + (pPed->RandomSeed & 255) + -128.0f;
                                if (Muscle > 400 && Weight < 250)
                                {
                                    if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                    {
                                        m_bPositiveOpening = true;
                                        pPed->Say(CONTEXT_GLOBAL_CONV_LIKE_PHYS, 0, 1.0f, true, false, false);
                                        bConversationStarted = true;
                                    }
                                }
                                else if (Muscle - Weight < 200 && Weight > 500)
                                {
                                    if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                    {
                                        m_bPositiveOpening = false;
                                        pPed->Say(CONTEXT_GLOBAL_CONV_DISL_PHYS, 0, 1.0f, true, false, false);
                                        bConversationStarted = true;
                                    }
                                }
                                break;
                            }
                            case 4:
                            {
                                Int32 RespectForShoes = CStats::GetStatValue(RESPECT_CLOTHES) + (pPed->RandomSeed & 1023) + -512.0f;
                                if (RespectForShoes > 700)
                                {
                                    if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                    {
                                        m_bPositiveOpening = true;
                                        pPed->Say(CONTEXT_GLOBAL_CONV_LIKE_SHOES, 0, 1.0f, true, false, false);
                                        bConversationStarted = true;
                                    }
                                }
                                else if (RespectForShoes < 300)
                                {
                                    if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                    {
                                        m_bPositiveOpening = false;
                                        pPed->Say(CONTEXT_GLOBAL_CONV_DISL_SHOES, 0, 1.0f, true, false, false);
                                        bConversationStarted = true;
                                    }
                                }
                                break;
                            }
                            case 5:
                            {
                                Int32 RespectForSmell = CStats::GetStatValue(SEX_APPEAL) + (pPed->RandomSeed & 511) + -256.0f;
                                if (RespectForSmell > 700)
                                {
                                    if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                    {
                                        m_bPositiveOpening = true;
                                        pPed->Say(CONTEXT_GLOBAL_CONV_LIKE_SMELL, 0, 1.0f, true, false, false);
                                        bConversationStarted = true;
                                    }
                                }
                                else if (RespectForSmell < 300)
                                {
                                    if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                    {
                                        m_bPositiveOpening = false;
                                        pPed->Say(CONTEXT_GLOBAL_CONV_DISL_SMELL, 0, 1.0f, true, false, false);
                                        bConversationStarted = true;
                                    }
                                }
                                break;
                            }
                            case 6:
                                if (FindPlayerPed()->GetPlayerData()->m_pClothes->HasVisibleTattoo())
                                {
                                    Int32 RespectForTattoo = CGeneral::GetRandomNumberInRange(0, 1000);
                                    if (RespectForTattoo > 700)
                                    {
                                        if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                        {
                                            m_bPositiveOpening = true;
                                            pPed->Say(CONTEXT_GLOBAL_CONV_LIKE_TATTOO, 0, 1.0f, true, false, false);
                                            bConversationStarted = true;
                                        }
                                    }
                                    else if (RespectForTattoo < 300)
                                    {
                                        if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                        {
                                            m_bPositiveOpening = false;
                                            pPed->Say(CONTEXT_GLOBAL_CONV_DISL_TATTOO, 0, 1.0f, true, false, false);
                                            bConversationStarted = true;
                                        }
                                    }
                                }
                                break;
                            case 7:
                                if (CWeather::Wind < 0.1f)
                                {
                                    if (CClock::GetGameClockHours() < 20 && CClock::GetGameClockHours() > 6)
                                    {
                                        if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                        {
                                            m_bPositiveOpening = true;
                                            pPed->Say(CONTEXT_GLOBAL_CONV_LIKE_WEATHER, 0, 1.0f, true, false, false);
                                            bConversationStarted = true;
                                        }
                                    }
                                }
                                else if (CWeather::Wind > 0.5f)
                                {
                                    if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                    {
                                        m_bPositiveOpening = false;
                                        pPed->Say(CONTEXT_GLOBAL_CONV_DISL_WEATHER, 0, 1.0f, true, false, false);
                                        bConversationStarted = true;
                                    }
                                }
                                break;
                            case 8:
                                if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                {
                                    pPed->Say(CONTEXT_GLOBAL_WHERE_YOU_FROM, 0, 1.0f, true, false, false);
                                    m_bPositiveOpening = true;
                                    bConversationStarted = true;
                                }
                                break;
                            case 9:
                                if (CAEPedSpeechAudioEntity::RequestPlayerConversation(pPed))
                                {
                                    pPed->Say(CONTEXT_GLOBAL_GANGBANG, 0, 1.0f, true, false, false);
                                    m_bPositiveOpening = true;
                                    bConversationStarted = true;
                                }
                                break;
                            }

                            if (bConversationStarted)
                            {
                                m_State = P2PSTATE_PEDHASOPENED;
                                m_pPed = pPed;
                                m_pPed->RegisterReference((CEntity **)&m_pPed);
                                m_StartTime = m_TimeOfLastPlayerConversation = CTimer::GetTimeInMilliseconds();
                                pPed->DisablePedSpeech(false);
                                g_ikChainMan.LookAt("Ped2Pl_Conversation", pPed, pPlayerPed, 100000, 5, NULL, false,
                                                    0.25f, 500, 8, false);
                                g_ikChainMan.LookAt("Ped2Pl_ConversationP", pPlayerPed, pPed, 100000, 5, NULL, false,
                                                    0.25f, 500, 8, false);
                                return;
                            }

                            if ((CGeneral::GetRandomNumber() & 4095) == 3)
                            {
                                pPed->Say(CONTEXT_GLOBAL_EYEING_PLAYER, 0, 1.0f, false, false, false);
                                return;
                            }
                        }
                    }
                }
            }
        }
        break;
    case P2PSTATE_PEDHASOPENED:
        if (m_pPed == NULL)
        {
            m_State = P2PSTATE_INACTIVE;
            CAEPedSpeechAudioEntity::ReleasePlayerConversation();
            if (g_ikChainMan.IsLooking(pPlayerPed))
            {
                g_ikChainMan.AbortLookAt(pPlayerPed);
            }
        }
        else if (CTimer::GetTimeInMilliseconds() > m_StartTime + 4000)
        {
            m_State = P2PSTATE_INACTIVE;
            CAEPedSpeechAudioEntity::ReleasePlayerConversation();
            m_pPed->EnablePedSpeech();
            if (g_ikChainMan.IsLooking(pPlayerPed))
            {
                g_ikChainMan.AbortLookAt(pPlayerPed);
            }
            if (g_ikChainMan.IsLooking(m_pPed))
            {
                g_ikChainMan.AbortLookAt(m_pPed);
                if (m_bPositiveOpening)
                    m_pPed->Say(CONTEXT_GLOBAL_CONV_IGNORED, 0, 1.0f, false, false, false);
            }
        }
        else if (CPad::GetPad(0)->ConversationYesJustDown())
        {
            if (m_bPositiveOpening)
            {
                switch (m_Topic)
                {
                case 0:
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_CAR_REPLY, 0, 1.0f, true, false, false);
                    break;
                case 1:
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_CLOTHES_REPLY, 0, 1.0f, true, false, false);
                    break;
                case 2:
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_HAIR_REPLY, 0, 1.0f, true, false, false);
                    break;
                case 3:
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_PHYS_REPLY, 0, 1.0f, true, false, false);
                    break;
                case 4:
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_SHOES_REPLY, 0, 1.0f, true, false, false);
                    break;
                case 5:
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_SMELL_REPLY, 0, 1.0f, true, false, false);
                    break;
                case 6:
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_TATTOO_REPLY, 0, 1.0f, true, false, false);
                    break;
                case 7:
                    pPlayerPed->Say(CONTEXT_GLOBAL_WEATHER_LIKE_REPLY, 0, 1.0f, true, false, false);
                    break;
                case 8:
                    pPlayerPed->Say(CONTEXT_GLOBAL_WHERE_YOU_FROM_POS, 0, 1.0f, true, false, false);
                    if (CGeneral::GetRandomNumberInRange(0, 100) < 75)
                    {
                        CTaskComplexSequence *pSeq = new CTaskComplexSequence();
                        pSeq->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
                        pSeq->AddTask(new CTaskComplexKillPedOnFoot(pPlayerPed, -1, 0, 0, 0, 0));
                        CEventScriptCommand event(TASK_PRIORITY_PRIMARY, pSeq, false);
                        m_pPed->GetPedIntelligence()->AddEvent(event, false);
                    }
                    EndConversation();
                    return;
                case 9:
                    pPlayerPed->Say(CONTEXT_GLOBAL_GANGBANG_YES, 0, 1.0f, true, false, false);
                    if (CGeneral::GetRandomNumberInRange(0, 100) < 75)
                    {
                        CTaskComplexSequence *pSeq = new CTaskComplexSequence();
                        pSeq->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
                        pSeq->AddTask(new CTaskComplexKillPedOnFoot(pPlayerPed, -1, 0, 0, 0, 0));
                        CEventScriptCommand event(TASK_PRIORITY_PRIMARY, pSeq, false);
                        m_pPed->GetPedIntelligence()->AddEvent(event, false);
                    }
                    EndConversation();
                    return;
                }
            }
            else
            {
                if (CPedType::IsFemaleType(m_pPed->GetPedType()))
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_DISMISS_FEMALE, 0, 1.0f, true, false, false);
                else
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_DISMISS_MALE, 0, 1.0f, true, false, false);
            }
            m_State = P2PSTATE_WAITINGTOFINISH;
            m_StartTime = CTimer::GetTimeInMilliseconds();
        }
        else if (CPad::GetPad(0)->ConversationNoJustDown())
        {
            if (m_bPositiveOpening)
            {
                switch (m_Topic)
                {
                case 8:
                    pPlayerPed->Say(CONTEXT_GLOBAL_WHERE_YOU_FROM_NEG, 0, 1.0f, true, false, false);
                    EndConversation();
                    return;
                case 9:
                    pPlayerPed->Say(CONTEXT_GLOBAL_GANGBANG_NO, 0, 1.0f, true, false, false);
                    EndConversation();
                    return;
                default:
                    if (CPedType::IsFemaleType(m_pPed->GetPedType()))
                        pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_DISMISS_FEMALE, 0, 1.0f, true, false, false);
                    else
                        pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_DISMISS_MALE, 0, 1.0f, true, false, false);
                    m_State = P2PSTATE_WAITINGFORFINALWORD;
                    m_StartTime = CTimer::GetTimeInMilliseconds();
                    break;
                }
            }
            else
            {
                if (CPedType::IsFemaleType(m_pPed->GetPedType()))
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_NEGATIVE_FEMALE, 0, 1.0f, true, false, false);
                else
                    pPlayerPed->Say(CONTEXT_GLOBAL_LIKE_NEGATIVE_MALE, 0, 1.0f, true, false, false);

                if (m_pPed->GetPedType() != PEDTYPE_GANG2)
                {
                    if (CGeneral::GetRandomNumberInRange(0, 100) < 40)
                    {
                        CTaskComplexSequence *pSeq = new CTaskComplexSequence();
                        pSeq->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
                        pSeq->AddTask(new CTaskComplexKillPedOnFoot(pPlayerPed, -1, 0, 0, 0, 0));
                        CEventScriptCommand event(TASK_PRIORITY_PRIMARY, pSeq, false);
                        m_pPed->GetPedIntelligence()->AddEvent(event, false);
                    }
                }
                m_State = P2PSTATE_WAITINGTOFINISH;
                m_StartTime = CTimer::GetTimeInMilliseconds();
            }
        }
        break;
    case P2PSTATE_WAITINGFORFINALWORD:
        if (m_pPed == NULL)
        {
            m_State = P2PSTATE_INACTIVE;
            CAEPedSpeechAudioEntity::ReleasePlayerConversation();
            if (g_ikChainMan.IsLooking(pPlayerPed))
            {
                g_ikChainMan.AbortLookAt(pPlayerPed);
            }
        }
        else if (CTimer::GetTimeInMilliseconds() > m_StartTime + 3000)
        {
            if (!m_pPed->GetPedTalking())
            {
                m_pPed->Say(CONTEXT_GLOBAL_LIKE_DISMISS_REPLY, 0, 1.0f, true, false, false);
                m_State = P2PSTATE_WAITINGTOFINISH;
                m_StartTime = CTimer::GetTimeInMilliseconds();
            }
        }
        break;
    case P2PSTATE_WAITINGTOFINISH:
        if (CTimer::GetTimeInMilliseconds() > m_StartTime + 2500 || m_pPed == NULL)
        {
            EndConversation();
        }
        break;
    }
}

void CPedToPlayerConversations::EndConversation()
{
    CPed *pPlayerPed = FindPlayerPed();

    m_State = P2PSTATE_INACTIVE;
    CAEPedSpeechAudioEntity::ReleasePlayerConversation();
    if (m_pPed)
        m_pPed->EnablePedSpeech();

    if (g_ikChainMan.IsLooking(pPlayerPed))
    {
        g_ikChainMan.AbortLookAt(pPlayerPed);
    }

    if (m_pPed && g_ikChainMan.IsLooking(m_pPed))
    {
        g_ikChainMan.AbortLookAt(m_pPed);
    }
}

Bool8 CPed::PedIsInvolvedInConversation()
{
    if (this == CPedToPlayerConversations::m_pPed)
        return true;
    return false;
}

// a near jne after GetTaskFighting, where a short one reaches: the rest is right. Bool8, like PedIsInvolvedInConversation,
// where Android has bool: IsPlayerInPositionForConversation returns its result through test al, al; setne al
Bool8 CPed::PedIsReadyForConversation(bool bRandomConversation)
{
    if (m_nPedFlags.bInVehicle || GetPedIntelligence()->GetTaskFighting())
        return false;

    if (bRandomConversation && FindPlayerPed()->GetWantedLevel())
        return false;

    if (GetMoveState() == PEDMOVE_JOG || GetMoveState() == PEDMOVE_RUN || GetMoveState() == PEDMOVE_SPRINT)
        return false;

    if (GetCharCreatedBy() != MISSION_CHAR)
    {
        if (GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_PARTNER_CHAT) ||
            GetPedIntelligence()->GetEventOfType(CEventTypes::EVENT_CHAT_PARTNER))
            return false;
    }

    return true;
}

// Unlike Android, the current node is copied from the first node's member once that is stored
void CConversations::DoneSettingUpConversation(bool bSuppressSubtitles)
{
    for (Int32 Node = 0; Node < m_SettingUpConversationNumNodes; Node++)
    {
        m_aTempNodes[Node].m_NodeYes = m_aTempNodes[Node].m_NodeNo = -1;
        for (Int32 LinkNode = 0; LinkNode < m_SettingUpConversationNumNodes; LinkNode++)
        {
            if (!strcmp(m_aTempNodes[Node].m_NameNodeYes, m_aTempNodes[LinkNode].m_Name))
            {
                m_aTempNodes[Node].m_NodeYes = LinkNode;
            }
            if (!strcmp(m_aTempNodes[Node].m_NameNodeNo, m_aTempNodes[LinkNode].m_Name))
            {
                m_aTempNodes[Node].m_NodeNo = LinkNode;
            }
        }
    }

    CConversationForPed *pConv = FindFreeConversationSlot();

    for (Int32 Node = 0; Node < m_SettingUpConversationNumNodes; Node++)
    {
        m_aTempNodes[Node].m_FinalSlot = FindFreeNodeSlot();
    }

    for (Int32 Node = 0; Node < m_SettingUpConversationNumNodes; Node++)
    {
        strcpy(m_aNodes[m_aTempNodes[Node].m_FinalSlot].m_Name, m_aTempNodes[Node].m_Name);
        if (m_aTempNodes[Node].m_NodeYes >= 0)
        {
            m_aNodes[m_aTempNodes[Node].m_FinalSlot].m_NodeYes = m_aTempNodes[m_aTempNodes[Node].m_NodeYes].m_FinalSlot;
        }
        else
        {
            m_aNodes[m_aTempNodes[Node].m_FinalSlot].m_NodeYes = -1;
        }

        if (m_aTempNodes[Node].m_NodeNo >= 0)
        {
            m_aNodes[m_aTempNodes[Node].m_FinalSlot].m_NodeNo = m_aTempNodes[m_aTempNodes[Node].m_NodeNo].m_FinalSlot;
        }
        else
        {
            m_aNodes[m_aTempNodes[Node].m_FinalSlot].m_NodeNo = -1;
        }

        m_aNodes[m_aTempNodes[Node].m_FinalSlot].m_Speech = m_aTempNodes[Node].m_Speech;
        m_aNodes[m_aTempNodes[Node].m_FinalSlot].m_SpeechY = m_aTempNodes[Node].m_SpeechY;
        m_aNodes[m_aTempNodes[Node].m_FinalSlot].m_SpeechN = m_aTempNodes[Node].m_SpeechN;
    }

    pConv->m_FirstNode = m_aTempNodes[0].m_FinalSlot;
    pConv->m_CurrentNode = pConv->m_FirstNode;
    pConv->m_pPed = m_pSettingUpConversationPed;
    REGISTER_REFERENCE(pConv->m_pPed, (CEntity **)&pConv->m_pPed);
    pConv->m_LastChange = CTimer::GetTimeInMilliseconds();
    pConv->m_LastTimeWeWereCloseEnough = 0;
    pConv->m_bEnabled = true;
    pConv->m_bSuppressSubtitles = bSuppressSubtitles;
    pConv->m_Status = CConversationForPed::STATUS_INACTIVE;

    m_SettingUpConversationNumNodes = 0;
    m_bSettingUpConversation = false;
}

// SecuROM moved it: dual, as VC10 gives Steam's bytes. The two tests are separate returns: one combined condition, or the
// body inside an if, puts the return false after everything, where both compilers put it before the found pointer's block
bool CConversations::IsConversationAtNode(char *pName, CPed *pPed)
{
    CConversationForPed *pConv = FindConversationForPed(pPed);

    if (pConv->m_CurrentNode < 0)
        return false;
    if (pConv->m_Status == CConversationForPed::STATUS_PLAYER_SPEAKING)
        return false;

    MakeUpperCase(pName);
    return strcmp(pName, m_aNodes[pConv->m_CurrentNode].m_Name) == 0;
}

// the bytes are right but for the padding, 3 nops in the original where cl gives lea ecx, [ecx]
bool CConversations::IsPlayerInPositionForConversation(CPed *pPed, bool bRandomConversation)
{
    CConversationForPed *pConv = FindConversationForPed(pPed);
    return pConv->IsPlayerInPositionForConversation(bRandomConversation);
}

// FAKEMATCH (#3818): libGTASA has no else here: DotPr is at function scope in its DWARF (282) and the tests after the
// distance test are at depth 1 (rows 282:28, 283:6, 287:6, 290:6). Without the else the function is 133 bytes off
// from +59, and its three inlined copies differ. The else after the distance test's return keeps its copy of return
// false there, which the next three tests jump back to, as the original has it. PC tests bRandomConversation without
// == true and the group size with >= 1
bool CConversationForPed::IsPlayerInPositionForConversation(bool bRandomConversation)
{
    float Dist = (FindPlayerCoors() - m_pPed->GetPosition()).Magnitude();

    if (Dist > 4.0f)
        return false;
    // FAKEMATCH (#3818): libGTASA's DWARF has DotPr at function scope, with no block, and its rows put every test
    // after it one tab shallower than this arm (Android's flat form, no else). An exact r15c splice of the flat form
    // reproduces the scope and 27 more columns, but cl 13 then lays out the Dist test differently (133 bytes differ).
    else
    {
        float DotPr = DotProduct(FindPlayerPed()->GetMatrix().GetForward(), m_pPed->GetMatrix().GetForward());
        if (DotPr > 0.0f)
            return false;

        if (FindPlayerPed()->GetMoveSpeed().Magnitude2D() > 0.01f)
            return false;

        if (m_pPed->pLastDamageEntity == FindPlayerPed() &&
            CTimer::GetTimeInMilliseconds() < m_pPed->LastDamagedTime + 6000)
            return false;

        if (bRandomConversation)
        {
            if (CPedGroups::ms_groups[FindPlayerPed()->GetPlayerData()->m_PlayerGroup]
                    .GetGroupMembership()
                    ->CountMembersExcludingLeader() >= 1)
                return false;
        }

        if (!FindPlayerPed()->PedIsReadyForConversation(bRandomConversation))
            return false;
        return m_pPed->PedIsReadyForConversation(bRandomConversation);
    }
}

// SecuROM moved it: dual, as VC10 gives Steam's bytes. m_LastTimeWeWereCloseEnough is stored once after the speaking
// branch and its else, where Android stores it in each. PC tests the status as PED_SPEAKING, WAITINGFORINPUT, INACTIVE,
// reads the pad before the node index, and drops Android's == true on IsPlayerInPositionForConversation and
// ConversationYesJustDown
void CConversationForPed::Update()
{
    if (m_pPed && m_bEnabled)
    {
        if (IsPlayerInPositionForConversation(false))
        {
            if (CTimer::GetTimeInMilliseconds() > m_LastTimeWeWereCloseEnough + 10000 ||
                (m_Status == STATUS_PLAYER_SPEAKING &&
                 (CTimer::GetTimeInMilliseconds() > m_LastChange + 4000 || CPad::GetPad(0)->ConversationNoJustDown() ||
                  CPad::GetPad(0)->ConversationYesJustDown())))
            {
                if (!m_bSuppressSubtitles)
                {
                    CMessages::ClearSmallMessagesOnly();
                    CMessages::AddMessageJumpQ(TheText.Get(CConversations::m_aNodes[m_CurrentNode].m_Name), 4000, 1,
                                               true);
                }
                if (CConversations::m_aNodes[m_CurrentNode].m_Speech > 0)
                    m_pPed->Say(CConversations::m_aNodes[m_CurrentNode].m_Speech, 0, 1.0f, false, false, false);
                if (CConversations::m_aNodes[m_CurrentNode].m_Speech < 0)
                    CConversations::AwkwardSay(-CConversations::m_aNodes[m_CurrentNode].m_Speech, m_pPed);
                m_Status = STATUS_PED_SPEAKING;
                m_LastChange = CTimer::GetTimeInMilliseconds();
            }
            else
            {
                if (CTimer::GetTimeInMilliseconds() > m_LastChange + 400 &&
                    (m_Status == STATUS_PED_SPEAKING || m_Status == STATUS_WAITINGFORINPUT ||
                     m_Status == STATUS_INACTIVE))
                {
                    if (CPad::GetPad(0)->ConversationNoJustDown() &&
                        CConversations::m_aNodes[m_CurrentNode].m_NodeNo >= 0)
                    {
                        if (!m_bSuppressSubtitles)
                        {
                            CMessages::ClearSmallMessagesOnly();
                            strcpy(gString, CConversations::m_aNodes[m_CurrentNode].m_Name);
                            strcat(gString, "N");
                            CMessages::AddMessageJumpQ(TheText.Get(gString), 4000, 3, true);
                        }
                        if (CConversations::m_aNodes[m_CurrentNode].m_SpeechN > 0)
                            FindPlayerPed()->Say(CConversations::m_aNodes[m_CurrentNode].m_SpeechN, 0, 1.0f, false,
                                                   false, false);
                        if (CConversations::m_aNodes[m_CurrentNode].m_SpeechN < 0)
                            CConversations::AwkwardSay(-CConversations::m_aNodes[m_CurrentNode].m_SpeechN,
                                                       FindPlayerPed());
                        m_CurrentNode = CConversations::m_aNodes[m_CurrentNode].m_NodeNo;
                        m_LastChange = CTimer::GetTimeInMilliseconds();
                        if (!m_bSuppressSubtitles)
                            CMessages::AddMessage(TheText.Get(CConversations::m_aNodes[m_CurrentNode].m_Name), 4000, 1,
                                                  true);
                        m_Status = STATUS_PLAYER_SPEAKING;
                    }
                    else if (CPad::GetPad(0)->ConversationYesJustDown() &&
                             CConversations::m_aNodes[m_CurrentNode].m_NodeYes >= 0)
                    {
                        if (!m_bSuppressSubtitles)
                        {
                            CMessages::ClearSmallMessagesOnly();
                            strcpy(gString, CConversations::m_aNodes[m_CurrentNode].m_Name);
                            strcat(gString, "Y");
                            CMessages::AddMessageJumpQ(TheText.Get(gString), 4000, 3, true);
                        }
                        if (CConversations::m_aNodes[m_CurrentNode].m_SpeechY > 0)
                            FindPlayerPed()->Say(CConversations::m_aNodes[m_CurrentNode].m_SpeechY, 0, 1.0f, false,
                                                   false, false);
                        if (CConversations::m_aNodes[m_CurrentNode].m_SpeechY < 0)
                            CConversations::AwkwardSay(-CConversations::m_aNodes[m_CurrentNode].m_SpeechY,
                                                       FindPlayerPed());
                        m_CurrentNode = CConversations::m_aNodes[m_CurrentNode].m_NodeYes;
                        m_LastChange = CTimer::GetTimeInMilliseconds();
                        if (!m_bSuppressSubtitles)
                            CMessages::AddMessage(TheText.Get(CConversations::m_aNodes[m_CurrentNode].m_Name), 4000, 1,
                                                  true);
                        m_Status = STATUS_PLAYER_SPEAKING;
                    }
                }
            }
            m_LastTimeWeWereCloseEnough = CTimer::GetTimeInMilliseconds();

            if (m_Status == STATUS_PED_SPEAKING && CTimer::GetTimeInMilliseconds() > m_LastChange + 4000)
            {
                m_Status = STATUS_WAITINGFORINPUT;
            }
        }
        else
        {
            m_Status = STATUS_INACTIVE;
        }
    }
    else
    {
        m_Status = STATUS_INACTIVE;
    }
}

// Equivalent: the crack rewrote the original's first `push 0` as a 5-byte push and padded with `mov esi, esi`
void CConversations::Update()
{
    // a negative speech ID is mission audio (AwkwardSay): load it, play it, and hold the conversations till it's done
    switch (m_AwkwardSayStatus)
    {
    case AWKWARDSAY_INACTIVE:
        break;
    case AWKWARDSAY_LOADING:
        if (AudioEngine.GetMissionAudioLoadingStatus(0) == 1)
        {
            AudioEngine.PlayLoadedMissionAudio(0);
            m_AwkwardSayStatus = AWKWARDSAY_PLAYING;
        }
        return;
    case AWKWARDSAY_PLAYING:
        if (!AudioEngine.IsMissionAudioSampleFinished(0))
            return;
        m_AwkwardSayStatus = AWKWARDSAY_INACTIVE;
        break;
    }

    for (Int32 C = 0; C < 14; C++)
    {
        m_aConversations[C].Update();
    }
}

// CCurves, Android's curves.cpp: this binary has its functions here, right after CConversations::Update

void CCurves::TestCurves()
{
}

float CCurves::DistForLineToCrossOtherLine(float LineBaseX, float LineBaseY, float LineDirX, float LineDirY,
                                           float OtherLineBaseX, float OtherLineBaseY, float OtherLineDirX,
                                           float OtherLineDirY)
{
    float Dist = (LineBaseX - OtherLineBaseX) * OtherLineDirY - (LineBaseY - OtherLineBaseY) * OtherLineDirX;
    float Dir = (LineDirX * OtherLineDirY - LineDirY * OtherLineDirX);

    if (Dir == 0.0f)
        return -1.0f;
    float DistOfCrossing = -Dist / Dir;

    return DistOfCrossing;
}

float CCurves::CalcSpeedVariationInBend(const CVector &startCoors, const CVector &endCoors, float StartDirX,
                                        float StartDirY, float EndDirX, float EndDirY)
{
    float ReturnVal; // unused: libGTASA's DWARF declares it (curves.cpp:245) with no location; the arms return

    float DotProduct = StartDirX * EndDirX + StartDirY * EndDirY;

    if (DotProduct <= 0.0f)
        return 0.3333333f;

    if (DotProduct > 0.7f)
    {
        float SideDist =
            CCollision::DistToMathematicalLine2D(endCoors.x, endCoors.y, EndDirX, EndDirY, startCoors.x, startCoors.y);
        float LengthDist = (startCoors - endCoors).Magnitude2D();
        float Fraction = SideDist / LengthDist;
        return Fraction * 0.3333333f;
    }

    return (1.0f - DotProduct / 0.7f) * 0.3333333f;
}

float CCurves::CalcSpeedScaleFactor(const CVector &startCoors, const CVector &endCoors, float StartDirX,
                                    float StartDirY, float EndDirX, float EndDirY)
{
    float SpeedVariation = CalcSpeedVariationInBend(startCoors, endCoors, StartDirX, StartDirY, EndDirX, EndDirY);
    float DistToPoint1 = DistForLineToCrossOtherLine(startCoors.x, startCoors.y, StartDirX, StartDirY, endCoors.x,
                                                     endCoors.y, EndDirX, EndDirY);
    float DistToPoint2 = DistForLineToCrossOtherLine(endCoors.x, endCoors.y, -EndDirX, -EndDirY, startCoors.x,
                                                     startCoors.y, StartDirX, StartDirY);
    float StraightDist1, StraightDist2, BendDist, BendDist_Time, BendDistOneSegment, TotalDist_Time;

    if (DistToPoint1 > 0.0f && DistToPoint2 > 0.0f)
    {
        BendDistOneSegment = CMaths::Min(DistToPoint1, DistToPoint2);
        BendDistOneSegment = CMaths::Min(5.0f, BendDistOneSegment);
        StraightDist1 = DistToPoint1 - BendDistOneSegment;
        StraightDist2 = DistToPoint2 - BendDistOneSegment;
        BendDist = BendDistOneSegment * 2.0f;
        BendDist_Time = BendDist;
    }
    else
    {
        // set here and not where they're declared, as Android has them: the original stores the zeros in this arm only
        StraightDist1 = 0.0f;
        StraightDist2 = 0.0f;
        BendDist = (startCoors - endCoors).Magnitude2D();
        BendDist_Time = BendDist / (1.0f - SpeedVariation);
    }

    TotalDist_Time = StraightDist1 + StraightDist2 + BendDist_Time;
    return TotalDist_Time;
}

// The blends are written with the b term first (`B * t + A * (1 - t)`), as cl evaluates operator+'s right operand first
// and the original works out the (1 - t) product first, and the bend arm's two sides go to CoorsOnLine1 and CoorsOnLine2
// before the blend, which is why they're function-scope locals. The brackets round CalcCorrectedDist's first argument
// place the call's argument pop and resultCoor's pointer load as the original schedules them (tiny6)
void CCurves::CalcCurvePoint(const CVector &startCoors, const CVector &endCoors, const CVector &startDir,
                             const CVector &endDir, float Time, Int32 TraverselTimeInMillis, CVector &resultCoor,
                             CVector &resultSpeed)
{
    Time = MAX(Time, 0.0f);
    Time = MIN(Time, 1.0f);

    float StraightDist1, StraightDist2, BendDist, BendDist_Time, CurrentDist_Time, Interpol,
          TotalDist_Time, OurTime;
    float BendDistOneSegment;
    CVector CoorsOnLine1, CoorsOnLine2;

    float SpeedVariation = CalcSpeedVariationInBend(startCoors, endCoors, startDir.x, startDir.y, endDir.x, endDir.y);

    float DistToPoint1 = DistForLineToCrossOtherLine(startCoors.x, startCoors.y, startDir.x, startDir.y, endCoors.x,
                                                     endCoors.y, endDir.x, endDir.y);

    float DistToPoint2 = DistForLineToCrossOtherLine(endCoors.x, endCoors.y, -endDir.x, -endDir.y, startCoors.x,
                                                     startCoors.y, startDir.x, startDir.y);

    if (DistToPoint1 > 0.0f && DistToPoint2 > 0.0f)
    {
        BendDistOneSegment = CMaths::Min(DistToPoint1, DistToPoint2);
        BendDistOneSegment = CMaths::Min(5.0f, BendDistOneSegment);
        StraightDist1 = DistToPoint1 - BendDistOneSegment;
        StraightDist2 = DistToPoint2 - BendDistOneSegment;

        BendDist = BendDistOneSegment * 2.0f;

        TotalDist_Time = StraightDist1 + BendDist + StraightDist2;

        CurrentDist_Time = Time * TotalDist_Time;

        if (CurrentDist_Time < StraightDist1)
        {
            resultCoor = startCoors + startDir * CurrentDist_Time;
        }
        else if (CurrentDist_Time < StraightDist1 + BendDist)
        {
            float BendInter = (CurrentDist_Time - StraightDist1) / BendDist;

            CVector BendStartCoors = startCoors + startDir * StraightDist1;
            CVector BendEndCoors = endCoors - endDir * StraightDist2;

            CoorsOnLine1 = BendStartCoors + startDir * BendInter * BendDistOneSegment;
            CoorsOnLine2 = BendEndCoors - endDir * (1.0f - BendInter) * BendDistOneSegment;
            resultCoor = CoorsOnLine2 * BendInter + CoorsOnLine1 * (1.0f - BendInter);
        }
        else
        {
            resultCoor = endCoors + endDir * (CurrentDist_Time - TotalDist_Time);
        }
    }
    else
    {
        BendDist = (startCoors - endCoors).Magnitude2D();
        BendDist_Time = BendDist / (1.0f - SpeedVariation);

        CurrentDist_Time = CalcCorrectedDist((Time * BendDist_Time), BendDist_Time, SpeedVariation, &Interpol);

        CoorsOnLine1 = startCoors + startDir * CurrentDist_Time;
        CoorsOnLine2 = endCoors + endDir * (CurrentDist_Time - BendDist);

        resultCoor = CoorsOnLine2 * Interpol + CoorsOnLine1 * (1.0f - Interpol);
        StraightDist2 = 0.0f;
        StraightDist1 = 0.0f;
    }

    resultSpeed.x = (startDir.x * (1.0f - Time) + endDir.x * Time) * (BendDist + StraightDist1 + StraightDist2) /
                    (TraverselTimeInMillis * 0.001f);
    resultSpeed.y = (startDir.y * (1.0f - Time) + endDir.y * Time) * (BendDist + StraightDist1 + StraightDist2) /
                    (TraverselTimeInMillis * 0.001f);
    resultSpeed.z = 0.0f;
}

float CCurves::CalcCorrectedDist(float Current, float Total, float SpeedVariation, float *pInterPol)
{
    float AverageSpeed = (1.0f - 2.0f * SpeedVariation + 1.0f) / 2.0f;

    float CorrectedDist = AverageSpeed * Current;

    if (Total < 0.00001f)
    {
        *pInterPol = 0.5f;
        return 0.0f;
    }

    // the original multiplies Total by 1/2pi before SpeedVariation: cl moves a constant factor of an ungrouped
    // product chain to the end, so Total / TWOPI was grouped in the source (#1594)
    CorrectedDist += (Total / TWOPI) * SpeedVariation * CMaths::Sin(Current * TWOPI / Total);
    *pInterPol = 0.5f - 0.5f * CMaths::Cos(Current / Total * PI);

    return CorrectedDist;
}
