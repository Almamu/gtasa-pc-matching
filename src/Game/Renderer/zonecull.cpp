#include "zonecull.h"
#include "../Core/Camera.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (855570-855610, #383)
#include "../Vehicles/handlingMgr.h"

Int32 CCullZones::NumAttributeZones;
Int32 CCullZones::NumMirrorAttributeZones;
Int32 CCullZones::NumTunnelAttributeZones;
Int32 CCullZones::CurrentFlags_Camera;
Int32 CCullZones::CurrentFlags_Player;
bool CCullZones::bRenderCullzones;
bool CCullZones::bMilitaryZonesDisabled;
CAttributeZone CCullZones::aAttributeZones[1300];
CAttributeZone CCullZones::aTunnelAttributeZones[40];
CMirrorAttributeZone CCullZones::aMirrorAttributeZones[72];

void CCullZones::Init()
{
    NumAttributeZones = 0;

    CurrentFlags_Camera = CurrentFlags_Player = 0;
}

CVector CZoneDef::FindCenter()
{
    return CVector(CornerX + Vec1X * 0.5f + Vec2X * 0.5f, CornerY + Vec1Y * 0.5f + Vec2Y * 0.5f, (MinZ + MaxZ) * 0.5f);
}

void CZoneDef::FindBoundingBox(CVector *pMin, CVector *pMax)
{
    pMin->x = CornerX + MIN(Vec1X, 0) + MIN(Vec2X, 0);
    pMax->x = CornerX + MAX(Vec1X, 0) + MAX(Vec2X, 0);
    pMin->y = CornerY + MIN(Vec1Y, 0) + MIN(Vec2Y, 0);
    pMax->y = CornerY + MAX(Vec1Y, 0) + MAX(Vec2Y, 0);
    pMin->z = MinZ;
    pMax->z = MaxZ;
}

bool CZoneDef::IsPointWithin(CVector TestCoors)
{
    if (TestCoors.z > MinZ && TestCoors.z < MaxZ)
    {
        float TestX = TestCoors.x - CornerX;
        float TestY = TestCoors.y - CornerY;
        float DotPr1 = TestX * Vec1X + TestY * Vec1Y;

        if (DotPr1 >= 0.0f && DotPr1 <= Vec1X * Vec1X + Vec1Y * Vec1Y)
        {
            float DotPr2 = TestX * Vec2X + TestY * Vec2Y;

            if (DotPr2 >= 0.0f && DotPr2 <= Vec2X * Vec2X + Vec2Y * Vec2Y)
            {
                return true;
            }
        }
    }

    return false;
}

Int32 CCullZones::FindAttributesForCoors(CVector TestCoors)
{
    Int32 Zone;
    Int32 Flags = 0;

    for (Zone = 0; Zone < NumAttributeZones; Zone++)
    {
        if (aAttributeZones[Zone].ZoneDef.IsPointWithin(TestCoors))
        {
            Flags |= aAttributeZones[Zone].Flags;
        }
    }

    return Flags;
}

Int32 CCullZones::FindTunnelAttributesForCoors(CVector TestCoors)
{
    Int32 Zone;
    Int32 Flags = 0;

    for (Zone = 0; Zone < NumTunnelAttributeZones; Zone++)
    {
        if (aTunnelAttributeZones[Zone].ZoneDef.IsPointWithin(TestCoors))
        {
            Flags |= aTunnelAttributeZones[Zone].Flags;
        }
    }

    return Flags;
}

CMirrorAttributeZone *CCullZones::FindMirrorAttributesForCoors(CVector TestCoors)
{
    for (Int32 Zone = 0; Zone < NumMirrorAttributeZones; Zone++)
    {
        if (aMirrorAttributeZones[Zone].ZoneDef.IsPointWithin(TestCoors))
        {
            return &aMirrorAttributeZones[Zone];
        }
    }

    return NULL;
}

CAttributeZone *CCullZones::FindZoneWithStairsAttributeForPlayer()
{
    Int32 Zone;
    CVector TestCoors = FindPlayerCoors(-1);

    for (Zone = 0; Zone < NumAttributeZones; Zone++)
    {
        if ((aAttributeZones[Zone].Flags & 2) && aAttributeZones[Zone].ZoneDef.IsPointWithin(TestCoors))
        {
            return &aAttributeZones[Zone];
        }
    }

    return NULL;
}

