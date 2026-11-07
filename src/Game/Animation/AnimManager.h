// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CAnimBlendAssociation;
class CAnimBlendHierarchy;
class CAnimBlendStaticAssociation;
struct RpClump;

enum AssocGroupId
{
    ANIM_STD_PED,
};

// From Android's list, where these come after 351 others
enum AnimationId
{
    ANIM_STD_IDLE = 3,
    ANIM_STD_PHONE_TALK = 147,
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
};

class CAnimManager
{
public:
    static CAnimBlock ms_aAnimBlocks[];
    static void Shutdown();
    static int32 GetAnimationBlockIndex(const char *pName);
    static void AddAnimBlockRef(int32 index);
    static void RemoveAnimBlockRef(int32 index);
    static CAnimBlendStaticAssociation *GetAnimAssociation(AssocGroupId groupId, AnimationId animId);
    static CAnimBlendAssociation *BlendAnimation(RpClump *pClump, AssocGroupId groupId, AnimationId animId,
                                                 float fBlendDelta);
    static void UncompressAnimation(CAnimBlendHierarchy *pAnim);
    static void RemoveFromUncompressedCache(CAnimBlendHierarchy *pAnim);
};
