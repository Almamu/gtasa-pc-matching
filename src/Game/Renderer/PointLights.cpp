#include "pointlights.h"

#include <rwcore.h>

#include "../Collision/ColPoint.h"
#include "../Core/Camera.h"
#include "../Core/World.h"
#include "../Maths/Maths.h"
#include "../RwStuff/setup.h"

void AddAnExtraDirectionalLight(RpWorld *world, float DirX, float DirY, float DirZ, float R, float G, float B);
void RemoveExtraDirectionalLights(RpWorld *world);

void CPointLights::Init()
{
    Int32 C;

    NextCachedValue = 0;

    for (C = 0; C < 32; C++)
    {
        aCachedMapReads[C] = CVector(0.0f, 0.0f, 0.0f);
        aCachedMapReadResults[C] = 0.0f;
    }
}

void CPointLights::AddLight(UInt8 Type, CVector Coors, CVector Dir, float Range, float Red, float Green, float Blue,
                            UInt8 FogEffect, bool bCastsShadowFromPlayerCarAndPed, CEntity *pArgCastingEntity)
{
    float DiffX, DiffY, Distance, Mult;

    DiffX = Coors.x - TheCamera.GetPosition().x;
    if (DiffX < Range + 15.0f && DiffX > -(Range + 15.0f))
    {
        DiffY = Coors.y - TheCamera.GetPosition().y;
        if (DiffY < Range + 15.0f && DiffY > -(Range + 15.0f))
        {
            if (NumLights < 32)
            {
                Distance = CMaths::Sqrt(DiffX * DiffX + DiffY * DiffY +
                                        (Coors.z - TheCamera.GetPosition().z) * (Coors.z - TheCamera.GetPosition().z));
                if (Distance < Range + 15.0f)
                {
                    aLights[NumLights].Type = Type;
                    aLights[NumLights].FogEffect = FogEffect;
                    aLights[NumLights].Coors = Coors;
                    aLights[NumLights].Dir = Dir;
                    aLights[NumLights].Range = Range;
                    aLights[NumLights].bCastsShadowFromPlayerCarAndPed = bCastsShadowFromPlayerCarAndPed;
                    aLights[NumLights].pCastingEntity = pArgCastingEntity;

                    if (Distance < (Range + 15.0f) * 0.75f)
                    {
                        aLights[NumLights].Red = Red;
                        aLights[NumLights].Green = Green;
                        aLights[NumLights].Blue = Blue;
                    }
                    else
                    {
                        Mult = 1.0f - (Distance / (Range + 15.0f) - 0.75f) * 4.0f;
                        aLights[NumLights].Red = Mult * Red;
                        aLights[NumLights].Green = Mult * Green;
                        aLights[NumLights].Blue = Mult * Blue;
                    }
                    NumLights++;
                }
            }
        }
    }
}

