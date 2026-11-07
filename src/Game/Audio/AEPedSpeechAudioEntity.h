// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEAudioEntity.h"
#include "AEBasicDefinitions.h"
#include "../Core/dma.h"

class CAESound;
class CEntity;
class CPed;

class CAEPedSpeechAudioEntity;

enum
{
    SPEECH_SLOT_FREE,
    SPEECH_SLOT_LOADING,
    SPEECH_SLOT_WAITING,
    SPEECH_SLOT_REQUESTED,
};

class CAEPedSpeechSlot
{
    Int16 m_InUse;
    CAEPedSpeechAudioEntity *m_pAudioEntity;
    CAESound *m_pSound;
    Int16 m_SoundID;
    Int16 m_BankID;
    UInt32 m_StartPlaybackTime;
    Int16 m_GlobalSpeechContext;
    Int16 m_PedType;
    Bool8 m_bForceAudible;
    Bool8 m_ReservedForPedConversation;
    Bool8 m_ReservedForPlayerConversation;
public:
    CAEPedSpeechSlot() {}
    ~CAEPedSpeechSlot() {}
    void Initialise()
    {
        m_InUse = SPEECH_SLOT_FREE;
        m_pAudioEntity = NULL;
        m_pSound = NULL;
        m_SoundID = -1;
        m_BankID = -1;
        m_StartPlaybackTime = 0;
        m_GlobalSpeechContext = -1;
        m_PedType = -1;
        m_ReservedForPedConversation = false;
        m_ReservedForPlayerConversation = false;
        m_bForceAudible = false;
    }
};

// 0x100 bytes: CPed has it at 0x294 and m_PedWeaponAudioEntity at 0x394 (CPed's constructor)
class CAEPedSpeechAudioEntity : public CAEAudioEntity
{
public:
    uint8 _pad7c[0x84];  // 0x7c: not declared yet
    static void Service();
    static void SetCJMood(Int16 nBasicMood, UInt32 nTimeInMilliseconds, Int16 nGangBanging, Int16 nFat,
                          Int16 nMuscle);
    static void Reset();
    static void ReleasePlayerConversation();
    static Bool8 RequestPedConversation(CPed *pPed1, CPed *pPed2);
    static void ReleasePedConversation();
    static Int16 s_Conversation[4][2];
    static Int16 s_ConversationLength;
    static void StaticInitialise();
private:
    static Bool8 s_bForceAudible;
    static Int16 s_PhraseMemory[150][2];
    static CAEPedSpeechSlot s_PedSpeechSlots[6];
    static Int16 s_NextSpeechSlot;
    static CPed *s_pConversationPed1;
    static CPed *s_pConversationPed2;
    static Int16 s_pConversationPedSlot1;
    static Int16 s_pConversationPedSlot2;
    static CPed *s_pPlayerConversationPed;
    static Bool8 s_bPedConversationHappening;
    static Bool8 s_bPlayerConversationHappening;
    static Bool8 s_bAllSpeechDisabled;
    static Bool8 s_bAPlayerSpeaking;
    static UInt32 s_nCJMoodOverrideTime;
    static Int16 s_nCJBasicMood;
    static Int16 s_nCJGangBanging;
    static Int16 s_nCJFat;
    static Int16 s_nCJWellDressed;
public:
    static void DisableAllPedSpeech();
    static void EnableAllPedSpeech();
    Int16 AddSayEvent(tAudioEvent AudioEvent, Int16 GlobalSpeechContext, UInt32 StartTimeDelay, float Probability,
                      Bool8 OverideSilence, Bool8 bForceAudible, Bool8 bFrontEnd);
    virtual void UpdateParameters(CAESound *pSound, Int16 PlayTime);  // vtable 0
    virtual void AddScriptSayEvent(tAudioEvent AudioEvent, tAudioEvent ScriptID, Bool8 OverideSilence,
                                   Bool8 bForceAudible, Bool8 bFrontEnd);  // vtable 1
    void Initialise(CEntity *pPed);
    virtual void Terminate();  // vtable 2
    virtual void PlayLoadedSound();  // vtable 3
    Bool8 GetPedTalking();
    void DisablePedSpeech(Int16 Curtail);
    void EnablePedSpeech();
    void DisablePedSpeechForScriptSpeech(Int16 Curtail);
    void EnablePedSpeechForScriptSpeech();
    Bool8 CanPedHoldConversation();
    virtual Int16 GetAllocatedVoice();  // vtable 4
    virtual Bool8 WillPedChatAboutTopic(Int16 ConversationTopic);  // vtable 5
    virtual Int16 GetPedType();  // vtable 6
    virtual Bool8 IsPedFemaleForAudio();  // vtable 7
};

// 0x118 bytes: CAudioEngine has it at 0x1e38 and m_GlobalDoorAudioEntity at 0x1f50
class CAEPedlessSpeechAudioEntity : public CAEPedSpeechAudioEntity
{
    CAESound *SoundPtrs[5];
    CEntity *m_pEntityAttachedTo;
public:
    CAEPedlessSpeechAudioEntity();
    ~CAEPedlessSpeechAudioEntity() {}
    void Initialise();
    Int16 AddSayEvent(tAudioEvent AudioEvent, Int16 GlobalSpeechContext, CEntity *pEntityAttachedTo,
                      UInt32 StartTimeDelay, float Probability, Bool8 OverideSilence, Bool8 bForceAudible,
                      Bool8 bFrontEnd);
};
