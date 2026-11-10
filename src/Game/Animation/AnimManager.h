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
    ANIM_BIKE_PED = 2,
    ANIM_BIKEW_PED = 6,
    ANIM_BMX_PED = 7,
    ANIM_MTB_PED,
    ANIM_CHOPPA_PED,
    ANIM_ATTACK_PYTHON = 11,
    ANIM_ATTACK_PYTHON_POOR,
    ANIM_ATTACK_COLT45,
    ANIM_ATTACK_COLT45_COP,
    ANIM_ATTACK_COLT45_PRO,
    ANIM_ATTACK_SAWNOFF,
    ANIM_ATTACK_SAWNOFF_PRO,
    ANIM_ATTACK_SILENCED,
    ANIM_ATTACK_SHOTGUN,
    ANIM_ATTACK_SHOTGUN_POOR,
    ANIM_ATTACK_BUDDYSGUN,
    ANIM_ATTACK_BUDDY_POOR,
    ANIM_ATTACK_UZI,
    ANIM_ATTACK_UZI_POOR,
    ANIM_ATTACK_RIFLE,
    ANIM_ATTACK_RIFLE_POOR,
    ANIM_ATTACK_SNIPER,
    ANIM_ATTACK_GRENADE,
    ANIM_ATTACK_FLAME,
    ANIM_ATTACK_ROCKET,
    ANIM_ATTACK_SPRAYCAN,
    ANIM_ATTACK_GOGGLES = 32,
    ANIM_MELEE_UNARMED_1 = 33,
    ANIM_MELEE_UNARMED_2,
    ANIM_MELEE_UNARMED_3,
    ANIM_MELEE_UNARMED_4,
    ANIM_MELEE_BBBAT_1,
    ANIM_MELEE_GOLFCLUB_1,
    ANIM_MELEE_KNIFE_1,
    ANIM_MELEE_SWORD_1,
    ANIM_MELEE_DILDO,
    ANIM_MELEE_FLOWERS,
    ANIM_MELEE_CHAINSAW,
    ANIM_MELEE_KICK_STD,
    ANIM_MELEE_PISTOLWHIP,
    ANIM_MEDIC_PED = 46,
    ANIM_BEACH_PED = 47,
    ANIM_SUNBATHE_PED = 48,
    ANIM_ATTR_PED = 53,
    ANIM_PLAYER_PED = 54,
    ANIM_PLAYER_FAT_PED,
    ANIM_PLAYER_MUSCLE_PED,
    ANIM_PLAYER_ROCKET_PED,
    ANIM_PLAYER_FAT_ROCKET_PED,
    ANIM_PLAYER_MUSCLE_ROCKET_PED,
    ANIM_PLAYER_2ARMED_PED = 60,
    ANIM_PLAYER_BBBAT_PED = 63,
    ANIM_PLAYER_CHAINSAW_PED = 66,
    ANIM_PLAYER_JETPACK_PED = 70,
    ANIM_PLAYER_FAT_TIRED_PED = 76,
    ANIM_PLAYER_IDLES_PED = 49,
    ANIM_SWIM_PED = 71,
    ANIM_PLAYER_SNEAK_PED = 69,
    ANIM_GANG_DRIVEBY = 72,
    ANIM_BIKE_DRIVEBY,
    ANIM_COP_DRIVEBY,
    ANIM_QUAD_DRIVEBY,
    ANIM_CARRY_BOX = 81,
    ANIM_CARRY_BOX_05,
    ANIM_CARRY_BOX_105,
    ANIM_INT_HOUSE_PED,
    ANIM_INT_OFFICE_PED,
    ANIM_VEH_STD = 88,
    ANIM_VEH_LOW,
    ANIM_VEH_TRK,
    ANIM_VEH_VAN = 101,
    ANIM_VEH_RUSTLER,
    ANIM_VEH_COACH = 103,
    ANIM_VEH_BUS,
    ANIM_VEH_CONVERTIBLE = 107,
    ANIM_VEH_MTRUCK,
    ANIM_VEH_STD_HIGH = 110,
    ANIM_VEH_TANK = 112,
    ANIM_VEH_BFINJ,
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
    ANIM_STD_MELEE_FWD = 41,
    ANIM_STD_MELEE_LEFT,
    ANIM_STD_MELEE_BACK,
    ANIM_STD_MELEE_RIGHT,
    ANIM_STD_FIGHT_SHUFFLE_F,
    ANIM_STD_FIGHT_SHUFFLE_B,
    ANIM_STD_FIGHT_2IDLE,
    ANIM_STD_DETONATE,
    ANIM_STD_WEAPON_STANCE,
    ANIM_STD_WEAPON_FWD,
    ANIM_STD_WEAPON_LEFT,
    ANIM_STD_WEAPON_BACK,
    ANIM_STD_WEAPON_RIGHT,
    ANIM_STD_WEAPON_2IDLE,
    ANIM_STD_WEAPON_CROUCH = 55,
    ANIM_STD_WEAPON_CROUCH_FWD,
    ANIM_STD_WEAPON_CROUCH_LEFT,
    ANIM_STD_WEAPON_CROUCH_BACK,
    ANIM_STD_WEAPON_CROUCH_RIGHT,
    ANIM_STD_CAR_SIT = 60,
    ANIM_STD_CAR_SIT_LO,
    ANIM_STD_CAR_SIT_BAD,
    ANIM_STD_CAR_SIT_PRO,
    ANIM_STD_CAR_SIT_P = 64,
    ANIM_STD_CAR_SIT_P_LO,
    ANIM_STD_CAR_DRIVE_LEFT,
    ANIM_STD_CAR_DRIVE_RIGHT,
    ANIM_STD_CAR_DRIVE_LEFT_LO,
    ANIM_STD_CAR_DRIVE_RIGHT_LO,
    ANIM_STD_CAR_DRIVE_LEFT_BAD,
    ANIM_STD_CAR_DRIVE_RIGHT_BAD,
    ANIM_STD_CAR_DRIVE_LEFT_PRO,
    ANIM_STD_CAR_DRIVE_RIGHT_PRO,
    ANIM_STD_CAR_DRIVEBY_LEFT,
    ANIM_STD_CAR_DRIVEBY_RIGHT,
    ANIM_STD_CAR_DRIVEBY_LEFT_LO,
    ANIM_STD_CAR_DRIVEBY_RIGHT_LO,
    ANIM_STD_CAR_LOOKBEHIND,
    ANIM_STD_CAR_LOOKBEHIND_BAD,
    ANIM_STD_CAR_LOOKBEHIND_PRO,
    ANIM_STD_BOAT_DRIVE = 81,
    ANIM_STD_BOAT_DRIVE_LEFT,
    ANIM_STD_BOAT_DRIVE_RIGHT,
    ANIM_STD_BOAT_LOOKBEHIND,
    ANIM_STD_CAR_DRIVE_LEFT_SLOW,
    ANIM_STD_CAR_DRIVE_RIGHT_SLOW,
    ANIM_STD_CAR_DRIVE_LEFT_BAD_SLOW,
    ANIM_STD_CAR_DRIVE_RIGHT_BAD_SLOW,
    ANIM_STD_CAR_DRIVE_LEFT_PRO_SLOW,
    ANIM_STD_CAR_DRIVE_RIGHT_PRO_SLOW,
    ANIM_STD_CAR_SIT_TRUCK,
    ANIM_STD_CAR_DRIVE_LEFT_TRUCK,
    ANIM_STD_CAR_DRIVE_RIGHT_TRUCK,
    ANIM_STD_CAR_LOOKBEHIND_TRUCK,
    ANIM_STD_CAR_SIT_KART,
    ANIM_STD_CAR_DRIVE_LEFT_KART,
    ANIM_STD_CAR_DRIVE_RIGHT_KART,
    ANIM_STD_CAR_LOOKBEHIND_KART,
    ANIM_STD_BIKE_FALLOFF = 105,
    ANIM_STD_BIKE_FALLBACK,
    ANIM_STD_CRAWLOUT_LHS = 108,
    ANIM_STD_CRAWLOUT_RHS,
    ANIM_STD_ROLLOUT_LHS,
    ANIM_STD_ROLLOUT_RHS,
    ANIM_STD_IDLE_SWIM = 14,
    ANIM_STD_KO_FRONT = 15,
    ANIM_STD_KO_SHOT_FACE = 19,
    ANIM_STD_KO_SHOT_STOMACH = 20,
    ANIM_STD_CHOKING_GAS = 21,
