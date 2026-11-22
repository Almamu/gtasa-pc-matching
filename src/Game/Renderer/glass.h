#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../Maths/matrix.h"

class CEntity;
class CFallingGlassPane;
class CPtrList;
class CVector;
class CVehicle;

// 0x70 bytes: CGlass::aGlassPanes steps 0x70 at a time
class CFallingGlassPane
{
public:
    CMatrix Matrix;  // 0x00
    CVector MoveSpeed;  // 0x48
    CVector Spin;  // 0x54
    uint32 TimeOfActivation;  // 0x60
    float GroundZ;  // 0x64
    float ScaleShatteredTexture;  // 0x68
    uint8 TriangleType;  // 0x6c
    bool Active;  // 0x6d
    bool bShattered;  // 0x6e
    bool bWindScreen;  // 0x6f
    void Update();
    void Render();
};

class CGlass
{
public:
    // GeneratePanesForWindow's TypeOfAccident: the DWARF's anonymous enum in the class (glass.h:93)
    enum
    {
        ALL_AT_ONCE,
        SLOWLY_FROM_POINT,
        SMASH_CAR_WINDSCREEN,
    };

    static UInt32 NumGlassEntities;
    static CEntity *apEntitiesToBeRendered[32];
    static CFallingGlassPane aGlassPanes[45];
    static void Init();
    static void Update();
    static CFallingGlassPane *FindFreePane();
    static void Render();
    static void GeneratePanesForWindow(UInt32 TypeOfAccident, CVector BaseCoors, CVector UpVec, CVector SideVec,
                                       CVector InitialSpeed, CVector CollisionPoint, float ExplodingForce,
                                       bool bShattered, bool bExplosion, Int32 NumberMultiplier, bool bArgWindScreen);
    static void AskForObjectToBeRenderedInGlass(CEntity *pEntity);
    // libGTASA's DWARF declares this (glass.h:116); no libGTASA unit defines it
    static void RenderEntityInGlass(CEntity *);
    static bool GlassObjectKeepsOwnModel(CEntity *pEntity);
    static UInt8 CalcAlphaWithNormal(CVector *pNormal);
    static void RenderHiLightPolys();
    static void RenderShatteredPolys();
    static void RenderReflectionPolys();
    static bool IsObjectGlass(CEntity *pEntity);
    static void WindowRespondsToCollision(CEntity *pEntity, float ImpulsMagnitude, CVector OtherGuysSpeed,
                                          CVector CollisionCoors, bool bExplosion);
    static void WindowRespondsToSoftCollision(CEntity *pEntity, float ImpulsMagnitude);
    static void WasGlassHitByBullet(CEntity *pEntity, CVector CoorsOfImpact);
    static void WindowRespondsToExplosion(CEntity *pEntity, CVector CoorsOfExplosion);
    static void CarWindscreenShatters(CVehicle *pVehicle, bool bExplosion);
    static bool HasGlassBeenShatteredAtCoors(float CoorsX, float CoorsY, float CoorsZ);
    static void FindWindowSectorList(CPtrList &list, float *pClosestDist, CEntity **ppNearestGlassEnt, float CoorsX,
                                     float CoorsY, float CoorsZ);
    static void BreakGlassPhysically(CVector Coors, float Radius);
};

#include "../Core/Entity.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/AtomicModelInfo.h"

inline bool CGlass::IsObjectGlass(CEntity *pEntity)
{
    if (!pEntity->GetIsTypeObject())
        return false;
    CAtomicModelInfo *pModel = CModelInfo::GetModelInfo(pEntity->GetModelIndex())->AsAtomicModelInfoPtr();
    if (!pModel)
        return false;
    return pModel->GetIsCodeGlass() || pModel->GetIsArtistGlass();
}

inline bool CGlass::GlassObjectKeepsOwnModel(CEntity *pEntity)
{
    // the DWARF's local (glass.h:139), Android's form
    CAtomicModelInfo *pModel = (CAtomicModelInfo *)CModelInfo::GetModelInfo(pEntity->GetModelIndex());
    return pModel->GetIsArtistGlass();
}
