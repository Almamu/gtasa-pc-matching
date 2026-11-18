// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Rect.h"
#include "../Maths/Vector.h"
#include "../Maths/Vector2D.h"

// 175 here, against Android's 250 (the name is ours)
#define NUM_RADAR_TRACES 175

// the radar map's tiles per side (gRadarTextures holds RADAR_NUM_TILES * RADAR_NUM_TILES); name Android's, not the
// original's (unconfirmed)
#define RADAR_NUM_TILES 12

// sRadarTrace::nColour's indices (CRadar::GetRadarTraceColour; 5 and 6 repeat red and blue): names Android's, not the
// original's (unconfirmed). Any other value is an RGBA colour
#define BLIP_COLOUR_RED 0
#define BLIP_COLOUR_GREEN 1
#define BLIP_COLOUR_BLUE 2
#define BLIP_COLOUR_WHITE 3
#define BLIP_COLOUR_YELLOW 4
#define BLIP_COLOUR_THREAT 7  // red, or blue for a friendly blip
#define BLIP_COLOUR_DESTINATION 8

class CEntryExit;
class CRGBA;
class CSprite2d;

enum eBlipType
{
    BLIPTYPE_UNUSED,
    BLIPTYPE_CAR,
    BLIPTYPE_CHAR,
    BLIPTYPE_OBJECT,
    BLIPTYPE_COORDS,
    BLIPTYPE_CONTACT,
    BLIPTYPE_SEARCHLIGHT,
    BLIPTYPE_PICKUP,
    BLIPTYPE_AIRSTRIP,
};

enum eBlipDisplay
{
    BLIPDISPLAY_NEITHER,
    BLIPDISPLAY_MARKERONLY,
    BLIPDISPLAY_BLIPONLY,
    BLIPDISPLAY_BOTH,
};

enum eCoordBlipAppearance
{
    COORD_BLIP_APPEARANCE_NORMAL,
    COORD_BLIP_APPEARANCE_FRIEND,
    COORD_BLIP_APPEARANCE_ENEMY,
};

// 0x28 bytes (GetNewUniqueBlipIndex's index * 40)
typedef struct
{
    UInt32 nColour;  // 0x00
    int32 PoolIndex;  // 0x04
    CVector position;  // 0x08
    UInt16 ReferenceIndex;  // 0x14
    float fBlipMarkerScale;  // 0x18
    int16 nBlipScale;  // 0x1c
    CEntryExit *pEntryExit;  // 0x20
    Int8 nBlipSprite;  // 0x24
    UInt8 bBright : 1;  // 0x25
    UInt8 bTrackingBlip : 1;
    UInt8 bShortRange : 1;
    UInt8 bFriendly : 1;
    UInt8 bBlipRemain : 1;
    UInt8 bBlipFade : 1;
    UInt8 nCoordBlipAppearance : 2;
    UInt8 nBlipDisplayFlag : 2;  // 0x26
    UInt8 BlipType : 4;
} sRadarTrace;

