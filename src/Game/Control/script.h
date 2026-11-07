// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Renderer/color.h"

#include "../Core/dma.h"

#include <rwcore.h>
#include <string.h>

class CEntity;
class CObject;
class CPedGenerator;
class CRunningScript;
class CVehicle;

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
    Int16 StreamedScriptIndex;
    uint8 _pad2[0x12];
};

class CScriptsForBrains
{
public:
    script_brain_struct ScriptBrainArray[70];
    void CheckIfNewEntityNeedsScript(CEntity *pNewEntity, Int8 BrainType, CPedGenerator *pPedGen);
    void RequestAttractorScriptBrainWithThisName(const Char *pScriptName);
    void MarkAttractorScriptBrainWithThisNameAsNoLongerNeeded(const Char *pScriptName);
    void StartOrRequestNewStreamedScriptBrainWithThisName(const char *pName, CEntity *pEntity, Int8 BrainType);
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

struct connect_lods_objects
{
    Int32 Object1ID;
    Int32 Object2ID;
};

class CTheScripts
{
public:
    static intro_text_line IntroTextLines[];
    static UInt16 NumberOfIntroTextLinesThisFrame;
    static CScriptsForBrains ScriptsForBrains;
    static CScriptResourceManager ScriptResourceManager;
    static CStreamedScripts StreamedScripts;
    static Bool8 bDrawSubtitlesBeforeFade;
    static uint8 ScriptSpace[];
    static connect_lods_objects ScriptConnectLodsObjects[10];
    static Bool8 bPlayerIsOffTheMap;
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
