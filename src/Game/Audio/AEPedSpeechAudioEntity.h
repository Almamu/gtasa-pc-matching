// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CAESound;
class CEntity;

typedef int tAudioEvent;

// 0x100 bytes: CPed has it at 0x294 and m_PedWeaponAudioEntity at 0x394 (CPed's constructor)
class CAEPedSpeechAudioEntity
{
public:
    uint8 _pad04[0xfc];  // 0x04: CAEAudioEntity's members and its own, not declared yet
    static void ReleasePlayerConversation();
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
