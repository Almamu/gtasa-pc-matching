#include <string.h>
#include "conversations.h"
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
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"

void MakeUpperCase(char *pString);

// Android declares these in CPedToPlayerConversations. Here they stay out of the header: one more declaration there flips
// two reloads in cHandlingDataMgr::LoadHandlingData, which includes it (docs/symptoms)
enum
{
    P2PSTATE_INACTIVE,
    P2PSTATE_PEDHASOPENED,
    P2PSTATE_WAITINGFORFINALWORD,
    P2PSTATE_WAITINGTOFINISH,
};

CConversationNode CConversations::m_aNodes[50];
CTempConversationNode CConversations::m_aTempNodes[12];
CConversationForPed CConversations::m_aConversations[14];
bool CConversations::m_bSettingUpConversation;
CPed *CConversations::m_pSettingUpConversationPed;
Int32 CConversations::m_SettingUpConversationNumNodes;
Int32 CConversations::m_AwkwardSayStatus;
UInt32 CPedToPlayerConversations::m_State;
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
    m_LastTimeWeWereCloseEnough = 0;
    m_LastChange = 0;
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
    m_AwkwardSayStatus = 0;
}

void CConversations::AwkwardSay(Int32 WhatToSay, CPed *pSpeakingPed)
{
    AudioEngine.PreloadMissionAudio(0, (tAudioEvent)WhatToSay);

    AudioEngine.AttachMissionAudioToPed(0, pSpeakingPed);

    m_AwkwardSayStatus = 1;
}

void CConversations::StartSettingUpConversation(CPed *pPed)
{
    m_pSettingUpConversationPed = pPed;
    m_pSettingUpConversationPed->RegisterReference((CEntity **)&m_pSettingUpConversationPed);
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
    FindConversationForPed(pPed)->m_bEnabled = bEnable;
}

Int32 CConversations::GetConversationStatus(CPed *pPed)
{
    return FindConversationForPed(pPed)->m_Status;
}

bool CConversations::IsConversationGoingOn()
{
    for (Int32 C = 0; C < 14; C++)
    {
        if (m_aConversations[C].m_Status != 0)
            return true;
    }
    return false;
}

void CPedToPlayerConversations::Clear()
{
    if (m_State)
    {
        CAEPedSpeechAudioEntity::ReleasePlayerConversation();
        m_State = 0;
    }
    m_pPed = NULL;
    m_TimeOfLastPlayerConversation = 0;
}

