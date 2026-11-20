#pragma once

#include "../Core/dma.h"

class CDraw
{
protected:
    static float ms_fNearClipZ;
    static float ms_fFarClipZ;
    static float ms_fLODDistance;
    static float ms_fFOV;
    static float ms_fAspectRatio;
    static int32 Drawn;
    static int32 NotDrawn;
public:
    static UInt8 FadeRed;
    static UInt8 FadeGreen;
    static UInt8 FadeBlue;
    static UInt8 FadeValue;
    static void SetNearClipZ(float NearClipZ) { ms_fNearClipZ = NearClipZ; }
    static float GetNearClipZ() { return ms_fNearClipZ; }
    static void SetFarClipZ(float FarClipZ) { ms_fFarClipZ = FarClipZ; }
    static float GetFarClipZ() { return ms_fFarClipZ; }
    static void SetLODDistance(float LODDistance) { ms_fLODDistance = LODDistance; }
    static float GetLODDistance();
    static void SetFOV(float fFOV);
    static float GetFOV() { return ms_fFOV; }
    static float CalculateAspectRatio();
    static float GetAspectRatio() { return ms_fAspectRatio; }
    // libGTASA's DWARF declares this (Draw.h:57); no libGTASA unit defines it: the precompiled header's payment (carai)
    static void InitialiseFog();
};
