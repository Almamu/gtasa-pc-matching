#include "Radar.h"
#include "Frontend.h"
#include "hud_colour.h"
#include "../Core/Camera.h"
#include "../Core/Entity.h"
#include "../Core/Game.h"
#include "../Core/Pad.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Core/zones.h"
#include "../Control/entryexits.h"
#include "../Control/gamelogic.h"
#include "../Control/gangwars.h"
#include "../Control/script.h"
#include "../Control/pickups.h"
#include "../Core/Pools.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/copped.h"
#include "../Renderer/specialfx.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/color.h"
#include "../Renderer/font.h"
#include "../Renderer/sprite2d.h"
#include "../RwStuff/TxdStore.h"
#include "../RwStuff/handy.h"
#include "../Text/text.h"
#include "../skeleton/skeleton.h"
#include <rwcore.h>
#include <stdio.h>

// Slots in the txd store, where Android's has textures
int32 gRadarTextures[144];

Int16 CRadar::MapLegendList[NUM_RADAR_TRACES];
UInt16 CRadar::MapLegendCounter;
CRGBA CRadar::ArrowBlipColour[6];
sRadarTrace CRadar::ms_RadarTrace[NUM_RADAR_TRACES];
CVector2D CRadar::vec2DRadarOrigin;
float CRadar::m_radarRange;
CRect CRadar::m_radarRect;
int32 CRadar::airstrip_blip;
uint8 CRadar::airstrip_location;
CSprite2d CRadar::RadarBlipSprites[64];

// the radar's size and position are given for a 640 x 448 screen
#define HUD_X(v) ((v) * (RsGlobal.screenWidth / 640.0f))
#define HUD_Y(v) ((v) * (RsGlobal.screenHeight / 448.0f))
#define DEGTORAD(x) ((x) * PI / 180.0f)

static float gTransformHeading;
static float gTransformSin;
static float gTransformCos;

struct sFilename
{
    const char *pBitmapFileName;
    const char *pMaskFileName;
};
extern sFilename RadarBlipSpriteFilenames[64];

struct sAirStripStruct
{
    float pos_x;
    float pos_y;
    float direction;
    float length;
};
extern sAirStripStruct airstrip_table[4];

void CRadar::LoadTextures()
{
    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(CTxdStore::FindTxdSlot("hud"));
    for (int32 Counter = 0; Counter < 64; Counter++)
    {
        RadarBlipSprites[Counter].SetTexture((char *)RadarBlipSpriteFilenames[Counter].pBitmapFileName);
    }
    CTxdStore::PopCurrentTxd();
}

int32 CRadar::GetNewUniqueBlipIndex(int32 ArrayIndex)
{
    int32 UniqueId;

    if (ms_RadarTrace[ArrayIndex].ReferenceIndex < 0xfffe)
        ms_RadarTrace[ArrayIndex].ReferenceIndex++;
    else
        ms_RadarTrace[ArrayIndex].ReferenceIndex = 1;

    UniqueId = ArrayIndex | (ms_RadarTrace[ArrayIndex].ReferenceIndex << 16);
    return UniqueId;
}

int32 CRadar::GetActualBlipArrayIndex(int32 Index)
{
    UInt32 ReferenceIndexOfThisBlip;
    int32 ArrayIndex;

    if (Index == -1)
        return -1;
    ArrayIndex = (Index & 0xffff);
    ReferenceIndexOfThisBlip = (UInt32)Index >> 16;
    if (ReferenceIndexOfThisBlip == ms_RadarTrace[ArrayIndex].ReferenceIndex)
    {
        if (ms_RadarTrace[ArrayIndex].bTrackingBlip)
        {
            return ArrayIndex;
        }
        return -1;
    }
    return -1;
}

float CRadar::LimitRadarPoint(CVector2D &radarPt)
{
    if (FrontEndMenuManager.DisplayingMap)
        return radarPt.Magnitude();
    else
    {
        float dist = radarPt.Magnitude();
        if (dist > 1.0f)
            radarPt /= dist;
        return dist;
    }
}

// ShowRadarTrace and ShowRadarTraceWithHeight only match with its body in the file.
void CRadar::LimitToMap(float *pXPos, float *pYPos)
{
    // Android's ternary is int-typed and converted to int16 afterwards, which gives the second and fourth tests' converted
    // limit a C2 temporary numbered 33 higher (tv228 for tv195), whose hash sorts the sum ahead of the scale; converting
    // each value as it's assigned, as here (or with both arms int16), keeps the original's order.
    int16 limit_amount;
    if (!FrontEndMenuManager.m_field78)
        limit_amount = 140;
    else
        limit_amount = FrontEndMenuManager.NEW_MAP_SCALE;

    if (*pXPos < (FrontEndMenuManager.MAP_OFFSET_X - limit_amount) * (RsGlobal.screenWidth / 640.0f))
        *pXPos = (FrontEndMenuManager.MAP_OFFSET_X - limit_amount) * (RsGlobal.screenWidth / 640.0f);
    if (*pXPos > (FrontEndMenuManager.MAP_OFFSET_X + limit_amount) * (RsGlobal.screenWidth / 640.0f))
        *pXPos = (FrontEndMenuManager.MAP_OFFSET_X + limit_amount) * (RsGlobal.screenWidth / 640.0f);
    if (*pYPos < (FrontEndMenuManager.MAP_OFFSET_Y - limit_amount) * (RsGlobal.screenHeight / 448.0f))
        *pYPos = (FrontEndMenuManager.MAP_OFFSET_Y - limit_amount) * (RsGlobal.screenHeight / 448.0f);
    if (*pYPos > (RsGlobal.screenHeight / 448.0f) * (limit_amount + FrontEndMenuManager.MAP_OFFSET_Y))
        *pYPos = (RsGlobal.screenHeight / 448.0f) * (limit_amount + FrontEndMenuManager.MAP_OFFSET_Y);
}

UInt8 CRadar::CalculateBlipAlpha(float AlphaMultiplier)
{
    if (FrontEndMenuManager.DisplayingMap)
        return 255;
    UInt32 FadeVal = 255.0f * (AlphaMultiplier / 6.0f);
    FadeVal = CMaths::Max(70.0f, 255 - FadeVal);
    return FadeVal;
}

void CRadar::TransformRadarPointToScreenSpace(CVector2D &screenPt, const CVector2D &radarPt)
{
    if (FrontEndMenuManager.DisplayingMap)
    {
        screenPt.x = FrontEndMenuManager.NEW_MAP_SCALE * radarPt.x + FrontEndMenuManager.MAP_OFFSET_X;
        screenPt.y = FrontEndMenuManager.MAP_OFFSET_Y - FrontEndMenuManager.NEW_MAP_SCALE * radarPt.y;
    }
    else
    {
        float centreX = (0.5f * HUD_X(94.0f)) + HUD_X(40.0f);
        screenPt.x = centreX + HUD_X(94.0f) * radarPt.x * 0.5f;
        float height = HUD_Y(76.0f);
        float centreY = (RsGlobal.screenHeight - HUD_Y(104.0f)) + height * 0.5f;
        screenPt.y = centreY - height * radarPt.y * 0.5f;
    }
}

void CRadar::TransformRealWorldPointToRadarSpace(CVector2D &radarPt, const CVector2D &worldPt)
{
    CVector2D temp;
    temp.x = worldPt.x - vec2DRadarOrigin.x;
    temp.y = worldPt.y - vec2DRadarOrigin.y;
    temp /= m_radarRange;

    radarPt.x = gTransformCos * temp.x + gTransformSin * temp.y;
    radarPt.y = -gTransformSin * temp.x + gTransformCos * temp.y;
}

void CRadar::TransformRadarPointToRealWorldSpace(CVector2D &worldPt, const CVector2D &radar)
{
    worldPt.x = gTransformCos * radar.x - gTransformSin * radar.y;
    worldPt.y = gTransformSin * radar.x + gTransformCos * radar.y;
    worldPt *= m_radarRange;
    worldPt.x += vec2DRadarOrigin.x;
    worldPt.y += vec2DRadarOrigin.y;
}

void CRadar::TransformRealWorldToTexCoordSpace(CVector2D &texCoord, const CVector2D &worldPt, int32 tileX, int32 tileY)
{
    texCoord.x = worldPt.x - (tileX * 500 - 3000.0f);
    texCoord.y = worldPt.y - ((12 - tileY) * 500 - 3000.0f);
    texCoord.y = -texCoord.y;
    texCoord /= 500.0f;
}

int32 CRadar::SetCoordBlip(eBlipType BlpType, CVector vecPosition, UInt32 nColour, eBlipDisplay DispFlag,
                           Char *pScriptName)
{
    UInt32 Index = 0;

    while (ms_RadarTrace[Index].bTrackingBlip && Index < NUM_RADAR_TRACES)
        Index++;

    if (Index < NUM_RADAR_TRACES)
    {
        ms_RadarTrace[Index].BlipType = BlpType;
        ms_RadarTrace[Index].nColour = 8;
        ms_RadarTrace[Index].bBright = true;
        ms_RadarTrace[Index].bTrackingBlip = true;
        ms_RadarTrace[Index].bShortRange = false;
        ms_RadarTrace[Index].bFriendly = false;
        ms_RadarTrace[Index].fBlipMarkerScale = 1.0f;
        ms_RadarTrace[Index].position = vecPosition;
        ms_RadarTrace[Index].PoolIndex = 0;
        ms_RadarTrace[Index].bBlipRemain = false;
        ms_RadarTrace[Index].bBlipFade = false;
        ms_RadarTrace[Index].nBlipScale = 1;
        ms_RadarTrace[Index].nBlipDisplayFlag = DispFlag;
        ms_RadarTrace[Index].nBlipSprite = 0;
        ms_RadarTrace[Index].nCoordBlipAppearance = COORD_BLIP_APPEARANCE_NORMAL;
        ms_RadarTrace[Index].pEntryExit = NULL;
        return GetNewUniqueBlipIndex(Index);
    }
    return -1;
}

int32 CRadar::SetShortRangeCoordBlip(eBlipType BlpType, CVector vecPosition, UInt32 nColour, eBlipDisplay DispFlag,
                                     Char *pScriptName)
{
    Int32 UniqueIndex, ActualIndex;

    UniqueIndex = SetCoordBlip(BlpType, vecPosition, nColour, DispFlag, pScriptName);
    if (UniqueIndex == -1)
        return -1;
    ActualIndex = GetActualBlipArrayIndex(UniqueIndex);
    ms_RadarTrace[ActualIndex].bShortRange = true;
    return UniqueIndex;
}

int32 CRadar::SetEntityBlip(eBlipType BlpType, Int32 IndexInPool, UInt32 nColour, eBlipDisplay DispFlag,
                            Char *pScriptName)
{
    UInt32 Index = 0;

    while (ms_RadarTrace[Index].bTrackingBlip && Index < NUM_RADAR_TRACES)
        Index++;

    if (Index < NUM_RADAR_TRACES)
    {
        ms_RadarTrace[Index].BlipType = BlpType;
        if (BlpType == BLIPTYPE_CHAR || BlpType == BLIPTYPE_CAR)
            ms_RadarTrace[Index].nColour = 7;
        else
            ms_RadarTrace[Index].nColour = 1;
        ms_RadarTrace[Index].bBright = true;
        ms_RadarTrace[Index].bTrackingBlip = true;
        ms_RadarTrace[Index].bShortRange = false;
        ms_RadarTrace[Index].bFriendly = false;
        ms_RadarTrace[Index].bBlipRemain = false;
        ms_RadarTrace[Index].bBlipFade = false;
        ms_RadarTrace[Index].fBlipMarkerScale = 1.0f;
        ms_RadarTrace[Index].PoolIndex = IndexInPool;
        ms_RadarTrace[Index].nBlipScale = 1;
        ms_RadarTrace[Index].nBlipDisplayFlag = DispFlag;
        ms_RadarTrace[Index].nBlipSprite = 0;
        ms_RadarTrace[Index].nCoordBlipAppearance = COORD_BLIP_APPEARANCE_NORMAL;
        ms_RadarTrace[Index].pEntryExit = NULL;
        return GetNewUniqueBlipIndex(Index);
    }
    return -1;
}

void CRadar::ChangeBlipColour(int32 nIndex, UInt32 nNewColour)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (ActualIndex != -1)
        ms_RadarTrace[ActualIndex].nColour = nNewColour;
}

bool8 CRadar::HasThisBlipBeenRevealed(int32 nIndex)
{
    if (FrontEndMenuManager.DisplayingMap && ms_RadarTrace[nIndex].bShortRange)
    {
        if (CTheZones::ZonesRevealed >= 80 ||
            CTheZones::GetCurrentZoneLockedOrUnlocked(ms_RadarTrace[nIndex].position.x, ms_RadarTrace[nIndex].position.y))
            return true;
        return false;
    }
    return true;
}

