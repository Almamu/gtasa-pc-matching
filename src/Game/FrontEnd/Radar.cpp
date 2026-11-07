#include "Radar.h"
#include "Frontend.h"
#include "hud_colour.h"
#include "../Core/Entity.h"
#include "../Core/Game.h"
#include "../Core/player.h"
#include "../Core/zones.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/color.h"
#include "../Renderer/sprite2d.h"
#include "../RwStuff/TxdStore.h"
#include "../skeleton/skeleton.h"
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

static float gTransformSin;
static float gTransformCos;

struct sFilename
{
    const char *pBitmapFileName;
    const char *pMaskFileName;
};
extern sFilename RadarBlipSpriteFilenames[64];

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
    if (ms_RadarTrace[ArrayIndex].ReferenceIndex < 0xfffe)
        ms_RadarTrace[ArrayIndex].ReferenceIndex++;
    else
        ms_RadarTrace[ArrayIndex].ReferenceIndex = 1;
    return ArrayIndex | (ms_RadarTrace[ArrayIndex].ReferenceIndex << 16);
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
        {
            float recip = 1.0f / dist;
            radarPt.x *= recip;
            radarPt.y *= recip;
        }
        return dist;
    }
}

#ifdef NONMATCHING
// One statement: for the second test the original computes the scale first and then the sum, and this has them the other
// way round, in each order of the operands tried. The other three tests match.
void CRadar::LimitToMap(float *pXPos, float *pYPos)
{
    int16 limit_amount = !FrontEndMenuManager.m_field78 ? 140 : (int16)FrontEndMenuManager.NEW_MAP_SCALE;

    if (*pXPos < (FrontEndMenuManager.MAP_OFFSET_X - limit_amount) * (RsGlobal.screenWidth / 640.0f))
        *pXPos = (FrontEndMenuManager.MAP_OFFSET_X - limit_amount) * (RsGlobal.screenWidth / 640.0f);
    if (*pXPos > (FrontEndMenuManager.MAP_OFFSET_X + limit_amount) * (RsGlobal.screenWidth / 640.0f))
        *pXPos = (FrontEndMenuManager.MAP_OFFSET_X + limit_amount) * (RsGlobal.screenWidth / 640.0f);
    if (*pYPos < (FrontEndMenuManager.MAP_OFFSET_Y - limit_amount) * (RsGlobal.screenHeight / 448.0f))
        *pYPos = (FrontEndMenuManager.MAP_OFFSET_Y - limit_amount) * (RsGlobal.screenHeight / 448.0f);
    if (*pYPos > (RsGlobal.screenHeight / 448.0f) * (limit_amount + FrontEndMenuManager.MAP_OFFSET_Y))
        *pYPos = (RsGlobal.screenHeight / 448.0f) * (limit_amount + FrontEndMenuManager.MAP_OFFSET_Y);
}
#endif

UInt8 CRadar::CalculateBlipAlpha(float AlphaMultiplier)
{
    if (FrontEndMenuManager.DisplayingMap)
        return 255;
    UInt32 FadeVal = 255.0f * (AlphaMultiplier / 6.0f);
    FadeVal = CMaths::Max(70.0f, 255 - FadeVal);
    return FadeVal;
}

#ifdef NONMATCHING
// The map's half matches. The radar's has the right operations and constants, but the original keeps the scale on the x87
// stack for HUD_X(40.0f) after 0.5f * width, where this reloads or reorders it. Tried it in one expression and with locals.
void CRadar::TransformRadarPointToScreenSpace(CVector2D &screenPt, const CVector2D &radarPt)
{
    if (FrontEndMenuManager.DisplayingMap)
    {
        screenPt.x = FrontEndMenuManager.NEW_MAP_SCALE * radarPt.x + FrontEndMenuManager.MAP_OFFSET_X;
        screenPt.y = FrontEndMenuManager.MAP_OFFSET_Y - FrontEndMenuManager.NEW_MAP_SCALE * radarPt.y;
    }
    else
    {
        float width = HUD_X(94.0f);
        float centreX = 0.5f * width + HUD_X(40.0f);
        screenPt.x = centreX + width * radarPt.x * 0.5f;
        float height = HUD_Y(76.0f);
        float centreY = (RsGlobal.screenHeight - HUD_Y(104.0f)) + height * 0.5f;
        screenPt.y = centreY - height * radarPt.y * 0.5f;
    }
}
#endif

void CRadar::TransformRealWorldPointToRadarSpace(CVector2D &radarPt, const CVector2D &worldPt)
{
    CVector2D temp;
    temp.x = worldPt.x - vec2DRadarOrigin.x;
    temp.y = worldPt.y - vec2DRadarOrigin.y;
    temp.x /= m_radarRange;
    temp.y /= m_radarRange;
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
    texCoord.x /= 500.0f;
    texCoord.y /= 500.0f;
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
        ms_RadarTrace[Index].PoolIndex = IndexInPool;
        ms_RadarTrace[Index].bBright = true;
        ms_RadarTrace[Index].bTrackingBlip = true;
        ms_RadarTrace[Index].bShortRange = false;
        ms_RadarTrace[Index].bFriendly = false;
        ms_RadarTrace[Index].fBlipMarkerScale = 1.0f;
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

#ifdef NONMATCHING
// The groups and tables match. The original has `mov al, 1; ret` at the first case, and each group jumps back to it, where
// here every `return true` goes to one copy at the end.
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
            if (FrontEndMenuManager.m_field45[0] && force < 0)
                return true;
            if (force == 1)
                return true;
            break;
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
            if (FrontEndMenuManager.m_field45[1] && force < 0)
                return true;
            if (force == 3)
                return true;
            break;
        default:
            if (FrontEndMenuManager.m_field45[3] && force < 0)
                return true;
            if (force == 2)
                return true;
            break;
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
        }
    }

    return false;
}
#endif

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

#ifdef NONMATCHING
// Which colour goes with which case is right. The original's branches differ in how the calls are shared: case 7 falls into
// colour 13's call and jumps to colour 0's in case 0, and this merges them the other way round.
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
        if (!bFriend)
            return HudColour.GetIntColour(0);
        return HudColour.GetIntColour(13);
    case 8:
        return HudColour.GetIntColour(11);
    }
}
#endif

void CRadar::SetupRadarRect(int32 x, int32 y)
{
    int32 tx, ty;

    tx = x - 6;
    ty = 5 - y;

    m_radarRect.left = tx * 500 - 500;
    m_radarRect.right = (tx + 2) * 500;
    m_radarRect.bottom = ty * 500 - 500;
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

#ifdef NONMATCHING
// The original does each int to float conversion through the same slot (the x argument), and this uses both arguments'.
void GetTextureCorners(int32 x, int32 y, CVector2D *pVerts)
{
    int32 tx, ty;

    tx = (x - 6) * 500;
    ty = (5 - y) * 500;

    pVerts[0].x = tx;
    pVerts[0].y = ty;
    pVerts[1].x = tx + 500;
    pVerts[1].y = ty;
    pVerts[2].x = tx + 500;
    pVerts[2].y = ty + 500;
    pVerts[3].x = tx;
    pVerts[3].y = ty + 500;
}
#endif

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
