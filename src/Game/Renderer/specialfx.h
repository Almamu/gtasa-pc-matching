// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>

#include "color.h"
#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../Maths/matrix.h"

class CEntity;

struct CBulletTrace
{
    CVector Start;
    CVector End;
    bool bIsUsed;
    UInt32 TimeCreated;
    UInt32 LifeTime;
    float Size;
    UInt8 Opaqueness;
    void Update();
};

class CBulletTraces
{
public:
    static CBulletTrace aTraces[16];
    static void Init();
    static void AddTrace(CVector *pStart, CVector *pEnd, Int32 WeaponType, CEntity *pFiredByEntity);
    static void AddTrace(CVector *pStart, CVector *pEnd, float SizeArg, UInt32 LifeTimeArg, UInt8 OpaquenessArg);
    static void Render();
    static void Update();
};

class CRegisteredMotionBlurStreak
{
public:
    uint32 ID;  // Android's u_native
    UInt8 R;
    UInt8 G;
    UInt8 B;
    UInt8 A;
    CVector FirstPoints[3];
    CVector SecondPoints[3];
    bool bThisOneUsed[3];
    void Update();
    void Render();
};

class CMotionBlurStreaks
{
public:
    static CRegisteredMotionBlurStreak aStreaks[4];
    static void RegisterStreak(uint32 ID, UInt8 R, UInt8 G, UInt8 B, UInt8 A, CVector FirstPoint, CVector SecondPoint);
    static void Init();
    static void Render();
    static void Update();
};

class CBrightLight
{
public:
    CVector Coors;
    CVector Up;
    CVector Side;
    CVector Front;
    float DistToCam;
    UInt8 Type;
    UInt8 Red;
    UInt8 Green;
    UInt8 Blue;
    void Render();
    // Type's values: the DWARF's anonymous enum
    enum
    {
        NONE,
        TRAFFICLIGHT_GREEN,
        TRAFFICLIGHT_ORANGE,
        TRAFFICLIGHT_RED,
        CAR_WHITE_LONG,
        CAR_WHITE_SMALL,
        CAR_WHITE_BIG,
        CAR_WHITE_TALL,
        CAR_RED_LONG,
        CAR_RED_SMALL,
        CAR_RED_BIG,
        CAR_RED_TALL,
        SIREN,
        TRAFFICLIGHT_GREEN_SMALL,
        TRAFFICLIGHT_ORANGE_SMALL,
        TRAFFICLIGHT_RED_SMALL,
        LAST_BRIGHTLIGHT_TYPE,
    };
};

class CBrightLights
{
public:
    enum
    {
        MAX_NUM_BRIGHTLIGHTS = 32,
    };
    static CBrightLight aBrightLights[MAX_NUM_BRIGHTLIGHTS];
    static Int32 NumBrightLights;
    static void Init();
    static void Render();
    static void RenderOutGeometryBuffer();
    static void RegisterOne(CVector Coors, CVector Up, CVector Side, CVector Front, UInt8 Type, UInt8 Red, UInt8 Green,
                            UInt8 Blue);
};

class CShinyText
{
public:
    CVector Coors1;
    CVector Coors2;
    CVector Coors3;
    CVector Coors4;
    float Tex1U;
    float Tex1V;
    float Tex2U;
    float Tex2V;
    float Tex3U;
    float Tex3V;
    float Tex4U;
    float Tex4V;
    float DistToCam;
    UInt8 Type;
    UInt8 Red;
    UInt8 Green;
    UInt8 Blue;
    void Render();
    enum
    {
        NONE,
        HANDMAN,
        WINDOW,
    };
};

class CShinyTexts
{
public:
    enum
    {
        MAX_NUM_SHINYTEXTS = 32,
    };
    static CShinyText aShinyTexts[MAX_NUM_SHINYTEXTS];
    static Int32 NumShinyTexts;
    static void Init();
    static void Render();
    static void RenderOutGeometryBuffer();
    static void RegisterOne(CVector Coors1, CVector Coors2, CVector Coors3, CVector Coors4, float Tex1U, float Tex1V,
                            float Tex2U, float Tex2V, float Tex3U, float Tex3V, float Tex4U, float Tex4V, UInt8 Type,
                            UInt8 Red, UInt8 Green, UInt8 Blue, float Range);
};

// Android's specialfx.h:165-168 (the DWARF's :176-179). Android's are CRGBAs, but PC's are destructor-less aggregates:
// each unit that reads one has its own copy in .rdata, with no initialiser (RV: libGTASA's CRGBA is mobile's form).
// PC's tube has an alpha of 32 where Android's has 100 (script9.cpp's checkpoints). Nothing on PC reads the arrow
static const RwRGBA COLMISSIONMARKER = {255, 0, 0, 255};
static const RwRGBA COLMISSIONARROW = {255, 255, 0, 255};
static const RwRGBA COLMISSIONTUBE = {255, 0, 0, 32};
static const RwRGBA COLMISSIONTORUS = {255, 0, 0, 255};