// Android's `default: return false;` inside the interior switch (no return after the if/else) keeps the first case's
// `return true` where the original has it, and each group's tests in one `||` stop cl turning the last into a setcc.
bool8 CRadar::DisplayThisBlip(int32 nIndex, int8 force)
{
    if (CGame::currArea == 0 && FindPlayerPed(-1)->GetAreaCode() == 0)
    {
        switch (nIndex)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            return true;
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
        case 11:
        case 14:
        case 17:
        case 22:
        case 27:
        case 29:
        case 30:
        case 33:
        case 35:
        case 36:
        case 39:
        case 45:
        case 48:
        case 49:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 63:
            if ((FrontEndMenuManager.m_field45[0] && force < 0) || force == 1)
                return true;
            return false;
        case 8:
        case 12:
        case 13:
        case 15:
        case 16:
        case 18:
        case 21:
        case 23:
        case 24:
        case 25:
        case 26:
        case 28:
        case 34:
        case 37:
        case 38:
        case 40:
        case 42:
        case 43:
        case 44:
        case 46:
        case 47:
        case 58:
        case 59:
        case 60:
        case 61:
        case 62:
            if ((FrontEndMenuManager.m_field45[1] && force < 0) || force == 3)
                return true;
            return false;
        default:
            if ((FrontEndMenuManager.m_field45[3] && force < 0) || force == 2)
                return true;
            return false;
        }
    }
    else
    {
        switch (nIndex)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 25:
        case 36:
        case 41:
        case 44:
        case 52:
            return true;
        default:
            return false;
        }
    }
}

void CRadar::ChangeBlipBrightness(int32 nIndex, int32 OnOrOff)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (ActualIndex != -1)
    {
        if (OnOrOff == 1)
            ms_RadarTrace[ActualIndex].bBright = false;
        else
            ms_RadarTrace[ActualIndex].bBright = true;
    }
}

void CRadar::ChangeBlipScale(int32 nIndex, int32 NewScale)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (FrontEndMenuManager.DisplayingMap)
        NewScale = 1;
    if (ActualIndex != -1)
        ms_RadarTrace[ActualIndex].nBlipScale = NewScale;
}

void CRadar::ChangeBlipDisplay(int32 nIndex, eBlipDisplay DispFlag)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (ActualIndex != -1)
        ms_RadarTrace[ActualIndex].nBlipDisplayFlag = DispFlag;
}

void CRadar::SetBlipSprite(int32 nIndex, int32 BlipSprite)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (ActualIndex != -1)
        ms_RadarTrace[ActualIndex].nBlipSprite = BlipSprite;
}

void CRadar::SetBlipAlwaysDisplayInZoom(int32 nIndex, Bool8 bAlwaysDisplay)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (ActualIndex != -1)
        ms_RadarTrace[ActualIndex].bBlipRemain = bAlwaysDisplay;
}

void CRadar::SetBlipFade(int32 nIndex, Bool8 bFade)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (ActualIndex != -1)
        ms_RadarTrace[ActualIndex].bBlipFade = bFade;
}

void CRadar::SetCoordBlipAppearance(int32 nIndex, UInt8 Appearance)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (ActualIndex != -1)
    {
        if (ms_RadarTrace[ActualIndex].BlipType == BLIPTYPE_COORDS && Appearance <= COORD_BLIP_APPEARANCE_ENEMY)
        {
            ms_RadarTrace[ActualIndex].nCoordBlipAppearance = Appearance;
        }
    }
}

void CRadar::SetBlipFriendly(int32 nIndex, Bool8 bBlipIsFriendly)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (ActualIndex != -1)
        ms_RadarTrace[ActualIndex].bFriendly = bBlipIsFriendly;
}

void CRadar::SetBlipEntryExit(int32 nIndex, CEntryExit *pEntryExit)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (ActualIndex != -1)
        ms_RadarTrace[ActualIndex].pEntryExit = pEntryExit;
}

// Android's, with each colour's two calls as an if: case 7's test is for bFriend, as the original falls into colour 13's
// call (which case 2 jumps to) and jumps to case 0's colour 0
UInt32 CRadar::GetRadarTraceColour(UInt32 nColourIndex, bool8 bBrightness, bool8 bFriend)
{
    switch (nColourIndex)
    {
    case 0:
    case 5:
        if (bBrightness)
            return HudColour.GetIntColour(0);
        return HudColour.GetIntColour(9);
    case 1:
        if (bBrightness)
            return HudColour.GetIntColour(1);
        return HudColour.GetIntColour(10);
    case 2:
    case 6:
        if (bBrightness)
            return HudColour.GetIntColour(3);
        return HudColour.GetIntColour(13);
    case 3:
        if (bBrightness)
            return HudColour.GetIntColour(4);
        return HudColour.GetIntColour(8);
    case 4:
        if (!bBrightness)
            return HudColour.GetIntColour(6);
        return HudColour.GetIntColour(11);
    case 7:
        if (bFriend)
            return HudColour.GetIntColour(13);
        return HudColour.GetIntColour(0);
    case 8:
        return HudColour.GetIntColour(11);
    default:
        return nColourIndex;
    }
}

void CRadar::SetupRadarRect(int32 x, int32 y)
{
    int32 tx, ty;

    // FAKEMATCH (#2504): the original has `ty = 11 - y` and subtracts 3000 on each side, as Android does (86 bytes off),
    // so the 3000 is folded into tx and ty here
    tx = x - 6;
    ty = 5 - y;

    m_radarRect.left = (tx - 1) * 500;
    m_radarRect.right = (tx + 2) * 500;
    m_radarRect.bottom = (ty - 1) * 500;
    m_radarRect.top = (ty + 2) * 500;
}

bool ClipRadarTileCoords(int32 &x, int32 &y)
{
    bool bOffMap = false;

    if (x < 0)
    {
        x = 0;
        bOffMap = true;
    }
    else if (x > 11)
    {
        x = 11;
        bOffMap = true;
    }

    if (y < 0)
    {
        y = 0;
        bOffMap = true;
    }
    else if (y > 11)
    {
        y = 11;
        bOffMap = true;
    }

    return bOffMap;
}

void CRadar::RequestMapSection(int32 x, int32 y)
{
    if (!ClipRadarTileCoords(x, y))
    {
        int32 tex = x + y * 12;
        if (gRadarTextures[tex] != -1)
            CStreaming::RequestTxd(gRadarTextures[tex], 10);
    }
}

void CRadar::RemoveMapSection(int32 x, int32 y)
{
    if (x >= 0 && x <= 11 && y >= 0 && y <= 11)
    {
        int32 tex = x + y * 12;
        if (gRadarTextures[tex] != -1)
            CStreaming::RemoveTxd(gRadarTextures[tex]);
    }
}

void CRadar::RemoveRadarSections()
{
    for (int32 i = 0; i < 12; i++)
        for (int32 j = 0; j < 12; j++)
            RemoveMapSection(i, j);
}

void CRadar::StreamRadarSections(int32 x, int32 y)
{
    for (int32 i = 0; i < 12; i++)
    {
        for (int32 j = 0; j < 12; j++)
        {
            if (i < x - 1 || i > x + 1 || j < y - 1 || j > y + 1)
                RemoveMapSection(i, j);
            else
                RequestMapSection(i, j);
        }
    }
}

bool IsPointInsideRadar(const CVector2D &pt)
{
    if (pt.x < -1 || pt.x > 1)
        return false;
    if (pt.y < -1 || pt.y > 1)
        return false;
    return true;
}

// Android's, with the -3000 of its world coordinates folded into tx and ty (x - 6 and 5 - y, where Android has x and
// 11 - y and subtracts 3000 from each product): Android's constants give other code, and these the original's
void GetTextureCorners(int32 x, int32 y, CVector2D *pVerts)
{
    int32 tx, ty;

    // FAKEMATCH (#2504): the original has `ty = 11 - y` (Radar.cpp:3294's rsb) and subtracts 3000 at each corner, as
    // Android does; that form is 107 bytes off, so the 3000 is folded into tx and ty here
    tx = x - 6;
    ty = 5 - y;

    pVerts[0].x = tx * 500;
    pVerts[0].y = ty * 500;
    pVerts[1].x = (tx + 1) * 500;
    pVerts[1].y = ty * 500;
    pVerts[2].x = (tx + 1) * 500;
    pVerts[2].y = (ty + 1) * 500;
    pVerts[3].x = tx * 500;
    pVerts[3].y = (ty + 1) * 500;
}

void CRadar::StreamRadarSections(const CVector &posn)
{
    int32 tileX = CMaths::Floor((posn.x + 3000.0f) / 500.0f);
    int32 tileY = CMaths::Ceil(11.0f - (posn.y + 3000.0f) / 500.0f);

    if (!CStreaming::ms_disableStreaming)
        StreamRadarSections(tileX, tileY);
}

void CRadar::Shutdown()
{
    for (int32 Counter = 0; Counter < 64; Counter++)
    {
        RadarBlipSprites[Counter].Delete();
    }
    RemoveRadarSections();
}

void CRadar::ClearActualBlip(int32 ActualIndex)
{
    if (ActualIndex >= 0 && ActualIndex < NUM_RADAR_TRACES)
    {
        ms_RadarTrace[ActualIndex].fBlipMarkerScale = 1.0f;
        ms_RadarTrace[ActualIndex].nBlipScale = 1;
        ms_RadarTrace[ActualIndex].pEntryExit = NULL;
        ms_RadarTrace[ActualIndex].nBlipSprite = 0;
        ms_RadarTrace[ActualIndex].bBright = true;
        ms_RadarTrace[ActualIndex].bTrackingBlip = false;
        ms_RadarTrace[ActualIndex].bShortRange = false;
        ms_RadarTrace[ActualIndex].bFriendly = false;
        ms_RadarTrace[ActualIndex].bBlipRemain = false;
        ms_RadarTrace[ActualIndex].bBlipFade = false;
        ms_RadarTrace[ActualIndex].nCoordBlipAppearance = COORD_BLIP_APPEARANCE_NORMAL;
        ms_RadarTrace[ActualIndex].nBlipDisplayFlag = BLIPDISPLAY_NEITHER;
        ms_RadarTrace[ActualIndex].BlipType = BLIPTYPE_UNUSED;
    }
}

void CRadar::ClearBlipForEntity(eBlipType BlpType, Int32 IndexInPool)
{
    for (UInt32 ActualIndex = 0; ActualIndex < NUM_RADAR_TRACES; ActualIndex++)
    {
        if (ms_RadarTrace[ActualIndex].BlipType == BlpType && ms_RadarTrace[ActualIndex].PoolIndex == IndexInPool)
            ClearActualBlip(ActualIndex);
    }
}

void CRadar::ClearBlip(int32 nIndex)
{
    int32 ActualIndex = GetActualBlipArrayIndex(nIndex);
    if (ActualIndex != -1)
        ClearActualBlip(ActualIndex);
}

void CRadar::Initialise()
{
    int32 i;

    airstrip_blip = 0;
    airstrip_location = 0;

    for (i = 0; i < NUM_RADAR_TRACES; i++)
    {
        ClearActualBlip(i);
        ms_RadarTrace[i].ReferenceIndex = 1;
    }

    m_radarRange = 350.0f;

    for (i = 0; i < 144; i++)
    {
        char name[16];
        sprintf(name, "radar%02d", i);
        gRadarTextures[i] = CTxdStore::FindTxdSlot(name);
    }
}

void CRadar::InitFrontEndMap()
{
    CalculateCachedSinCos();

    vec2DRadarOrigin.x = vec2DRadarOrigin.y = 0.0f;
    m_radarRange = 2990.0f;

    for (UInt16 i = 0; i < NUM_RADAR_TRACES; i++)
    {
        MapLegendList[i] = 0;
    }
    MapLegendCounter = 0;

    for (uint8 c = 0; c < 6; c++)
        ArrowBlipColour[c] = CRGBA(0, 0, 0, 0);
}

void CRadar::ShowRadarTrace(float fXPos, float fYPos, UInt32 Size, UInt8 R, UInt8 G, UInt8 B, UInt8 A)
{
    if (FrontEndMenuManager.DisplayingMap)
    {
        fXPos = (RsGlobal.screenWidth / 640.0f) * fXPos;
        fYPos = (RsGlobal.screenHeight / 448.0f) * fYPos;
        LimitToMap(&fXPos, &fYPos);
    }

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
    CSprite2d::DrawRect(CRect(fXPos - Size - 1.0f, fYPos - Size - 1.0f, fXPos + Size + 1.0f, fYPos + Size + 1.0f),
                        CRGBA(0, 0, 0, A));
    CSprite2d::DrawRect(CRect(fXPos - Size, fYPos - Size, fXPos + Size, fYPos + Size), CRGBA(R, G, B, A));
}

