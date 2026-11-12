#include "pointlights.h"

#include <rwcore.h>

#include "../Collision/ColPoint.h"
#include "../Core/Camera.h"
#include "../Core/World.h"
#include "../Maths/Maths.h"
#include "../RwStuff/setup.h"
#include "../Animation/CutsceneMgr.h"
#include "../Core/Timer.h"
#include "Sprite.h"
#include "clouds.h"
#include "weather.h"
#include "PostEffects.h"

void AddAnExtraDirectionalLight(RpWorld *world, float DirX, float DirY, float DirZ, float R, float G, float B);
void RemoveExtraDirectionalLights(RpWorld *world);

Int32 CPointLights::NumLights;
CRegisteredPointLight CPointLights::aLights[32];
CVector CPointLights::aCachedMapReads[32];
float CPointLights::aCachedMapReadResults[32];
Int32 CPointLights::NextCachedValue;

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
// (tiny2) The slot order (original Range, Multiplier, Distance, Delta, LightMult from the bottom) didn't move for: 0-63
// extern declarations ahead of the function (not a symbol-count effect), 1-19 unused float locals or 1-8 unused CVectors,
// Distance/RDistance/DotPr/Range/Multiplier/Delta in their own blocks, LightMult initialised at its declaration, sqrtf,
// `LightMult = LightMult * DistScaled`, `(1.0f - DistScaled)` written out at each use or in its own local; all 44 bytes.
// Floats DeltaX/Y/Z (any declaration order) give DeltaZ, DeltaY, DeltaX, Multiplier, Range, Distance, LightMult (48)
// (gp3c batch) generators (sink/hoist/tail/else/flip/swap/isplit/lone/probe 1-8; ~30) and combinations of: Multiplier =
// 1 - DistScaled before the pPointLightsTotal test (Android) or in its own local, LightMult initialised at its
// declaration, a separate Dir vector for the normalised delta, Delta.Magnitude(), a bracketed return: the frame never
// moves (all still 64 stack-offset differences); a Dir vector or Magnitude() change the code (29+)
// 44 bytes differ, all of them stack offsets: the original has Range at 0x10, Multiplier at 0x14, Delta at 0x1c and
// LightMult at 0x28, and this has Multiplier at 0x10, Range at 0x14, LightMult at 0x1c and Delta at 0x20. The order of the
// declarations, their scope and the names don't change it. Delta has to be a CVector, as x, y and z go up in memory
// Also tried (n4b): Android's separate DeltaX/Y/Z floats put LightMult in the original's slot but reverse the deltas;
// Multiplier hoisted, LightMult initialised at its declaration, Delta *= RDistance, Range in the loop: no better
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

// in .data, between other files' data
extern float FogSizes[8];

