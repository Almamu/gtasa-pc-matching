#pragma once

#include "../Core/dma.h"
#include "../Maths/Maths.h"
#include "../Maths/Vector.h"

class CActiveOccluder;
class CMatrix;

// 0x12 bytes (AddOne's index * 18)
class COccluder
{
    Int16 iCenterX;  // 0x0
    Int16 iCenterY;  // 0x2
    Int16 iCenterZ;  // 0x4
    Int16 iLength;  // 0x6
    Int16 iWidth;  // 0x8
    Int16 iHeight;  // 0xa
    UInt8 iRotZ;  // 0xc
    UInt8 iRotY;  // 0xd
    UInt8 iRotX;  // 0xe

public:
    Int16 NextInList : 15;  // 0x10
    Int16 bDontStream : 1;

    bool ProcessOneOccluder(CActiveOccluder *pActive);
    bool ProcessLineSegment(Int32 Pnt1, Int32 Pnt2, CActiveOccluder *pActive);
    bool NearCamera();

    float GetCenterX() { return iCenterX / 4.0f; }
    float GetCenterY() { return iCenterY / 4.0f; }
    float GetCenterZ() { return iCenterZ / 4.0f; }
    void SetCenterX(float Val) { iCenterX = Val * 4.0f; }
    void SetCenterY(float Val) { iCenterY = Val * 4.0f; }
    void SetCenterZ(float Val) { iCenterZ = Val * 4.0f; }

    float GetLength() { return iLength / 4.0f; }
    float GetWidth() { return iWidth / 4.0f; }
    float GetHeight() { return iHeight / 4.0f; }
    void SetLength(float Val) { iLength = Val * 4.0f; }
    void SetWidth(float Val) { iWidth = Val * 4.0f; }
    void SetHeight(float Val) { iHeight = Val * 4.0f; }

    float GetRotX() { return iRotX * (TWOPI / 256.0f); }
    float GetRotY() { return iRotY * (TWOPI / 256.0f); }
    float GetRotZ() { return iRotZ * (TWOPI / 256.0f); }
    void SetRotX(float Val) { iRotX = Val * (256.0f / TWOPI); }
    void SetRotY(float Val) { iRotY = Val * (256.0f / TWOPI); }
    void SetRotZ(float Val) { iRotZ = Val * (256.0f / TWOPI); }
};

struct COcclusionLine
{
    float BaseX;
    float BaseY;
    float DeltaX;
    float DeltaY;
    float Length;
};

// 0xac bytes (ProcessBeforeRendering's stride)
class CActiveOccluder
{
public:
    COcclusionLine Lines[6];  // 0x0
    Int16 DistToCam;  // 0x78
    Int8 LinesUsed;  // 0x7a
    Int8 FacesUsed;  // 0x7b
    CVector FaceNormals[3];  // 0x7c
    float FaceOffset[3];  // 0xa0

    bool IsPointWithinOcclusionArea(float PointX, float PointY, float Radius);
    bool IsPointBehindOccluder(CVector Pos, float Radius);
};

// Names ours, not the original's (unconfirmed)
#define NUM_OCCLUDERS 1000
#define NUM_INTERIOR_OCCLUDERS 40
#define NUM_ACTIVE_OCCLUDERS 28

// The map's occluders are in two lists linked by index (NextInList, -1 ending them): the far-away one, walked a few
// at a time each frame for those that came near the camera, and the nearby one, processed every frame
class COcclusion
{
public:
    static COccluder aOccluders[NUM_OCCLUDERS];
    static Int32 NumOccludersOnMap;
    static COccluder aInteriorOccluders[NUM_INTERIOR_OCCLUDERS];
    static Int32 NumInteriorOccludersOnMap;
    static CActiveOccluder aActiveOccluders[NUM_ACTIVE_OCCLUDERS];
    static Int32 NumActiveOccluders;
    static Int16 FarAwayList;
    static Int16 NearbyList;
    static Int16 ListWalkThroughFA;
    static Int16 PreviousListWalkThroughFA;

    static void Init();
    // libGTASA's DWARF declares this (occlusion.h:127); no libGTASA unit defines it
    static void AddOne(CMatrix);
    static void AddOne(float X, float Y, float Z, float ArgWidth, float ArgLength, float ArgHeight, float ZRot,
                       float YRot, float XRot, UInt32 Flags, bool bInterior);
    static void ProcessBeforeRendering();
    static bool OccluderHidesBehind(CActiveOccluder *pTestOcc, CActiveOccluder *pHideOcc);
    static bool IsPositionOccluded(CVector Pos, float Radius);
};