void CRadar::DrawRotatingRadarSprite(CSprite2d *pSprite, float fXPos, float fYPos, float angle, UInt32 Width,
                                     UInt32 Height, CRGBA colour)
{
    if (FrontEndMenuManager.DisplayingMap)
    {
        fXPos = (RsGlobal.screenWidth / 640.0f) * fXPos;
        fYPos = (RsGlobal.screenHeight / 448.0f) * fYPos;
        LimitToMap(&fXPos, &fYPos);
    }

    CVector2D verts[4];
    CVector2D temp(0.0f, 1.0f);

    angle -= PI / 4.0f;
    for (int32 i = 0; i < 4; i++)
    {
        verts[i].x =
            fXPos + (CMaths::Cos(angle + i * HALFPI) * temp.x + CMaths::Sin(angle + i * HALFPI) * temp.y) * Width;
        verts[i].y =
            fYPos + (CMaths::Cos(angle + i * HALFPI) * temp.y - CMaths::Sin(angle + i * HALFPI) * temp.x) * Height;
    }

    pSprite->Draw(verts[3].x, verts[3].y, verts[2].x, verts[2].y, verts[0].x, verts[0].y, verts[1].x, verts[1].y,
                  colour);
}

void CRadar::DrawYouAreHereSprite(float fXPos, float fYPos)
{
    static UInt32 LastFlash;
    static bool8 ToDisplayPlayer = true;

    if (ToDisplayPlayer)
    {
        if (CTimer::m_snTimeInMillisecondsPauseMode - LastFlash > 500)
        {
            LastFlash = CTimer::m_snTimeInMillisecondsPauseMode;
            ToDisplayPlayer = false;
        }
    }
    else
    {
        if (CTimer::m_snTimeInMillisecondsPauseMode - LastFlash > 200)
        {
            LastFlash = CTimer::m_snTimeInMillisecondsPauseMode;
            ToDisplayPlayer = true;
        }
    }

    if (ToDisplayPlayer)
    {
        float new_dir2 = FindPlayerHeading(0) + PI;
        float xa = fXPos + CMaths::Cos(new_dir2 + HALFPI) * 17.0f;
        float ya = fYPos - CMaths::Sin(new_dir2 + HALFPI) * 17.0f;
        DrawRotatingRadarSprite(&RadarBlipSprites[3], xa, ya, new_dir2, HUD_X(25.0f), HUD_Y(25.0f),
                                CRGBA(255, 255, 255, 255));
    }

    MapLegendList[MapLegendCounter] = 3;
    MapLegendCounter++;
}

void CRadar::AddBlipToLegendList(bool8 ArrowBlip, int32 BlipIndex)
{
    if (FrontEndMenuManager.DisplayingMap)
    {
        int8 type_of_blip = BlipIndex;
        if (ArrowBlip)
        {
            switch (ms_RadarTrace[BlipIndex].BlipType)
            {
            case BLIPTYPE_CAR:
            case BLIPTYPE_CHAR:
                type_of_blip = ms_RadarTrace[BlipIndex].bFriendly ? -3 : -4;
                break;
            case BLIPTYPE_COORDS:
                type_of_blip = -1;
                break;
            case BLIPTYPE_OBJECT:
                type_of_blip = -2;
                break;
            default:
                type_of_blip = -5;
                break;
            }
        }

        {
            bool8 IsFound = false;
            for (UInt16 c = 0; c < NUM_RADAR_TRACES; c++)
            {
                if (type_of_blip == MapLegendList[c])
                    IsFound = true;
            }

            if (!IsFound)
            {
                MapLegendList[MapLegendCounter] = type_of_blip;
                MapLegendCounter++;

                if (ArrowBlip)
                {
                    UInt32 BlipColour =
                        GetRadarTraceColour(ms_RadarTrace[BlipIndex].nColour, ms_RadarTrace[BlipIndex].bBright,
                                            ms_RadarTrace[BlipIndex].bFriendly);
                    ArrowBlipColour[-type_of_blip] =
                        CRGBA(BlipColour >> 24, (BlipColour >> 16) & 0xff, (BlipColour >> 8) & 0xff, 255);
                }
            }
        }
    }
}

void CRadar::DrawRadarSprite(UInt16 SpriteID, float fXPos, float fYPos, UInt8 Alpha)
{
    if (FrontEndMenuManager.DisplayingMap)
    {
        fXPos = (RsGlobal.screenWidth / 640.0f) * fXPos;
        fYPos = (RsGlobal.screenHeight / 448.0f) * fYPos;
        LimitToMap(&fXPos, &fYPos);
    }

    UInt32 SizeX = HUD_X(8.0f);
    UInt32 SizeY = HUD_Y(8.0f);

    if (DisplayThisBlip(SpriteID, -99))
    {
        RadarBlipSprites[SpriteID].Draw(CRect(fXPos - SizeX, fYPos - SizeY, fXPos + SizeX, fYPos + SizeY),
                                        CRGBA(255, 255, 255, Alpha));
        AddBlipToLegendList(false, SpriteID);
    }
}

int32 LineRadarBoxCollision(CVector2D &result, const CVector2D &start, const CVector2D &end)
{
    // Android declares y and x in each block. The original keeps them in start's argument slot and the ratios in end's,
    // which the frame's list order gives only when the edge point has more references than a block's ratio (4 each in
    // one block), so they were declared for the whole function, as here (one fCoord for all four matches too)
    // FAKEMATCH (#2503): the DWARF has y and x in each block, two unused CVectors and result = CVector2D(...) per block
    float y, x;
    float fFinalRatio = 1.0f;
    int32 rt = -1;

    float fDistance1 = -1.0f - start.x;
    float fDistance2 = -1.0f - end.x;
    if (fDistance1 * fDistance2 < 0.0f)
    {
        float fRatio = fDistance1 / (fDistance1 - fDistance2);
        y = (end.y - start.y) * fRatio + start.y;
        if ((y >= -1.0f) && (y <= 1.0f) && (fRatio <= fFinalRatio))
        {
            fFinalRatio = fRatio;
            result.x = -1.0f;
            result.y = y;
            rt = 3;
        }
    }
    fDistance1 = start.x + -1.0f;
    fDistance2 = end.x + -1.0f;
    if (fDistance1 * fDistance2 < 0.0f)
    {
        float fRatio = fDistance1 / (fDistance1 - fDistance2);
        y = (end.y - start.y) * fRatio + start.y;
        if ((y >= -1.0f) && (y <= 1.0f) && (fRatio <= fFinalRatio))
        {
            fFinalRatio = fRatio;
            result.x = 1.0f;
            result.y = y;
            rt = 1;
        }
    }
    fDistance1 = -1.0f - start.y;
    fDistance2 = -1.0f - end.y;
    if (fDistance1 * fDistance2 < 0.0f)
    {
        float fRatio = fDistance1 / (fDistance1 - fDistance2);
        x = (end.x - start.x) * fRatio + start.x;
        if ((x >= -1.0f) && (x <= 1.0f) && (fRatio <= fFinalRatio))
        {
            fFinalRatio = fRatio;
            result.x = x;
            result.y = -1.0f;
            rt = 0;
        }
    }
    fDistance1 = start.y + -1.0f;
    fDistance2 = end.y + -1.0f;
    if (fDistance1 * fDistance2 < 0.0f)
    {
        float fRatio = fDistance1 / (fDistance1 - fDistance2);
        x = (end.x - start.x) * fRatio + start.x;
        if ((x >= -1.0f) && (x <= 1.0f) && (fRatio <= fFinalRatio))
        {
            fFinalRatio = fRatio;
            result.x = x;
            result.y = 1.0f;
            rt = 2;
        }
    }

    return rt;
}

// Two statements differ from Android's: prevClip is set before num's increment after the first clip, and the corners
// are copied with pClipVerts[num++] where Android copies pClipVerts[i] and sets num = 4 after the loop
int32 CRadar::ClipRadarPoly(CVector2D *pClipVerts, const CVector2D *pVerts)
{
    int32 i, j;
    int32 before, after;
    int32 num = 0;
    bool bInsideRadar[4];
    int32 prevClip = -1, beforeClip, afterClip;
    CVector2D radarCorners[4] = {CVector2D(1.0f, -1.0f), CVector2D(1.0f, 1.0f), CVector2D(-1.0f, 1.0f),
                                 CVector2D(-1.0f, -1.0f)};

    for (i = 0; i < 4; i++)
        bInsideRadar[i] = IsPointInsideRadar(pVerts[i]);

    for (i = 0; i < 4; i++)
    {
        if (bInsideRadar[i])
        {
            pClipVerts[num++] = pVerts[i];
        }
        else
        {
            before = (i - 1) & 3;
            after = (i + 1) & 3;
            beforeClip = LineRadarBoxCollision(pClipVerts[num], pVerts[i], pVerts[before]);
            if (beforeClip != -1)
            {
                prevClip = beforeClip;
                num++;
            }
            afterClip = LineRadarBoxCollision(pClipVerts[num], pVerts[i], pVerts[after]);
            if (afterClip != -1)
            {
                if (beforeClip == -1)
                {
                    if (prevClip == -1)
                    {
                        for (j = 3; j >= i; j--)
                        {
                            CVector2D temp;
                            int32 clip;
                            if (j == 0)
                                clip = LineRadarBoxCollision(temp, pVerts[0], pVerts[3]);
                            else
                                clip = LineRadarBoxCollision(temp, pVerts[j], pVerts[j - 1]);
                            if (clip != -1)
                            {
                                prevClip = clip;
                                break;
                            }
                        }
                    }
                    // FAKEMATCH (#2503): the DWARF has one CVector2D temp in this block (and no clip local in the
                    // search loop)
                    float x = pClipVerts[num].x;
                    float y = pClipVerts[num].y;
                    for (j = prevClip; j != afterClip; j = (j + 1) & 3)
                        pClipVerts[num++] = radarCorners[j];
                    pClipVerts[num].x = x;
                    pClipVerts[num].y = y;
                }
                num++;
            }
        }
    }

    if (num == 0)
    {
        float a1 = (pVerts[0].y - pVerts[1].y) / (pVerts[0].x - pVerts[1].x);
        float a2 = (pVerts[0].y - pVerts[3].y) / (pVerts[0].x - pVerts[3].x);
        if ((pVerts[0].x * a1 - pVerts[0].y) * (a1 * pVerts[3].x - pVerts[3].y) < 0.0f &&
            (pVerts[0].x * a2 - pVerts[0].y) * (pVerts[1].x * a2 - pVerts[1].y) < 0.0f)
        {
            for (i = 0; i < 4; i++)
                pClipVerts[num++] = radarCorners[i];
        }
    }

    return num;
}

void CRadar::CalculateCachedSinCos()
{
    CVector OriginalFrontVect;

    if (FrontEndMenuManager.DisplayingMap)
    {
        gTransformSin = 0.0f;
        gTransformCos = 1.0f;
    }
    else if (TheCamera.GetLookDirection() != 3)
    {
        if (TheCamera.Cams[TheCamera.ActiveCam].Mode == 16)
        {
            OriginalFrontVect = TheCamera.Cams[TheCamera.ActiveCam].CamTargetEntity->GetMatrix().GetForward();
            OriginalFrontVect.Normalise();
        }
        else
        {
            OriginalFrontVect = TheCamera.Cams[TheCamera.ActiveCam].CamTargetEntity->GetPosition() -
                                TheCamera.Cams[TheCamera.ActiveCam].SourceBeforeLookBehind;
        }

        if (TheCamera.GetLookDirection() == 0)
        {
            OriginalFrontVect = TheCamera.Cams[TheCamera.ActiveCam].CamTargetEntity->GetMatrix().GetForward();
            OriginalFrontVect.Normalise();
        }

        float OriginalHeadingAngle = CMaths::ATan2(-OriginalFrontVect.x, OriginalFrontVect.y);
        gTransformSin = CMaths::Sin(OriginalHeadingAngle);
        gTransformCos = CMaths::Cos(OriginalHeadingAngle);
        gTransformHeading = OriginalHeadingAngle;
    }
    else
    {
        gTransformHeading = TheCamera.GetHeading();
        gTransformSin = CMaths::Sin(gTransformHeading);
        gTransformCos = CMaths::Cos(gTransformHeading);
    }
}

void CRadar::DrawRadarMask()
{
    CVector2D radarCorners[4] = {CVector2D(-1.0f, 1.0f), CVector2D(1.0f, 1.0f), CVector2D(1.0f, -1.0f),
                                 CVector2D(-1.0f, -1.0f)};
    CVector2D screenPt[8];
    CVector2D radarPt;
    int32 i, j;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, (void *)rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, (void *)rwALPHATESTFUNCTIONALWAYS);

    for (i = 0; i < 4; i++)
        TransformRadarPointToScreenSpace(screenPt[i], radarCorners[i]);

    CSprite2d::SetMaskVertices(4, (float *)screenPt, RwIm2DGetFarScreenZ());
    RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, CSprite2d::maVertices, 4);

    for (i = 0; i < 4; i++)
    {
        radarPt = radarCorners[i];
        TransformRadarPointToScreenSpace(screenPt[0], radarPt);
        for (j = 0; j < 7; j++)
        {
            radarPt.x = CMaths::Cos(j * HALFPI / 6.0f) * radarCorners[i].x;
            radarPt.y = CMaths::Sin(j * HALFPI / 6.0f) * radarCorners[i].y;
            TransformRadarPointToScreenSpace(screenPt[j + 1], radarPt);
        }
        CSprite2d::SetMaskVertices(8, (float *)screenPt, CSprite2d::NearScreenZ);
        RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, CSprite2d::maVertices, 8);
    }

    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, (void *)rwALPHATESTFUNCTIONGREATER);
}

