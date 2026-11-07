// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Renderer/color.h"

#include <rwplcore.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"

#include <rwcore.h>
#include <string.h>

class CBuilding;
class CCheckpoint;
class CEntity;
class CObject;
class CPed;
class CPedGenerator;
class CRunningScript;
class CVehicle;
class FxSystem_c;

// cleanup_entity_struct::Type values: the DWARF's anonymous enum of script.h (line 125)
enum
{
    CLEANUP_UNUSED,
    CLEANUP_CAR,
    CLEANUP_CHAR,
    CLEANUP_OBJECT,
    CLEANUP_EFFECT_SYSTEM,
    CLEANUP_PEDGROUP,
    CLEANUP_THREAT_LIST,
    CLEANUP_ATTRACTOR,
    CLEANUP_SEQUENCE_TASK,
    CLEANUP_DECISION_MAKER,
    CLEANUP_FRIEND_LIST,
    CLEANUP_SEARCHLIGHT,
    CLEANUP_CHECKPOINT,
    CLEANUP_TEXTURE_DICTIONARY,
};

struct cleanup_entity_struct
{
    UInt8 Type;
    Int32 Id;
};

class CMissionCleanup
{
    cleanup_entity_struct cleanup_entities[75];
public:
    cleanup_entity_struct *GetMissionEntities() { return cleanup_entities; }
    void RemoveEntityFromList(Int32 Id, UInt8 Type);
};

// 0x14 bytes: ~CObject's stride
struct script_brain_struct
{
    Int16 StreamedScriptIndex;  // 0x0
    Int8 TypeOfBrain;  // 0x2
    Int8 ObjectGroupingID;  // 0x3
    Bool8 bBrainActive;  // 0x4
    float ObjectBrainActivationRange;  // 0x8
    union
    {
        struct
        {
            int16 PedModelOrPedGeneratorIndex;
            UInt16 PercentageChance;
            UInt32 Pad;
        } RandomPedData;
        Char ScriptName[8];
    };  // 0xc
};

class CScriptsForBrains
{
public:
    // script_brain_struct::TypeOfBrain (the BrainType arguments): the DWARF's anonymous enum of script.h (line 264)
    enum
    {
        PED_STREAMED,
        OBJECT_STREAMED,
        PED_GENERATOR_STREAMED,
        CODE_PED,
        CODE_OBJECT,
        CODE_ATTRACTOR_PED,
    };

    script_brain_struct ScriptBrainArray[70];
    CScriptsForBrains();
    void Init();
    void SwitchAllObjectBrainsWithThisID(Int8 object_grouping_id, bool bBrainOn);
    void AddNewScriptBrain(Int16 StreamedScriptIndex, Int16 PedModelOrPedGeneratorIndex, UInt16 Percentage,
                           Int8 BrainType, Int8 object_grouping_id, float ObjectActivationRange);
    void AddNewStreamedScriptBrainForCodeUse(Int16 StreamedScriptIndex, Char *pScriptName, Int8 BrainType);
    void StartOrRequestNewStreamedScriptBrain(UInt8 ScriptBrainIndex, CEntity *pEntity, Int8 BrainType,
                                              Bool8 bFirstTime);
    void StartNewStreamedScriptBrain(UInt8 ScriptBrainIndex, CEntity *pEntity, Bool8 bPedCreatedAtAttractor);
    void CheckIfNewEntityNeedsScript(CEntity *pNewEntity, Int8 BrainType, CPedGenerator *pPedGen);
    Int16 GetIndexOfScriptBrainWithThisName(const Char *pScriptName, const Int8 BrainType);
    void StartOrRequestNewStreamedScriptBrainWithThisName(const char *pName, CEntity *pEntity, Int8 BrainType);
    void RequestAttractorScriptBrainWithThisName(const Char *pScriptName);
    void MarkAttractorScriptBrainWithThisNameAsNoLongerNeeded(const Char *pScriptName);
    Bool8 HasAttractorScriptBrainWithThisNameLoaded(const Char *pScriptName);
    void StartAttractorScriptBrainWithThisName(const Char *pScriptName, CEntity *pEntity, Bool8 bPedCreatedAtAttractor);
    Bool8 IsObjectWithinBrainActivationRange(CObject *pObject, const CVector &vecCentrePoint);
};

// PC has 34 locals (32 and two timers) where Android has 42: bIsThisAStreamedScript is at 0xc7
// (CStreamedScripts::StartNewStreamedScript)
class CRunningScript
{
public:
    CRunningScript *pNext;
    CRunningScript *pPrevious;
    Char ScriptName[8];
    UInt8 *BaseAddressOfThisScript;
    UInt8 *PCPointer;
    UInt8 *PCStack[8];
    UInt16 StackDepth;
    Int32 Locals[34];
    Bool8 bActive;
    Bool8 CmpFlag;
    Bool8 IsThisAMissionScript;
    Bool8 bIsThisAStreamedScript;
    Bool8 bIsThisAMiniGameScript;  // 0xc8
    Int8 ScriptBrainType;  // 0xc9
};

