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

void AddAnExtraDirectionalLight(RpWorld *world, float DirX, float DirY, float DirZ, float R, float G, float B);
void RemoveExtraDirectionalLights(RpWorld *world);

Int32 CPointLights::NumLights;
CRegisteredPointLight CPointLights::aLights[NUM_POINTLIGHTS];
CVector CPointLights::aCachedMapReads[NUM_CACHED_MAP_READS];
float CPointLights::aCachedMapReadResults[NUM_CACHED_MAP_READS];
Int32 CPointLights::NextCachedValue;

void CPointLights::Init()
{
    Int32 C;

    NextCachedValue = 0;

    for (C = 0; C < NUM_CACHED_MAP_READS; C++)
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
            if (NumLights < NUM_POINTLIGHTS)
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

// PC: no MultNorm, the total takes a third of each colour, and the falloff is flat up to half the range. The deltas
// and the normalised direction are Android's separate floats (DeltaX/Y/Z, DirX/Y/Z), not a CVector: the original has
// them above Range, Multiplier and Distance and below LightMult, which a 12-byte local can't be, as cl packs the frame
// by size first (docs/decompiling.md#the-stack-frame), and each Dir takes its Delta's slot.
float CPointLights::GenerateLightsAffectingObject(const CVector *pCoors, float *pPointLightsTotal, CEntity *pEntity)
{
    float Range, DeltaX, DeltaY, DeltaZ, Distance, Multiplier;
    float LightMult, DistScaled, RDistance, DirX, DirY, DirZ, DotPr;
    Int16 Light;

    LightMult = 1.0f;

    for (Light = 0; Light < NumLights; Light++)
    {
        if (aLights[Light].Type != PLTYPE_ONLYFOGEFFECT_ALWAYS && aLights[Light].Type != PLTYPE_ONLYFOGEFFECT)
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
                            if (aLights[Light].Type == PLTYPE_ANTILIGHT)
                            {
                                // The division is in both arms, where Android works DistScaled out once ahead of the
                                // test (#2164): the original's line table (libGTASA.so) has its one vdiv at line 0,
                                // between the distance test (PointLights.cpp:179) and the type test (181), which r15c
                                // clang gives two divisions hoisted out of the arms and not one of its own statement.
                                // Here the frame wants the extra reference to Range and Distance (Range below
                                // Multiplier, Distance below the deltas), and cl merges the two into the one ahead of the
                                // jump (docs/symptoms/2026-11-13-0710-code-cl-merges-*)
                                LightMult = CMaths::MultNorm(LightMult, Distance / Range);
                            }
                            else
                            {
                                DistScaled = Distance / Range;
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
                                    DirX = CMaths::MultNorm(DeltaX, RDistance);
                                    DirY = CMaths::MultNorm(DeltaY, RDistance);
                                    DirZ = CMaths::MultNorm(DeltaZ, RDistance);

                                    if (aLights[Light].Type == PLTYPE_DIRECTIONAL &&
                                        aLights[Light].pCastingEntity != pEntity)
                                    {
                                        // libGTASA's DotPr has no location: the negation folds into the subtraction
                                        // below, and only with `-(` do 223's columns (66, 69) and 224's (97) put both
                                        // statements at one column. Line 224 inlines MultNorm(x, 2.0f), Max(0.0f, x)
                                        // and MultNorm(Multiplier, x), the order their parameters' locations give.
                                        DotPr = -(CMaths::MultNorm(DirX, aLights[Light].Dir.x) +
                                                  CMaths::MultNorm(DirY, aLights[Light].Dir.y) +
                                                  CMaths::MultNorm(DirZ, aLights[Light].Dir.z));
                                        Multiplier = CMaths::MultNorm(
                                            Multiplier, CMaths::Max(0.0f, CMaths::MultNorm(DotPr - 0.5f, 2.0f)));
                                    }

                                    if (Multiplier > 0.0f)
                                    {
                                        // The colour is MultNorm's first argument: libGTASA's `a` holds it (231-233)
                                        AddAnExtraDirectionalLight(Scene.world, DirX, DirY, DirZ,
                                                                   CMaths::MultNorm(aLights[Light].Red, Multiplier),
                                                                   CMaths::MultNorm(aLights[Light].Green, Multiplier),
                                                                   CMaths::MultNorm(aLights[Light].Blue, Multiplier));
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
        if (aLights[Light].Type != PLTYPE_ONLYFOGEFFECT_ALWAYS && aLights[Light].Type != PLTYPE_ONLYFOGEFFECT)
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
                            if (aLights[Light].Type == PLTYPE_ANTILIGHT)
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

// PC's is older than Android's: the coordinates are cut to 16 bits and rounded down with a %, the sprite's index comes
// from the shifted coordinates with its low bit as the test, and the light type is tested with ifs. X, Y and Index
// are each loop nest's own (the original has them in other slots in the two), and the directional light's second
// differences are stored in DiffX and DiffY again, where Android has DiffX2 and DiffY2: the original has one slot
// for both
// The directional light's ground height reads TestColPoint's m_vecPosition directly: libGTASA's DWARF lists no CColPoint
// accessor among the function's inlined calls (a reference getter can leave none, so it doesn't prove it). Through
// GetPosition() the point light's squared camera distance loads its x term's factors the other way round, as one
// local-class symbol more (the getter's `this`) moves its C2 numbers (getpos3, 2026-11-14)
void CPointLights::RenderFogEffect()
{
    RwV3d ScreenPos;
    float MinX, MaxX, MinY, MaxY;
    float DiffX, DiffY, DiffZ, DotP, LenSq, PerpSq, Dist, CamDist, CamFade;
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

    for (Int32 Light = 0; Light < NumLights; Light++)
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

                    for (Int32 X = (Int16)MinX - (Int16)MinX % 4; X <= (Int16)MaxX + 4; X += 4)
                    {
                        for (Int32 Y = (Int16)MinY - (Int16)MinY % 4; Y <= (Int16)MaxY + 4; Y += 4)
                        {
                            Int16 Index = ((X >> 2) ^ (Y >> 2)) & 15;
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
                                        FogPos.z = TestColPoint.m_vecPosition.z + 1.3f;

                                        DiffX = X - aLights[Light].Coors.x;
                                        DiffY = Y - aLights[Light].Coors.y;
                                        DiffZ = FogPos.z - aLights[Light].Coors.z;
                                        DotP = DiffX * aLights[Light].Dir.x + DiffY * aLights[Light].Dir.y +
                                               DiffZ * aLights[Light].Dir.z;
                                        if (DotP > 0.0f && DotP < 12.0f)
                                        {
                                            LenSq = DiffX * DiffX + DiffY * DiffY + DiffZ * DiffZ;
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

                        for (Int32 X = (Int16)MinX - (Int16)MinX % 2; X <= (Int16)MaxX + 2; X += 2)
                        {
                            for (Int32 Y = (Int16)MinY - (Int16)MinY % 2; Y <= (Int16)MaxY + 2; Y += 2)
                            {
                                Int16 Index = ((X / 2) ^ (Y / 2)) & 15;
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

bool CPointLights::ProcessVerticalLineUsingCache(CVector Coors, float *pResult)
{
    for (int32 C = 0; C < NUM_CACHED_MAP_READS; C++)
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
        aCachedMapReads[NextCachedValue] = Coors;
        aCachedMapReadResults[NextCachedValue] = TestColPoint.GetPosition().z;
        NextCachedValue = (NextCachedValue + 1) % NUM_CACHED_MAP_READS;
        *pResult = TestColPoint.GetPosition().z;
        return true;
    }

    return false;
}