void CRadar::ShowRadarMarker(CVector vecTargetPos, UInt32 nColour, float fScale)
{
    CVector TempVec1, TempVec2;

    TempVec1 = vecTargetPos + (fScale * 1.4f) * TheCamera.m_cameraMatrix.GetUp();
    TempVec2 = vecTargetPos + (fScale * 0.5f) * TheCamera.m_cameraMatrix.GetUp();
    CTheScripts::ScriptDebugLine3D(TempVec1.x, TempVec1.y, TempVec1.z, TempVec2.x, TempVec2.y, TempVec2.z, nColour,
                                   nColour);

    TempVec1 = vecTargetPos - (fScale * 1.4f) * TheCamera.m_cameraMatrix.GetUp();
    TempVec2 = vecTargetPos - (fScale * 0.5f) * TheCamera.m_cameraMatrix.GetUp();
    CTheScripts::ScriptDebugLine3D(TempVec1.x, TempVec1.y, TempVec1.z, TempVec2.x, TempVec2.y, TempVec2.z, nColour,
                                   nColour);

    TempVec1 = vecTargetPos + (fScale * 1.4f) * TheCamera.m_cameraMatrix.GetRight();
    TempVec2 = vecTargetPos + (fScale * 0.5f) * TheCamera.m_cameraMatrix.GetRight();
    CTheScripts::ScriptDebugLine3D(TempVec1.x, TempVec1.y, TempVec1.z, TempVec2.x, TempVec2.y, TempVec2.z, nColour,
                                   nColour);

    TempVec1 = vecTargetPos - (fScale * 1.4f) * TheCamera.m_cameraMatrix.GetRight();
    TempVec2 = vecTargetPos - (fScale * 0.5f) * TheCamera.m_cameraMatrix.GetRight();
    CTheScripts::ScriptDebugLine3D(TempVec1.x, TempVec1.y, TempVec1.z, TempVec2.x, TempVec2.y, TempVec2.z, nColour,
                                   nColour);
}

void CRadar::DrawRadarSectionMap(int32 x, int32 y, CRect Pos)
{
    int32 tex;
    RwTexDictionary *pTxd;
    RwTexture *pTexture;

    Int32 xTemp = x;
    Int32 yTemp = y;
    if (!ClipRadarTileCoords(xTemp, yTemp))
    {
        tex = x + y * 12;
        if (gRadarTextures[tex] != -1)
        {
            pTxd = CTxdStore::GetTxd(gRadarTextures[tex]);
            if (pTxd)
            {
                pTexture = GetFirstTexture(pTxd);
                if (pTexture)
                {
                    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(pTexture));
                    CSprite2d::SetVertices(Pos, CRGBA(255, 255, 255, 255), CRGBA(255, 255, 255, 255),
                                           CRGBA(255, 255, 255, 255), CRGBA(255, 255, 255, 255));
                    RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, CSprite2d::maVertices, 4);
                }
            }
        }
    }
}

void CRadar::DrawAreaOnRadar(const CRect &rect, const CRGBA &rgba, bool bFullMap)
{
    CVector2D pt[8];
    CVector2D tc[8];
    CVector2D sc[8];
    CVector2D cliprd[8];
    CVector2D rd[4];
    int32 i, num;

    if (!bFullMap && !rect.DoesIntersect(m_radarRect))
        return;

    pt[0].x = rect.left;
    pt[0].y = rect.bottom;
    pt[1].x = rect.right;
    pt[1].y = rect.bottom;
    pt[2].x = rect.right;
    pt[2].y = rect.top;
    pt[3].x = rect.left;
    pt[3].y = rect.top;

    for (i = 0; i < 4; i++)
        TransformRealWorldPointToRadarSpace(rd[i], pt[i]);

    num = ClipRadarPoly(cliprd, rd);
    if (num == 0)
        return;

    for (i = 0; i < num; i++)
    {
        TransformRadarPointToRealWorldSpace(pt[i], cliprd[i]);
        TransformRadarPointToScreenSpace(sc[i], cliprd[i]);
        if (FrontEndMenuManager.DisplayingMap)
        {
            sc[i].x *= (RsGlobal.screenWidth / 640.0f);
            tc[i].x *= (RsGlobal.screenWidth / 640.0f);
            sc[i].y *= (RsGlobal.screenHeight / 448.0f);
            tc[i].y *= (RsGlobal.screenHeight / 448.0f);
        }
    }

    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
    CSprite2d::SetVertices(num, (float *)sc, (float *)tc, rgba);
    if (num > 2)
        RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, CSprite2d::maVertices, num);
}

// COLMISSIONMARKER (Android: 255, 0, 0) is written out for the contact marker: it has no PC definition yet
void CRadar::Draw3dMarkers()
{
    CEntity *pEntity;
    int32 ActualPickupIndex;

    for (int32 nTrace = 0; nTrace < NUM_RADAR_TRACES; nTrace++)
    {
        if (ms_RadarTrace[nTrace].bTrackingBlip)
        {
            UInt32 BlipColour = GetRadarTraceColour(ms_RadarTrace[nTrace].nColour, ms_RadarTrace[nTrace].bBright,
                                                    ms_RadarTrace[nTrace].bFriendly);
            switch (ms_RadarTrace[nTrace].BlipType)
            {
            case BLIPTYPE_CONTACT:
                if (!CTheScripts::IsPlayerOnAMission())
                {
                    if (ms_RadarTrace[nTrace].nBlipDisplayFlag == BLIPDISPLAY_BOTH ||
                        ms_RadarTrace[nTrace].nBlipDisplayFlag == BLIPDISPLAY_MARKERONLY)
                    {
                        if (FindPlayerPed(-1) &&
                            ((ms_RadarTrace[nTrace].pEntryExit && FindPlayerPed(-1)->GetAreaCode() != AREA_MAIN_MAP) ||
                             (!ms_RadarTrace[nTrace].pEntryExit && FindPlayerPed(-1)->GetAreaCode() == AREA_MAIN_MAP)))
                        {
                            C3dMarkers::PlaceMarkerSet(
                                nTrace | (ms_RadarTrace[nTrace].ReferenceIndex << 16),
                                MARKER3D_CYLINDER2, ms_RadarTrace[nTrace].position, 2.0f, 255, 0, 0, 228, 2048, 0.2f, 0);
                        }
                    }
                }
                break;
            // unconfirmed which: three or four empty cases here are needed for the original's block order (literal
            // pool), and the line table leaves about eight lines between the contact and car cases
            case BLIPTYPE_UNUSED:
            case BLIPTYPE_COORDS:
            case BLIPTYPE_SEARCHLIGHT:
            case BLIPTYPE_AIRSTRIP:
                break;
            case BLIPTYPE_CAR:
            {
                CVehicle *pVehicle = CPools::GetVehiclePool().GetAt(ms_RadarTrace[nTrace].PoolIndex);
                if (ms_RadarTrace[nTrace].nBlipDisplayFlag == BLIPDISPLAY_BOTH ||
                    ms_RadarTrace[nTrace].nBlipDisplayFlag == BLIPDISPLAY_MARKERONLY)
                {
                    float fArrowSize = 2.0f;
                    float fVehicleTop = pVehicle->GetColModel().GetBoundBoxMax().z;
                    CVector vecPos = pVehicle->GetPosition();
                    // the original multiplies in each arm and adds the result straight in, where Android scales
                    // fVehicleTop first
                    vecPos.z += (pVehicle->GetModelIndex() == 553 ? fVehicleTop * 0.6f : fVehicleTop * 1.2f) + fArrowSize;
                    C3dMarkers::PlaceMarkerCone(nTrace | (ms_RadarTrace[nTrace].ReferenceIndex << 16), vecPos,
                                                fArrowSize, BlipColour >> 24, BlipColour >> 16, BlipColour >> 8, 255,
                                                1024, 0.2f, 5, true);
                }
                break;
            }
            case BLIPTYPE_CHAR:
            {
                CPed *pPed = CPools::GetPedPool().GetAt(ms_RadarTrace[nTrace].PoolIndex);
                if (pPed)
                {
                    if (pPed->m_nPedFlags.bInVehicle)
                        pEntity = pPed->m_pMyVehicle;
                    else
                        pEntity = pPed;
                }
                else
                    pEntity = NULL;
                if (ms_RadarTrace[nTrace].nBlipDisplayFlag == BLIPDISPLAY_BOTH ||
                    ms_RadarTrace[nTrace].nBlipDisplayFlag == BLIPDISPLAY_MARKERONLY)
                {
                    float fArrowSize = 1.2f;
                    CVector vecPos = pEntity->GetPosition();
                    vecPos.z += 2.7f;
                    C3dMarkers::PlaceMarkerCone(nTrace | (ms_RadarTrace[nTrace].ReferenceIndex << 16), vecPos,
                                                fArrowSize, BlipColour >> 24, BlipColour >> 16, BlipColour >> 8, 255,
                                                1024, 0.2f, 5, true);
                }
                break;
            }
            case BLIPTYPE_OBJECT:
            case BLIPTYPE_PICKUP:
                if (ms_RadarTrace[nTrace].nBlipDisplayFlag == BLIPDISPLAY_BOTH ||
                    ms_RadarTrace[nTrace].nBlipDisplayFlag == BLIPDISPLAY_MARKERONLY)
                {
                    float fArrowSize = 0.8f;
                    float fVehicleTop;
                    CVector vecPos(0.0f, 0.0f, 0.0f);

                    if (ms_RadarTrace[nTrace].BlipType == BLIPTYPE_OBJECT)
                    {
                        pEntity = CPools::GetObjectPool().GetAt(ms_RadarTrace[nTrace].PoolIndex);
                        fVehicleTop = CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundBoxMax().z;
                        vecPos = pEntity->GetPosition();
                    }
                    else
                    {
                        fVehicleTop = 2.0f;  // Android sets it with the declaration, but the original stores it here
                        ActualPickupIndex = CPickups::GetActualPickupIndex(ms_RadarTrace[nTrace].PoolIndex);
                        if (ActualPickupIndex >= 0)
                            vecPos = CPickups::aPickUps[ActualPickupIndex].GetCoors();
                    }

                    // the original has the whole sum in each arm, its constants folded to 1.8 and 1.6; Android adds 1.0 or 0.8
                    // to fVehicleTop first
                    if (CGame::currArea == AREA_MAIN_MAP && FindPlayerPed(-1)->GetAreaCode() == AREA_MAIN_MAP)
                        vecPos.z += fVehicleTop + 1.0f + fArrowSize;
                    else
                        vecPos.z += fVehicleTop + 0.8f + fArrowSize;
                    C3dMarkers::PlaceMarkerCone(nTrace | (ms_RadarTrace[nTrace].ReferenceIndex << 16), vecPos,
                                                fArrowSize, BlipColour >> 24, BlipColour >> 16, BlipColour >> 8, 255,
                                                1024, 0.2f, 5, true);
                }
                break;
            }
        }
    }
}

void CRadar::SetupAirstripBlips()
{
    if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->GetVehicleType() == VEHICLE_TYPE_PLANE &&
        FindPlayerVehicle(-1, false)->GetModelIndex() != 539)
    {
        if (CTimer::m_FrameCounter & 4)
        {
            float Distance[4];
            for (uint8 c = 0; c < 4; c++)
            {
                Distance[c] =
                    CMaths::Sqrt((airstrip_table[c].pos_x - FindPlayerVehicle(-1, false)->GetPosition().x) *
                                     (airstrip_table[c].pos_x - FindPlayerVehicle(-1, false)->GetPosition().x) +
                                 (airstrip_table[c].pos_y - FindPlayerVehicle(-1, false)->GetPosition().y) *
                                     (airstrip_table[c].pos_y - FindPlayerVehicle(-1, false)->GetPosition().y));
            }

            uint8 Nearest;
            if (Distance[0] < Distance[1] && Distance[0] < Distance[2] && Distance[0] < Distance[3])
                Nearest = 0;
            else if (Distance[1] < Distance[0] && Distance[1] < Distance[2] && Distance[1] < Distance[3])
                Nearest = 1;
            else if (Distance[2] < Distance[0] && Distance[2] < Distance[1] && Distance[2] < Distance[3])
                Nearest = 2;
            else
                Nearest = 3;

            if (airstrip_location != Nearest && airstrip_blip)
            {
                ClearBlip(airstrip_blip);
                airstrip_blip = 0;
                airstrip_location = Nearest;
            }
        }

        if (airstrip_blip == 0)
        {
            airstrip_blip = SetCoordBlip(
                BLIPTYPE_AIRSTRIP,
                CVector(airstrip_table[airstrip_location].pos_x, airstrip_table[airstrip_location].pos_y, 0.0f), 0,
                BLIPDISPLAY_BLIPONLY, "CODEAIR");
        }
    }
    else if (airstrip_blip)
    {
        ClearBlip(airstrip_blip);
        airstrip_blip = 0;
    }
}

