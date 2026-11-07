// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CEntity;
class CPhysical;
class CVector;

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

class CVehicle;

class CShadows
{
public:
    static void AddPermanentShadow(UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX, float ForwardY,
                                   float SideX, float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue,
                                   float ShadowDepth, UInt32 Duration, float TextureScale);
    static bool StoreRealTimeShadow(CPhysical *pPhysical, float ShadowDisplacementX, float ShadowDisplacementY,
                                    float ShadowFrontX, float ShadowFrontY, float ShadowSideX, float ShadowSideY);
    static void RenderExtraPlayerShadows();
    static void StoreShadowForVehicle(CVehicle *pCar, VEH_SHD_TYPE eShadowType);
    static void StoreShadowForPedObject(CEntity *pPed, float fDisplacementX, float fDisplacementY, float fFrontX,
                                        float fFrontY, float fSideX, float fSideY);
    static bool StoreStaticShadow(UInt32 ID, UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX,
                                  float ForwardY, float SideX, float SideY, Int16 Brightness, UInt8 Red, UInt8 Green,
                                  UInt8 Blue, float ShadowDepth, float TextureScale, float MaxDist, bool bFromTree,
                                  float Margin);
    static void CalcPedShadowValues(CVector UnitVecToLight, float *pShadowFrontX, float *pShadowFrontY,
                                    float *pShadowSideX, float *pShadowSideY, float *pShadowDisplacementX,
                                    float *pShadowDisplacementY);
};

extern RwTexture *gpShadowExplosionTex;
extern RwTexture *gpBloodPoolTex;