#ifdef NONMATCHING
// PC's is older than Android's: the coordinates are cut to 16 bits and rounded down with a %, the sprite's index comes
// from the shifted coordinates with its low bit as the test, and the light type is tested with ifs. The code and the
// frame's size are the original's; its locals' slots aren't. The original keeps the float Y in the slot of the integer
// Y it's loaded from, and Size, MinX, MaxX and the inner loop's start one slot higher. The order of the declarations
// doesn't change that. Without fX and fY, or with the second differences in DiffX and DiffY, the first dot product keeps DiffY on the
// FPU stack, and the frame is 4 bytes smaller
// (p2f) A parentheses search over assignments, comparisons, product terms and call arguments found nothing
void CPointLights::RenderFogEffect()
{
    Int32 Light, X, Y;
    Int16 Index;
    RwV3d ScreenPos;
    float MinX, MaxX, MinY, MaxY;
    float DiffX2, DiffY2, DiffX, DiffY, DiffZ, DotP, LenSq, PerpSq, Dist, CamDist, CamFade;
    float Intensity, LengthRel;
    float Strength;
    CColPoint TestColPoint;
    CEntity *TestEntity;
    float Size;
    float GroundZ;

    if (CCutsceneMgr::IsCutsceneRunning())
        return;

    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(gpCloudTex[0]));

    CSprite::InitSpriteBuffer();

    for (Light = 0; Light < NumLights; Light++)
    {
        if (aLights[Light].FogEffect == FOGEFF_ON || aLights[Light].FogEffect == FOGEFF_ALWAYS)
        {
            if (aLights[Light].FogEffect == FOGEFF_ON)
            {
                Strength = CWeather::Foggyness;
                Size = 9.0f;
            }
            else
            {
                Strength = 0.4f;
                Size = 3.0f;
            }

            if (Strength != 0.0f)
            {
                if (aLights[Light].Type == PLTYPE_DIRECTIONAL)
                {
                    CVector LightEnd = aLights[Light].Coors + aLights[Light].Dir * 12.0f;

                    if (LightEnd.x < aLights[Light].Coors.x)
                    {
                        MinX = LightEnd.x;
                        MaxX = aLights[Light].Coors.x;
                    }
                    else
                    {
                        MinX = aLights[Light].Coors.x;
                        MaxX = LightEnd.x;
                    }
                    if (LightEnd.y < aLights[Light].Coors.y)
                    {
                        MinY = LightEnd.y;
                        MaxY = aLights[Light].Coors.y;
                    }
                    else
                    {
                        MinY = aLights[Light].Coors.y;
                        MaxY = LightEnd.y;
                    }

                    MinX -= 5.0f;
                    MaxX += 5.0f;
                    MinY -= 5.0f;
                    MaxY += 5.0f;

                    for (X = (Int16)MinX - (Int16)MinX % 4; X <= (Int16)MaxX + 4; X += 4)
                    {
                        for (Y = (Int16)MinY - (Int16)MinY % 4; Y <= (Int16)MaxY + 4; Y += 4)
                        {
                            Index = ((X >> 2) ^ (Y >> 2)) & 15;
                            if (Index & 1)
                            {
                                Index >>= 1;

                                float fX = X, fY = Y;
                                DiffX = fX - aLights[Light].Coors.x;
                                DiffY = fY - aLights[Light].Coors.y;
                                DotP = DiffX * aLights[Light].Dir.x + DiffY * aLights[Light].Dir.y;
                                if (DotP > 0.0f && DotP < 12.0f &&
                                    DiffX * DiffX + DiffY * DiffY - DotP * DotP < 25.0f)
                                {
                                    float ScaleX, ScaleY;
                                    CVector FogPos(X, Y, aLights[Light].Coors.z + 10.0f);
                                    if (CWorld::ProcessVerticalLine(FogPos, FogPos.z - 20.0f, TestColPoint, TestEntity,
                                                                    true, false, false, false, true, false, NULL))
                                    {
                                        FogPos.z = TestColPoint.GetPosition().z + 1.3f;

                                        DiffX2 = X - aLights[Light].Coors.x;
                                        DiffY2 = Y - aLights[Light].Coors.y;
                                        DiffZ = FogPos.z - aLights[Light].Coors.z;
                                        DotP = DiffX2 * aLights[Light].Dir.x + DiffY2 * aLights[Light].Dir.y +
                                               DiffZ * aLights[Light].Dir.z;
                                        if (DotP > 0.0f && DotP < 12.0f)
                                        {
                                            LenSq = DiffX2 * DiffX2 + DiffY2 * DiffY2 + DiffZ * DiffZ;
                                            PerpSq = LenSq - DotP * DotP;

                                            if (PerpSq < 25.0f)
                                            {
                                                LengthRel = CMaths::Sqrt(LenSq);
                                                Intensity = DotP / LengthRel * Strength * 50.0f;
                                                Intensity *= 1.0f - (DotP / 12.0f) * (DotP / 12.0f);
                                                Intensity *= 1.0f - (CMaths::Sqrt(PerpSq) / 5.0f) *
                                                                        (CMaths::Sqrt(PerpSq) / 5.0f);

                                                if (CSprite::CalcScreenCoors(CVector(X, Y, FogPos.z), &ScreenPos,
                                                                             &ScaleX, &ScaleY, true, true))
                                                {
                                                    CSprite::RenderBufferedOneXLUSprite_Rotate_Aspect(
                                                        ScreenPos.x, ScreenPos.y, ScreenPos.z,
                                                        FogSizes[Index] * ScaleX, FogSizes[Index] * ScaleY,
                                                        Intensity * aLights[Light].Red, Intensity * aLights[Light].Green,
                                                        Intensity * aLights[Light].Blue, Intensity,
                                                        1.0f / ScreenPos.z,
                                                        (CTimer::GetTimeInMilliseconds() & 8191) * (6.28 / 8192.0),
                                                        255);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                else if (aLights[Light].Type == PLTYPE_POINTLIGHT || aLights[Light].Type == PLTYPE_ONLYFOGEFFECT ||
                         aLights[Light].Type == PLTYPE_ONLYFOGEFFECT_ALWAYS)
                {
                    if (ProcessVerticalLineUsingCache(aLights[Light].Coors, &GroundZ))
                    {
                        MinX = aLights[Light].Coors.x - Size;
                        MaxX = Size + aLights[Light].Coors.x;
                        MinY = aLights[Light].Coors.y - Size;
                        MaxY = Size + aLights[Light].Coors.y;

                        for (X = (Int16)MinX - (Int16)MinX % 2; X <= (Int16)MaxX + 2; X += 2)
                        {
                            for (Y = (Int16)MinY - (Int16)MinY % 2; Y <= (Int16)MaxY + 2; Y += 2)
                            {
                                Index = ((X / 2) ^ (Y / 2)) & 15;
                                if (Index & 1)
                                {
                                    Index >>= 1;

                                    Dist = CMaths::Sqrt((X - aLights[Light].Coors.x) * (X - aLights[Light].Coors.x) +
                                                        (Y - aLights[Light].Coors.y) * (Y - aLights[Light].Coors.y));
                                    if (Dist < Size)
                                    {
                                        CamDist = CMaths::Sqrt(
                                            (X - TheCamera.GetPosition().x) * (X - TheCamera.GetPosition().x) +
                                            (Y - TheCamera.GetPosition().y) * (Y - TheCamera.GetPosition().y));
                                        if (CamDist < 15.0f)
                                        {
                                            if (CamDist < 7.5f)
                                                CamFade = 1.0f;
                                            else
                                                CamFade = 1.0f - (CamDist - 7.5f) / 7.5f;

                                            Intensity =
                                                (1.0f - (Dist / Size) * (Dist / Size)) * CamFade * Strength * 37.0f;

                                            float ScaleX, ScaleY;
                                            CVector FogPos(X, Y, GroundZ + 1.6f);
                                            if (CSprite::CalcScreenCoors(FogPos, &ScreenPos, &ScaleX, &ScaleY, true, true))
                                            {
                                                CSprite::RenderBufferedOneXLUSprite_Rotate_Aspect(
                                                    ScreenPos.x, ScreenPos.y, ScreenPos.z, FogSizes[Index] * ScaleX,
                                                    FogSizes[Index] * ScaleY * 0.7f, Intensity * aLights[Light].Red,
                                                    Intensity * aLights[Light].Green, Intensity * aLights[Light].Blue,
                                                    Intensity, 1.0f / ScreenPos.z,
                                                    ((CTimer::GetTimeInMilliseconds() + Index * 2300) & 32767) *
                                                        (6.28 / 32768.0),
                                                    255);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    CSprite::FlushSpriteBuffer();
}
#endif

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

// 700be0, after CPointLights::RenderFogEffect and ahead of PostEffects.cpp's inline copies, so the original has it at
// the end of this file. Android's is an inline in PostEffects.h that only clamps below 0; PC's clamps to [0, 1].
void CPostEffects::SpeedFXManualSpeedForThisFrame(float fSpeed)
{
    if (fSpeed < 0.0f)
        m_fSpeedFXManualSpeedCurrentFrame = 0.0f;
    else if (fSpeed > 1.0f)
        m_fSpeedFXManualSpeedCurrentFrame = 1.0f;
    else
        m_fSpeedFXManualSpeedCurrentFrame = fSpeed;
}
