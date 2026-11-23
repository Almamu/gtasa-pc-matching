// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwplcore.h>
#include "dma.h"
#include "../Maths/Vector.h"

class CBaseModelInfo;
class CEntity;
class CPhysical;
class CPtrList;
struct EntityInfo;

extern float FadeDistMult;

inline float GetFadeDistMult()
{
    return FadeDistMult;
}

class CRenderer
{
public:
    static CVector ms_vecCameraPosition;
    static float ms_fCameraHeading;
    static float ms_fFarClipPlane;
    static bool ms_bRenderOutsideTunnels;
    static bool ms_bRenderTunnels;
    static float ms_lodDistScale;
    static void SetLodDistanceScale(float scale) { ms_lodDistScale = scale; }
    static float GetLodDistanceScale() { return ms_lodDistScale; }
protected:
    static int32 ms_nNoOfVisibleEntities;
    static int32 ms_nNoOfVisibleLods;
    static int32 ms_nNoOfVisibleSuperLods;
    static int32 ms_nNoOfInVisibleEntities;
    static CEntity *ms_aVisibleEntityPtrs[1000];
    static CEntity *ms_aVisibleLodPtrs[1000];
    static CEntity *ms_aVisibleSuperLodPtrs[50];
    static CEntity *ms_aInVisibleEntityPtrs[150];
public:
    static bool m_loadingPriority;
protected:
    static bool ms_bInTheSky;
    static CEntity *m_pFirstPersonVehicle;
    static float ms_lowLodDistScale;
    static EntityInfo *ms_pLodRenderList;
    static EntityInfo *ms_pLodDontRenderList;
public:
    static void SetIsLoadingPriority(bool pri) { m_loadingPriority = pri; }
    static bool IsLoadingPriority() { return m_loadingPriority; }
    static float GetLowLodDistanceScale() { return ms_lowLodDistScale; }
    static void Init();
    static void Shutdown();
    static void ConstructReflectionList();  // Android's Renderer.h:51 and the DWARF's: libGTASA's, not PC's
    static void ConstructRenderList();
    static void PreRender();
    static void RenderRoads();
    static void RenderEverythingBarRoads();
    static void RenderFadingInEntities();
    static void RenderFadingInUnderwaterEntities();
    // libGTASA's DWARF declares these two (Renderer.h:102, 103) and no unit of libGTASA defines them; they pay for the
    // count-fragile units' header moves (#3499)
    static void RenderVehiclesButNotBoats();
    static void RenderBoats();
    static void RenderFirstPersonVehicle();
    static void RenderOneRoad(CEntity *pEntity);
    static void RenderOneNonRoad(CEntity *pEntity);
    static bool SetupVehiclePedLights(CPhysical *pEntity);
    static void RemoveVehiclePedLights(CPhysical *pEntity, bool ResetColours);
    static void RequestObjectsInDirection(const CVector &posn, float heading, int32 flags);
    static void RequestObjectsInFrustum(RwMatrix *pMatrix, int32 flags);
    static int32 GetObjectsInFrustum(CEntity **pEntityList, float farPlane, RwMatrix *pMatrix);
    enum VisibilityState
    {
        ENTITY_INVISIBLE,
        ENTITY_VISIBLE,
        ENTITY_OFFSCREEN,
        ENTITY_STREAM_MODEL,
    };
    static CRenderer::VisibilityState SetupEntityVisibility(CEntity *pEntity, float &dist);
    static CRenderer::VisibilityState SetupBigBuildingVisibility(CEntity *pEntity, float &dist);
    static CRenderer::VisibilityState SetupMapEntityVisibility(CEntity *pEntity, CBaseModelInfo *pModelInfo, float dist,
                                                               bool doStream);
    static bool ShouldModelBeStreamed(CEntity *pEntity, const CVector &posn, float farPlane);
protected:
    static void AddEntityToRenderList(CEntity *pEntity, float dist);
    static void ScanWorld();
    static void ConstructPtrList(Int32 BlockX, Int32 BlockY);
    static void ScanSectorList(Int32 BlockX, Int32 BlockY);
    static void ScanSectorList_RequestModels(Int32 BlockX, Int32 BlockY);
    static void ScanPtrList_RequestModels(CPtrList &ptrList);
    static void ScanSectorList_ListModels(Int32 BlockX, Int32 BlockY);
    static void ScanSectorList_ListModelsVisible(Int32 BlockX, Int32 BlockY);
    static void ScanBigBuildingList(Int32 BlockX, Int32 BlockY);
    static EntityInfo *GetLodRenderListBase();
    static EntityInfo *GetLodDontRenderListBase();
    static void ResetLodRenderLists();
    static void AddToLodRenderList(CEntity *pEntity, float dist);
    static void AddToLodDontRenderList(CEntity *pEntity, float dist);
    static void ProcessLodRenderLists();
public:
    // libGTASA's DWARF declares this (Renderer.h:107); no libGTASA unit defines it: a payment (#3499)
    static void RenderOneFadingObject(Int32);
    // libGTASA's DWARF declares this (Renderer.h:119); no libGTASA unit defines it: a payment (#3499)
    static float GetFadeDistance(CEntity *, CBaseModelInfo *);
};
