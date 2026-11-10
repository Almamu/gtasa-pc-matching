#include <stdio.h>
#include <rwcore.h>
#include <rpworld.h>
#include <rphanim.h>
#include "Ped.h"
#include "../Animation/AnimBlendClumpData.h"
#include "../Collision/ColPoint.h"
#include "../Core/localisation.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (851030-8510d0, #383)
#include "../Vehicles/handlingMgr.h"

class CVisibilityPlugins
{
public:
    static void SetAtomicRenderCallback(RpAtomic *pAtomic, RpAtomicCallBackRender renderCB);
};

RpHAnimHierarchy *GetAnimHierarchyFromSkinClump(RpClump *pClump);

// unconfirmed: not in the DWARF; the index the original reads
enum
{
    PED_FRAME_HEAD = 2,
};

RpClump *pNastyClump;

RwObject *SetPedAtomicVisibilityCB(RwObject *pObject, void *pData)
{
    if (pData == NULL)
        rwObjectSetFlags(pObject, 0);
    return pObject;
}

RwFrame *RecurseFrameChildrenVisibilityCB(RwFrame *pFrame, void *pData)
{
    RwFrameForAllObjects(pFrame, SetPedAtomicVisibilityCB, pData);
    RwFrameForAllChildren(pFrame, RecurseFrameChildrenVisibilityCB, NULL);
    return pFrame;
}

RwObject *CloneAtomicToFrameCB(RwObject *pObject, void *pData)
{
    RpAtomic *pCurrentAtomic = RpAtomicClone((RpAtomic *)pObject);
    RpAtomicSetFrame(pCurrentAtomic, (RwFrame *)pData);
    RpClumpAddAtomic(pNastyClump, pCurrentAtomic);
    CVisibilityPlugins::SetAtomicRenderCallback(pCurrentAtomic, NULL);
    return pObject;
}

RwFrame *RecurseFrameChildrenToCloneCB(RwFrame *pFrame, void *pData)
{
    RwFrame *pParentCloneFrame = (RwFrame *)pData;
    RwFrame *pNewCloneFrame = RwFrameCreate();
    RwFrameAddChild(pParentCloneFrame, pNewCloneFrame);
    RwMatrix *pMatrix = RwFrameGetMatrix(pFrame);
    RwFrameTransform(pNewCloneFrame, pMatrix, rwCOMBINEREPLACE);
    RwFrameForAllObjects(pFrame, CloneAtomicToFrameCB, pNewCloneFrame);
    RwFrameForAllChildren(pFrame, RecurseFrameChildrenToCloneCB, pNewCloneFrame);
    return pNewCloneFrame;
}

void CPed::RemoveBodyPart(int32 index, int8 dirn)
{
    if (m_aPedFrames[index]->pFrame == NULL)
    {
        printf("Trying to remove ped component");
        return;
    }

    if (CLocalisation::ShootLimbs())
    {
        m_nPedFlags.bRemoveHead = true;
        m_nLimbRemoveIndex = index;
    }
}

void CPed::SpawnFlyingComponent(int32 index, int8 dirn)
{
}

uint8 CPed::DoesLOSBulletHitPed(CColPoint &colPoint)
{
    CVector vec(0.0f, 0.0f, 0.0f);
    RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)m_pRwObject);
    int32 bone = RpHAnimIDGetIndex(pHierarchy, m_aPedFrames[PED_FRAME_HEAD]->boneTag);
    RwMatrix *pMatrix = RpHAnimHierarchyGetMatrixArray(pHierarchy) + bone;
    RwV3dTransformPoints((RwV3d *)&vec, (RwV3d *)&vec, 1, pMatrix);

    if (m_nPedState == PED_FALL || colPoint.GetPosition().z < vec.z)
        return 1;
    if (vec.z + 0.2f > colPoint.GetPosition().z)
        return 2;
    return 0;
}

uint8 CPed::IsPedHeadAbovePos(float fTestHeight)
{
    CVector vec(0.0f, 0.0f, 0.0f);
    RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)m_pRwObject);
    int32 bone = RpHAnimIDGetIndex(pHierarchy, m_aPedFrames[PED_FRAME_HEAD]->boneTag);
    RwMatrix *pMatrix = RpHAnimHierarchyGetMatrixArray(pHierarchy) + bone;
    RwV3dTransformPoints((RwV3d *)&vec, (RwV3d *)&vec, 1, pMatrix);

    if (vec.z > GetPosition().z + fTestHeight)
        return true;
    return false;
}

void CPed::RemoveWeaponAnims(int32 nWeaponType, float fBlendDelta)
{
    CAnimBlendAssociation *pAnim;
    bool bFoundNonPartial = false;

    for (int32 i = 0; i < 34; i++)
    {
        pAnim = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_WEAPON_ATTACK);
        if (pAnim)
        {
            pAnim->SetFlag(ASSOC_DELETEFADEDOUT);
            if (pAnim->IsPartial())
                pAnim->SetBlendDelta(fBlendDelta);
            else
                bFoundNonPartial = true;
        }
    }

    if (bFoundNonPartial)
        CAnimManager::BlendAnimation((RpClump *)m_pRwObject, m_motionAnimGroup, ANIM_STD_IDLE, -fBlendDelta);
}
