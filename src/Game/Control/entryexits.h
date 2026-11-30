#pragma once

#include "../Core/dma.h"
#include "../Maths/Rect.h"
#include "../Maths/Vector.h"
#include "../Templates/Pool.h"

class CEntity;
class CEntryExit;
class CPed;
class CPtrList;
class CQuadTreeNode;
class CVector2D;

// the entry-exit pool's size. Real name unknown: Android has a literal (455 there)
#define NUM_ENTRY_EXITS 400  // real name unknown

// CEntryExit::flags (Android's names)
#define EEFLAG_RUBBISH_VISIBLE 0x0001
#define EEFLAG_SKIP_WALK_IN 0x0002
#define EEFLAG_LINK_TO_PAIR 0x0004
#define EEFLAG_SHOP 0x0008
#define EEFLAG_LEAVE_SHOP 0x0010
#define EEFLAG_CARS_ALLOWED 0x0020
#define EEFLAG_BIKES_ALLOWED 0x0040
#define EEFLAG_WARP_GANG 0x0100
#define EEFLAG_NO_TELEPORT 0x0200
#define EEFLAG_RANDOMLY_CLOSED 0x0400
#define EEFLAG_VEHICLES_ONLY 0x0800
#define EEFLAG_BURGLARY_HOUSE 0x1000
#define EEFLAG_IN_USE 0x2000
#define EEFLAG_ENABLED 0x4000
#define EEFLAG_DELETE_AFTER_USE 0x8000

class CEntryExit
{
public:
    char cTitle[8];
    CRect rect;
    float pz;
    float prot;
    float spawnx;
    float spawny;
    float spawnz;
    float spawnrot;
    uint16 flags;
    uint8 areacode;
    uint8 extracol;
    uint8 openTime;
    uint8 shutTime;
    int8 NumRandomPedsToCreate;
    CEntryExit *pLink;
    static CEntryExit *ms_spawnPoint;
    static CEntity *ms_pDoor;
    static bool ms_bWarping;
    void SetFlag(uint16 flag) { flags |= flag; }
    bool IsInArea(const CVector &posn);
    bool TransitionStarted(CPed *pPed);
    bool TransitionFinished(CPed *pPed);
    void WarpGangWithPlayer(CPed *pPed);
    void FindValidTeleportPoint(CVector &posn);
    void GetCentre(CVector &c)
    {
        rect.GetCentre(c.x, c.y);
        c.z = pz;
    }
    void GetPositionRelativeToOutsideWorld(CVector &posn);
    void RequestAmbientPeds();
    void GenerateAmbientPeds(const CVector &spawn);
    void ProcessStealableObjects(CPed *pPed);
    void RequestObjectsInFrustum();
    CEntryExit *GetEntryExitToDisplayNameOf();
};

typedef class CPool<CEntryExit, CEntryExit> CEntryExitPool;

// CEntryExitManager::ms_exitEnterState
enum
{
    EE_DOING_NOTHING,
    EE_ENTERING,  // walking to the door under a fixed camera
    EE_CAMERA_FADE,  // fading out
    EE_JUST_ENTERED,  // arrived
    EE_JUST_ENTERED2,
};

// The DWARF makes the statics and the last few functions private. The five statics CEntryExit's TransitionStarted,
// TransitionFinished and GetEntryExitToDisplayNameOf use stay public: the original needs CEntryExit as a friend for
// them, which the DWARF can't show (it has no friend records) and Android's header doesn't declare
class CEntryExitManager
{
private:
    static CQuadTreeNode *mp_QuadTree;
public:
    static CEntryExitPool *mp_poolEntryExits;
private:
    static CEntryExit *mp_Active;
public:
    static CEntryExit *ms_entryExitStack[4];
    static int32 ms_entryExitStackPosn;
private:
    static CEntity *ms_visibleEntityList[32];
public:
    static int32 ms_numVisibleEntities;
private:
    static int32 ms_oldAreaCode;
public:
    static int32 ms_exitEnterState;
private:
    static bool ms_bDisabled;
    static bool ms_bBurglaryHousesEnabled;
public:
    static void Init();
    static void Shutdown();
    static void ShutdownForRestart();
    static void Update();
    static int32 AddOne(float px, float py, float pz, float prot, float wx, float wy, float wz, float spawnx,
                        float spawny, float spawnz, float spawnrot, int32 areacode, int32 flags, int32 extracol,
                        int32 openTime, int32 shutTime, Int32 ArgNumRandomPedsToCreate, const char *p_cTitle);
    static void DeleteOne(int32 index);
    static int32 GetEntryExitIndex(const char *pName, uint8 flagsSet, uint8 flagsClear);
    static int32 GetEnterState() { return ms_exitEnterState; }
    static CEntryExit *GetEntryExit(int32 index) { return mp_poolEntryExits->GetSlot(index); }
    static void SetEnabled(int32 index, bool enabled);
    static void SetEnabledByName(const char *p_cName, bool enabled);
    static void SetEntryExitFlag(const char *pName, uint32 flag, bool bSet);
    static void SetEntryExitFlagWithIndex(const int32 index, uint32 flag, bool bSet);
    static void DisableAllEntryExits(bool bDisable) { ms_bDisabled = bDisable; }
    static int32 FindNearestEntryExit(const CVector2D &pos, float range, int32 areaLeaving);
    static void PostEntryExitsCreation();
    static void LinkEntryExit(CEntryExit *pEntryExit);
    static bool WeAreInInteriorTransition();
    static void AddEntryExitToStack(CEntryExit *pEE);
    static void ClearEntryExitStack() { ms_entryExitStackPosn = 0; }
    static void GetPositionRelativeToOutsideWorld(CVector &posn);
    static CEntity *FindNearestDoor(const CEntryExit &entryExit, float range);
    static void EnableBurglaryHouses(bool bEnable);
    static CEntryExitPool &GetEntryExitPool() { return *mp_poolEntryExits; }
    static bool Save();
    static bool Load();
    static void SetAreaCodeForVisibleObjects();
    static void ResetAreaCodeForVisibleObjects();
    static void GotoEntryExit(CEntryExit *pEE);
    static void GotoEntryExitVC(const char *pName);
    static void GotoNextEntryExit();
    static void GotoPreviousEntryExit();
};
