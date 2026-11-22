// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CEntity;
class CPhysical;
class CPtrList;
class CRealTimeShadow;
class CVehicle;

enum
{
    SHAD_TYPE_NONE,
    SHAD_TYPE_DARK,
    SHAD_TYPE_ADDITIVE,
    SHAD_TYPE_MASKCOLOR,
    SHAD_TYPE_OIL,
    SHAD_TYPE_OIL_BURNING,
    SHAD_TYPE_OIL_DONE_BURNING,
    SHAD_TYPE_OIL_JUST_IGNITED,
    SHAD_TYPE_SCRIPT_OIL,
};

// 0x34 bytes
struct CStoredShadow
{
    CVector Coors;  // 0x00
    float ForwardX;  // 0x0c
    float ForwardY;  // 0x10
    float SideX;  // 0x14
    float SideY;  // 0x18
    float ShadowDepth;  // 0x1c
    float TextureScale;  // 0x20
    RwTexture *pTex;  // 0x24
    CRealTimeShadow *pRealTimeShadow;  // 0x28
    Int16 Brightness;  // 0x2c
    UInt8 Type;  // 0x2e
    UInt8 Red;  // 0x2f
    UInt8 Green;  // 0x30
    UInt8 Blue;  // 0x31
    UInt8 OnWater : 1;  // 0x32
    UInt8 bRendered : 1;
    UInt8 bIsPlayer : 1;
};

// 0x68 bytes
struct CPolyBunch
{
    CVector Coors[7];  // 0x00
    CPolyBunch *pNext;  // 0x54
    Int16 NumPoints;  // 0x58
    UInt8 nTextureX[7];  // 0x5a
    UInt8 nTextureY[7];  // 0x61
};

// 0x40 bytes
class CStaticShadow
{
public:
    UInt32 ID;  // 0x00
    CPolyBunch *pFirstBunch;  // 0x04
    UInt32 TimeAdded;  // 0x08
    CVector Coors;  // 0x0c
    float ForwardX;  // 0x18
    float ForwardY;  // 0x1c
    float SideX;  // 0x20
    float SideY;  // 0x24
    float ShadowDepth;  // 0x28
    float TextureScale;  // 0x2c
    RwTexture *pTex;  // 0x30
    Int16 Brightness;  // 0x34
    UInt8 Type;  // 0x36
    UInt8 Red;  // 0x37
    UInt8 Green;  // 0x38
    UInt8 Blue;  // 0x39
    UInt8 UpdatedThisFrame;  // 0x3a
    bool bRendered;  // 0x3b
    bool bFromTree;  // 0x3c
    UInt8 lightingMult;  // 0x3d
    void Free();
};

// 0x38 bytes
struct CPermanentShadow
{
    CVector Coors;  // 0x00
    float ForwardX;  // 0x0c
    float ForwardY;  // 0x10
    float SideX;  // 0x14
    float SideY;  // 0x18
    float ShadowDepth;  // 0x1c
    float TextureScale;  // 0x20
    UInt32 StartTime;  // 0x24
    UInt32 Duration;  // 0x28
    RwTexture *pTex;  // 0x2c
    Int16 Brightness;  // 0x30
    UInt8 Type;  // 0x32
    UInt8 Red;  // 0x33
    UInt8 Green;  // 0x34
    UInt8 Blue;  // 0x35
};

enum VEH_SHD_TYPE
{
    VEHICLE_SHADOW_CAR,
    VEHICLE_SHADOW_BIKE,
    VEHICLE_SHADOW_HELI,
    VEHICLE_SHADOW_PLANE,
    VEHICLE_SHADOW_RCBARON,
    VEHICLE_SHADOW_HUGEPLANE,
    VEHICLE_SHADOW_DEFAULT = 0,
};