// C3dMarker::m_nType's values (and C3dMarkers::m_pRpClumpArray's slots): the DWARF's anonymous enum (specialfx.h:183).
// A free marker has type 257
enum
{
    MARKER3D_ARROW,
    MARKER3D_CYLINDER2,
    MARKER3D_TUBE,
    MARKER3D_ARROW2,
    MARKER3D_TORUS,
    MARKER3D_CONE,
    MARKER3D_CONE_NO_COLLISION,
    MARKER3D_NUM,
};

class C3dMarker
{
public:
    CMatrix m_mat;
    RwObject *m_pRwObject;
    RpMaterial *m_pMaterial;
    uint16 m_nType;
    bool m_bIsUsed;
    bool m_bIsActive;
    uint32 m_nIdentifier;  // Android's u_native
    RwRGBA rwColour;
    uint16 m_nPulsePeriod;
    int16 m_nRotateRate;
    uint32 m_nStartTime;
    float m_fPulseFraction;
    float m_fStdSize;
    float m_fSize;
    float m_fBrightness;
    float m_fCameraRange;
    CVector m_normal;
    Int16 m_LastMapReadX;
    Int16 m_LastMapReadY;
    float m_LastMapReadResultZ;
    float m_roofHeight;
    CVector m_lastPosition;
    uint32 m_OnScreenTestTime;
    C3dMarker() {}
    ~C3dMarker() {}
    bool8 AddMarker(uint32 nIdentifier, uint16 nType, float fSize, uint8 setr, uint8 setg, uint8 setb, uint8 seta,
                    uint16 nPeriod, float fPulseFrac, int16 nRotRate);
    void DeleteMarkerObject();
    void Render();
    void UpdateZCoordinate(CVector vecTempPlayerPos, float fSize);
    void SetZCoordinateIfNotUpToDate(float NewZ);
    bool IsZCoordinateUpToDate();
};

class C3dMarkers
{
public:
    static bool8 IgnoreRenderLimit;

    struct user3dMarkers
    {
        bool bActive;
        CVector pos;
        Int32 r;
        Int32 g;
        Int32 b;
    };
    static user3dMarkers ms_user3dMarkers[5];
    static RwRGBA m_user3dMarkerColor;
    static Int32 User3dMarkerFindFirstFreeSlot();
    static Int32 User3dMarkerSet(float x, float y, float z, Int32 colID);
    static void User3dMarkerDelete(Int32 n);
    static void User3dMarkerDeleteAll();
    static void User3dMarkersDraw();
    static RpAtomic *User3dMarkerAtomicCB(RpAtomic *pAtomic, void *pData);
    static bool LoadUser3dMarkers();
    static bool SaveUser3dMarkers();
    struct directionArrows
    {
        bool bActive;
        CVector pos;
        float fSize;
        CVector normal;
        Int32 r;
        Int32 g;
        Int32 b;
        Int32 a;
    };
    static directionArrows ms_directionArrows[5];
    static void DirectionArrowsInit();
    static Int32 DirectionArrowFindFirstFreeSlot();
    static void DirectionArrowSet(CVector pos, float fSize, Int32 r, Int32 g, Int32 b, Int32 a, float normalX,
                                  float normalY, float normalZ);
    static void DirectionArrowsDraw();
    static RpClump *m_pRpClumpArray[MARKER3D_NUM];
    static C3dMarker m_aMarkerArray[32];
    static int32 NumActiveMarkers;
    // Android's is a CRGBA (specialfx.h:266), but PC holds it as static data, the first of specialfx.cpp's .data, which
    // CRGBA's out-of-line constructor can't give (RV: libGTASA's CRGBA is mobile's form)
    static RwRGBA m_colDiamond;
    static CRGBA m_colDiamondMat;  // Android's specialfx.h:267 and the DWARF's: neither defines it, and PC doesn't
    static float m_angleDiamond;
    static void Init();
    static void Shutdown();
    static void Update();
    static void Render();
    static void ForceRender(bool8 value);
    static RpClump *LoadMarker(const char *name);
    static void PlaceMarkerCone(uint32 nIdentifier, CVector &vecPosition, float fSize, uint8 r, uint8 g, uint8 b,
                                uint8 a, uint16 nPeriod, float fPulseFrac, int16 nRotRate, bool8 useCollision);
    static C3dMarker *PlaceMarker(uint32 nIdentifier, uint16 nType, CVector &vecPosition, float fSize, uint8 r, uint8 g,
                                  uint8 b, uint8 a, uint16 nPeriod, float fPulseFrac, int16 nRotRate, float normalX,
                                  float normalY, float normalZ, bool zCheck);
    static C3dMarker *PlaceMarkerSet(uint32 nIdentifier, uint16 nType, CVector &vecPosition, float fSize, uint8 r,
                                     uint8 g, uint8 b, uint8 a, uint16 nPeriod, float fPulseFrac, int16 nRotRate);
};

