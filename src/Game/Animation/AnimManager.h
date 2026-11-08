// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "AnimBlendAssocGroup.h"
#include "AnimBlendHierarchy.h"
#include "../Core/dma.h"
#include "../Maths/Quaternion.h"
#include "../Maths/Vector.h"
#include "../Templates/LinkList.h"
#include <string.h>

class CAnimBlendAssociation;
class CAnimBlendHierarchy;
class CAnimBlendStaticAssociation;
struct RpClump;

// From Android's list, of which only these have been needed
enum AssocGroupId
{
    ANIM_STD_PED,
    ANIM_BMX_PED = 7,
    ANIM_MTB_PED,
    ANIM_CHOPPA_PED,
    ANIM_ATTACK_GOGGLES = 32,
    ANIM_MEDIC_PED = 46,
    ANIM_BEACH_PED,
    ANIM_SUNBATHE_PED,
    ANIM_PLAYER_IDLES_PED = 49,
    ANIM_ATTR_PED = 53,
    ANIM_PLAYER_PED = 54,
    ANIM_PLAYER_FAT_PED,
    ANIM_PLAYER_MUSCLE_PED,
    ANIM_SWIM_PED = 71,
    ANIM_PLAYER_FAT_TIRED_PED = 76,
    ANIM_CARRY_BOX = 81,
    ANIM_CARRY_BOX_05,
    ANIM_CARRY_BOX_105,
    ANIM_INT_HOUSE_PED,
    ANIM_INT_OFFICE_PED,
    ANIM_VEH_STD = 88,
    ANIM_VEH_COACH = 103,
    ANIM_VEH_BUS,
};

