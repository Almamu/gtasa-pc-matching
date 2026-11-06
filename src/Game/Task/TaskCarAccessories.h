// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"

class CTaskSimpleCarAlign
{
public:
    static void FinishAnimCarAlignCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarOpenDoorFromOutside
{
public:
    static void FinishAnimCarOpenDoorFromOutsideCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarOpenLockedDoorFromOutside
{
public:
    static void FinishAnimCarOpenLockedDoorFromOutsideCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimplePickUpBike
{
public:
    static void FinishAnimPickUpBikeCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarCloseDoorFromInside
{
public:
    static void FinishAnimCarCloseDoorFromInsideCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarCloseDoorFromOutside
{
public:
    static void FinishAnimCarCloseDoorFromOutsideCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarGetIn
{
public:
    static void FinishAnimCarGetInCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarShuffle
{
public:
    static void FinishAnimCarShuffleCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarGetOut
{
public:
    static void FinishAnimCarGetOutCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarJumpOut
{
public:
    static void FinishAnimCarJumpOutCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarSlowDragPedOut
{
public:
    static void FinishAnimCarSlowDragPedOutCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarSlowBeDraggedOut
{
public:
    static void FinishAnimCarSlowBeDraggedOutCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleBikeJacked
{
public:
    static void FinishAnimBikeHitCB(CAnimBlendAssociation *pAnim, void *pData);
};