void CPedToPlayerConversations::Update()
{
    CPed *pPlayerPed = FindPlayerPed(-1);
    static CVehicle *pLastVehicle;
    static Int32 RandomPed;

    if (FindPlayerVehicle(-1, false))
    {
        pLastVehicle = FindPlayerVehicle(-1, false);
        pLastVehicle->RegisterReference((CEntity **)&pLastVehicle);
    }

    // a random ped opens on a topic (m_Topic: 0 car, 1 clothes, 2 hair, 3 physique, 4 shoes, 5 smell, 6 tattoo,
    // 7 weather, 8 where you're from, 9 gang bang, the order of the CONV_LIKE/CONV_DISL contexts), the player answers
    // yes or no, and the ped has the last word
    switch (m_State)
    {
    case P2PSTATE_INACTIVE:
        if (CTimer::GetTimeInMilliseconds() > m_TimeOfLastPlayerConversation + 30000 && !FindPlayerVehicle(-1, false) &&
            FindPlayerPed(-1)->GetWantedLevel() == 0 && !CConversations::IsConversationGoingOn() &&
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
                    if ((pPed->GetPosition() - FindPlayerCoors(-1)).Magnitude() < 7.0f)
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
                                Int32 RespectForClothes = CStats::GetStatValue(66) + (pPed->RandomSeed & 511) + -256.0f;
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
                                Int32 RespectForHair = CStats::GetStatValue(66) + (pPed->RandomSeed & 511) + -256.0f;
                                if (FindPlayerPed(-1)->GetPlayerData()->m_pClothes->HasVisibleNewHairCut(0))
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
                                    else if (RespectForHair < 150 || CStats::GetStatValue(31) < 5.0f)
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
                                Int32 Muscle = CStats::GetStatValue(23) + (pPed->RandomSeed & 255) + -128.0f;
                                Int32 Weight = CStats::GetStatValue(21) + (pPed->RandomSeed & 255) + -128.0f;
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
                                Int32 RespectForShoes = CStats::GetStatValue(66) + (pPed->RandomSeed & 1023) + -512.0f;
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
                                Int32 RespectForSmell = CStats::GetStatValue(25) + (pPed->RandomSeed & 511) + -256.0f;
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
                                if (FindPlayerPed(-1)->GetPlayerData()->m_pClothes->HasVisibleTattoo())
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
                g_ikChainMan.AbortLookAt(pPlayerPed, 250);
            }
        }
        else if (CTimer::GetTimeInMilliseconds() > m_StartTime + 4000)
        {
            m_State = P2PSTATE_INACTIVE;
            CAEPedSpeechAudioEntity::ReleasePlayerConversation();
            m_pPed->EnablePedSpeech();
            if (g_ikChainMan.IsLooking(pPlayerPed))
            {
                g_ikChainMan.AbortLookAt(pPlayerPed, 250);
            }
            if (g_ikChainMan.IsLooking(m_pPed))
            {
                g_ikChainMan.AbortLookAt(m_pPed, 250);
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
                        CEventScriptCommand event(TASK_PRIMARY_PRIMARY, pSeq, false);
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
                        CEventScriptCommand event(TASK_PRIMARY_PRIMARY, pSeq, false);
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
                        CEventScriptCommand event(TASK_PRIMARY_PRIMARY, pSeq, false);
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
                g_ikChainMan.AbortLookAt(pPlayerPed, 250);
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
    CPed *pPlayerPed = FindPlayerPed(-1);

    m_State = 0;
    CAEPedSpeechAudioEntity::ReleasePlayerConversation();
    if (m_pPed)
        m_pPed->EnablePedSpeech();

    if (g_ikChainMan.IsLooking(pPlayerPed))
    {
        g_ikChainMan.AbortLookAt(pPlayerPed, 250);
    }

    if (m_pPed && g_ikChainMan.IsLooking(m_pPed))
    {
        g_ikChainMan.AbortLookAt(m_pPed, 250);
    }
}

Bool8 CPed::PedIsInvolvedInConversation()
{
    return this == CPedToPlayerConversations::m_pPed;
}

// a near jne after GetTaskFighting, where a short one reaches: the rest is right. Bool8, like PedIsInvolvedInConversation,
// where Android has bool: IsPlayerInPositionForConversation returns its result through test al, al; setne al
Bool8 CPed::PedIsReadyForConversation(bool bRandomConversation)
{
    if (m_nPedFlags.bInVehicle || GetPedIntelligence()->GetTaskFighting())
        return false;

    if (bRandomConversation && FindPlayerPed(-1)->GetWantedLevel())
        return false;

    if (GetMoveState() == PEDMOVE_JOG || GetMoveState() == PEDMOVE_RUN || GetMoveState() == PEDMOVE_SPRINT)
        return false;

    if (CharCreatedBy != MISSION_CHAR)
    {
        if (GetPedIntelligence()->FindTaskByType(1204) ||
            GetPedIntelligence()->GetEventOfType(19))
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
    pConv->m_pPed->RegisterReference((CEntity **)&pConv->m_pPed);
    pConv->m_LastChange = CTimer::GetTimeInMilliseconds();
    pConv->m_LastTimeWeWereCloseEnough = 0;
    pConv->m_bEnabled = true;
    pConv->m_bSuppressSubtitles = bSuppressSubtitles;
    pConv->m_Status = 0;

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
    if (pConv->m_Status == 1)
        return false;

    MakeUpperCase(pName);
    return strcmp(pName, m_aNodes[pConv->m_CurrentNode].m_Name) == 0;
}

// the bytes are right but for the padding, 3 nops in the original where cl gives lea ecx, [ecx]
bool CConversations::IsPlayerInPositionForConversation(CPed *pPed, bool bRandomConversation)
{
    return FindConversationForPed(pPed)->IsPlayerInPositionForConversation(bRandomConversation);
}

// The else after the distance test's return keeps its copy of return false there, which the next three tests jump
// back to, as the original has it. PC tests bRandomConversation without == true and the group size with >= 1
bool CConversationForPed::IsPlayerInPositionForConversation(bool bRandomConversation)
{
    float Dist = (FindPlayerCoors(-1) - m_pPed->GetPosition()).Magnitude();

    if (Dist > 4.0f)
        return false;
    else
    {
        float DotPr = DotProduct(FindPlayerPed(-1)->GetMatrix().GetForward(), m_pPed->GetMatrix().GetForward());
        if (DotPr > 0.0f)
            return false;

        if (FindPlayerPed(-1)->GetMoveSpeed().Magnitude2D() > 0.01f)
            return false;

        if (m_pPed->pLastDamageEntity == FindPlayerPed(-1) &&
            CTimer::GetTimeInMilliseconds() < m_pPed->LastDamagedTime + 6000)
            return false;

        if (bRandomConversation)
        {
            if (CPedGroups::ms_groups[FindPlayerPed(-1)->GetPlayerData()->m_PlayerGroup]
                    .GetGroupMembership()
                    ->CountMembersExcludingLeader() >= 1)
                return false;
        }

        if (!FindPlayerPed(-1)->PedIsReadyForConversation(bRandomConversation))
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
                            FindPlayerPed(-1)->Say(CConversations::m_aNodes[m_CurrentNode].m_SpeechN, 0, 1.0f, false,
                                                   false, false);
                        if (CConversations::m_aNodes[m_CurrentNode].m_SpeechN < 0)
                            CConversations::AwkwardSay(-CConversations::m_aNodes[m_CurrentNode].m_SpeechN,
                                                       FindPlayerPed(-1));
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
                            FindPlayerPed(-1)->Say(CConversations::m_aNodes[m_CurrentNode].m_SpeechY, 0, 1.0f, false,
                                                   false, false);
                        if (CConversations::m_aNodes[m_CurrentNode].m_SpeechY < 0)
                            CConversations::AwkwardSay(-CConversations::m_aNodes[m_CurrentNode].m_SpeechY,
                                                       FindPlayerPed(-1));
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
    case 0:
        break;
    case 1:
        if (AudioEngine.GetMissionAudioLoadingStatus(0) == 1)
        {
            AudioEngine.PlayLoadedMissionAudio(0);
            m_AwkwardSayStatus = 2;
        }
        return;
    case 2:
        if (!AudioEngine.IsMissionAudioSampleFinished(0))
            return;
        m_AwkwardSayStatus = 0;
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
    float Dir;
    float Dist;
    float DistOfCrossing;

    Dist = (LineBaseX - OtherLineBaseX) * OtherLineDirY - (LineBaseY - OtherLineBaseY) * OtherLineDirX;
    Dir = LineDirX * OtherLineDirY - LineDirY * OtherLineDirX;

    if (Dir == 0.0f)
        return -1.0f;
    DistOfCrossing = -Dist / Dir;

    return DistOfCrossing;
}

float CCurves::CalcSpeedVariationInBend(const CVector &startCoors, const CVector &endCoors, float StartDirX,
                                        float StartDirY, float EndDirX, float EndDirY)
{
    float DotProduct;
    float ReturnVal;

    DotProduct = StartDirX * EndDirX + StartDirY * EndDirY;

    if (DotProduct <= 0.0f)
        ReturnVal = 0.3333333f;
    else if (DotProduct > 0.7f)
    {
        float SideDist =
            CCollision::DistToMathematicalLine2D(endCoors.x, endCoors.y, EndDirX, EndDirY, startCoors.x, startCoors.y);
        float LengthDist = (startCoors - endCoors).Magnitude2D();
        float Fraction = SideDist / LengthDist;
        ReturnVal = Fraction * 0.3333333f;
    }
    else
    {
        ReturnVal = (1.0f - DotProduct / 0.7f) * 0.3333333f;
    }

    return ReturnVal;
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

#ifdef NONMATCHING
// (na5, 2026-11-12) Still 11 bytes. The `add esp, 10h` is the call's argument pop, which cl defers and the scheduler
// places: a scratch file with this function alone gives the same two swaps, so nothing else in conversations.cpp is
// involved, and 1-11 extern or 1-6 function declarations at the top don't move it. No change: parentheses round each of
// the 17 operands of the last arm in turn, the zero stores chained or in five other places (all others 300-1000 bytes
// off), the CoorsOnLine1/2 sums in all 16 operand orders, `BendDist_Time * Time`, `CCurves::CalcCorrectedDist`, the
// locals' declaration order (CoorsOnLine1/2 first or swapped, Interpol last or alone, Android's unused OurTime). Worse:
// Android's zero initialisers (852), CoorsOnLine2 first (809), the sums or the blend as `+=` (807-872), the blend in
// Android's order with any zero placement (805-873).
// (na2, 2026-11-12) 11 bytes, two scheduling swaps in the last arm: after the call to CalcCorrectedDist the original
// has `fld st(0); fmul [edi]; add esp, 10h` where this pops the arguments first, and it loads resultCoor's pointer
// (`mov edx, [esp + 60h]`) one fmul earlier. What got it from 815 bytes: the blends written with the b term first
// (`B * t + A * (1 - t)`, as cl evaluates operator+'s right operand first and the original works out the (1 - t)
// product first), and the bend arm's two sides assigned to CoorsOnLine1 and CoorsOnLine2 before the blend, which is
// why they're function-scope locals. Tried without change: the draft after CalcCorrectedDist; worse: CoorsOnLine1/2
// block-scoped in the last arm (21), the float-first products there (181), the two zero stores the other way (1037).
void CCurves::CalcCurvePoint(const CVector &startCoors, const CVector &endCoors, const CVector &startDir,
                             const CVector &endDir, float Time, Int32 TraverselTimeInMillis, CVector &resultCoor,
                             CVector &resultSpeed)
{
    Time = Time > 0.0f ? Time : 0.0f;
    Time = Time < 1.0f ? Time : 1.0f;

    float StraightDist1, StraightDist2, BendDist, BendDist_Time, CurrentDist_Time, Interpol,
          TotalDist_Time;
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
            resultCoor = startDir * CurrentDist_Time + startCoors;
        }
        else if (CurrentDist_Time < StraightDist1 + BendDist)
        {
            float BendInter = (CurrentDist_Time - StraightDist1) / BendDist;

            CVector BendStartCoors = startDir * StraightDist1 + startCoors;
            CVector BendEndCoors = endCoors - endDir * StraightDist2;

            CoorsOnLine1 = BendStartCoors + startDir * BendInter * BendDistOneSegment;
            CoorsOnLine2 = BendEndCoors - endDir * (1.0f - BendInter) * BendDistOneSegment;
            resultCoor = CoorsOnLine2 * BendInter + CoorsOnLine1 * (1.0f - BendInter);
        }
        else
        {
            resultCoor = endDir * (CurrentDist_Time - TotalDist_Time) + endCoors;
        }
    }
    else
    {
        BendDist = (startCoors - endCoors).Magnitude2D();
        BendDist_Time = BendDist / (1.0f - SpeedVariation);

        CurrentDist_Time = CalcCorrectedDist(Time * BendDist_Time, BendDist_Time, SpeedVariation, &Interpol);

        CoorsOnLine1 = startDir * CurrentDist_Time + startCoors;
        CoorsOnLine2 = endDir * (CurrentDist_Time - BendDist) + endCoors;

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
#endif

float CCurves::CalcCorrectedDist(float Current, float Total, float SpeedVariation, float *pInterPol)
{
    float AverageSpeed;
    float CorrectedDist;

    AverageSpeed = (1.0f - 2.0f * SpeedVariation + 1.0f) / 2.0f;

    if (Total < 0.00001f)
    {
        *pInterPol = 0.5f;
        CorrectedDist = 0.0f;
    }
    else
    {
        // FAKEMATCH (#1594): the original works out *pInterPol first, and Total / TWOPI as one factor; the order of the
        // sine term's factors is the one that gave it
        *pInterPol = 0.5f - 0.5f * CMaths::Cos(Current / Total * PI);
        CorrectedDist = AverageSpeed * Current;
        CorrectedDist += SpeedVariation * (Total / TWOPI) * CMaths::Sin(Current / Total * TWOPI);
    }

    return CorrectedDist;
}