void CRadar::DrawRadarSection(int32 x, int32 y)
{
    RwTexture *pTexture = NULL;
    CVector2D pt[8];
    GetTextureCorners(x, y, pt);

    Int32 xTemp = x;
    Int32 yTemp = y;
    bool bOffMap = ClipRadarTileCoords(xTemp, yTemp);

    if (!bOffMap && !CTheScripts::bPlayerIsOffTheMap)
    {
        int32 tex = x + y * 12;
        if (gRadarTextures[tex] == -1)
            return;
        RwTexDictionary *pTxd = CTxdStore::GetTxd(gRadarTextures[tex]);
        if (pTxd == NULL)
            return;
        pTexture = GetFirstTexture(pTxd);
        if (pTexture == NULL)
            return;
    }

    CVector2D rd[4];
    for (int32 i = 0; i < 4; i++)
        TransformRealWorldPointToRadarSpace(rd[i], pt[i]);

    CVector2D cliprd[8];
    int32 num = ClipRadarPoly(cliprd, rd);
    if (num == 0)
        return;

    CVector2D tc[8];
    CVector2D sc[8];
    for (int32 i = 0; i < num; i++)
    {
        TransformRadarPointToRealWorldSpace(pt[i], cliprd[i]);
        TransformRealWorldToTexCoordSpace(tc[i], pt[i], x, y);
        TransformRadarPointToScreenSpace(sc[i], cliprd[i]);
    }

    if (bOffMap)
    {
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
        CSprite2d::SetVertices(num, (float *)sc, (float *)tc, CRGBA(111, 137, 170, 255));
    }
    else if (CTheScripts::bPlayerIsOffTheMap)
    {
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
        CSprite2d::SetVertices(num, (float *)sc, (float *)tc, CRGBA(204, 204, 204, 255));
    }
    else
    {
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(pTexture));
        CSprite2d::SetVertices(num, (float *)sc, (float *)tc, CRGBA(255, 255, 255, 255));
    }

    if (num > 2)
        RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, CSprite2d::maVertices, num);
}

void CRadar::DrawRadarMap()
{
    DrawRadarMask();

    CVector2D posn;
    posn.x = vec2DRadarOrigin.x + 3000.0f;
    posn.y = vec2DRadarOrigin.y + 3000.0f;

    int32 tileX = CMaths::Floor(posn.x / 500.0f);
    int32 tileY = CMaths::Ceil(11.0f - posn.y / 500.0f);

    SetupRadarRect(tileX, tileY);
    StreamRadarSections(tileX, tileY);

    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, (void *)rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void *)rwTEXTUREADDRESSCLAMP);
    RwRenderStateSet(rwRENDERSTATETEXTUREPERSPECTIVE, (void *)FALSE);

    DrawRadarSection(tileX - 1, tileY - 1);
    DrawRadarSection(tileX, tileY - 1);
    DrawRadarSection(tileX + 1, tileY - 1);
    DrawRadarSection(tileX - 1, tileY);
    DrawRadarSection(tileX, tileY);
    DrawRadarSection(tileX + 1, tileY);
    DrawRadarSection(tileX - 1, tileY + 1);
    DrawRadarSection(tileX, tileY + 1);
    DrawRadarSection(tileX + 1, tileY + 1);

    DrawRadarGangOverlay(false);

    if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->GetVehicleType() == VEHICLE_TYPE_PLANE &&
        FindPlayerVehicle(-1, false)->GetModelIndex() != 539)
    {
        CVector vec2Pheight = FindPlayerCentreOfWorldForMap(0);

        float tempSin = gTransformSin;
        float tempCos = gTransformCos;
        gTransformSin = CMaths::Sin(PI);
        gTransformCos = CMaths::Cos(PI);

        float horizon = CMaths::ATan2(-FindPlayerVehicle(-1, false)->GetMatrix().GetForward().z,
                                      FindPlayerVehicle(-1, false)->GetMatrix().GetUp().z) *
                        RADTODEG;

        DrawAreaOnRadar(CRect(vec2Pheight.x - 1000.0f, vec2Pheight.y - horizon * 2.0f, vec2Pheight.x + 1000.0f,
                              vec2Pheight.y + 2000.0f),
                        CRGBA(20, 175, 20, 200), false);

        gTransformSin = tempSin;
        gTransformCos = tempCos;
    }

    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
}

void CRadar::DrawRadarGangOverlay(bool bFullMap)
{
    static CRect rect;

    if (!CGangWars::bGangWarsActive)
        return;

    if (!FrontEndMenuManager.m_field45[4])
        return;

    for (Int32 C = 0; C < CTheZones::TotalNumberOfNavigationZones; C++)
    {
        UInt16 ZoneInfoI = CTheZones::NavigationZoneArray[C].ZoneInfoIndex;
        if (ZoneInfoI)
        {
            if (CTheZones::ZoneInfoArray[ZoneInfoI].RadarMode &&
                CGangWars::CanPlayerStartAGangWarHere(&CTheZones::ZoneInfoArray[ZoneInfoI]))
            {
                rect.left = CTheZones::NavigationZoneArray[C].x1;
                rect.right = CTheZones::NavigationZoneArray[C].x2;
                rect.top = CTheZones::NavigationZoneArray[C].y2;
                rect.bottom = CTheZones::NavigationZoneArray[C].y1;

                switch (CTheZones::ZoneInfoArray[ZoneInfoI].RadarMode)
                {
                case 1:
                    DrawAreaOnRadar(rect,
                                    CRGBA(CTheZones::ZoneInfoArray[ZoneInfoI].RadarRed,
                                          CTheZones::ZoneInfoArray[ZoneInfoI].RadarGreen,
                                          CTheZones::ZoneInfoArray[ZoneInfoI].RadarBlue,
                                          CTheZones::ZoneInfoArray[ZoneInfoI].RadarAlpha),
                                    bFullMap);
                    break;
                case 2:
                {
                    UInt8 FlashingAlpha;
                    if (!FrontEndMenuManager.DisplayingMap)
                    {
                        FlashingAlpha =
                            CTheZones::ZoneInfoArray[ZoneInfoI].RadarAlpha * ((CMaths::Sin((CTimer::m_snTimeInMilliseconds & 1023) * (TWOPI / 1024.0f)) + 1.0f) * 0.5f);
                    }
                    else
                    {
                        FlashingAlpha =
                            CTheZones::ZoneInfoArray[ZoneInfoI].RadarAlpha *
                            ((CMaths::Sin((CTimer::m_snTimeInMillisecondsPauseMode & 1023) * (TWOPI / 1024.0f)) + 1.0f) * 0.5f);
                    }
                    DrawAreaOnRadar(rect,
                                    CRGBA(CTheZones::ZoneInfoArray[ZoneInfoI].RadarRed,
                                          CTheZones::ZoneInfoArray[ZoneInfoI].RadarGreen,
                                          CTheZones::ZoneInfoArray[ZoneInfoI].RadarBlue, FlashingAlpha),
                                    bFullMap);
                    break;
                }
                }
            }
        }
    }
}

void CRadar::DrawMap()
{
    CalculateCachedSinCos();

    if (FindPlayerVehicle(-1, false) && !CWorld::Players[CWorld::PlayerInFocus].IsPlayerInRemoteMode())
    {
        float speed;

        if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->GetVehicleType() == VEHICLE_TYPE_PLANE &&
            FindPlayerVehicle(-1, false)->GetModelIndex() != 539)
        {
            speed = FindPlayerVehicle(-1, false)->GetPosition().z / 200.0f;
            if (speed < 0.3f)
                m_radarRange = 340.0f;
            else if (speed < 0.9f)
                m_radarRange = (speed - 0.3f) * 10.0f / (0.9f - 0.3f) + 340.0f;
            else
                m_radarRange = 350.0f;
        }
        else
        {
            speed = FindPlayerSpeed(-1).Magnitude();
            if (speed < 0.3f)
                m_radarRange = 180.0f;
            else if (speed < 0.9f)
                m_radarRange = (speed - 0.3f) * 170.0f / (0.9f - 0.3f) + 180.0f;
            else
                m_radarRange = 350.0f;
        }
    }
    else
    {
        if (CTheScripts::RadarZoomValue != 0)
            m_radarRange = 180 - CTheScripts::RadarZoomValue;
        else
            m_radarRange = 180.0f;
    }

    if (!CGameLogic::IsCoopGameGoingOn())
    {
        vec2DRadarOrigin = CVector2D::ConvertTo2D(FindPlayerCentreOfWorldForMap(0));
    }
    else
    {
        switch (CGameLogic::n2PlayerPedInFocus)
        {
        case 0:
            vec2DRadarOrigin = CVector2D::ConvertTo2D(FindPlayerCentreOfWorldForMap(0));
            break;
        case 1:
            vec2DRadarOrigin = CVector2D::ConvertTo2D(FindPlayerCentreOfWorldForMap(1));
            break;
        default:
            vec2DRadarOrigin =
                CVector2D::ConvertTo2D((FindPlayerCentreOfWorldForMap(0) + FindPlayerCentreOfWorldForMap(1)) * 0.5f);
            break;
        }
    }

    if (CGame::currArea == 0 && FindPlayerPed(-1)->GetAreaCode() == 0 && FrontEndMenuManager.m_field24 != 1)
        DrawRadarMap();
}

void CRadar::ShowRadarTraceWithHeight(float fXPos, float fYPos, UInt32 Size, UInt8 R, UInt8 G, UInt8 B, UInt8 A,
                                      uint8 h)
{
    if (FrontEndMenuManager.DisplayingMap)
    {
        fXPos = (RsGlobal.screenWidth / 640.0f) * fXPos;
        fYPos = (RsGlobal.screenHeight / 448.0f) * fYPos;
        LimitToMap(&fXPos, &fYPos);
    }

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);

    switch (h)
    {
    case 0:
        CSprite2d::Draw2DPolygon(fXPos + HUD_X(Size + 3), fYPos + HUD_Y(Size + 2), fXPos - HUD_X(Size + 3),
                                 fYPos + HUD_Y(Size + 2), fXPos, fYPos - HUD_Y(Size + 3), fXPos,
                                 fYPos - HUD_Y(Size + 3), CRGBA(0, 0, 0, A));
        CSprite2d::Draw2DPolygon(fXPos + HUD_X(Size + 1), fYPos + HUD_Y(Size + 1), fXPos - HUD_X(Size + 1),
                                 fYPos + HUD_Y(Size + 1), fXPos, fYPos - HUD_Y(Size + 1), fXPos,
                                 fYPos - HUD_Y(Size + 1), CRGBA(R, G, B, A));
        break;
    case 1:
        CSprite2d::Draw2DPolygon(fXPos, fYPos + HUD_Y(Size + 3), fXPos, fYPos + HUD_Y(Size + 3),
                                 fXPos + HUD_X(Size + 3), fYPos - HUD_Y(Size + 2), fXPos - HUD_X(Size + 3),
                                 fYPos - HUD_Y(Size + 2), CRGBA(0, 0, 0, A));
        CSprite2d::Draw2DPolygon(fXPos, fYPos + HUD_Y(Size + 1), fXPos, fYPos + HUD_Y(Size + 1),
                                 fXPos + HUD_X(Size + 1), fYPos - HUD_Y(Size + 1), fXPos - HUD_X(Size + 1),
                                 fYPos - HUD_Y(Size + 1), CRGBA(R, G, B, A));
        break;
    case 2:
        CSprite2d::DrawRect(CRect(fXPos - HUD_X(Size + 1), fYPos - HUD_Y(Size + 1), fXPos + HUD_X(Size + 1),
                                  fYPos + HUD_Y(Size + 1)),
                            CRGBA(0, 0, 0, A));
        CSprite2d::DrawRect(CRect(fXPos - HUD_X(Size), fYPos - HUD_Y(Size), fXPos + HUD_X(Size), fYPos + HUD_Y(Size)),
                            CRGBA(R, G, B, A));
        break;
    }
}

