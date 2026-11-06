// Partial: declarations are added as decompiled units need them. The virtuals are in the order of _ZTV4CPed.
#pragma once

#include <stddef.h>

#include "../Animation/AnimBlendAssociation.h"
#include "../Audio/AEPedSpeechAudioEntity.h"
#include "../Core/Physical.h"
#include "../Weapons/Weapon.h"

class CPlayerPedData;

enum ePedState
{
    PED_NONE,
    PED_IDLE,
    PED_LOOK_ENTITY,
    PED_LOOK_HEADING,
    PED_WANDER_RANGE,
    PED_WANDER_PATH,
    PED_SEEK_POSITION,
    PED_SEEK_ENTITY,
    PED_FLEE_POSITION,
    PED_FLEE_ENTITY,
    PED_PURSUE,
    PED_FOLLOW_PATH,
    PED_SNIPER_MODE,
    PED_ROCKETLAUNCHER_MODE,
    PED_DUMMY,
    PED_PAUSE,
    PED_ATTACK,
    PED_FIGHT,
    PED_FACE_PHONE,
    PED_MAKE_PHONECALL,
    PED_CHAT,
    PED_MUG,
    PED_AIMGUN,
    PED_AI_CONTROL,
    PED_SEEK_CAR,
    PED_SEEK_BOAT_POSITION,
    PED_FOLLOW_ROUTE,
    PED_CPR,
    PED_SOLICIT,
    PED_BUY_ICE_CREAM,
    PED_INVESTIGATE_EVENT,
    PED_EVADE_STEP,
    PED_ON_FIRE,
    PED_SUNBATHE,
    PED_FLASH,
    PED_JOG,
    PED_ANSWER_MOBILE,
    PED_HANG_OUT,
    PED_STATES_NO_AI,
    PED_ABSEIL_FROM_HELI,
    PED_SIT,
    PED_JUMP,
    PED_FALL,
    PED_GETUP,
    PED_STAGGER,
    PED_EVADE_DIVE,
    PED_STATES_CAN_SHOOT,
    PED_ENTER_TRAIN,
    PED_EXIT_TRAIN,
    PED_ARREST_PLAYER,
    PED_DRIVING,
    PED_PASSENGER,
    PED_TAXI_PASSENGER,
    PED_OPEN_DOOR,
    PED_DIE,
    PED_DEAD,
    PED_DIE_BY_STEALTH,
    PED_CARJACK,
    PED_DRAGGED_FROM_CAR,
    PED_ENTER_CAR,
    PED_STEAL_CAR,
    PED_EXIT_CAR,
    PED_HANDS_UP,
    PED_ARRESTED,
    PED_DEPLOY_STINGER,
    PED_NUM_STATES,
};

// CharCreatedBy values: the DWARF's anonymous enum of Ped.h (line 369)
enum
{
    UNUSED_CHAR,
    RANDOM_CHAR,
    MISSION_CHAR,
    REPLAY_CHAR,
};

// 0x79c bytes: CCopPed's own members start at 0x79c (CCopPed's constructor)
class CPed : public CPhysical
{
public:
    uint8 _pad138[0x15c];  // 0x138: m_PedAudioEntity, not declared yet
    CAEPedSpeechAudioEntity m_PedSpeechAudioEntity;  // 0x294
    uint8 _pad394[0xec];  // 0x394: m_PedWeaponAudioEntity and m_pPedIntelligence, not declared yet
protected:
    CPlayerPedData *m_pPlayerData;  // 0x480
    UInt8 CharCreatedBy;  // 0x484
    uint8 _pad485[0xab];  // 0x485: not declared yet
private:
    ePedState m_nPedState;  // 0x530 (SetPedState)
public:
    uint8 _pad534[0xc];  // 0x534: m_eMoveState and others, not declared yet
    float m_nHealth;  // 0x540 (CGenericGameStorage::DoGameSpecificStuffBeforeSave)
    uint8 _pad544[0x5c];  // 0x544: not declared yet
    CWeapon m_WeaponSlots[13];  // 0x5a0
    uint8 _pad70c[0xc];  // 0x70c: m_eStoredWeapon, m_eDelayedWeapon and m_delayedAmmo, not declared yet
    int8 m_nCurrentWeapon;  // 0x718
    uint8 _pad719[0x83];  // 0x719: the rest of CPed's members, not declared yet

    UInt8 GetCharCreatedBy() const { return CharCreatedBy; }
    explicit CPed(uint32);
    virtual ~CPed();  // vtable 0
    static void *operator new(size_t nSize);
    static void *operator new(size_t nSize, int32 index);
    static void operator delete(void *pVoid);
    static void operator delete(void *pVoid, int32 index);
    virtual void SetModelIndex(uint32 index);  // vtable 5
    virtual void DeleteRwObject();  // vtable 8
    virtual void ProcessControl();  // vtable 10
    virtual void Teleport(CVector NewCoors, Bool8 bClearOrientation);  // vtable 14
    virtual void SpecialEntityPreCollisionStuff(CPhysical *pPhysical, bool bDoingShift, bool &bSkipTestEntirely,
                                                bool &bSkipCol, bool &bForceBuildingCol,
                                                bool &bForceSoftCol);  // vtable 15
    virtual uint8 SpecialEntityCalcCollisionSteps(bool &bDoPreCheckAtFullSpeed,
                                                  bool &bDoPreCheckAtHalfSpeed);  // vtable 16
    virtual void PreRender();  // vtable 17
    virtual void Render();  // vtable 18
    virtual bool SetupLighting();  // vtable 19
    virtual void RemoveLighting(bool reset);  // vtable 20
    virtual void FlagToDestroyWhenNextProcessed();  // vtable 21
    virtual int32 ProcessEntityCollision(CEntity *pEntity, CColPoint *aColPoints);  // vtable 22
    virtual void SetMoveAnim();  // vtable 23
    virtual bool Save();  // vtable 24
    virtual bool Load();  // vtable 25
    CWeapon *GetWeapon() { return &m_WeaponSlots[m_nCurrentWeapon]; }
    int32 GetPedState() const { return m_nPedState; }
    static void RestoreHeadingRateCB(CAnimBlendAssociation *pAnim, void *pData);
    static void FinishJumpCB(CAnimBlendAssociation *pAnim, void *pData);
    CPlayerPedData *GetPlayerData() const { return m_pPlayerData; }
    Bool8 GetPedTalking();
    void DisablePedSpeech(Int16 Curtail);
    void EnablePedSpeech();
    void DisablePedSpeechForScriptSpeech(Int16 Curtail);
    void EnablePedSpeechForScriptSpeech();
    Bool8 CanPedHoldConversation();
    void SayScript(tAudioEvent ScriptID, Bool8 OverideSilence, Bool8 bForceAudible, Bool8 bFrontEnd);
    Int16 Say(UInt16 Phrase, UInt32 StartTimeDelay, float Probability, Bool8 bOverideSilence, Bool8 bForceAudible,
              Bool8 bFrontEnd);
};

// an out-of-line copy lands where its address is taken (NetMessages.cpp's CBArray)
inline void CPed::FinishJumpCB(CAnimBlendAssociation *pAnim, void *pData)
{
}
