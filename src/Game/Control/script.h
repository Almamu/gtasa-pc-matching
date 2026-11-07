// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Renderer/color.h"

#include <rwplcore.h>
#include "../Core/dma.h"

class CEntity;
class CPed;
class CPedGenerator;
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
    void StartOrRequestNewStreamedScriptBrainWithThisName(const char *pName, CEntity *pEntity, Int8 BrainType);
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
    void ReInitialise();
    bool LoadStreamedScript(RwStream *pStream, int32 StreamedScriptIndex);
    void RemoveStreamedScriptFromMemory(int32 StreamedScriptIndex);
    UInt8 GetNumUsersOfStreamedScript(int32 StreamedScriptIndex)
    {
        return ScriptStructures[StreamedScriptIndex].NumberOfUsers;
    }
};

class CTheScripts
{
public:
    static CStreamedScripts StreamedScripts;
    static void RemoveThisPed(CPed *pPed);
    static intro_text_line IntroTextLines[];
    static UInt16 NumberOfIntroTextLinesThisFrame;
    static CScriptsForBrains ScriptsForBrains;
    static Bool8 bDrawSubtitlesBeforeFade;
    static uint8 ScriptSpace[];
    static Bool8 bPlayerIsOffTheMap;
    static Bool8 bEnableCraneRaise;
    static Bool8 bEnableCraneLower;
    static Bool8 bEnableCraneRelease;
    static bool IsPlayerOnAMission();
    static void RemoveFromWaitingForScriptBrainArray(CEntity *pEntity, int16 BrainIndex);
    static CMissionCleanup MissionCleanUp;
    static void Process();
    static void Save();
    static void Load();
    static void DoScriptSetupAfterPoolsHaveLoaded();
};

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