void CRadar::DrawCoordBlip(int32 BlipIndex, bool8 bDrawSpriteBlip)
{
    sRadarTrace *p_RadarTrace = &ms_RadarTrace[BlipIndex];

    if (p_RadarTrace->BlipType == BLIPTYPE_CONTACT && CTheScripts::IsPlayerOnAMission())
        return;

    UInt32 BlipColour;
    if (p_RadarTrace->nCoordBlipAppearance == COORD_BLIP_APPEARANCE_NORMAL)
        BlipColour = GetRadarTraceColour(p_RadarTrace->nColour, p_RadarTrace->bBright, false);
    else if (p_RadarTrace->nCoordBlipAppearance == COORD_BLIP_APPEARANCE_FRIEND)
        BlipColour = HudColour.GetIntColour(13);
    else
        BlipColour = HudColour.GetIntColour(0);

    if (p_RadarTrace->nBlipDisplayFlag == BLIPDISPLAY_BOTH || p_RadarTrace->nBlipDisplayFlag == BLIPDISPLAY_MARKERONLY)
    {
        if (CTheScripts::DbgFlag)
        {
            ShowRadarMarker(p_RadarTrace->position, BlipColour, p_RadarTrace->fBlipMarkerScale);
            p_RadarTrace->fBlipMarkerScale -= 0.1f;
            if (p_RadarTrace->fBlipMarkerScale < 1.0f)
                p_RadarTrace->fBlipMarkerScale = 5.0f;
        }
    }

    if (bDrawSpriteBlip == (p_RadarTrace->nBlipSprite == 0))
        return;

    if (p_RadarTrace->nBlipDisplayFlag == BLIPDISPLAY_BOTH || p_RadarTrace->nBlipDisplayFlag == BLIPDISPLAY_BLIPONLY)
    {
        CVector realPosition = p_RadarTrace->position;
        if (p_RadarTrace->pEntryExit)
            p_RadarTrace->pEntryExit->GetPositionRelativeToOutsideWorld(realPosition);

        CVector2D radarPt;
        TransformRealWorldPointToRadarSpace(radarPt, CVector2D(realPosition));
        float AlphaMult = LimitRadarPoint(radarPt);
        UInt8 BlipAlpha = CalculateBlipAlpha(AlphaMult);
        if (CTheScripts::RadarZoomValue)
            AlphaMult = 255.0f;
        if (!p_RadarTrace->bBlipFade)
            BlipAlpha = BlipColour;

        CVector2D screenPt;
        TransformRadarPointToScreenSpace(screenPt, radarPt);

        if (bDrawSpriteBlip)
        {
            if (p_RadarTrace->nBlipSprite)
            {
                if (!p_RadarTrace->bShortRange || AlphaMult <= 1.0f || FrontEndMenuManager.DisplayingMap)
                {
                    if (HasThisBlipBeenRevealed(BlipIndex))
                        DrawRadarSprite(p_RadarTrace->nBlipSprite, screenPt.x, screenPt.y, 255);
                }
            }
        }
        else if (p_RadarTrace->nBlipSprite == 0)
        {
            uint8 newBlipHeight;
            float bh = realPosition.z;
            CVector vec2Pheight = FindPlayerCentreOfWorldForMap(0);
            float ph = vec2Pheight.z;

            if (ph < bh - 2.0f)
                newBlipHeight = 0;
            else if (ph > bh + 4.0f)
                newBlipHeight = 1;
            else
                newBlipHeight = 2;

            if (!FrontEndMenuManager.DisplayingMap || FrontEndMenuManager.m_field45[2])
            {
                ShowRadarTraceWithHeight(screenPt.x, screenPt.y, p_RadarTrace->nBlipScale, BlipColour >> 24,
                                         BlipColour >> 16, BlipColour >> 8, BlipAlpha, newBlipHeight);

                AddBlipToLegendList(true, BlipIndex);
            }
        }
    }
}

// The runway's angles go through DEGTORAD (x87c): its inner brackets round the direction are a #615 scheduler node
// between the angle's `fld` and `fmul`, which delays the fmul three cycles, so the runway lights convert offset_pos
// (movsx / mov) before the multiply, as the original does; written out as `direction * PI / 180.0f` (Android's
// Radar.cpp) the fmul issued with the movsx and the function was 15 bytes off. The macro is the one Android's other
// files define.
// PC's: the legend's group m_field45[2] hides the arrows on the map, the sprites' sizes are HUD-scaled where Android's
// come from the radar widget, and the airstrip transforms its point once more before moving it along the runway.
void CRadar::DrawEntityBlip(int32 BlipIndex, bool8 bDrawSpriteBlip)
{
    CPed *pPed;
    CEntity *pEntity = NULL;
    CVector2D radarPt;
    CVector2D screenPt;
    float AlphaMult;
    int32 ActualSearchlightIndex;
    script_searchlight_struct *pSearchLight = NULL;
    bool8 bAirStrip = false;
    int32 ActualPickupIndex;
    CPickup *pPickup = NULL;
    CVector WorldPosition;

    switch (ms_RadarTrace[BlipIndex].BlipType)
    {
    case BLIPTYPE_CAR:
        pEntity = CPools::GetVehiclePool().GetAt(ms_RadarTrace[BlipIndex].PoolIndex);
        break;
    case BLIPTYPE_CHAR:
        pPed = CPools::GetPedPool().GetAt(ms_RadarTrace[BlipIndex].PoolIndex);
        if (pPed)
        {
            if (pPed->m_nPedFlags.bInVehicle)
            {
                pEntity = pPed->m_pMyVehicle;
            }
            else
            {
                pEntity = pPed;
            }
        }
        break;
    case BLIPTYPE_OBJECT:
        pEntity = CPools::GetObjectPool().GetAt(ms_RadarTrace[BlipIndex].PoolIndex);
        break;
    case BLIPTYPE_SEARCHLIGHT:
        ActualSearchlightIndex =
            CTheScripts::GetActualScriptThingIndex(ms_RadarTrace[BlipIndex].PoolIndex, SCRIPT_THING_SEARCHLIGHT);
        if (ActualSearchlightIndex >= 0)
            pSearchLight = &CTheScripts::ScriptSearchLightArray[ActualSearchlightIndex];
        break;
    case BLIPTYPE_PICKUP:
        ActualPickupIndex = CPickups::GetActualPickupIndex(ms_RadarTrace[BlipIndex].PoolIndex);
        if (ActualPickupIndex >= 0)
            pPickup = &CPickups::aPickUps[ActualPickupIndex];
        break;
    case BLIPTYPE_AIRSTRIP:
        bAirStrip = true;
        break;
    }

    static bool8 dont_display = false;
    float Distance;
    if (bAirStrip)
        Distance =
            CMaths::Sqrt((airstrip_table[airstrip_location].pos_x - FindPlayerVehicle(-1, false)->GetPosition().x) *
                             (airstrip_table[airstrip_location].pos_x - FindPlayerVehicle(-1, false)->GetPosition().x) +
                         (airstrip_table[airstrip_location].pos_y - FindPlayerVehicle(-1, false)->GetPosition().y) *
                             (airstrip_table[airstrip_location].pos_y - FindPlayerVehicle(-1, false)->GetPosition().y));

    if (pEntity || pSearchLight || pPickup || bAirStrip)
    {
        if (pEntity)
        {
            WorldPosition = pEntity->GetPosition();
            if (pEntity->GetIsTypePed())
            {
                CEntryExit *pEE = ((CPed *)pEntity)->m_pLastEntryExit;
                if (pEE)
                    pEE->GetPositionRelativeToOutsideWorld(WorldPosition);
            }
        }
        else if (pSearchLight)
        {
            WorldPosition = pSearchLight->SearchLightPointAt;
        }
        else if (bAirStrip)
        {
            if (Distance < 500.0f)
            {
                static int16 offset_pos = -airstrip_table[airstrip_location].length;
                static int16 old_offset_pos = -airstrip_table[airstrip_location].length;
                WorldPosition = ms_RadarTrace[BlipIndex].position;
                TransformRealWorldPointToRadarSpace(radarPt, CVector2D(WorldPosition));

                static uint32 RunwayLightCounter = 0;

                WorldPosition.x += CMaths::Cos(DEGTORAD(airstrip_table[airstrip_location].direction)) * offset_pos;
                WorldPosition.y -= CMaths::Sin(DEGTORAD(airstrip_table[airstrip_location].direction)) * offset_pos;
                TransformRealWorldPointToRadarSpace(radarPt, CVector2D(WorldPosition));

                if (radarPt.Magnitude() >= 0.9f || GETTIMEINMILLISECONDS() - RunwayLightCounter > 3)
                {
                    offset_pos += 100;
                    if (offset_pos > airstrip_table[airstrip_location].length)
                        offset_pos = -airstrip_table[airstrip_location].length;

                    if (old_offset_pos == offset_pos)
                        dont_display = false;

                    if (radarPt.Magnitude() < 0.9f)
                    {
                        old_offset_pos = offset_pos;
                        dont_display = true;
                    }

                    RunwayLightCounter = GETTIMEINMILLISECONDS();
                }

                LimitRadarPoint(radarPt);
            }
            else
                dont_display = false;
        }
        else
        {
            WorldPosition = pPickup->GetCoors();
        }

        UInt32 nEntColour = GetRadarTraceColour(ms_RadarTrace[BlipIndex].nColour, ms_RadarTrace[BlipIndex].bBright,
                                                ms_RadarTrace[BlipIndex].bFriendly);

        if (ms_RadarTrace[BlipIndex].nBlipDisplayFlag == BLIPDISPLAY_BOTH ||
            ms_RadarTrace[BlipIndex].nBlipDisplayFlag == BLIPDISPLAY_MARKERONLY)
        {
            if (CTheScripts::DbgFlag)
            {
                ShowRadarMarker(WorldPosition, nEntColour, ms_RadarTrace[BlipIndex].fBlipMarkerScale);
                ms_RadarTrace[BlipIndex].fBlipMarkerScale -= 0.1f;
                if (ms_RadarTrace[BlipIndex].fBlipMarkerScale < 1.0f)
                    ms_RadarTrace[BlipIndex].fBlipMarkerScale = 5.0f;
            }
        }

        if (ms_RadarTrace[BlipIndex].pEntryExit)
            ms_RadarTrace[BlipIndex].pEntryExit->GetPositionRelativeToOutsideWorld(WorldPosition);

        if (ms_RadarTrace[BlipIndex].nBlipDisplayFlag != BLIPDISPLAY_BOTH &&
            ms_RadarTrace[BlipIndex].nBlipDisplayFlag != BLIPDISPLAY_BLIPONLY)
            return;

        TransformRealWorldPointToRadarSpace(radarPt, CVector2D(WorldPosition));
        AlphaMult = LimitRadarPoint(radarPt);
        TransformRadarPointToScreenSpace(screenPt, radarPt);

        if (ms_RadarTrace[BlipIndex].bShortRange && AlphaMult > 1.0f && !FrontEndMenuManager.DisplayingMap)
            return;

        if (CTheScripts::RadarZoomValue && !FindPlayerVehicle(-1, false) &&
            ms_RadarTrace[BlipIndex].BlipType != BLIPTYPE_OBJECT &&
            ms_RadarTrace[BlipIndex].BlipType != BLIPTYPE_PICKUP)
        {
            if (bDrawSpriteBlip)
                return;

            if (ms_RadarTrace[BlipIndex].bBlipRemain || radarPt.Magnitude() <= 1.0f)
            {
                float entity_dir = 0.0f;
                if (pEntity)
                    entity_dir = pEntity->GetHeading();

                if (!FrontEndMenuManager.DisplayingMap || FrontEndMenuManager.m_field45[2])
                {
                    CVector vbh = WorldPosition;
                    float bh = vbh.z;
                    CVector vec2Pheight = FindPlayerCentreOfWorldForMap(0);
                    float ph = vec2Pheight.z;

                    if (ph < bh - 2.0f)
                    {
                        if (CTheScripts::RadarShowBlipOnAllLevels)
                            ShowRadarTraceWithHeight(screenPt.x, screenPt.y, ms_RadarTrace[BlipIndex].nBlipScale,
                                                     nEntColour >> 24, nEntColour >> 16, nEntColour >> 8, nEntColour, 0);
                    }
                    else if (ph > bh + 4.0f)
                    {
                        if (CTheScripts::RadarShowBlipOnAllLevels)
                            ShowRadarTraceWithHeight(screenPt.x, screenPt.y, ms_RadarTrace[BlipIndex].nBlipScale,
                                                     nEntColour >> 24, nEntColour >> 16, nEntColour >> 8, nEntColour, 1);
                    }
                    else if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_TOPDOWN)
                    {
                        DrawRotatingRadarSprite(&RadarBlipSprites[2], screenPt.x, screenPt.y, entity_dir + PI, HUD_X(8.0f),
                                                HUD_Y(8.0f), CRGBA(nEntColour >> 24, nEntColour >> 16, nEntColour >> 8, 255));
                    }
                    else
                    {
                        DrawRotatingRadarSprite(&RadarBlipSprites[2], screenPt.x, screenPt.y,
                                                entity_dir - (gTransformHeading + PI), HUD_X(8.0f), HUD_Y(8.0f),
                                                CRGBA(nEntColour >> 24, nEntColour >> 16, nEntColour >> 8, 255));
                    }
                }
            }
            return;
        }

        if (!bDrawSpriteBlip)
        {
            if (!ms_RadarTrace[BlipIndex].nBlipSprite)
            {
                if (!FrontEndMenuManager.DisplayingMap || FrontEndMenuManager.m_field45[2])
                {
                    if (pSearchLight)
                    {
                        if (radarPt.Magnitude() <= 0.9f && !FrontEndMenuManager.DisplayingMap)
                        {
                            float new_rad = HUD_X(94.0f) / m_radarRange * pSearchLight->Radius * 0.6f;
                            CSprite2d::DrawCircleAtNearClip(CVector2D(screenPt.x, screenPt.y), new_rad,
                                                            CRGBA(0, 0, 0, 150), 15);
                            CSprite2d::DrawCircleAtNearClip(CVector2D(screenPt.x, screenPt.y),
                                                            new_rad - RsGlobal.screenWidth / 640.0f,
                                                            CRGBA(220, 220, 220, 200), 15);
                        }
                    }
                    else if (bAirStrip)
                    {
                        if (!FrontEndMenuManager.DisplayingMap && radarPt.Magnitude() < 0.9f && Distance < 500.0f)
                            DrawRotatingRadarSprite(&RadarBlipSprites[56], screenPt.x, screenPt.y, 0.0f, HUD_X(8.0f),
                                                    HUD_Y(8.0f), CRGBA(255, 255, 255, 255));

                        WorldPosition = ms_RadarTrace[BlipIndex].position;
                        TransformRealWorldPointToRadarSpace(radarPt, CVector2D(WorldPosition));
                        LimitRadarPoint(radarPt);
                        TransformRadarPointToScreenSpace(screenPt, radarPt);

                        if (FrontEndMenuManager.DisplayingMap)
                        {
                            // San Fierro's runway isn't turned (Android has it as a select)
                            // FAKEMATCH (#2331): the original copies it with fld / fstp; bare, it goes via edx
                            float dir = (airstrip_table[airstrip_location].direction);
                            if (airstrip_location != 1)
                                dir -= 90.0f;
                            DrawRotatingRadarSprite(&RadarBlipSprites[57], screenPt.x, screenPt.y, DEGTORAD(dir),
                                                    HUD_X(16.0f), HUD_Y(16.0f), CRGBA(255, 255, 255, 255));
                            AddBlipToLegendList(false, 57);
                        }
                        else if (!dont_display)
                        {
                            DrawRotatingRadarSprite(&RadarBlipSprites[57], screenPt.x, screenPt.y,
                                                    -gTransformHeading -
                                                        DEGTORAD(airstrip_table[airstrip_location].direction - 90.0f),
                                                    HUD_X(16.0f), HUD_Y(16.0f), CRGBA(255, 255, 255, 255));
                        }
                    }
                    else
                    {
                        uint8 newBlipHeight;
                        CVector vbh = WorldPosition;
                        float bh = vbh.z;
                        CVector vec2Pheight = FindPlayerCentreOfWorldForMap(0);
                        float ph = vec2Pheight.z;

                        if (ph < bh - 2.0f)
                            newBlipHeight = 0;
                        else if (ph > bh + 4.0f)
                            newBlipHeight = 1;
                        else
                            newBlipHeight = 2;

                        ShowRadarTraceWithHeight(screenPt.x, screenPt.y, ms_RadarTrace[BlipIndex].nBlipScale,
                                                 nEntColour >> 24, nEntColour >> 16, nEntColour >> 8, nEntColour,
                                                 newBlipHeight);
                    }

                    if (FrontEndMenuManager.DisplayingMap && !pSearchLight && !bAirStrip)
                        AddBlipToLegendList(true, BlipIndex);
                }
            }
        }
        else if (ms_RadarTrace[BlipIndex].nBlipSprite)
        {
            if (HasThisBlipBeenRevealed(BlipIndex))
                DrawRadarSprite(ms_RadarTrace[BlipIndex].nBlipSprite, screenPt.x, screenPt.y, 255);
        }
    }
}