struct intro_text_line
{
    float ScriptTextXScale;  // 0x0
    float ScriptTextYScale;  // 0x4
    CRGBA ScriptTextColor;  // 0x8
    Bool8 ScriptTextJustify;  // 0xc
    Bool8 ScriptTextCentre;  // 0xd
    Bool8 ScriptTextBackgrnd;  // 0xe
    Bool8 ScriptTextBackgrndOnlyText;  // 0xf
    float ScriptTextWrapX;  // 0x10
    float ScriptTextCentreSize;  // 0x14
    CRGBA ScriptTextBackgrndColor;  // 0x18
    Bool8 ScriptTextProportional;  // 0x1c
    CRGBA ScriptTextDropShadowColour;  // 0x1d
    Int8 ScriptTextDropShadow;  // 0x21
    Int8 ScriptTextEdge;  // 0x22
    Bool8 ScriptTextBeforeFade;  // 0x23
    Bool8 ScriptTextRightJustify;  // 0x24
    UInt8 Pad;  // 0x25
    Int32 ScriptTextFontStyle;  // 0x28
    float ScriptTextAtX;  // 0x2c
    float ScriptTextAtY;  // 0x30
    Char ScriptTextLabel[8];  // 0x34
    Int32 NumberToInsert1;  // 0x3c
    Int32 NumberToInsert2;  // 0x40
};

// 0x18 bytes: DrawScriptSpheres' stride
struct script_sphere_struct
{
    Bool8 bUsed;  // 0x0
    UInt8 Pad;  // 0x1
    UInt16 ReferenceIndex;  // 0x2
    UInt32 UniqueId;  // 0x4
    CVector Centre;  // 0x8
    float Radius;  // 0x14
};

// 0xc bytes: UndoBuildingSwaps' stride
struct building_swap_struct
{
    CBuilding *pBuilding;  // 0x0
    Int32 NewModelIndex;  // 0x4
    Int32 OldModelIndex;  // 0x8
};

struct invisibility_setting_struct
{
    CEntity *pEntity;
};

// 8 bytes: GetActualScriptThingIndex's stride
struct script_effect_struct
{
    Bool8 bUsed;  // 0x0
    UInt8 Pad;  // 0x1
    UInt16 ReferenceIndex;  // 0x2
    FxSystem_c *pFXSystem;  // 0x4
};

// 0x7c bytes: GetActualScriptThingIndex's stride
struct script_searchlight_struct
{
    Bool8 bUsed;  // 0x0
    Bool8 bClipIfColliding;  // 0x1
    Bool8 bRenderGroundLight;  // 0x2
    UInt8 SearchLightState;  // 0x3
    UInt16 ReferenceIndex;  // 0x4
    CVector SearchLightSource;  // 0x8
    CVector SearchLightPointAt;  // 0x14
    float Radius;  // 0x20
    float SourceRadius;  // 0x24
    CVector SearchLightPoint1;  // 0x28
    CVector SearchLightPoint2;  // 0x34
    float MoveSpeed;  // 0x40
    CEntity *pSearchLightSourceEntity;  // 0x44
    CEntity *pSearchLightTargetEntity;  // 0x48
    CObject *pSearchLightBase;  // 0x4c
    CObject *pSearchLightHousing;  // 0x50
    CObject *pSearchLightBulb;  // 0x54
    CVector vecEllipseCentre;  // 0x58
    CVector vecEllipseForward;  // 0x64
    CVector vecEllipseSide;  // 0x70
};

// 8 bytes: GetActualScriptThingIndex's stride
struct script_checkpoint_struct
{
    Bool8 bUsed;  // 0x0
    UInt16 ReferenceIndex;  // 0x2
    CCheckpoint *pCheckpoint;  // 0x4
};

// 4 bytes: GetActualScriptThingIndex's stride
struct script_unique_thing_struct
{
    Bool8 bUsed;  // 0x0
    UInt16 ReferenceIndex;  // 0x2
};

// CTheScripts::GetNewUniqueScriptThingIndex's and GetActualScriptThingIndex's ArrayToUse
#define SCRIPT_THING_SPHERE 0  // ScriptSphereArray
#define SCRIPT_THING_EFFECT_SYSTEM 1  // ScriptEffectSystemArray
#define SCRIPT_THING_SEARCHLIGHT 2  // ScriptSearchLightArray
#define SCRIPT_THING_CHECKPOINT 3  // ScriptCheckpointArray
#define SCRIPT_THING_SEQUENCE_TASK 4  // ScriptSequenceTaskArray
#define SCRIPT_THING_FIRE 5  // gFireManager.m_Fires
#define SCRIPT_THING_2D_EFFECT 6  // CScripted2dEffects (attractors)
#define SCRIPT_THING_DECISION_MAKER 7  // CDecisionMakerTypes
#define SCRIPT_THING_PED_GROUP 8  // CPedGroups

