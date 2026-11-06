// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"

class CPed;
class CTask;

class CTaskSimpleDie
{
public:
    static void FinishAnimDieCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleSitDown
{
public:
    static void FinishAnimSitDownCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleStandUp
{
public:
    static void FinishAnimStandUpCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleTurn180
{
public:
    static void FinishAnimTurn180CB(CAnimBlendAssociation *pAnim, void *pData);
};

class CScriptedBrainTaskStore
{
public:
    static CTask *GetTask(const CPed *pPed);
};