void CCullZones::AddTunnelAttributeZone(const CVector &posn, float ArgVec1X, float ArgVec1Y, float ArgMinZ,
                                        float ArgVec2X, float ArgVec2Y, float ArgMaxZ, UInt16 ArgFlags)
{
    aTunnelAttributeZones[NumTunnelAttributeZones].ZoneDef.CornerX = posn.x - ArgVec1X - ArgVec2X;
    aTunnelAttributeZones[NumTunnelAttributeZones].ZoneDef.CornerY = posn.y - ArgVec1Y - ArgVec2Y;
    aTunnelAttributeZones[NumTunnelAttributeZones].ZoneDef.Vec1X = 2.0f * ArgVec1X;
    aTunnelAttributeZones[NumTunnelAttributeZones].ZoneDef.Vec1Y = 2.0f * ArgVec1Y;
    aTunnelAttributeZones[NumTunnelAttributeZones].ZoneDef.MinZ = ArgMinZ;
    aTunnelAttributeZones[NumTunnelAttributeZones].ZoneDef.Vec2X = 2.0f * ArgVec2X;
    aTunnelAttributeZones[NumTunnelAttributeZones].ZoneDef.Vec2Y = 2.0f * ArgVec2Y;
    aTunnelAttributeZones[NumTunnelAttributeZones].ZoneDef.MaxZ = ArgMaxZ;
    aTunnelAttributeZones[NumTunnelAttributeZones].Flags = ArgFlags;

    NumTunnelAttributeZones++;
}

void CCullZones::AddMirrorAttributeZone(const CVector &posn, float ArgVec1X, float ArgVec1Y, float ArgMinZ,
                                        float ArgVec2X, float ArgVec2Y, float ArgMaxZ, UInt16 ArgFlags,
                                        float ArgMirrorV, float ArgMirrorNormalX, float ArgMirrorNormalY,
                                        float ArgMirrorNormalZ)
{
    aMirrorAttributeZones[NumMirrorAttributeZones].ZoneDef.CornerX = posn.x - ArgVec1X - ArgVec2X;
    aMirrorAttributeZones[NumMirrorAttributeZones].ZoneDef.CornerY = posn.y - ArgVec1Y - ArgVec2Y;
    aMirrorAttributeZones[NumMirrorAttributeZones].ZoneDef.Vec1X = 2.0f * ArgVec1X;
    aMirrorAttributeZones[NumMirrorAttributeZones].ZoneDef.Vec1Y = 2.0f * ArgVec1Y;
    aMirrorAttributeZones[NumMirrorAttributeZones].ZoneDef.MinZ = ArgMinZ;
    aMirrorAttributeZones[NumMirrorAttributeZones].ZoneDef.Vec2X = 2.0f * ArgVec2X;
    aMirrorAttributeZones[NumMirrorAttributeZones].ZoneDef.Vec2Y = 2.0f * ArgVec2Y;
    aMirrorAttributeZones[NumMirrorAttributeZones].ZoneDef.MaxZ = ArgMaxZ;
    aMirrorAttributeZones[NumMirrorAttributeZones].Flags = ArgFlags;
    aMirrorAttributeZones[NumMirrorAttributeZones].MirrorV = ArgMirrorV;
    aMirrorAttributeZones[NumMirrorAttributeZones].MirrorNormalX = ArgMirrorNormalX * 100.0f;
    aMirrorAttributeZones[NumMirrorAttributeZones].MirrorNormalY = ArgMirrorNormalY * 100.0f;
    aMirrorAttributeZones[NumMirrorAttributeZones].MirrorNormalZ = ArgMirrorNormalZ * 100.0f;

    NumMirrorAttributeZones++;
}

Bool8 CCullZones::CamCloseInForPlayer()
{
    return (CurrentFlags_Player & 0x1) != 0;
}

Bool8 CCullZones::CamStairsForPlayer()
{
    // FAKEMATCH (#627): the original tests the low byte, for the flags in it, and only the cast gets that
    return (Bool8)(CurrentFlags_Player & 0x2) != 0;
}

Bool8 CCullZones::Cam1stPersonForPlayer()
{
    // FAKEMATCH (#627): the original tests the low byte, for the flags in it, and only the cast gets that
    return (Bool8)(CurrentFlags_Player & 0x4) != 0;
}

Bool8 CCullZones::NoPolice()
{
    // FAKEMATCH (#627): the original tests the low byte, for the flags in it, and only the cast gets that
    return (Bool8)(CurrentFlags_Player & 0x10) != 0;
}

Bool8 CCullZones::PoliceAbandonCars()
{
    return (CurrentFlags_Player & 0x100) != 0;
}