struct jump_table_entry
{
    Int32 Value;
    Int32 Address;
};

// script_resource_struct's ResourceType: what ResourceIndex counts (names ours, not the original's (unconfirmed);
// defines, as the units' DWARF has no enum for them)
#define SCRIPT_RESOURCE_NONE 0  // a free slot
#define SCRIPT_RESOURCE_ANIMATION 1  // an animation block (CStreaming::RequestAnimations)
#define SCRIPT_RESOURCE_MODEL 2  // a model index (special characters as their model, 290 + slot)
#define SCRIPT_RESOURCE_DECISION_MAKER 3  // a decision maker's unique script id

struct script_resource_struct
{
    Int32 ResourceIndex;
    CRunningScript *pUsedBy;
    UInt16 ResourceType;
};

class CScriptResourceManager
{
    script_resource_struct ScriptResources[75];
public:
    void Initialise();
    void AddToResourceManager(Int32 Index, UInt32 Type, CRunningScript *pScriptUsingThisResource);
    Bool8 RemoveFromResourceManager(Int32 Index, UInt32 Type, CRunningScript *pScriptFreeingThisResource);
    Bool8 HasResourceBeenRequested(Int32 Index, UInt32 Type);
};

struct streamed_script_struct
{
    UInt8 *pStreamedScriptMemory;
    UInt8 NumberOfUsers;
    Int16 IndexUsedByScriptFile;
    Char Filename[20];
    Int32 SizeInBytes;
};

class CStreamedScripts
{
    streamed_script_struct ScriptStructures[82];
    UInt32 SizeOfLargestStreamedScript;
    UInt16 NumberOfStreamedScripts;
public:
    void Initialise();
    void ReInitialise();
    int32 RegisterScript(const char *pName);
    void ReadStreamedScriptData();
    Int16 GetProperIndexFromIndexUsedByScript(Int16 IndexFromScriptFile);
    int32 FindStreamedScriptQuiet(const char *pName);
    int32 FindStreamedScript(const char *pName);
    bool LoadStreamedScript(RwStream *pStream, int32 StreamedScriptIndex);
    CRunningScript *StartNewStreamedScript(int32 StreamedScriptIndex);
    void RemoveStreamedScriptFromMemory(int32 StreamedScriptIndex);
    const char *GetStreamedScriptFilename(UInt16 StreamedScriptIndex);
    UInt8 GetNumUsersOfStreamedScript(int32 StreamedScriptIndex)
    {
        return ScriptStructures[StreamedScriptIndex].NumberOfUsers;
    }
    void SetNumUsersOfStreamedScript(int32 StreamedScriptIndex, UInt8 NewNumberOfUsers)
    {
        ScriptStructures[StreamedScriptIndex].NumberOfUsers = NewNumberOfUsers;
    }
    UInt8 *GetPointerToStreamedScriptMemory(int32 StreamedScriptIndex)
    {
        return ScriptStructures[StreamedScriptIndex].pStreamedScriptMemory;
    }
    Int32 GetStreamedScriptWithThisStartAddress(UInt8 *pStartAddress);
};

struct entity_waiting_for_script_brain
{
    CEntity *pEntity;
    Int16 ScriptBrainIndex;
};

struct connect_lods_objects
{
    Int32 Object1ID;
    Int32 Object2ID;
};