// From Android's list, where these come after 351 others
enum AnimationId
{
    ANIM_STD_WALK,
    ANIM_STD_RUN,
    ANIM_STD_RUNFAST,
    ANIM_STD_IDLE,
    ANIM_STD_ROADCROSS,
    ANIM_STD_STARTWALK,
    ANIM_STD_RUNSTOP1,
    ANIM_STD_RUNSTOP2,
    ANIM_STD_IDLE_HBHB = 9,
    ANIM_STD_IDLE_TIRED,
    ANIM_STD_CHAT = 12,
    ANIM_STD_IDLE_SWIM = 14,
    ANIM_STD_WEAPON_CROUCH = 55,
    ANIM_STD_WEAPON_CROUCH_FWD,
    ANIM_STD_WEAPON_CROUCH_LEFT,
    ANIM_STD_WEAPON_CROUCH_BACK,
    ANIM_STD_WEAPON_CROUCH_RIGHT,
    ANIM_STD_CAR_SIT = 60,
    ANIM_STD_CAR_SIT_LO,
    ANIM_STD_CAR_SIT_P = 64,
    ANIM_STD_CAR_SIT_P_LO,
    ANIM_STD_BOAT_DRIVE = 81,
    ANIM_STD_CRAWLOUT_LHS = 108,
    ANIM_STD_CRAWLOUT_RHS,
    ANIM_STD_KO_FRONT = 15,
    ANIM_STD_HIT_FLOOR_FRONT = 39,
    ANIM_STD_DROWN = 140,
    ANIM_STD_DEAD_IN_CAR_LHS = 187,
    ANIM_STD_DEAD_IN_CAR_RHS,
    ANIM_STD_GET_UP = 112,
    ANIM_STD_JUMP_LAUNCH = 116,
    ANIM_STD_JUMP_GLIDE = 118,
    ANIM_STD_CLIMB_GRAB = 128,
    ANIM_STD_TURN180 = 136,
    ANIM_STD_ARREST = 139,
    ANIM_STD_DUCK_COWER = 141,
    ANIM_STD_PHONE_IN = 145,
    ANIM_STD_PHONE_OUT,
    ANIM_STD_PHONE_TALK = 147,
    ANIM_STD_SEAT_DOWN,
    ANIM_STD_SEAT_UP,
    ANIM_STD_SEAT_IDLE,
    ANIM_STD_ABSEIL = 152,
    ANIM_STD_LOOK = 165,
    ANIM_STD_PARTIAL_FUCKU = 144,
    ANIM_STD_FACIAL_SURPRISEPANIC = 154,
    ANIM_STD_FACIAL_SURPRISEMILD = 155,
    ANIM_STD_FACIAL_CURIOSITY = 156,
    ANIM_STD_FACIAL_ANGER = 157,
    ANIM_STD_FACIAL_TALKING = 160,
    ANIM_STD_FACIAL_CHEWING = 161,
    ANIM_STD_NUM = 191,
    ANIM_BIKE_RIDE = 194,
    ANIM_BIKE_BUNNYHOP = 206,
    ANIM_BIKE_PEDAL,
    ANIM_BIKE_SPRINT,
    ANIM_WEAPON_ATTACK = 224,
    ANIM_BEACH_LIE_MALE_1 = 239,
    ANIM_SUNBATHE_DOWN_MALE_1 = 244,
    ANIM_SUNBATHE_UP_MALE_1 = 249,
    ANIM_SUNBATHE_IDLEA_MALE_1 = 254,
    ANIM_SUNBATHE_IDLEA_FEMALE_1 = 257,
    ANIM_MEDIC_CPR = 260,
    ANIM_ATTR_SEATSTEP_DOWN = 308,
    ANIM_ATTR_SEATSTEP_UP,
    ANIM_ATTR_SEATSTEP_IDLE,
    ANIM_CARRY_PICKUP = 317,
    ANIM_CARRY_HOLD,
    ANIM_CARRY_PUTDOWN,
    ANIM_PLAYER_IDLE1 = 261,
    ANIM_PLAYER_IDLE2,
    ANIM_PLAYER_IDLE3,
    ANIM_PLAYER_IDLE4,
    ANIM_SWIM_BREAST = 311,
    ANIM_SWIM_CRAWL,
    ANIM_SWIM_DIVE,
    ANIM_SWIM_UWATER,
    ANIM_SWIM_UWATER_IDLE,
    ANIM_SWIM_JUMP,
    ANIM_INT_OFFICE_DESK_IN = 328,
    ANIM_INT_BEDRM_BED_IN_L = 337,
    ANIM_INT_BEDRM_BED_IN_R = 340,
    ANIM_INT_LOUNGE_CHAIR_IN = 343,
    ANIM_VEH_ALIGN_LHS = 351,
    ANIM_VEH_ALIGN_RHS,
    ANIM_VEH_ALIGNHI_LHS,
    ANIM_VEH_ALIGNHI_RHS,
    ANIM_VEH_OPEN_OUTSIDE_FRONT_LHS,
    ANIM_VEH_OPEN_OUTSIDE_FRONT_RHS,
    ANIM_VEH_OPEN_OUTSIDE_REAR_LHS,
    ANIM_VEH_OPEN_OUTSIDE_REAR_RHS,
    ANIM_VEH_GETIN_FRONT_LHS,
    ANIM_VEH_GETIN_FRONT_RHS,
    ANIM_VEH_GETIN_REAR_LHS,
    ANIM_VEH_GETIN_REAR_RHS,
    ANIM_VEH_GETIN_WINDOW,
    ANIM_VEH_PULLOUT_LHS,
    ANIM_VEH_PULLOUT_RHS,
    ANIM_VEH_PULLOUT_WINDOW,
    ANIM_VEH_CLOSE_INSIDE_FRONT_LHS,
    ANIM_VEH_CLOSE_INSIDE_FRONT_RHS,
    ANIM_VEH_CLOSE_INSIDE_REAR_LHS,
    ANIM_VEH_CLOSE_INSIDE_REAR_RHS,
    ANIM_VEH_SHUFFLE_LHS,
    ANIM_VEH_SHUFFLE_RHS,
    ANIM_VEH_GETOUT_FRONT_LHS,
    ANIM_VEH_GETOUT_FRONT_RHS,
    ANIM_VEH_GETOUT_REAR_LHS,
    ANIM_VEH_GETOUT_REAR_RHS,
    ANIM_VEH_GETOUT_WINDOW,
    ANIM_VEH_JACKED_LHS,
    ANIM_VEH_JACKED_RHS,
    ANIM_VEH_CLOSE_OUTSIDE_FRONT_LHS,
    ANIM_VEH_CLOSE_OUTSIDE_FRONT_RHS,
    ANIM_VEH_CLOSE_OUTSIDE_REAR_LHS,
    ANIM_VEH_CLOSE_OUTSIDE_REAR_RHS,
    ANIM_VEH_JUMPOUT_LHS,
    ANIM_VEH_JUMPOUT_RHS,
    ANIM_VEH_CLOSE_DOOR_ROLLING,
    ANIM_VEH_FALL_OUT_LHS,
    ANIM_VEH_FALL_OUT_RHS,
    ANIM_VEH_OPEN_OUTSIDE_LOCKED_LHS,
    ANIM_VEH_OPEN_OUTSIDE_LOCKED_RHS,
};

// 0x20 bytes, the stride of CAnimManager::ms_aAnimBlocks
class CAnimBlock
{
public:
    char m_name[16];
    bool m_loaded;
    int16 m_numRefs;
    int32 m_animIndex;
    int32 m_numAnims;
    AssocGroupId m_firstAssocGroup;
    // inline (AnimManager.h:40): the static initialiser of CAnimManager::ms_aAnimBlocks clears these two
    CAnimBlock()
    {
        m_name[0] = '\0';
        m_numRefs = 0;
    }
    // inline (AnimManager.h:54), from its inlined copies (CAnimManager::RegisterAnimBlock)
    void SetName(const char *pName) { strncpy(m_name, pName, 16); }
};