class CShadows
{
public:
    static UInt16 ShadowsStoredToBeRendered;
    static CStoredShadow asShadowsStored[48];
    static CPolyBunch aPolyBunches[360];
    static CStaticShadow aStaticShadows[48];
    static CPolyBunch *pEmptyBunchList;
    static CPermanentShadow aPermanentShadows[48];
    static void Init();
    static void Shutdown();
    static void AddPermanentShadow(UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX, float ForwardY,
                                   float SideX, float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue,
                                   float ShadowDepth, UInt32 Duration, float TextureScale);
    static bool StoreStaticShadow(UInt32 ID, UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX,
                                  float ForwardY, float SideX, float SideY, Int16 Brightness, UInt8 Red, UInt8 Green,
                                  UInt8 Blue, float ShadowDepth, float TextureScale, float MaxDist, bool bFromTree,
                                  float Margin);
    static void StoreShadowToBeRendered(UInt8 Type, CVector *pCoors, float ForwardX, float ForwardY, float SideX,
                                        float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue);
    static void StoreShadowToBeRendered(UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX,
                                        float ForwardY, float SideX, float SideY, Int16 Brightness, UInt8 Red,
                                        UInt8 Green, UInt8 Blue, float ShadowDepth, bool OnWater, float TextureScale,
                                        CRealTimeShadow *pRealTimeShadow, bool bIsPlayer);
    static void StoreShadowForVehicle(CVehicle *pVehicle, VEH_SHD_TYPE VehicleShadowType);
    static void StoreCarLightShadow(CVehicle *pCar, Int32 ID, RwTexture *pTexture, CVector *pShadowPos, float ForwardX,
                                    float ForwardY, float SideX, float SideY, UInt8 Red, UInt8 Green, UInt8 Blue,
                                    float Radius);
    static void StoreShadowForPedObject(CEntity *pPed, float ShadowDisplacementX, float ShadowDisplacementY, float ShadowFrontX,
                                        float ShadowFrontY, float ShadowSideX, float ShadowSideY);
    // bool in Android, but PC's leaves al alone and CRealTimeShadowManager::Update never asks
    static void StoreRealTimeShadow(CPhysical *pPhysical, float ShadowDisplacementX, float ShadowDisplacementY,
                                    float ShadowFrontX, float ShadowFrontY, float ShadowSideX, float ShadowSideY);
    static void StoreShadowForTree(CEntity *pTree);
    static void StoreShadowForPole(CEntity *pPole, float OffsetX, float OffsetY, float ShiftUp, float Length,
                                   float Width, UInt32 Number);
    static void SetRenderModeForShadowType(UInt8 ShadowType);
    static void RenderStoredShadows(bool renderAdditive);
    static void RenderStaticShadows(bool renderAdditive);
    static void GeneratePolysForStaticShadow(Int16 ShadowNum);
    static void CastShadowSectorList(CPtrList &list, float XMin, float YMin, float XMax, float YMax,
                                     CVector *pShadowPos, float ForwardX, float ForwardY, float SideX, float SideY,
                                     Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue, float ShadowDepth,
                                     float TextureScale, CPolyBunch **ppBunch, UInt8 *lightingMult, Int32 ShadowType);
    static void CastPlayerShadowSectorList(CPtrList &list, float XMin, float YMin, float XMax, float YMax,
                                           CVector *pShadowPos, float ForwardX, float ForwardY, float SideX,
                                           float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue,
                                           float ShadowDepth, float TextureScale, CPolyBunch **ppBunch,
                                           UInt8 *lightingMult, Int32 ShadowType);
    static void CastRealTimeShadowSectorList(CPtrList &list, float XMin, float YMin, float XMax, float YMax,
                                             CVector *pShadowPos, float ForwardX, float ForwardY, float SideX,
                                             float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue,
                                             float ShadowDepth, float TextureScale, CPolyBunch **ppBunch,
                                             CRealTimeShadow *pRealTimeShadow, UInt8 *lightingMult);
    static void CastShadowEntityXY(CEntity *pEntity, float XMin, float YMin, float XMax, float YMax,
                                   CVector *pShadowPos, float ForwardX, float ForwardY, float SideX, float SideY,
                                   Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue, float ShadowDepth,
                                   float TextureScale, CPolyBunch **ppBunch, UInt8 *lightingMult, Int32 ShadowType);
    static void CastShadowEntityXYZ(CEntity *pEntity, CVector *pShadowPos, float ForwardX, float ForwardY, float SideX,
                                    float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue,
                                    float ShadowDepth, float TextureScale, CPolyBunch **ppBunch,
                                    CRealTimeShadow *pRealTimeShadow, UInt8 *lightingMult);
    static void UpdateStaticShadows();
    static void UpdatePermanentShadows();
    static void RemoveOilInArea(float MinX, float MaxX, float MinY, float MaxY);
    static void PrintDebugPoly(CVector *pVect1, CVector *pVect2, CVector *pVect3);
    static void CalcPedShadowValues(CVector UnitVecToLight, float *pShadowFrontX, float *pShadowFrontY,
                                    float *pShadowSideX, float *pShadowSideY, float *pShadowDisplacementX,
                                    float *pShadowDisplacementY);
    static void RenderExtraPlayerShadows();
    static void RenderIndicatorShadow(UInt32 ID, UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX,
                                      float ForwardY, float SideX, float SideY, Int16 Brightness);
    static void TidyUpShadows();
    static void GunShotSetsOilOnFire(const CVector *pShotStart, const CVector *pShotEnd);
    static void AffectColourWithLighting(uint8 shadowType, uint8 lightingMult, uint8 origR, uint8 origG, uint8 origB,
                                         uint8 *r, uint8 *g, uint8 *b);
};

class RenderBuffer
{
    static Int32 IndicesToBeStored;
    static Int32 VerticesToBeStored;

public:
    static void ClearRenderBuffer();
    static void StartStoring(int32 IndicesWeNeed, int32 VerticesWeNeed, RwImVertexIndex **ppIndex,
                             RwIm3DVertex **ppVertex);
    static void StopStoring();
    static void RenderStuffInBuffer();
};

extern RwTexture *gpShadowCarTex;
extern RwTexture *gpShadowPedTex;
extern RwTexture *gpShadowHeliTex;
extern RwTexture *gpShadowBikeTex;
extern RwTexture *gpShadowBaronTex;
extern RwTexture *gpShadowExplosionTex;
extern RwTexture *gpShadowHeadLightsTex;
extern RwTexture *gpShadowHeadLightsTex2;
extern RwTexture *gpBloodPoolTex;
extern RwTexture *gpHandManTex;
extern RwTexture *gpCrackedGlassTex;
extern RwTexture *gpPostShadowTex;
extern float MAX_DISTANCE_PED_SHADOWS;
extern float MAX_DISTANCE_PED_SHADOWS_SQR;