Bool8 CCullZones::InRoomForAudio()
{
    return (CurrentFlags_Camera & 0x200) != 0;
}

Bool8 CCullZones::FewerCars()
{
    return (CurrentFlags_Player & 0x8000) != 0;
}

Bool8 CCullZones::FewerPeds()
{
    return (CurrentFlags_Player & 0x400) != 0;
}

Bool8 CCullZones::DoINeedToLoadCollision()
{
    // FAKEMATCH (#627): the original tests the low byte, for the flags in it, and only the cast gets that
    return (Bool8)(CurrentFlags_Player & 0x40) != 0;
}

Bool8 CCullZones::CamNoRain()
{
    // FAKEMATCH (#627): the original tests the low byte, for the flags in it, and only the cast gets that
    return (Bool8)(CurrentFlags_Camera & 0x8) != 0;
}

Bool8 CCullZones::PlayerNoRain()
{
    // FAKEMATCH (#627): the original tests the low byte, for the flags in it, and only the cast gets that
    return (Bool8)(CurrentFlags_Player & 0x8) != 0;
}

Bool8 CCullZones::DoExtraAirResistanceForPlayer()
{
    return (CurrentFlags_Player & 0x4000) != 0;
}

bool IsPointWithinArbitraryArea(float TestPointX, float TestPointY, float Point1X, float Point1Y, float Point2X,
                                float Point2Y, float Point3X, float Point3Y, float Point4X, float Point4Y)
{
    if ((TestPointX - Point1X) * (Point2Y - Point1Y) - (TestPointY - Point1Y) * (Point2X - Point1X) < 0.0f)
        return false;
    if ((TestPointX - Point2X) * (Point3Y - Point2Y) - (TestPointY - Point2Y) * (Point3X - Point2X) < 0.0f)
        return false;
    if ((TestPointX - Point3X) * (Point4Y - Point3Y) - (TestPointY - Point3Y) * (Point4X - Point3X) < 0.0f)
        return false;
    if ((TestPointX - Point4X) * (Point1Y - Point4Y) - (TestPointY - Point4Y) * (Point1X - Point4X) < 0.0f)
        return false;

    return true;
}

void CCullZones::Update()
{
    CVector TestCoors;

    switch (CTimer::m_FrameCounter & 7)
    {
    case 2:
        TestCoors = *TheCamera.GetGameCamPosition();

        CurrentFlags_Camera = FindAttributesForCoors(TestCoors);
        break;

    case 6:
        TestCoors = FindPlayerCoors(-1);

        CurrentFlags_Player = FindAttributesForCoors(TestCoors);

        if (!bMilitaryZonesDisabled && (CurrentFlags_Player & 0x1000))
        {
            if (FindPlayerPed(-1)->IsAlive())
            {
                FindPlayerPed(-1)->SetWantedLevelNoDrop(5);
            }
        }
        break;
    }
}

void CCullZones::AddCullZone(const CVector &posn, float ArgVec1X, float ArgVec1Y, float ArgMinZ, float ArgVec2X,
                             float ArgVec2Y, float ArgMaxZ, UInt16 ArgFlags, Int16 ArgWantedLevelDrop)
{
    if ((ArgFlags & 0x80) || (ArgFlags & 0x800))
    {
        AddTunnelAttributeZone(posn, ArgVec1X, ArgVec1Y, ArgMinZ, ArgVec2X, ArgVec2Y, ArgMaxZ, ArgFlags);

        ArgFlags &= ~0x880;
    }

    if (ArgFlags)
    {
        aAttributeZones[NumAttributeZones].ZoneDef.CornerX = posn.x - ArgVec1X - ArgVec2X;
        aAttributeZones[NumAttributeZones].ZoneDef.CornerY = posn.y - ArgVec1Y - ArgVec2Y;
        aAttributeZones[NumAttributeZones].ZoneDef.Vec1X = 2.0f * ArgVec1X;
        aAttributeZones[NumAttributeZones].ZoneDef.Vec1Y = 2.0f * ArgVec1Y;
        aAttributeZones[NumAttributeZones].ZoneDef.MinZ = ArgMinZ;
        aAttributeZones[NumAttributeZones].ZoneDef.Vec2X = 2.0f * ArgVec2X;
        aAttributeZones[NumAttributeZones].ZoneDef.Vec2Y = 2.0f * ArgVec2Y;
        aAttributeZones[NumAttributeZones].ZoneDef.MaxZ = ArgMaxZ;
        aAttributeZones[NumAttributeZones].Flags = ArgFlags;

        NumAttributeZones++;
    }
}