class CAnimManager
{
public:
    typedef struct
    {
        char NodeName[24];
        int32 AnimFlags;
        int32 NFrames;
        int32 LoopStart;
        int32 LoopEnd;
        int32 BoneTag;
    } CIFFAnimData;
    typedef struct
    {
        QuaternionData quatRotation;
        float time;
    } CIFFRKey;
    typedef struct
    {
        QuaternionData quatRotation;
        CVector vecTranslation;
        float time;
    } CIFFRTKey;
    typedef struct
    {
        QuaternionData quatRotation;
        CVector vecTranslation;
        CVector vecScale;
        float time;
    } CIFFRTSKey;
    typedef struct
    {
        AnimationId id;
        uint32 defaultFlags;
    } AnimDescriptor;
    typedef struct
    {
        char pName[16];
        char pBlockName[16];
        int32 associatedClumpId;
        int32 numReqAnims;
        const char **aReqAnims;
        CAnimManager::AnimDescriptor *aAnimDesc;
    } AnimAssocDefinition;
    static void Initialise();
    static void Shutdown();
    static void LoadAnimFiles();
    static int32 RegisterAnimBlock(const char *pName);
    static void LoadAnimFile(const char *pShortName);
    static void LoadAnimFile(RwStream *pStream, bool bLoadCompressed, const char (*pLoadUncompressed)[32]);
    static void RemoveLastAnimFile();
    static void RemoveAnimBlock(int32 index);
    static CAnimManager::AnimAssocDefinition *AddAnimAssocDefinition(const char *pName, const char *pFile,
                                                                     uint32 modelId, uint32 numAnims,
                                                                     CAnimManager::AnimDescriptor *pAnimDescs);
    static void AddAnimToAssocDefinition(CAnimManager::AnimAssocDefinition *pDef, const char *pName);
    static void ReadAnimAssociationDefinitions();
    static int32 GetNumAnimAssocDefinitions() { return ms_numAnimAssocDefinitions; }
    static void CreateAnimAssocGroups();
    static CAnimBlendAssociation *CreateAnimAssociation(AssocGroupId groupId, AnimationId animId);
    static CAnimBlendStaticAssociation *GetAnimAssociation(AssocGroupId groupId, AnimationId animId);
    static CAnimBlendStaticAssociation *GetAnimAssociation(AssocGroupId groupId, const char *pName);
    static CAnimBlendAssociation *AddAnimation(RpClump *pClump, AssocGroupId groupId, AnimationId animId);
    static CAnimBlendAssociation *AddAnimation(RpClump *pClump, CAnimBlendHierarchy *pHier, int32 flags);
    static CAnimBlendAssociation *BlendAnimation(RpClump *pClump, AssocGroupId groupId, AnimationId animId,
                                                 float delta);
    static CAnimBlendAssociation *BlendAnimation(RpClump *pClump, CAnimBlendHierarchy *pHier, int32 flags, float delta);
    static const char *GetAnimGroupName(AssocGroupId groupId);
    static const char *GetAnimBlockName(AssocGroupId groupId);
    static CAnimBlendAssocGroup *GetAnimBlendAssoc(AssocGroupId groupId);
    static void UncompressAnimation(CAnimBlendHierarchy *pAnim);
    static void RemoveFromUncompressedCache(CAnimBlendHierarchy *pAnim);
    static CAnimBlendHierarchy *GetAnimation(int32 iAnimationNum) { return &ms_aAnimations[iAnimationNum]; }
    static CAnimBlock *GetAnimationBlock(int32 index) { return &ms_aAnimBlocks[index]; }
    static CAnimBlock *GetAnimationBlock(const char *pName);
    static int32 GetAnimationBlockIndex(const char *pName);
    static AssocGroupId GetFirstAssocGroup(const char *pName);
    static CAnimBlendHierarchy *GetAnimation(const char *pName, const CAnimBlock *pAnimBlock);
    static CAnimBlendHierarchy *GetAnimation(uint32 hashKey, const CAnimBlock *pAnimBlock);
    static void AddAnimBlockRef(int32 index);
    static void RemoveAnimBlockRef(int32 index);
    static void RemoveAnimBlockRefWithoutDelete(int32 index);
    static int32 GetNumRefsToAnimBlock(int32 index);
    static CAnimBlock ms_aAnimBlocks[180];
    static CAnimManager::AnimAssocDefinition ms_aAnimAssocDefinitions[145];
    static CAnimBlendHierarchy ms_aAnimations[2500];
protected:
    static CAnimBlendAssociation *AddAnimationAndSync(RpClump *pClump, CAnimBlendAssociation *pSyncAnim,
                                                      AssocGroupId groupId, AnimationId animId);
    static int32 ms_numAnimations;
    static int32 ms_numAnimBlocks;
    static CAnimBlendAssocGroup *ms_aAnimAssocGroups;
    static int32 ms_numAnimAssocDefinitions;
    static CLinkList<CAnimBlendHierarchy *> ms_animCache;
};

inline CAnimBlendAssocGroup *CAnimManager::GetAnimBlendAssoc(AssocGroupId groupId)
{
    return &ms_aAnimAssocGroups[groupId];
}
