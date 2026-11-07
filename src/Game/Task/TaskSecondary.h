// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"

// Partial: only its expressions
class CTaskSimpleFacial
{
public:
    // m_type's values: the expressions (the DWARF's anonymous enum, TaskSecondary.h:194)
    enum
    {
        FACIAL_SURPRISEPANIC,
        FACIAL_SURPRISEMILD,
        FACIAL_CURIOSITY,
        FACIAL_ANGER,
        FACIAL_HAPPINESS,
        FACIAL_SADNESS,
        MAX_NUM_EMOTIONS,
        FACIAL_TALKING,
        FACIAL_CHEWING,
    };
};

// Partial: what's called from outside the task
class CTaskComplexFacial
{
public:
    void SetRequest(int32 type, int32 time, int32 type2, int32 time2);
    void StopAll();
};

class CTaskSimpleShakeFist
{
public:
    static void FinishAnimShakeFistCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleHoldEntity
{
public:
    static void FinishAnimHoldEntityCB(CAnimBlendAssociation *pAnim, void *pData);
};