class CRadar
{
public:
    static sRadarTrace ms_RadarTrace[NUM_RADAR_TRACES];
    static float m_radarRange;
    static CRect m_radarRect;
    static CVector2D vec2DRadarOrigin;
    static Int16 MapLegendList[NUM_RADAR_TRACES];
    static UInt16 MapLegendCounter;
    static CRGBA ArrowBlipColour[6];

private:
    static int32 airstrip_blip;
    static uint8 airstrip_location;

public:
    static CSprite2d RadarBlipSprites[64];

private:
    static void ClearActualBlip(int32 ActualIndex);

public:
    static void Initialise();
    static void LoadTextures();
    static void RequestMapSection(int32 x, int32 y);
    static void RemoveMapSection(int32 x, int32 y);
    static void Shutdown();
    static int32 GetNewUniqueBlipIndex(int32 ArrayIndex);
    static int32 GetActualBlipArrayIndex(int32 Index);
    static bool8 HasThisBlipBeenRevealed(int32 nIndex);
    static bool8 DisplayThisBlip(int32 nIndex, int8 force);
    static float LimitRadarPoint(CVector2D &radarPt);
    static void LimitToMap(float *pXPos, float *pYPos);
    static UInt8 CalculateBlipAlpha(float AlphaMultiplier);
    static void TransformScreenSpaceToRadarPoint(CVector2D &screenPt, CVector2D &radarPt);
    static void TransformRadarPointToScreenSpace(CVector2D &screenPt, const CVector2D &radarPt);
    static void TransformRealWorldPointToRadarSpace(CVector2D &radarPt, const CVector2D &worldPt);
    static void TransformRadarPointToRealWorldSpace(CVector2D &worldPt, const CVector2D &radar);
    static void TransformRealWorldToTexCoordSpace(CVector2D &texCoord, const CVector2D &worldPt, int32 tileX,
                                                  int32 tileY);
    static UInt32 GetRadarTraceColour(UInt32 nColourIndex, bool8 bBrightness, bool8 bFriend);
    static int32 SetCoordBlip(eBlipType BlpType, CVector vecPosition, UInt32 nColour, eBlipDisplay DispFlag,
                              Char *pScriptName);
    static int32 SetShortRangeCoordBlip(eBlipType BlpType, CVector vecPosition, UInt32 nColour, eBlipDisplay DispFlag,
                                        Char *pScriptName);
    static int32 SetEntityBlip(eBlipType BlpType, Int32 IndexInPool, UInt32 nColour, eBlipDisplay DispFlag,
                               Char *pScriptName);
    static void ClearBlipForEntity(eBlipType BlpType, Int32 IndexInPool);
    static void ClearBlip(int32 nIndex);
    static void ChangeBlipColour(int32 nIndex, UInt32 nNewColour);
    static void ChangeBlipBrightness(int32 nIndex, int32 OnOrOff);
    static void ChangeBlipScale(int32 nIndex, int32 NewScale);
    static void ChangeBlipDisplay(int32 nIndex, eBlipDisplay DispFlag);
    static void SetBlipSprite(int32 nIndex, int32 BlipSprite);
    static void SetBlipFade(int32 nIndex, Bool8 bFade);
    static void SetBlipAlwaysDisplayInZoom(int32 nIndex, Bool8 bAlwaysDisplay);
    static void SetCoordBlipAppearance(int32 nIndex, UInt8 Appearance);
    static void SetBlipFriendly(int32 nIndex, Bool8 bBlipIsFriendly);
    static void SetBlipEntryExit(int32 nIndex, CEntryExit *pEntryExit);
    static void SetupRadarRect(int32 x, int32 y);
    static void StreamRadarSections(int32 x, int32 y);
    static void StreamRadarSections(const CVector &posn);
    static void RemoveRadarSections();
    static void Draw3dMarkers();
    static void InitFrontEndMap();
    static void CalculateCachedSinCos();
    static void ShowRadarTrace(float fXPos, float fYPos, UInt32 Size, UInt8 R, UInt8 G, UInt8 B, UInt8 A);
    static void DrawRotatingRadarSprite(CSprite2d *pSprite, float fXPos, float fYPos, float angle, UInt32 Width,
                                        UInt32 Height, CRGBA colour);
    static void DrawYouAreHereSprite(float fXPos, float fYPos);
    static void AddBlipToLegendList(bool8 ArrowBlip, int32 BlipIndex);
    static void DrawRadarMask();
    static void SetMapCentreToPlayerCoords();
    static void DrawCoordBlip(int32 BlipIndex, bool8 bDrawSpriteBlip);
    static void DrawEntityBlip(int32 BlipIndex, bool8 bDrawSpriteBlip);
    static void ShowRadarTraceWithHeight(float fXPos, float fYPos, UInt32 Size, UInt8 R, UInt8 G, UInt8 B, UInt8 A,
                                         uint8 h);
    static void DrawMap();
    // PC's takes no argument: CHud::DrawRadar jumps to it with nothing pushed, and it reads none (Android's takes the
    // circle size)
    static void DrawBlips();
    static void DrawRadarSection(int32 x, int32 y);
    static void DrawRadarMap();
    static void DrawRadarGangOverlay(bool bFullMap);
    static void ShowRadarMarker(CVector vecTargetPos, UInt32 nColour, float fScale);
    // PC's takes no opacity: PrintMap, its only caller, passes x, y and the rectangle
    static void DrawRadarSectionMap(int32 x, int32 y, CRect Pos);
    static void DrawLegend(Int32 x_position, Int32 y_position, Int32 legend_list_num);
    static void DrawAreaOnRadar(const CRect &rect, const CRGBA &rgba, bool bFullMap);
    static void SetupAirstripBlips();
    static void DrawRadarSprite(UInt16 SpriteID, float fXPos, float fYPos, UInt8 Alpha);
    static int32 ClipRadarPoly(CVector2D *pClipVerts, const CVector2D *pVerts);
    static bool Save();
    static bool Load();
    static Int32 GetBlipDifferenceToPlayer(const CVector);
};
