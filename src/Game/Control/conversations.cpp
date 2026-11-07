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
#include "../Vehicles/Vehicle.h"

void MakeUpperCase(char *pString);

class IKChainManager_c
{
public:
    bool IsLooking(CPed *pPed);
    void AbortLookAt(CPed *pPed, Int32 BlendTime);
};

extern IKChainManager_c g_ikChainMan;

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

#ifdef NONMATCHING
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
#endif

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

#ifdef NONMATCHING
// a near jne after GetTaskFighting, where a short one reaches: the rest is right
bool CPed::PedIsReadyForConversation(bool bRandomConversation)
{
    if (m_nPedFlags.bInVehicle || GetPedIntelligence()->GetTaskFighting())
        return false;

    if (bRandomConversation && FindPlayerPed(-1)->GetWantedLevel())
        return false;

    if (m_eMoveState == 5 || m_eMoveState == 6 || m_eMoveState == 7)
        return false;

    if (CharCreatedBy != MISSION_CHAR)
    {
        if (GetPedIntelligence()->FindTaskByType(1204) ||
            GetPedIntelligence()->GetEventGroup().GetEventOfType(19))
            return false;
    }

    return true;
}
#endif

#ifdef NONMATCHING
// all right up to the assignments after the loop, where the original has mov edx, ecx and stores through both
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

    pConv->m_CurrentNode = pConv->m_FirstNode = m_aTempNodes[0].m_FinalSlot;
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
#endif

#ifdef NONMATCHING
// the original puts the return false before the inlined FindConversationForPed's tail, and this after everything
bool CConversations::IsConversationAtNode(char *pName, CPed *pPed)
{
    CConversationForPed *pConv = FindConversationForPed(pPed);

    if (pConv->m_CurrentNode >= 0 && pConv->m_Status != 1)
    {
        MakeUpperCase(pName);
        return strcmp(pName, m_aNodes[pConv->m_CurrentNode].m_Name) == 0;
    }

    return false;
}
#endif

#ifdef NONMATCHING
// the bytes are right but for the padding, 3 nops in the original where cl gives lea ecx, [ecx]
bool CConversations::IsPlayerInPositionForConversation(CPed *pPed, bool bRandomConversation)
{
    return FindConversationForPed(pPed)->IsPlayerInPositionForConversation(bRandomConversation);
}
#endif

#ifdef NONMATCHING
// 174 bytes differ: the original puts the shared return false right after the distance test, which the later tests
// jump back to, where this puts it after the damage test, and it converts PedIsReadyForConversation's result with
// test al, al; setne al. A Bool8 return for that and one combined early-return condition didn't help. PC tests
// bRandomConversation without == true and the group size with >= 1
bool CConversationForPed::IsPlayerInPositionForConversation(bool bRandomConversation)
{
    float Dist = (FindPlayerCoors(-1) - m_pPed->GetPosition()).Magnitude();

    if (Dist > 4.0f)
        return false;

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

    if (FindPlayerPed(-1)->PedIsReadyForConversation(bRandomConversation) == true)
        return m_pPed->PedIsReadyForConversation(bRandomConversation);

    return false;
}
#endif

#ifdef NONMATCHING
// 4 bytes short, the rest the same calls in the same order: the original saves edi before the first timer test where this
// saves it in the no/yes branch, copies m_LastTimeWeWereCloseEnough's store into each arm, and has no nop in the inlined
// strcpy. PC tests the status as PED_SPEAKING, WAITINGFORINPUT, INACTIVE, reads the pad before the node index, and drops
// Android's == true on IsPlayerInPositionForConversation and ConversationYesJustDown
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
                m_LastChange = m_LastTimeWeWereCloseEnough = CTimer::GetTimeInMilliseconds();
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
                m_LastTimeWeWereCloseEnough = CTimer::GetTimeInMilliseconds();
            }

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
#endif