// Draft, but outside #ifdef NONMATCHING: cl only emits the inline copy of CVector2D's operator+ (582780) for this
// function, so the matching build compiles it. Its asm is still what's linked (2026-11-11-1551).
// (small, 2026-11-15) The squares' order can't come from the source text: both are (mul m m) of the same kind, so
// their Sethi-Ullman counts are equal and the hash of radarPt's split-member numbers decides (x $450, y $604); source
// order would only count if the counts differed. libGTASA's rows (Vector2D.h:29, `*` at col 50, `+` 54, `*` 58)
// show the original's Magnitude written `x * x + y * y`, as ours is. radarPt.y is numbered after the WHOLE function's
// locals-class symbols, so one no-code `{ CVector2D zz = CVector2D(1.0f, 2.0f); zz.x = zz.y; }` anywhere (top,
// before or after the blip loops, the end) takes y to $705-$737 (wrapped: the squares then come out in the
// original's order), but it also moves the first copy's TransformRealWorldPointToRadarSpace temp.x from a reused
// $479 to a fresh $580, above gTransformCos $524, which turns that copy's two products round (10 bytes). So the
// original has extra locals-class symbols that leave temp.x's low number free: two coupled conditions (y in
// $683-$1132 with x near $450, and the first copy's temp.x below $524).
// (num2, 2026-11-15) EXACT, with ida/pool's sym/free hooks: pass 1 numbers 33 locals-class symbols (0-31 and 448); the
// inliner fills 449-479, and the first INLINED TransformRealWorldPointToRadarSpace (the "you are here" one; the north
// and cursor copies are calls) takes temp at 477, a split at 478 and temp.x at 479, the pool's LAST slot (fresh, not
// reused), then opens 576 for temp.y. radarPt.x is split while operator= is inlined ($450), but radarPt.y only in the
// split batch after inlining (586, 602, 603, then y $604). So the requirement is: NO extra symbol held anywhere ahead
// of that temp.x (its slack is 0: any pass-1 local, $T or held inline symbol ahead of it sends it to 576 or later,
// above gTransformCos $524), and 4 or more locals-class symbols HELD between that temp.x and the post-inline split
// (y then opens the next locals pool at $736; 96 x 736 + 48 wraps to 1430h, below x's a8f0h). Checked with 1-6
// `screenPt /= 1.0f;` probes (operator/= holds its oof) after FindPlayerHeading: 1-3 give y $605-$607, 4 give $736 and
// move the first difference from +46e into the probe's own code, with temp.x still $479. The window's inline sites
// are the rest of that copy (oof, dist, oof), DrawYouAreHereSprite, and the players' loop (GetVehicleType,
// GetModelIndex, CVector2D(CVector), the transform, LimitRadarPoint, the colour's two CRGBA::operator=). The DWARF's
// locals and inlines there are ours one for one (playerPosn; Player, PlayerCoors, PlayerBlipColour; the same
// inlines), Android's colour select changes the code, and Android's constant `DisplayThisBlip(RADAR_SPRITE_WAYPOINT,
// ...)` (the DWARF's nIndex = const 41) is AHEAD of temp.x and changes the code too (613 bytes). So the four symbols
// would have to come from PC-only code (the colour's assignment, the sprites' sizes), where there's no evidence.
// 8 bytes off (24 before ch21's note below), in the two copies of LimitRadarPoint inlined for the "you are here" sprite and the players' arrows: the
// original squares x before y for the magnitude, and keeps the reciprocal on the x87 stack after scaling y (`fld y; fmul
// st(1)`, popped where the branches meet), where this squares y first and scales y with `fmul` from memory. Writing
// LimitRadarPoint as Android does (`radarPt /= dist`), with the squares the other way round or with `1.0f / dist` first
// gives the same code. The rest matches, with DisplayThisBlip's draft above compiled so that cl can inline it for the
// waypoint, as the original does (the first loop calls it).
// PC's own: the map's cursor lines, drawn while the mouse is off the map or not shown, and the blips' layers passed to
// DisplayThisBlip, which is Android's simpler version without them. The rest follows Android without the widget's alpha.
// Also tried (nr2): seven LimitRadarPoint bodies (it stays matching), FindPlayerCentreOfWorldForMap(0) without its
// local or as CVector2D(p.x, p.y), 1-8 valued dummy locals (34) and a parentheses search over the last part.
// (ch21, 2026-11-13) 24 bytes to 8 with `radarPt = CVector2D(0.0f, 0.0f);` for Android's two member stores (the same
// two `mov`s, in the same order). The commute log has both differences on the vector's numbers: with the member stores
// radarPt.x is $9 and radarPt.y $11, below LimitRadarPoint's inlined `recip` ($578 and $594), so `recip * y` loads
// recip first and multiplies from memory; assigned whole, x is $450 and y $604, above recip, which gives the original's
// `fld y; fmul st(1)` and the pop at the join. What's left is the squares, twice: `(mul y y)` e2b0 sorts ahead of
// `(mul x x)` a8f0, and the original squares x first. A square hashes 96n + 48 in 16 bits, so with x at $450 that
// wants y between $683 and $1132: 79 or more symbols made ahead of it by the rest of the function (a whole-function
// count, 2026-11-13-0440). Not it: the stores as `radarPt.y` first or chained (18 bytes, and the two `mov`s swap), the
// constructor at the declaration (133), screenPt declared first, CVector2D(CVector(0, 0, 0)) (10), the assignment
// inside the call's argument, and 4 to 40 dead `{ CVector2D zz(1.0f, 2.0f); zz.Magnitude(); }` probes after it (10).
// (x87ks, 2026-11-15) Not an x87 keep-or-spill gap any more: since ch21 the reciprocal's verdict and pop are the
// original's in both copies, and the 8 bytes are the commute order of the two squares only (#2054/#2153's hash).
// Also tried (2026-11-11 p2e): brackets round LimitRadarPoint's returns, dist and recip, `*= 1.0f / dist`, `/=`,
// `x = x * (1.0f / dist)` (no change at all), brackets round each sum or product of
// TransformRealWorldPointToRadarSpace (no better).
void CRadar::DrawBlips()
{
    CVector2D radarPt;
    CVector2D screenPt;
    float PlayerHeading;
    int32 nTrace;

    Int32 top = HUD_Y(60.0f);
    Int32 bottom = RsGlobal.screenHeight - HUD_Y(60.0f);
    Int32 left = HUD_X(60.0f);
    Int32 right = RsGlobal.screenWidth - HUD_X(60.0f);

    SetupAirstripBlips();

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);

    // Android stores the members (`radarPt.x = 0.0f; radarPt.y = 0.0f;`), which numbers both ahead of everything else
    radarPt = CVector2D(0.0f, 0.0f);
    TransformRadarPointToScreenSpace(screenPt, radarPt);

    if (!FrontEndMenuManager.DisplayingMap)
    {
        TransformRealWorldPointToRadarSpace(radarPt, vec2DRadarOrigin + CVector2D(0.0f, m_radarRange * 1.4142135f));
        LimitRadarPoint(radarPt);
        TransformRadarPointToScreenSpace(screenPt, radarPt);
        DrawRadarSprite(4, screenPt.x, screenPt.y, 255);
    }
    else if (FrontEndMenuManager.m_field78)
    {
        if ((!CPad::GetPad(0)->GetLeftMouseButtonOn() && FrontEndMenuManager.MousePosY > top &&
             FrontEndMenuManager.MousePosY < bottom && FrontEndMenuManager.MousePosX > left &&
             FrontEndMenuManager.MousePosX < right) ||
            !FrontEndMenuManager.DisplayTheMouse)
        {
            TransformRealWorldPointToRadarSpace(
                radarPt, CVector2D(CVector(FrontEndMenuManager.m_field70, FrontEndMenuManager.m_field74, 0.0f)));
            LimitRadarPoint(radarPt);
            TransformRadarPointToScreenSpace(screenPt, radarPt);
            LimitToMap(&screenPt.x, &screenPt.y);
            CSprite2d::DrawRect(
                CRect(HUD_X(screenPt.x) - 1.0f, 0.0f, HUD_X(screenPt.x) + 1.0f, RsGlobal.screenHeight),
                HudColour.GetRGBA(6));
            CSprite2d::DrawRect(
                CRect(0.0f, HUD_Y(screenPt.y) - 1.0f, RsGlobal.screenWidth, HUD_Y(screenPt.y) + 1.0f),
                HudColour.GetRGBA(6));
        }
    }

    bool8 Order = true;
    do
    {
        for (uint8 c = 1; c <= 3; c++)
        {
            for (nTrace = 0; nTrace < NUM_RADAR_TRACES; nTrace++)
            {
                if (ms_RadarTrace[nTrace].bTrackingBlip)
                {
                    switch (ms_RadarTrace[nTrace].BlipType)
                    {
                    case BLIPTYPE_COORDS:
                    case BLIPTYPE_CONTACT:
                        if (ms_RadarTrace[nTrace].nBlipSprite != 41)  // the waypoint, drawn last
                        {
                            if (DisplayThisBlip(ms_RadarTrace[nTrace].nBlipSprite, c))
                                DrawCoordBlip(nTrace, Order);
                        }
                        break;
                    case BLIPTYPE_CAR:
                    case BLIPTYPE_CHAR:
                    case BLIPTYPE_OBJECT:
                    case BLIPTYPE_PICKUP:
                        if (DisplayThisBlip(ms_RadarTrace[nTrace].nBlipSprite, c))
                            DrawEntityBlip(nTrace, Order);
                        break;
                    case BLIPTYPE_SEARCHLIGHT:
                    case BLIPTYPE_AIRSTRIP:
                        if (c == 3)
                        {
                            if (!CTheScripts::bPlayerIsOffTheMap || !FrontEndMenuManager.DisplayingMap)
                                DrawEntityBlip(nTrace, Order);
                        }
                        break;
                    }
                }
            }
        }

        for (nTrace = 0; nTrace < NUM_RADAR_TRACES; nTrace++)
        {
            if (ms_RadarTrace[nTrace].bTrackingBlip)
            {
                switch (ms_RadarTrace[nTrace].BlipType)
                {
                case BLIPTYPE_COORDS:
                case BLIPTYPE_CONTACT:
                    if (ms_RadarTrace[nTrace].nBlipSprite == 41)
                    {
                        if (DisplayThisBlip(ms_RadarTrace[nTrace].nBlipSprite, 2))
                            DrawCoordBlip(nTrace, Order);
                    }
                    break;
                }
            }
        }

        Order = !Order;
    } while (!Order);

    if (FrontEndMenuManager.DisplayingMap)
    {
        CVector playerPosn = FindPlayerCentreOfWorldForMap(0);
        TransformRealWorldPointToRadarSpace(radarPt, CVector2D(playerPosn));
        LimitRadarPoint(radarPt);
        TransformRadarPointToScreenSpace(screenPt, radarPt);
        DrawYouAreHereSprite(screenPt.x, screenPt.y);
    }

    if (!FrontEndMenuManager.DisplayingMap)
    {
        for (Int32 Player = 0; Player < 2; Player++)
        {
            if (FindPlayerPed(Player))
            {
                if (!FindPlayerVehicle(Player, false) ||
                    FindPlayerVehicle(Player, false)->GetVehicleType() != VEHICLE_TYPE_PLANE ||
                    FindPlayerVehicle(Player, false)->GetModelIndex() == 539)
                {
                    // original bug: every player's arrow is drawn at player 0's position (0 here, not Player)
                    CVector PlayerCoors = FindPlayerCentreOfWorldForMap(0);
                    TransformRealWorldPointToRadarSpace(radarPt, CVector2D(PlayerCoors));
                    LimitRadarPoint(radarPt);
                    TransformRadarPointToScreenSpace(screenPt, radarPt);

                    PlayerHeading = FindPlayerHeading(Player);

                    // assigned, where Android initialises it with a select: the original copies each byte
                    CRGBA PlayerBlipColour;
                    if (CWorld::Players[Player].pPed->IsHidden())
                        PlayerBlipColour = CRGBA(50, 50, 80, 255);
                    else
                        PlayerBlipColour = CRGBA(255, 255, 255, 255);

                    if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_TOPDOWN)
                        DrawRotatingRadarSprite(&RadarBlipSprites[2], screenPt.x, screenPt.y,
                                                PlayerHeading + PI, HUD_X(8.0f), HUD_X(8.0f), PlayerBlipColour);
                    else
                        DrawRotatingRadarSprite(&RadarBlipSprites[2], screenPt.x, screenPt.y,
                                                PlayerHeading - (gTransformHeading + PI), HUD_X(8.0f), HUD_X(8.0f),
                                                PlayerBlipColour);
                }
            }
        }
    }
}