#ifdef NONMATCHING
// 44 bytes differ, all of them stack offsets: the original has Range at 0x10, Multiplier at 0x14, Delta at 0x1c and
// LightMult at 0x28, and this has Multiplier at 0x10, Range at 0x14, LightMult at 0x1c and Delta at 0x20. The order of the
// declarations, their scope and the names don't change it. Delta has to be a CVector, as x, y and z go up in memory
float CPointLights::GenerateLightsAffectingObject(const CVector *pCoors, float *pPointLightsTotal, CEntity *pEntity)
{
    CVector Delta;
    float Range, Distance, Multiplier;
    float LightMult, DistScaled, RDistance, DotPr;
    Int16 Light;

    LightMult = 1.0f;

    for (Light = 0; Light < NumLights; Light++)
    {
        if (aLights[Light].Type != 3 && aLights[Light].Type != 4)
        {
            Range = aLights[Light].Range;
            Delta.x = aLights[Light].Coors.x - pCoors->x;
            if (Delta.x > -Range && Delta.x < Range)
            {
                Delta.y = aLights[Light].Coors.y - pCoors->y;
                if (Delta.y > -Range && Delta.y < Range)
                {
                    Delta.z = aLights[Light].Coors.z - pCoors->z;
                    if (Delta.z > -Range && Delta.z < Range)
                    {
                        Distance = CMaths::Sqrt(Delta.x * Delta.x + Delta.y * Delta.y + Delta.z * Delta.z);
                        if (Distance < Range)
                        {
                            DistScaled = Distance / Range;
                            if (aLights[Light].Type == 2)
                            {
                                LightMult *= DistScaled;
                            }
                            else
                            {
                                if (pPointLightsTotal)
                                {
                                    Multiplier = 1.0f - DistScaled;
                                    *pPointLightsTotal += Multiplier * aLights[Light].Red * (1.0f / 3.0f);
                                    *pPointLightsTotal += Multiplier * aLights[Light].Green * (1.0f / 3.0f);
                                    *pPointLightsTotal += Multiplier * aLights[Light].Blue * (1.0f / 3.0f);
                                }

                                if (DistScaled < 0.5f)
                                    Multiplier = 1.0f;
                                else
                                    Multiplier = 1.0f - (DistScaled - 0.5f) * 2.0f;

                                if (Distance != 0.0f)
                                {
                                    RDistance = 1.0f / Distance;
                                    Delta.x *= RDistance;
                                    Delta.y *= RDistance;
                                    Delta.z *= RDistance;

                                    if (aLights[Light].Type == 1 && aLights[Light].pCastingEntity != pEntity)
                                    {
                                        DotPr = Delta.x * aLights[Light].Dir.x + Delta.y * aLights[Light].Dir.y +
                                                Delta.z * aLights[Light].Dir.z;
                                        Multiplier *= CMaths::Max(0.0f, (-DotPr - 0.5f) * 2.0f);
                                    }

                                    if (Multiplier > 0.0f)
                                    {
                                        AddAnExtraDirectionalLight(Scene.world, Delta.x, Delta.y, Delta.z,
                                                                   Multiplier * aLights[Light].Red,
                                                                   Multiplier * aLights[Light].Green,
                                                                   Multiplier * aLights[Light].Blue);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return LightMult;
}
#endif

float CPointLights::GetLightMultiplier(const CVector *pCoors)
{
    float DeltaX, DeltaY, DeltaZ;
    float Range, Multiplier;
    float Distance, DistScaled;
    float lightMult = 1.0f;
    float lightTotal = 0.0f;
    Int16 Light;

    for (Light = 0; Light < NumLights; Light++)
    {
        if (aLights[Light].Type != 3 && aLights[Light].Type != 4)
        {
            Range = aLights[Light].Range;
            DeltaX = aLights[Light].Coors.x - pCoors->x;
            if (DeltaX > -Range && DeltaX < Range)
            {
                DeltaY = aLights[Light].Coors.y - pCoors->y;
                if (DeltaY > -Range && DeltaY < Range)
                {
                    DeltaZ = aLights[Light].Coors.z - pCoors->z;
                    if (DeltaZ > -Range && DeltaZ < Range)
                    {
                        Distance = CMaths::Sqrt(DeltaX * DeltaX + DeltaY * DeltaY + DeltaZ * DeltaZ);
                        if (Distance < Range)
                        {
                            DistScaled = Distance / Range;
                            if (aLights[Light].Type == 2)
                            {
                                lightMult *= DistScaled;
                            }
                            else
                            {
                                Multiplier = 1.0f - DistScaled;

                                lightTotal += Multiplier * aLights[Light].Red * (1.0f / 3.0f);
                                lightTotal += Multiplier * aLights[Light].Green * (1.0f / 3.0f);
                                lightTotal += Multiplier * aLights[Light].Blue * (1.0f / 3.0f);
                            }
                        }
                    }
                }
            }
        }
    }

    return lightTotal + lightMult;
}

void CPointLights::RemoveLightsAffectingObject()
{
    RemoveExtraDirectionalLights(Scene.world);
}

bool CPointLights::ProcessVerticalLineUsingCache(CVector Coors, float *pResult)
{
    for (int32 C = 0; C < 32; C++)
    {
        if (aCachedMapReads[C] == Coors)
        {
            *pResult = aCachedMapReadResults[C];
            return true;
        }
    }

    CColPoint TestColPoint;
    CEntity *TestEntity;

    if (CWorld::ProcessVerticalLine(Coors, Coors.z - 20.0f, TestColPoint, TestEntity, true, false, false, false, true,
                                    false, NULL))
    {
        aCachedMapReadResults[NextCachedValue] = TestColPoint.GetPosition().z;
        aCachedMapReads[NextCachedValue] = Coors;
        NextCachedValue = (NextCachedValue + 1) % 32;
        *pResult = TestColPoint.GetPosition().z;
        return true;
    }

    return false;
}
