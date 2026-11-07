// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CEntity;
class CPedGenerator;

class CScriptsForBrains
{
public:
    void CheckIfNewEntityNeedsScript(CEntity *pNewEntity, Int8 BrainType, CPedGenerator *pPedGen);
};

class CTheScripts
{
public:
    static CScriptsForBrains ScriptsForBrains;
    static uint8 ScriptSpace[];
    static Bool8 bPlayerIsOffTheMap;
    static bool IsPlayerOnAMission();
};