#ifdef NONMATCHING
    // only CPed::KillPedWithCar, a draft, uses them
    ANIM_STD_SPINFORWARD_LEFT = 22,
    ANIM_STD_SPINFORWARD_RIGHT = 23,
#endif
    ANIM_STD_HIGHIMPACT_FRONT = 24,
    ANIM_STD_HIGHIMPACT_LEFT = 25,
    ANIM_STD_HIGHIMPACT_BACK = 26,
    ANIM_STD_HIGHIMPACT_RIGHT = 27,
    ANIM_STD_HITBYGUN_FRONT = 28,
    ANIM_STD_HITBYGUN_LEFT = 29,
    ANIM_STD_HITBYGUN_BACK = 30,
    ANIM_STD_HITBYGUN_RIGHT = 31,
    ANIM_STD_HIT_FRONT = 32,
    ANIM_STD_HIT_LEFT = 33,
    ANIM_STD_HIT_BACK = 34,
    ANIM_STD_HIT_RIGHT = 35,
    ANIM_STD_HIT_WALK = 37,
    ANIM_STD_HIT_WALL = 38,
    ANIM_STD_HIT_FLOOR_FRONT = 39,
    ANIM_STD_HIT_BEHIND = 40,
    ANIM_STD_HIT_FLOOR = 36,
    ANIM_STD_FALL_ONFRONT = 125,
    ANIM_STD_EVADE_STEP = 126,
    ANIM_STD_EVADE_DIVE,
    ANIM_STD_DROWN = 140,
    ANIM_STD_DEAD_IN_CAR_LHS = 187,
    ANIM_STD_DEAD_IN_CAR_RHS,
    ANIM_STD_CAR_RADIO,
    ANIM_STD_GET_UP = 112,
    ANIM_STD_JUMP_LAUNCH = 116,
    ANIM_STD_FALL = 120,
    ANIM_STD_JUMP_GLIDE = 118,
    ANIM_STD_TURN180 = 136,
    ANIM_STD_TURN_L,
    ANIM_STD_TURN_R,
    ANIM_STD_CLIMB_GRAB = 128,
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
    ANIM_DRIVE_RELAXED_TAP_L = 162,
    ANIM_DRIVE_RELAXED_TAP_R,
    ANIM_STD_CAR_SMOKING = 169,
    ANIM_STD_CAR_SMOKING_PASS,
    ANIM_STD_GANG_WEAPON_IDLE = 190,
    ANIM_STD_NUM = 191,
    ANIM_BIKE_RIDE = 194,
    ANIM_BIKE_HIT = 201,
    ANIM_BIKE_RIDE_P = 205,
    ANIM_BIKE_BUNNYHOP = 206,
    ANIM_BIKE_PEDAL,
    ANIM_BIKE_SPRINT,
    ANIM_MELEE_ATTACK_1 = 214,
    ANIM_MELEE_ATTACK_2,
    ANIM_MELEE_ATTACK_3,
    ANIM_MELEE_GROUND,
    ANIM_MELEE_RUNNING,
    ANIM_MELEE_HIT_1 = 219,
    ANIM_MELEE_HIT_2,
    ANIM_MELEE_HIT_3,
    ANIM_MELEE_BLOCK,
    ANIM_MELEE_IDLE = 223,
    ANIM_WEAPON_ATTACK = 224,
    ANIM_WEAPON_ATTACK_CROUCH,
    ANIM_WEAPON_RELOAD,
    ANIM_WEAPON_RELOAD_CROUCH,
    ANIM_BEACH_LIE_MALE_1 = 239,
    ANIM_SUNBATHE_DOWN_MALE_1 = 244,
    ANIM_SUNBATHE_UP_MALE_1 = 249,
    ANIM_SUNBATHE_IDLEA_MALE_1 = 254,
    ANIM_SUNBATHE_IDLEA_FEMALE_1 = 257,
    ANIM_WEAPON_THROW_START = 228,
    ANIM_WEAPON_THROW_LO,
    ANIM_WEAPON_THROW_HI,
    ANIM_GANGDB_WINDOW_LHS,
    ANIM_GANGDB_ROOF_LHS,
    ANIM_GANGDB_FWD_LHS,
    ANIM_GANGDB_BAK_LHS,
    ANIM_GANGDB_WINDOW_RHS,
    ANIM_GANGDB_ROOF_RHS,
    ANIM_GANGDB_FWD_RHS,
    ANIM_GANGDB_BAK_RHS,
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
    ANIM_STEALTH_ATTACK = 348,
    ANIM_STEALTH_HIT_PART1,
    ANIM_STEALTH_HIT_PART2,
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
    ANIM_STD_GET_UP_FRONT = 115,
    ANIM_STD_JUMP_LAUNCH_R = 117,
    ANIM_STD_JUMP_LAND = 119,
    ANIM_STD_FALL_GLIDE = 121,
    ANIM_STD_FALL_LAND = 122,
    ANIM_STD_FALL_COLLAPSE = 123,
    ANIM_STD_FALL_ONBACK = 124,
    ANIM_STD_CLIMB_IDLE = 129,
    ANIM_STD_CLIMB_PULLUP = 130,
    ANIM_STD_CLIMB_STANDUP = 131,
    ANIM_STD_CLIMB_STANDFINISH = 132,
    ANIM_STD_CLIMB_VAULTOVER = 133,
    ANIM_STD_CLIMB_VAULTFINISH = 134,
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