class CTheScripts
{
public:
    static script_sphere_struct ScriptSphereArray[16];
    static building_swap_struct BuildingSwapArray[25];
    static invisibility_setting_struct InvisibilitySettingArray[20];
    static Int32 SuppressedVehicleModels[40];
    static Int32 VehicleModelsBlockedByScript[20];
    static script_effect_struct ScriptEffectSystemArray[32];
    static script_searchlight_struct ScriptSearchLightArray[8];
    static script_checkpoint_struct ScriptCheckpointArray[20];
    static script_unique_thing_struct ScriptSequenceTaskArray[];
    static CScriptResourceManager ScriptResourceManager;
    static CStreamedScripts StreamedScripts;
    static entity_waiting_for_script_brain EntitiesWaitingForScriptBrain[150];
    static void RemoveThisPed(CPed *pPed);
    static void ScriptDebugLine3D(float x1, float y1, float z1, float x2, float y2, float z2, UInt32 Colour1,
                                  UInt32 Colour2);
    static intro_text_line IntroTextLines[];
    static UInt16 NumberOfIntroTextLinesThisFrame;
    static CScriptsForBrains ScriptsForBrains;
    static Bool8 bDrawSubtitlesBeforeFade;
    static uint8 ScriptSpace[];
    static connect_lods_objects ScriptConnectLodsObjects[10];
    static Bool8 bPlayerIsOffTheMap;
    static Bool8 HideAllFrontEndMapBlips;
    static Bool8 DbgFlag;
    static UInt8 RadarZoomValue;
    static Bool8 bEnableCraneRaise;
    static Bool8 bEnableCraneLower;
    static Bool8 bEnableCraneRelease;
    static UInt16 NumberOfEntriesStillToReadForSwitch;
    static Int32 ValueToCheckInSwitchStatement;
    static Bool8 SwitchDefaultExists;
    static Int32 SwitchDefaultAddress;
    static UInt16 NumberOfEntriesInSwitchTable;
    static jump_table_entry SwitchJumpTable[75];
    static bool IsPlayerOnAMission();
    static void RemoveFromWaitingForScriptBrainArray(CEntity *pEntity, int16 BrainIndex);
    static CMissionCleanup MissionCleanUp;
    static void Process();
    static CRunningScript *StartNewScript(UInt8 *pStartPC);
    static void Save();
    static void Load();
    static void DoScriptSetupAfterPoolsHaveLoaded();
    static int32 GetNewUniqueScriptThingIndex(int32 ArrayIndex, UInt8 ArrayToUse);
    static int32 GetActualScriptThingIndex(int32 Index, UInt8 ArrayToUse);
    static void DrawScriptSpheres();
    static int32 AddScriptSphere(UInt32 SphereId, CVector CentreCoords, float Radius);
    static void RemoveScriptSphere(int32 ScriptSphereIndex);
    static void AddToBuildingSwapArray(CBuilding *pBildng, Int32 OldModIndx, Int32 NewModIndx);
    static void AddToInvisibilitySwapArray(CEntity *pEnt, bool bVisible);
    static void UndoBuildingSwaps();
    static void UndoEntityInvisibilitySettings();
    static void ClearAllSuppressedCarModels();
    static void AddToSuppressedCarModelArray(Int32 NewCarModel);
    static void RemoveFromSuppressedCarModelArray(Int32 CarModelToRemove);
    static Bool8 HasCarModelBeenSuppressed(Int32 CarModel);
    static void ClearAllVehicleModelsBlockedByScript();
    static void AddToVehicleModelsBlockedByScript(Int32 NewVehicleModel);
    static void RemoveFromVehicleModelsBlockedByScript(Int32 VehicleModelToRemove);
    static Bool8 HasVehicleModelBeenBlockedByScript(Int32 VehicleModel);
    static void ClearSpaceForMissionEntity(const CVector &vecPos, CEntity *pEntity);
    static void InitialiseConnectLodObjects(UInt16 ArrayIndex);
    static void InitialiseAllConnectLodObjects();
    static void AddToListOfConnectedLodObjects(CObject *pObject1, CObject *pObject2);
    static void ScriptConnectLodsFunction(Int32 ObjectId1, Int32 ObjectId2);
    static Int32 ReadInt32FromScript(UInt8 *&PC);
    static Int16 ReadInt16FromScript(UInt8 *&PC);
    static Int8 ReadInt8FromScript(UInt8 *&PC);
    static void ReinitialiseSwitchStatementData();
    static void AddToSwitchJumpTable(Int32 NewValue, Int32 NewAddress);
    static void UseSwitchJumpTable(Int32 *pJumpAddress);
    static bool CheckStreamedScriptVersion(RwStream *pStream, char *strFileName);
    static void AddToWaitingForScriptBrainArray(CEntity *pEntity, Int16 ScriptBrainToLoad);
    static void ProcessWaitingForScriptBrainArray();
};

inline void CopyUnalignedInt32(void *pDest, void *pSrc)
{
    memcpy(pDest, pSrc, 4);
}

inline void CopyUnalignedInt16(void *pDest, void *pSrc)
{
    memcpy(pDest, pSrc, 2);
}

inline Int32 CTheScripts::ReadInt32FromScript(UInt8 *&PC)
{
    Int32 NewVar;
    CopyUnalignedInt32(&NewVar, PC);
    PC += 4;
    return NewVar;
}

inline Int16 CTheScripts::ReadInt16FromScript(UInt8 *&PC)
{
    Int16 NewVar;
    CopyUnalignedInt16(&NewVar, PC);
    PC += 2;
    return NewVar;
}

inline Int8 CTheScripts::ReadInt8FromScript(UInt8 *&PC)
{
    Int8 OneByte = *(Int8 *)PC;
    PC += 1;
    return OneByte;
}

struct upsidedown_car_data
{
    Int32 CarID;
    UInt32 UpsideDownTimer;
};

class CUpsideDownCarCheck
{
    upsidedown_car_data Cars[6];
public:
    Bool8 IsCarUpsideDown(const CVehicle *pVehicleToCheck);
};