// PC's prints the entry's name next to its icon, which Android's doesn't. Original bug: the sprites without a name (0 to
// 2, 4 and 56) leave pText unset, and PrintString still gets it (the original reads the slot it shares with y_position).
// The cases are in the order the original lays out their code, which is also the order of its strings.
void CRadar::DrawLegend(Int32 x_position, Int32 y_position, Int32 legend_list_num)
{
    char *pText;
    switch (legend_list_num)
    {
    case 3:
        pText = TheText.Get("LG_01");
        break;
    case 5:
        pText = TheText.Get("LG_02");
        break;
    case 6:
        pText = TheText.Get("LG_03");
        break;
    case 7:
        pText = TheText.Get("LG_04");
        break;
    case 8:
        pText = TheText.Get("LG_05");
        break;
    case 9:
        pText = TheText.Get("LG_06");
        break;
    case 10:
        pText = TheText.Get("LG_07");
        break;
    case 12:
        pText = TheText.Get("LG_09");
        break;
    case 13:
        pText = TheText.Get("LG_10");
        break;
    case 14:
        pText = TheText.Get("LG_11");
        break;
    case 15:
        pText = TheText.Get("LG_12");
        break;
    case 16:
        pText = TheText.Get("LG_13");
        break;
    case 18:
        pText = TheText.Get("LG_15");
        break;
    case 19:
        pText = TheText.Get("LG_16");
        break;
    case 20:
        pText = TheText.Get("LG_17");
        break;
    case 21:
        pText = TheText.Get("LG_18");
        break;
    case 22:
        pText = TheText.Get("LG_19");
        break;
    case 23:
        pText = TheText.Get("LG_20");
        break;
    case 24:
        pText = TheText.Get("LG_21");
        break;
    case 25:
        pText = TheText.Get("LG_22");
        break;
    case 26:
        pText = TheText.Get("LG_23");
        break;
    case 27:
        pText = TheText.Get("LG_24");
        break;
    case 28:
        pText = TheText.Get("LG_25");
        break;
    case 29:
        pText = TheText.Get("LG_26");
        break;
    case 30:
        pText = TheText.Get("LG_27");
        break;
    case 31:
        pText = TheText.Get("LG_28");
        break;
    case 32:
        pText = TheText.Get("LG_29");
        break;
    case 33:
        pText = TheText.Get("LG_30");
        break;
    case 34:
        pText = TheText.Get("LG_31");
        break;
    case 35:
        pText = TheText.Get("LG_32");
        break;
    case 36:
        pText = TheText.Get("LG_33");
        break;
    case 63:
        pText = TheText.Get("LG_34");
        break;
    case 38:
        pText = TheText.Get("LG_35");
        break;
    case 39:
        pText = TheText.Get("LG_36");
        break;
    case 40:
        pText = TheText.Get("LG_37");
        break;
    case 42:
        pText = TheText.Get("LG_39");
        break;
    case 43:
        pText = TheText.Get("LG_40");
        break;
    case 44:
        pText = TheText.Get("LG_41");
        break;
    case 45:
        pText = TheText.Get("LG_42");
        break;
    case 46:
        pText = TheText.Get("LG_43");
        break;
    case 47:
        pText = TheText.Get("LG_44");
        break;
    case 48:
        pText = TheText.Get("LG_45");
        break;
    case 49:
        pText = TheText.Get("LG_46");
        break;
    case 50:
        pText = TheText.Get("LG_47");
        break;
    case 51:
        pText = TheText.Get("LG_48");
        break;
    case 52:
        pText = TheText.Get("LG_51");
        break;
    case 53:
        pText = TheText.Get("LG_52");
        break;
    case 54:
        pText = TheText.Get("LG_53");
        break;
    case 55:
        pText = TheText.Get("LG_57");
        break;
    case 58:
        pText = TheText.Get("LG_58");
        break;
    case 59:
        pText = TheText.Get("LG_59");
        break;
    case 60:
        pText = TheText.Get("LG_60");
        break;
    case 61:
        pText = TheText.Get("LG_61");
        break;
    case 62:
        pText = TheText.Get("LG_62");
        break;
    case 37:
        pText = TheText.Get("LG_63");
        break;
    case 41:
        pText = TheText.Get("LG_64");
        break;
    case 11:
        pText = TheText.Get("LG_66");
        break;
    case 17:
        pText = TheText.Get("LG_67");
        break;
    case 57:
        pText = TheText.Get("LG_65");
        break;
    case -1:
        pText = TheText.Get("LG_49");
        break;
    case -2:
        pText = TheText.Get("LG_50");
        break;
    case -3:
        pText = TheText.Get("LG_54");
        break;
    case -4:
        pText = TheText.Get("LG_55");
        break;
    case -5:
        pText = TheText.Get("LG_56");
        break;
    }

    CFont::PrintString(x_position + (RsGlobal.screenWidth / 640.0f) * 20.0f,
                       y_position + (RsGlobal.screenHeight / 448.0f) * 3.0f, pText);

    if (legend_list_num >= 0)
    {
        RadarBlipSprites[legend_list_num].Draw(CRect(x_position, y_position,
                                                     x_position + (RsGlobal.screenWidth / 640.0f) * 16.0f,
                                                     y_position + (RsGlobal.screenWidth / 640.0f) * 16.0f),
                                               CRGBA(255, 255, 255, 255));
    }
    else
    {
        static UInt32 LastFlash = 0;
        static UInt8 WhichToDisplay = 0;
        CRGBA thisBlipColour = ArrowBlipColour[-legend_list_num];

        if (GETTIMEINMILLISECONDS() - LastFlash > 600)
        {
            LastFlash = GETTIMEINMILLISECONDS();
            if (WhichToDisplay == 2)
                WhichToDisplay = 0;
            else
                WhichToDisplay++;
        }

        // An arrow blip's icon cycles through its three shapes every 0.6 seconds: above the player (a triangle up),
        // below (down) and level (a square)
        x_position = x_position + (RsGlobal.screenWidth / 640.0f) * 8.0f;
        y_position = y_position + (RsGlobal.screenHeight / 448.0f) * 8.0f;

        switch (WhichToDisplay)
        {
        case 0:
            CSprite2d::Draw2DPolygon(x_position + (RsGlobal.screenWidth / 640.0f) * 7.0f,
                                     y_position + (RsGlobal.screenHeight / 448.0f) * 6.0f,
                                     x_position - (RsGlobal.screenWidth / 640.0f) * 7.0f,
                                     y_position + (RsGlobal.screenHeight / 448.0f) * 6.0f, x_position,
                                     y_position - (RsGlobal.screenHeight / 448.0f) * 7.0f, x_position,
                                     y_position - (RsGlobal.screenHeight / 448.0f) * 7.0f, CRGBA(0, 0, 0, 255));
            CSprite2d::Draw2DPolygon(x_position + (RsGlobal.screenWidth / 640.0f) * 5.0f,
                                     y_position + (RsGlobal.screenHeight / 448.0f) * 5.0f,
                                     x_position - (RsGlobal.screenWidth / 640.0f) * 5.0f,
                                     y_position + (RsGlobal.screenHeight / 448.0f) * 5.0f, x_position,
                                     y_position - (RsGlobal.screenHeight / 448.0f) * 5.0f, x_position,
                                     y_position - (RsGlobal.screenHeight / 448.0f) * 5.0f, thisBlipColour);
            break;
        case 1:
            CSprite2d::Draw2DPolygon(x_position, y_position + (RsGlobal.screenHeight / 448.0f) * 7.0f, x_position,
                                     y_position + (RsGlobal.screenHeight / 448.0f) * 7.0f,
                                     x_position + (RsGlobal.screenWidth / 640.0f) * 7.0f,
                                     y_position + (RsGlobal.screenHeight / 448.0f) * -6.0f,
                                     x_position - (RsGlobal.screenWidth / 640.0f) * 7.0f,
                                     y_position + (RsGlobal.screenHeight / 448.0f) * -6.0f, CRGBA(0, 0, 0, 255));
            CSprite2d::Draw2DPolygon(x_position, y_position + (RsGlobal.screenHeight / 448.0f) * 5.0f, x_position,
                                     y_position + (RsGlobal.screenHeight / 448.0f) * 5.0f,
                                     x_position + (RsGlobal.screenWidth / 640.0f) * 5.0f,
                                     y_position - (RsGlobal.screenHeight / 448.0f) * 5.0f,
                                     x_position - (RsGlobal.screenWidth / 640.0f) * 5.0f,
                                     y_position - (RsGlobal.screenHeight / 448.0f) * 5.0f, thisBlipColour);
            break;
        case 2:
            CSprite2d::DrawRect(CRect(x_position - (RsGlobal.screenWidth / 640.0f) * 5.0f,
                                      y_position - (RsGlobal.screenHeight / 448.0f) * 5.0f,
                                      x_position + (RsGlobal.screenWidth / 640.0f) * 5.0f,
                                      y_position + (RsGlobal.screenHeight / 448.0f) * 5.0f),
                                CRGBA(0, 0, 0, 255));
            CSprite2d::DrawRect(CRect(x_position - (RsGlobal.screenWidth / 640.0f) * 4.0f,
                                      y_position - (RsGlobal.screenHeight / 448.0f) * 4.0f,
                                      x_position + (RsGlobal.screenWidth / 640.0f) * 4.0f,
                                      y_position + (RsGlobal.screenHeight / 448.0f) * 4.0f),
                                thisBlipColour);
            break;
        }
    }
}

void CRadar::SetMapCentreToPlayerCoords()
{
    if (FindPlayerPed(-1))
    {
        float x, y;

        FrontEndMenuManager.DisplayingMap = true;
        InitFrontEndMap();

        CVector2D screenPt;
        CVector2D radarPt;

        CVector playerPosn = FindPlayerCentreOfWorldForMap(0);

        if (CTheScripts::HideAllFrontEndMapBlips || CTheScripts::bPlayerIsOffTheMap)
        {
            playerPosn.x = playerPosn.y = 0.0f;
        }

        TransformRealWorldPointToRadarSpace(radarPt, CVector2D(playerPosn));
        LimitRadarPoint(radarPt);

        x = 320.0f - radarPt.x * FrontEndMenuManager.NEW_MAP_SCALE;
        y = radarPt.y * FrontEndMenuManager.NEW_MAP_SCALE + 224.0f;

        FrontEndMenuManager.m_field70 = playerPosn.x;
        FrontEndMenuManager.m_field74 = playerPosn.y;
        FrontEndMenuManager.MAP_OFFSET_X = x;
        FrontEndMenuManager.MAP_OFFSET_Y = y;
        FrontEndMenuManager.DisplayingMap = false;
    }
}