// CCheckpoint::m_nType's values: the DWARF's anonymous enum. A free checkpoint has type 257
enum
{
    CHECKPOINT_TUBE,
    CHECKPOINT_ENDTUBE,
    CHECKPOINT_EMPTYTUBE,
    CHECKPOINT_TORUS,
    CHECKPOINT_TORUS_NOFADE,
    CHECKPOINT_TORUSROT,
    CHECKPOINT_TORUSTHROUGH,
    CHECKPOINT_TORUS_UPDOWN,
    CHECKPOINT_TORUS_DOWN,
    CHECKPOINT_NUM,
};

class CCheckpoint
{
public:
    uint16 m_nType;
    bool m_bIsUsed;
    bool m_rotFlag;
    uint32 m_nIdentifier;
    RwRGBA rwColour;
    uint16 m_nPulsePeriod;
    int16 m_nRotateRate;
    CVector m_pos;
    CVector m_pointDir;
    float m_fPulseFraction;
    float m_fSize;
    float m_fCameraRange;
    float m_multiSize;
    void Render();
};

class CCheckpoints
{
public:
    static CCheckpoint m_aCheckPtArray[32];
    static int32 NumActiveCPts;
    static void Init();
    static void Shutdown();
    static void Update();
    static void UpdatePos(uint32 nIdentifier, CVector &newPos);
    static void SetHeading(uint32 nIdentifier, float fHeading);
    static void Render();
    static CCheckpoint *PlaceMarker(uint32 nIdentifier, uint16 nType, CVector &vecPosition, CVector &pointDir,
                                    float fSize, uint8 r, uint8 g, uint8 b, uint8 a, uint16 nPeriod, float fPulseFrac,
                                    int16 nRotRate);
    static void DeleteCP(uint32 nIdentifier, uint16 nType);
};

// Android's specialfx.h:335-371 and libGTASA's DWARF (specialfx.h:269-302), where their home is: no libGTASA unit
// defines their functions, and PC has none. specialfx.cpp defines CLightFxs' data
class CLightFx
{
public:
    CVector Coors;
    CVector Up;
    CVector Side;
    CVector Front;
    float DistToCam;
    UInt8 Red;
    UInt8 Green;
    UInt8 Blue;
    UInt8 Alpha;
    float intensityMin;
    float intensityMax;
    float sizeXMin;
    float sizeXMax;
    float sizeYMin;
    float sizeYMax;
    void DrawQuad(float, float, float, float, float, float, float, float, float, float, float, float, float, UInt8,
                  UInt8, UInt8, UInt8, UInt8, UInt8, UInt8, UInt8, UInt8, UInt8, UInt8, UInt8, UInt8, UInt8, UInt8,
                  UInt8);
    void Render();
};

class CLightFxs
{
public:
    static CLightFx m_aLightFxArray[32];
    // Nothing on PC reads these two, but the original's .bss has a dword for each, at c7c6d0 (after StreakIndexList)
    // and c7c708 (after IgnoreRenderLimit); which is which isn't known, as both are zero and unread
    static int32 NumActiveLightFxs;
    static RwRaster *backBufferRas;
    static void Init();
    static void Render();
    static void Update();
    static void Shutdown();
    static void RegisterOne(CVector, CVector, CVector, CVector, UInt8, UInt8, UInt8, UInt8, float, float, float, float,
                            float, float);
};

class CSpecialFX
{
public:
    static bool bVideoCam;
    static bool bLiftCam;
    static UInt32 SnapShotFrames;
    static bool bSnapShotActive;
    static void Init();
    static void Shutdown();
    static void Update();
    static void Render();
    static void Render2DFXs();
    static void TriggerCameraFlash()
    {
        bSnapShotActive = true;
        SnapShotFrames = 0;
    }
    static void AddWeaponStreak(int32 nWeaponType);
};

class CMirrors
{
public:
    // TypeOfMirror's values: the DWARF's anonymous enum
    enum
    {
        MIRTYPE_NONE,
        MIRTYPE_WALL,
        MIRTYPE_FLOOR,
        MIRTYPE_SPHEREMAP,
    };

    static RwRaster *pBuffer;
    static RwRaster *pZBuffer;
    static RwRaster *reflBuffer[2];  // Android's specialfx.h:407 and the DWARF's: PC doesn't define it
    static float MirrorV;
    static CVector MirrorNormal;
    static Int32 TypeOfMirror;
    static UInt32 MirrorFlags;
    static bool bRenderingReflection;
    static bool d3dRestored;
    static void Init();
    static void ShutDown();
    static void BeforeConstructRenderList();
    static void BeforeMainRender();
    static void RenderReflections();  // Android's specialfx.h:418 and the DWARF's: libGTASA's, not PC's
    static void CreateBuffer();
    static void RenderMirrorBuffer();  // PC's takes no withZ
    static void BuildCameraMatrixForScreens(CMatrix *pCamMatrix);
    static void BuildCamMatrix(CMatrix *pCamMatrix, CVector Source, CVector Dest);
    static void RenderReflBuffer(bool hidden);  // Android's specialfx.h:423 and the DWARF's: libGTASA's, not PC's
};

struct CScreenDefinition
{
    float x1;
    float y1;
    float z1;
    float x2;
    float y2;
    float z2;
    float x3;
    float y3;
    float z3;
    float x4;
    float y4;
    float z4;
};
