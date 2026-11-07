// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEAudioEntity.h"
#include "AEBasicDefinitions.h"
#include "../Core/dma.h"

class CAESound;
class CEntity;
class CPed;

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
    Int16 AddSayEvent(tAudioEvent AudioEvent, Int16 GlobalSpeechContext, CEntity *pEntityAttachedTo,
                      UInt32 StartTimeDelay, float Probability, Bool8 OverideSilence, Bool8 bForceAudible,
                      Bool8 bFrontEnd);
};
